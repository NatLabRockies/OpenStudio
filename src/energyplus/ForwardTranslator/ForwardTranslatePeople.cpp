/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "../ForwardTranslator.hpp"

#include "../../model/Model.hpp"
#include "../../model/People.hpp"
#include "../../model/People_Impl.hpp"
#include "../../model/PeopleDefinition.hpp"
#include "../../model/PeopleDefinition_Impl.hpp"
#include "../../model/ComfortViewFactorAngles.hpp"
#include "../../model/Space.hpp"
#include "../../model/Space_Impl.hpp"
#include "../../model/SpaceType.hpp"
#include "../../model/SpaceType_Impl.hpp"
#include "../../model/ThermalZone.hpp"
#include "../../model/ThermalZone_Impl.hpp"
#include "../../model/Schedule.hpp"
#include "../../model/Schedule_Impl.hpp"
#include "../../model/Surface.hpp"
#include "../../model/Surface_Impl.hpp"
#include "../../model/SubSurface.hpp"
#include "../../model/SubSurface_Impl.hpp"
#include "../../model/InternalMass.hpp"
#include "../../model/InternalMass_Impl.hpp"
#include "../../model/ComfortViewFactorAngles.hpp"
#include "../../model/ComfortViewFactorAngles_Impl.hpp"
#include "../../model/LifeCycleCost.hpp"

#include "../../utilities/idf/IdfExtensibleGroup.hpp"

#include <utilities/idd/People_FieldEnums.hxx>
#include <utilities/idd/People_Definition_FieldEnums.hxx>
#include <utilities/idd/People_Instance_FieldEnums.hxx>
#include "../../utilities/idd/IddEnums.hpp"
#include <utilities/idd/IddEnums.hxx>

using namespace openstudio::model;

using namespace std;

namespace openstudio {

namespace energyplus {

  boost::optional<IdfObject> ForwardTranslator::translatePeople(People& modelObject) {
    if (m_forwardTranslatorOptions.excludeSpaceLoadInstances()) {
      return translatePeopleLegacy(modelObject);
    }
    return translatePeopleInstance(modelObject);
  }

  boost::optional<IdfObject> ForwardTranslator::translatePeopleLegacy(People& modelObject) {
    IdfObject idfObject(openstudio::IddObjectType::People);
    m_idfObjects.push_back(idfObject);

    for (LifeCycleCost lifeCycleCost : modelObject.lifeCycleCosts()) {
      translateAndMapModelObject(lifeCycleCost);
    }

    PeopleDefinition definition = modelObject.peopleDefinition();

    idfObject.setString(PeopleFields::Name, modelObject.name().get());

    IdfObject parentIdfObject = getSpaceLoadParent(modelObject);
    idfObject.setString(PeopleFields::ZoneorZoneListorSpaceorSpaceListName, parentIdfObject.nameString());

    if (boost::optional<Schedule> schedule = modelObject.numberofPeopleSchedule()) {
      auto idf_schedule_ = translateAndMapModelObject(*schedule);
      OS_ASSERT(idf_schedule_);
      idfObject.setString(PeopleFields::NumberofPeopleScheduleName, idf_schedule_->nameString());
    }

    idfObject.setString(PeopleFields::NumberofPeopleCalculationMethod, definition.numberofPeopleCalculationMethod());

    double multiplier = modelObject.multiplier();

    OptionalDouble d = definition.numberofPeople();
    if (d) {
      idfObject.setDouble(PeopleFields::NumberofPeople, (*d) * multiplier);
    }

    d = definition.peopleperSpaceFloorArea();
    if (d) {
      idfObject.setDouble(PeopleFields::PeopleperFloorArea, (*d) * multiplier);
    }

    d = definition.spaceFloorAreaperPerson();
    if (d) {
      idfObject.setDouble(PeopleFields::FloorAreaperPerson, (*d) * multiplier);
    }

    d = definition.fractionRadiant();
    if (d) {
      idfObject.setDouble(PeopleFields::FractionRadiant, *d);
    }

    d = definition.sensibleHeatFraction();
    if (d) {
      idfObject.setDouble(PeopleFields::SensibleHeatFraction, *d);
    }

    if (boost::optional<Schedule> schedule_ = modelObject.activityLevelSchedule()) {
      if (auto idf_schedule_ = translateAndMapModelObject(schedule_.get())) {
        idfObject.setString(PeopleFields::ActivityLevelScheduleName, idf_schedule_->nameString());
      }
    }

    if (!definition.isCarbonDioxideGenerationRateDefaulted()) {
      idfObject.setDouble(PeopleFields::CarbonDioxideGenerationRate, definition.carbonDioxideGenerationRate());
    }

    if (!definition.isEnableASHRAE55ComfortWarningsDefaulted()) {
      if (definition.enableASHRAE55ComfortWarnings()) {
        idfObject.setString(PeopleFields::EnableASHRAE55ComfortWarnings, "Yes");
      } else {
        idfObject.setString(PeopleFields::EnableASHRAE55ComfortWarnings, "No");
      }
    }

    std::string mrtType = definition.meanRadiantTemperatureCalculationType();
    if (auto target = modelObject.surfaceNameAngleFactorListName()) {
      if (target->optionalCast<Surface>() || target->optionalCast<SubSurface>() || target->optionalCast<InternalMass>()) {
        if (!istringEqual(mrtType, "SurfaceWeighted")) {
          LOG(Warn, modelObject.briefDescription() << " references " << target->briefDescription()
                                                   << ", but its PeopleDefinition has Mean Radiant Temperature Calculation Type '" << mrtType
                                                   << "'. Using 'SurfaceWeighted'.");
        }
        if (auto idfTarget = translateAndMapModelObject(*target)) {
          mrtType = "SurfaceWeighted";
          idfObject.setString(PeopleFields::SurfaceName_AngleFactorListName, idfTarget->nameString());
        } else {
          LOG(Warn, "Could not translate " << target->briefDescription() << " referenced by " << modelObject.briefDescription()
                                           << "; using 'EnclosureAveraged' for Mean Radiant Temperature Calculation Type.");
          mrtType = "EnclosureAveraged";
        }
      } else if (target->optionalCast<ComfortViewFactorAngles>()) {
        if (!istringEqual(mrtType, "AngleFactor")) {
          LOG(Warn, modelObject.briefDescription() << " references " << target->briefDescription()
                                                   << ", but its PeopleDefinition has Mean Radiant Temperature Calculation Type '" << mrtType
                                                   << "'. Using 'AngleFactor'.");
        }
        if (auto idfTarget = translateAndMapModelObject(*target)) {
          mrtType = "AngleFactor";
          idfObject.setString(PeopleFields::SurfaceName_AngleFactorListName, idfTarget->nameString());
        } else {
          LOG(Warn, "Could not translate " << target->briefDescription() << " referenced by " << modelObject.briefDescription()
                                           << "; using 'EnclosureAveraged' for Mean Radiant Temperature Calculation Type.");
          mrtType = "EnclosureAveraged";
        }
      } else {
        LOG(Warn, modelObject.briefDescription() << " references unsupported Surface Name/Angle Factor List Name object "
                                                 << target->briefDescription()
                                                 << "; using 'EnclosureAveraged' for Mean Radiant Temperature Calculation Type.");
        mrtType = "EnclosureAveraged";
      }
    } else if (!istringEqual(mrtType, "EnclosureAveraged")) {
      LOG(Warn, modelObject.briefDescription() << " has Mean Radiant Temperature Calculation Type '" << mrtType
                                               << "' but no Surface Name/Angle Factor List Name; using 'EnclosureAveraged'.");
      mrtType = "EnclosureAveraged";
    }

    if (!definition.isMeanRadiantTemperatureCalculationTypeDefaulted() || !istringEqual(mrtType, "EnclosureAveraged")) {
      idfObject.setString(PeopleFields::MeanRadiantTemperatureCalculationType, mrtType);
    }

    if (boost::optional<Schedule> schedule_ = modelObject.workEfficiencySchedule()) {
      if (auto idf_schedule_ = translateAndMapModelObject(schedule_.get())) {
        idfObject.setString(PeopleFields::WorkEfficiencyScheduleName, idf_schedule_->nameString());
      }
    }

    // Clothing Insulation
    // ---
    // ClothingInsulationSchedule: Only Clothing Insulation Schedule Name should be filled.
    // DynamicClothingModelASHRAE55: Neither should be filled.
    // CalculationMethodSchedule: Both Clothing Insulation Calculation Method Schedule Name and Clothing Insulation Schedule Name should be filled.

    // Clothing Insulation Calculation Method
    const std::string clothingInsulationCalculationMethod = modelObject.clothingInsulationCalculationMethod();
    idfObject.setString(PeopleFields::ClothingInsulationCalculationMethod, clothingInsulationCalculationMethod);

    // Clothing Insulation Calculation Method Schedule Name
    if (istringEqual(clothingInsulationCalculationMethod, "CalculationMethodSchedule")) {
      if (boost::optional<Schedule> schedule_ = modelObject.clothingInsulationCalculationMethodSchedule()) {
        if (auto idf_schedule_ = translateAndMapModelObject(schedule_.get())) {
          idfObject.setString(PeopleFields::ClothingInsulationCalculationMethodScheduleName, idf_schedule_->nameString());
        }
      }
    }

    // Clothing Insulation Schedule Name
    if (istringEqual(clothingInsulationCalculationMethod, "ClothingInsulationSchedule")
        || istringEqual(clothingInsulationCalculationMethod, "CalculationMethodSchedule")) {
      if (boost::optional<Schedule> schedule_ = modelObject.clothingInsulationSchedule()) {
        if (auto idf_schedule_ = translateAndMapModelObject(schedule_.get())) {
          idfObject.setString(PeopleFields::ClothingInsulationScheduleName, idf_schedule_->nameString());
        }
      }
    }

    if (boost::optional<Schedule> schedule_ = modelObject.airVelocitySchedule()) {
      if (auto idf_schedule_ = translateAndMapModelObject(schedule_.get())) {
        idfObject.setString(PeopleFields::AirVelocityScheduleName, idf_schedule_->nameString());
      }
    }

    // As of 22.2.0, this is no longer possible to make this an extensible field
    // because E+ added 3 regular fields at the end (eg: Ankle Level Velocity Schedule Name)
    for (int i = 0, numComfortModelTypes = 0; i < definition.numThermalComfortModelTypes(); ++i) {
      OptionalString s = definition.getThermalComfortModelType(i);
      if (s) {
        ++numComfortModelTypes;
        if (numComfortModelTypes > 7) {
          LOG(Warn, "For " << definition.briefDescription() << ", only 7 Thermal Comfort Model Types are supported by EnergyPlus, number "
                           << numComfortModelTypes << " [=" << *s << "] will be ignored.");
        } else {
          idfObject.setString(PeopleFields::ThermalComfortModel1Type + i, *s);
        }
      }
    }

    if (boost::optional<Schedule> schedule_ = modelObject.ankleLevelAirVelocitySchedule()) {
      if (auto idf_schedule_ = translateAndMapModelObject(schedule_.get())) {
        idfObject.setString(PeopleFields::AnkleLevelAirVelocityScheduleName, idf_schedule_->nameString());
      }
    }

    if (!modelObject.isColdStressTemperatureThresholdDefaulted()) {
      idfObject.setDouble(PeopleFields::ColdStressTemperatureThreshold, modelObject.coldStressTemperatureThreshold());
    }

    if (!modelObject.isHeatStressTemperatureThresholdDefaulted()) {
      idfObject.setDouble(PeopleFields::HeatStressTemperatureThreshold, modelObject.heatStressTemperatureThreshold());
    }

    return idfObject;
  }

  boost::optional<IdfObject> ForwardTranslator::translatePeopleInstance(People& modelObject) {

    IdfObject idfObject = createRegisterAndNameIdfObject(openstudio::IddObjectType::People_Instance, modelObject);

    for (LifeCycleCost lifeCycleCost : modelObject.lifeCycleCosts()) {
      translateAndMapModelObject(lifeCycleCost);
    }

    PeopleDefinition definition = modelObject.peopleDefinition();
    std::string mrtType = definition.meanRadiantTemperatureCalculationType();
    if (boost::optional<ModelObject> target = modelObject.surfaceNameAngleFactorListName()) {
      if (target->optionalCast<Surface>() || target->optionalCast<SubSurface>() || target->optionalCast<InternalMass>()) {
        if (!istringEqual(mrtType, "SurfaceWeighted")) {
          LOG(Warn, modelObject.briefDescription() << " references " << target->briefDescription()
                                                   << ", but its PeopleDefinition has Mean Radiant Temperature Calculation Type '" << mrtType
                                                   << "'. Using 'SurfaceWeighted'.");
        }
        if (auto idfTarget = translateAndMapModelObject(*target)) {
          mrtType = "SurfaceWeighted";
          idfObject.setString(People_InstanceFields::SurfaceName_AngleFactorListName, idfTarget->nameString());
        } else {
          LOG(Warn, "Could not translate " << target->briefDescription() << " referenced by " << modelObject.briefDescription()
                                           << "; using 'EnclosureAveraged' for Mean Radiant Temperature Calculation Type.");
          mrtType = "EnclosureAveraged";
        }
      } else if (target->optionalCast<ComfortViewFactorAngles>()) {
        if (!istringEqual(mrtType, "AngleFactor")) {
          LOG(Warn, modelObject.briefDescription() << " references " << target->briefDescription()
                                                   << ", but its PeopleDefinition has Mean Radiant Temperature Calculation Type '" << mrtType
                                                   << "'. Using 'AngleFactor'.");
        }
        if (auto idfTarget = translateAndMapModelObject(*target)) {
          mrtType = "AngleFactor";
          idfObject.setString(People_InstanceFields::SurfaceName_AngleFactorListName, idfTarget->nameString());
        } else {
          LOG(Warn, "Could not translate " << target->briefDescription() << " referenced by " << modelObject.briefDescription()
                                           << "; using 'EnclosureAveraged' for Mean Radiant Temperature Calculation Type.");
          mrtType = "EnclosureAveraged";
        }
      } else {
        LOG(Warn, modelObject.briefDescription() << " references unsupported Surface Name/Angle Factor List Name object "
                                                 << target->briefDescription()
                                                 << "; using 'EnclosureAveraged' for Mean Radiant Temperature Calculation Type.");
        mrtType = "EnclosureAveraged";
      }
    } else if (!istringEqual(mrtType, "EnclosureAveraged")) {
      LOG(Warn, modelObject.briefDescription() << " has Mean Radiant Temperature Calculation Type '" << mrtType
                                               << "' but no Surface Name/Angle Factor List Name; using 'EnclosureAveraged'.");
      mrtType = "EnclosureAveraged";
    }

    auto definitionIdfObject_ = translateAndMapModelObject(definition);
    OS_ASSERT(definitionIdfObject_);
    if (!definition.isMeanRadiantTemperatureCalculationTypeDefaulted() || !istringEqual(mrtType, "EnclosureAveraged")) {
      // The instance target determines the effective MRT type, so override the definition's original value in the translated IDF.
      definitionIdfObject_->setString(People_DefinitionFields::MeanRadiantTemperatureCalculationType, mrtType);
    }
    idfObject.setString(People_InstanceFields::PeopleDefinitionName, definitionIdfObject_->nameString());

    IdfObject parentIdfObject = getSpaceLoadParent(modelObject);
    idfObject.setString(People_InstanceFields::ZoneorZoneListorSpaceorSpaceListName, parentIdfObject.nameString());

    if (boost::optional<Schedule> schedule = modelObject.numberofPeopleSchedule()) {
      auto idf_schedule_ = translateAndMapModelObject(*schedule);
      OS_ASSERT(idf_schedule_);
      idfObject.setString(People_InstanceFields::NumberofPeopleScheduleName, idf_schedule_->nameString());
    }

    if (boost::optional<Schedule> schedule_ = modelObject.activityLevelSchedule()) {
      if (auto idf_schedule_ = translateAndMapModelObject(schedule_.get())) {
        idfObject.setString(People_InstanceFields::ActivityLevelScheduleName, idf_schedule_->nameString());
      }
    }

    if (boost::optional<Schedule> schedule_ = modelObject.workEfficiencySchedule()) {
      if (auto idf_schedule_ = translateAndMapModelObject(schedule_.get())) {
        idfObject.setString(People_InstanceFields::WorkEfficiencyScheduleName, idf_schedule_->nameString());
      }
    }

    // Clothing Insulation
    // ---
    // ClothingInsulationSchedule: Only Clothing Insulation Schedule Name should be filled.
    // DynamicClothingModelASHRAE55: Neither should be filled.
    // CalculationMethodSchedule: Both Clothing Insulation Calculation Method Schedule Name and Clothing Insulation Schedule Name should be filled.

    // Clothing Insulation Calculation Method
    const std::string clothingInsulationCalculationMethod = modelObject.clothingInsulationCalculationMethod();
    idfObject.setString(People_InstanceFields::ClothingInsulationCalculationMethod, clothingInsulationCalculationMethod);

    // Clothing Insulation Calculation Method Schedule Name
    if (istringEqual(clothingInsulationCalculationMethod, "CalculationMethodSchedule")) {
      if (boost::optional<Schedule> schedule_ = modelObject.clothingInsulationCalculationMethodSchedule()) {
        if (auto idf_schedule_ = translateAndMapModelObject(schedule_.get())) {
          idfObject.setString(People_InstanceFields::ClothingInsulationCalculationMethodScheduleName, idf_schedule_->nameString());
        }
      }
    }

    // Clothing Insulation Schedule Name
    if (istringEqual(clothingInsulationCalculationMethod, "ClothingInsulationSchedule")
        || istringEqual(clothingInsulationCalculationMethod, "CalculationMethodSchedule")) {
      if (boost::optional<Schedule> schedule_ = modelObject.clothingInsulationSchedule()) {
        if (auto idf_schedule_ = translateAndMapModelObject(schedule_.get())) {
          idfObject.setString(People_InstanceFields::ClothingInsulationScheduleName, idf_schedule_->nameString());
        }
      }
    }

    if (boost::optional<Schedule> schedule_ = modelObject.airVelocitySchedule()) {
      if (auto idf_schedule_ = translateAndMapModelObject(schedule_.get())) {
        idfObject.setString(People_InstanceFields::AirVelocityScheduleName, idf_schedule_->nameString());
      }
    }

    idfObject.setDouble(People_InstanceFields::Multiplier, modelObject.multiplier());

    if (boost::optional<Schedule> schedule_ = modelObject.ankleLevelAirVelocitySchedule()) {
      if (auto idf_schedule_ = translateAndMapModelObject(schedule_.get())) {
        idfObject.setString(People_InstanceFields::AnkleLevelAirVelocityScheduleName, idf_schedule_->nameString());
      }
    }

    if (!modelObject.isColdStressTemperatureThresholdDefaulted()) {
      idfObject.setDouble(People_InstanceFields::ColdStressTemperatureThreshold, modelObject.coldStressTemperatureThreshold());
    }

    if (!modelObject.isHeatStressTemperatureThresholdDefaulted()) {
      idfObject.setDouble(People_InstanceFields::HeatStressTemperatureThreshold, modelObject.heatStressTemperatureThreshold());
    }

    return idfObject;
  }

}  // namespace energyplus

}  // namespace openstudio
