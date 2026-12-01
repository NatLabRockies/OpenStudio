/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "PeopleInstance.hpp"
#include "PeopleInstance_Impl.hpp"
#include "SpaceLoadDefinition/PeopleDefinition.hpp"
#include "SpaceLoadDefinition/PeopleDefinition_Impl.hpp"
#include "Schedule/Schedule.hpp"
#include "Schedule/Schedule_Impl.hpp"
#include "Schedule/ScheduleConstant.hpp"
#include "Schedule/ScheduleConstant_Impl.hpp"
#include "scaffolds/ComfortViewFactorAngles.hpp"
#include "scaffolds/ComfortViewFactorAngles_Impl.hpp"

#include "Model.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/core/Compare.hpp>
#include <utilities/math/FloatCompare.hpp>
#include <utilities/idd/People_Instance_FieldEnums.hxx>
#include <utilities/idd/IddEnums.hxx>
#include <utilities/idd/IddFactory.hxx>
#include <utilities/idd/IddObject.hpp>

namespace openstudio {
namespace epmodel {

  PeopleInstance::PeopleInstance(const PeopleDefinition& peopleDefinition) : SpaceLoadInstance(PeopleInstance::iddObjectType(), peopleDefinition) {
    auto schedule = model().alwaysOnDiscreteSchedule();
    OS_ASSERT(setNumberofPeopleSchedule(schedule));
    OS_ASSERT(getImpl<detail::PeopleInstance_Impl>()->assignDefaultActivityLevelSchedule());
  }

  PeopleInstance::PeopleInstance(std::shared_ptr<detail::PeopleInstance_Impl> impl) : SpaceLoadInstance(std::move(impl)) {}

  IddObjectType PeopleInstance::iddObjectType() {
    return IddObjectType::People_Instance;
  }

  std::vector<std::string> PeopleInstance::clothingInsulationCalculationMethodValues() {
    return getIddKeyNames(IddFactory::instance().getObject(iddObjectType()).get(),
                          openstudio::People_InstanceFields::ClothingInsulationCalculationMethod);
  }

  std::string PeopleInstance::defaultActivityLevelScheduleName() {
    return "Default People Activity Level 120 W/person";
  }

  PeopleDefinition PeopleInstance::peopleDefinition() const {
    return getImpl<detail::PeopleInstance_Impl>()->peopleDefinition();
  }

  bool PeopleInstance::setPeopleDefinition(const PeopleDefinition& definition) {
    return getImpl<detail::PeopleInstance_Impl>()->setPeopleDefinition(definition);
  }

  boost::optional<Schedule> PeopleInstance::numberofPeopleSchedule() const {
    return getImpl<detail::PeopleInstance_Impl>()->numberofPeopleSchedule();
  }

  bool PeopleInstance::isNumberofPeopleScheduleDefaulted() const {
    return getImpl<detail::PeopleInstance_Impl>()->isNumberofPeopleScheduleDefaulted();
  }

  bool PeopleInstance::setNumberofPeopleSchedule(Schedule& schedule) {
    return getImpl<detail::PeopleInstance_Impl>()->setNumberofPeopleSchedule(schedule);
  }

  void PeopleInstance::resetNumberofPeopleSchedule() {
    getImpl<detail::PeopleInstance_Impl>()->resetNumberofPeopleSchedule();
  }

  boost::optional<Schedule> PeopleInstance::activityLevelSchedule() const {
    return getImpl<detail::PeopleInstance_Impl>()->activityLevelSchedule();
  }

  bool PeopleInstance::isActivityLevelScheduleDefaulted() const {
    return getImpl<detail::PeopleInstance_Impl>()->isActivityLevelScheduleDefaulted();
  }

  bool PeopleInstance::setActivityLevelSchedule(Schedule& schedule) {
    return getImpl<detail::PeopleInstance_Impl>()->setActivityLevelSchedule(schedule);
  }

  void PeopleInstance::resetActivityLevelSchedule() {
    getImpl<detail::PeopleInstance_Impl>()->resetActivityLevelSchedule();
  }

  boost::optional<Schedule> PeopleInstance::workEfficiencySchedule() const {
    return getImpl<detail::PeopleInstance_Impl>()->workEfficiencySchedule();
  }

  bool PeopleInstance::setWorkEfficiencySchedule(Schedule& schedule) {
    return getImpl<detail::PeopleInstance_Impl>()->setWorkEfficiencySchedule(schedule);
  }

  void PeopleInstance::resetWorkEfficiencySchedule() {
    getImpl<detail::PeopleInstance_Impl>()->resetWorkEfficiencySchedule();
  }

  std::string PeopleInstance::clothingInsulationCalculationMethod() const {
    return getImpl<detail::PeopleInstance_Impl>()->clothingInsulationCalculationMethod();
  }

  bool PeopleInstance::setClothingInsulationCalculationMethod(const std::string& clothingInsulationCalculationMethod) {
    return getImpl<detail::PeopleInstance_Impl>()->setClothingInsulationCalculationMethod(clothingInsulationCalculationMethod);
  }

  boost::optional<Schedule> PeopleInstance::clothingInsulationCalculationMethodSchedule() const {
    return getImpl<detail::PeopleInstance_Impl>()->clothingInsulationCalculationMethodSchedule();
  }

  bool PeopleInstance::setClothingInsulationCalculationMethodSchedule(Schedule& schedule) {
    return getImpl<detail::PeopleInstance_Impl>()->setClothingInsulationCalculationMethodSchedule(schedule);
  }

  void PeopleInstance::resetClothingInsulationCalculationMethodSchedule() {
    getImpl<detail::PeopleInstance_Impl>()->resetClothingInsulationCalculationMethodSchedule();
  }

  boost::optional<Schedule> PeopleInstance::clothingInsulationSchedule() const {
    return getImpl<detail::PeopleInstance_Impl>()->clothingInsulationSchedule();
  }

  bool PeopleInstance::setClothingInsulationSchedule(Schedule& schedule) {
    return getImpl<detail::PeopleInstance_Impl>()->setClothingInsulationSchedule(schedule);
  }

  void PeopleInstance::resetClothingInsulationSchedule() {
    getImpl<detail::PeopleInstance_Impl>()->resetClothingInsulationSchedule();
  }

  boost::optional<Schedule> PeopleInstance::airVelocitySchedule() const {
    return getImpl<detail::PeopleInstance_Impl>()->airVelocitySchedule();
  }

  bool PeopleInstance::setAirVelocitySchedule(Schedule& schedule) {
    return getImpl<detail::PeopleInstance_Impl>()->setAirVelocitySchedule(schedule);
  }

  void PeopleInstance::resetAirVelocitySchedule() {
    getImpl<detail::PeopleInstance_Impl>()->resetAirVelocitySchedule();
  }

  boost::optional<Schedule> PeopleInstance::ankleLevelAirVelocitySchedule() const {
    return getImpl<detail::PeopleInstance_Impl>()->ankleLevelAirVelocitySchedule();
  }

  bool PeopleInstance::setAnkleLevelAirVelocitySchedule(Schedule& schedule) {
    return getImpl<detail::PeopleInstance_Impl>()->setAnkleLevelAirVelocitySchedule(schedule);
  }

  void PeopleInstance::resetAnkleLevelAirVelocitySchedule() {
    getImpl<detail::PeopleInstance_Impl>()->resetAnkleLevelAirVelocitySchedule();
  }

  boost::optional<ModelObject> PeopleInstance::surfaceNameAngleFactorListName() const {
    return getImpl<detail::PeopleInstance_Impl>()->surfaceNameAngleFactorListName();
  }

  bool PeopleInstance::setSurfaceNameAngleFactorListName(const ModelObject& modelObject) {
    return getImpl<detail::PeopleInstance_Impl>()->setSurfaceNameAngleFactorListName(modelObject);
  }

  void PeopleInstance::resetSurfaceNameAngleFactorListName() {
    getImpl<detail::PeopleInstance_Impl>()->resetSurfaceNameAngleFactorListName();
  }

  bool PeopleInstance::setMultiplier(double multiplier) {
    return getImpl<detail::PeopleInstance_Impl>()->setMultiplier(multiplier);
  }

  void PeopleInstance::resetMultiplier() {
    getImpl<detail::PeopleInstance_Impl>()->resetMultiplier();
  }

  double PeopleInstance::coldStressTemperatureThreshold() const {
    return getImpl<detail::PeopleInstance_Impl>()->coldStressTemperatureThreshold();
  }

  bool PeopleInstance::isColdStressTemperatureThresholdDefaulted() const {
    return getImpl<detail::PeopleInstance_Impl>()->isColdStressTemperatureThresholdDefaulted();
  }

  bool PeopleInstance::setColdStressTemperatureThreshold(double coldStressTemperatureThreshold) {
    return getImpl<detail::PeopleInstance_Impl>()->setColdStressTemperatureThreshold(coldStressTemperatureThreshold);
  }

  void PeopleInstance::resetColdStressTemperatureThreshold() {
    getImpl<detail::PeopleInstance_Impl>()->resetColdStressTemperatureThreshold();
  }

  double PeopleInstance::heatStressTemperatureThreshold() const {
    return getImpl<detail::PeopleInstance_Impl>()->heatStressTemperatureThreshold();
  }

  bool PeopleInstance::isHeatStressTemperatureThresholdDefaulted() const {
    return getImpl<detail::PeopleInstance_Impl>()->isHeatStressTemperatureThresholdDefaulted();
  }

  bool PeopleInstance::setHeatStressTemperatureThreshold(double heatStressTemperatureThreshold) {
    return getImpl<detail::PeopleInstance_Impl>()->setHeatStressTemperatureThreshold(heatStressTemperatureThreshold);
  }

  void PeopleInstance::resetHeatStressTemperatureThreshold() {
    getImpl<detail::PeopleInstance_Impl>()->resetHeatStressTemperatureThreshold();
  }

  boost::optional<double> PeopleInstance::numberOfPeople() const {
    return getImpl<detail::PeopleInstance_Impl>()->numberOfPeople();
  }

  boost::optional<double> PeopleInstance::peoplePerFloorArea() const {
    return getImpl<detail::PeopleInstance_Impl>()->peoplePerFloorArea();
  }

  boost::optional<double> PeopleInstance::spaceFloorAreaPerPerson() const {
    return getImpl<detail::PeopleInstance_Impl>()->spaceFloorAreaPerPerson();
  }

  double PeopleInstance::getNumberOfPeople(double floorArea) const {
    return getImpl<detail::PeopleInstance_Impl>()->getNumberOfPeople(floorArea);
  }

  double PeopleInstance::getPeoplePerFloorArea(double floorArea) const {
    return getImpl<detail::PeopleInstance_Impl>()->getPeoplePerFloorArea(floorArea);
  }

  double PeopleInstance::getFloorAreaPerPerson(double floorArea) const {
    return getImpl<detail::PeopleInstance_Impl>()->getFloorAreaPerPerson(floorArea);
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    unsigned PeopleInstance_Impl::parentIndex() const {
      return openstudio::People_InstanceFields::ZoneorZoneListorSpaceorSpaceListName;
    }

    unsigned PeopleInstance_Impl::definitionIndex() const {
      return openstudio::People_InstanceFields::PeopleDefinitionName;
    }

    unsigned PeopleInstance_Impl::multiplierIndex() const {
      return openstudio::People_InstanceFields::Multiplier;
    }

    PeopleDefinition PeopleInstance_Impl::peopleDefinition() const {
      return definition().cast<PeopleDefinition>();
    }

    bool PeopleInstance_Impl::setPeopleDefinition(const PeopleDefinition& definition) {
      if (definition.model() != model()) {
        return false;
      }
      return setPointer(definitionIndex(), definition.handle());
    }

    bool PeopleInstance_Impl::setDefinition(const SpaceLoadDefinition& definition) {
      if (auto peopleDefinition = definition.optionalCast<PeopleDefinition>()) {
        return setPeopleDefinition(*peopleDefinition);
      }
      return false;
    }

    boost::optional<Schedule> PeopleInstance_Impl::numberofPeopleSchedule() const {
      return getObject<ModelObject>().getModelObjectTarget<Schedule>(openstudio::People_InstanceFields::NumberofPeopleScheduleName);
    }

    bool PeopleInstance_Impl::isNumberofPeopleScheduleDefaulted() const {
      return isEmpty(openstudio::People_InstanceFields::NumberofPeopleScheduleName);
    }

    bool PeopleInstance_Impl::setNumberofPeopleSchedule(Schedule& schedule) {
      return ModelObject_Impl::setSchedule(openstudio::People_InstanceFields::NumberofPeopleScheduleName, "PeopleInstance", "Number of People",
                                           schedule);
    }

    void PeopleInstance_Impl::resetNumberofPeopleSchedule() {
      // EnergyPlus requires a schedule: always-on is the equivalent of Model's "no specific schedule".
      auto schedule = model().alwaysOnDiscreteSchedule();
      OS_ASSERT(setNumberofPeopleSchedule(schedule));
    }

    boost::optional<Schedule> PeopleInstance_Impl::activityLevelSchedule() const {
      return getObject<ModelObject>().getModelObjectTarget<Schedule>(openstudio::People_InstanceFields::ActivityLevelScheduleName);
    }

    bool PeopleInstance_Impl::isActivityLevelScheduleDefaulted() const {
      return isEmpty(openstudio::People_InstanceFields::ActivityLevelScheduleName);
    }

    bool PeopleInstance_Impl::setActivityLevelSchedule(Schedule& schedule) {
      return ModelObject_Impl::setSchedule(openstudio::People_InstanceFields::ActivityLevelScheduleName, "PeopleInstance", "Activity Level",
                                           schedule);
    }

    void PeopleInstance_Impl::resetActivityLevelSchedule() {
      // EnergyPlus requires a schedule, see assignDefaultActivityLevelSchedule.
      OS_ASSERT(assignDefaultActivityLevelSchedule());
    }

    bool PeopleInstance_Impl::assignDefaultActivityLevelSchedule() {
      // TODO: 120 W/person is a placeholder for seated, light office work (about 1.15 met for a 1.8 m^2 adult). Replace it with
      // the activity level schedule of a default schedule set once EPModel has DefaultScheduleSet.
      constexpr double defaultActivityLevel = 120.0;
      const auto name = PeopleInstance::defaultActivityLevelScheduleName();
      for (auto& candidate : model().getConcreteModelObjects<ScheduleConstant>()) {
        if (istringEqual(candidate.nameString(), name) && equal(candidate.value(), defaultActivityLevel)) {
          if (setActivityLevelSchedule(candidate)) {
            return true;
          }
        }
      }

      ScheduleConstant schedule(model());
      schedule.setName(name);
      OS_ASSERT(schedule.setValue(defaultActivityLevel));
      if (setActivityLevelSchedule(schedule)) {
        return true;
      }
      schedule.remove();
      return false;
    }

    boost::optional<Schedule> PeopleInstance_Impl::workEfficiencySchedule() const {
      return getObject<ModelObject>().getModelObjectTarget<Schedule>(openstudio::People_InstanceFields::WorkEfficiencyScheduleName);
    }

    bool PeopleInstance_Impl::setWorkEfficiencySchedule(Schedule& schedule) {
      return ModelObject_Impl::setSchedule(openstudio::People_InstanceFields::WorkEfficiencyScheduleName, "PeopleInstance", "Work Efficiency",
                                           schedule);
    }

    void PeopleInstance_Impl::resetWorkEfficiencySchedule() {
      OS_ASSERT(setString(openstudio::People_InstanceFields::WorkEfficiencyScheduleName, ""));
    }

    std::string PeopleInstance_Impl::clothingInsulationCalculationMethod() const {
      auto value = getString(openstudio::People_InstanceFields::ClothingInsulationCalculationMethod, true);
      OS_ASSERT(value);
      return *value;
    }

    bool PeopleInstance_Impl::setClothingInsulationCalculationMethod(const std::string& clothingInsulationCalculationMethod) {
      return setString(openstudio::People_InstanceFields::ClothingInsulationCalculationMethod, clothingInsulationCalculationMethod);
    }

    boost::optional<Schedule> PeopleInstance_Impl::clothingInsulationCalculationMethodSchedule() const {
      return getObject<ModelObject>().getModelObjectTarget<Schedule>(
        openstudio::People_InstanceFields::ClothingInsulationCalculationMethodScheduleName);
    }

    bool PeopleInstance_Impl::setClothingInsulationCalculationMethodSchedule(Schedule& schedule) {
      return ModelObject_Impl::setSchedule(openstudio::People_InstanceFields::ClothingInsulationCalculationMethodScheduleName, "PeopleInstance",
                                           "Clothing Insulation Calculation Method", schedule);
    }

    void PeopleInstance_Impl::resetClothingInsulationCalculationMethodSchedule() {
      OS_ASSERT(setString(openstudio::People_InstanceFields::ClothingInsulationCalculationMethodScheduleName, ""));
    }

    boost::optional<Schedule> PeopleInstance_Impl::clothingInsulationSchedule() const {
      return getObject<ModelObject>().getModelObjectTarget<Schedule>(openstudio::People_InstanceFields::ClothingInsulationScheduleName);
    }

    bool PeopleInstance_Impl::setClothingInsulationSchedule(Schedule& schedule) {
      return ModelObject_Impl::setSchedule(openstudio::People_InstanceFields::ClothingInsulationScheduleName, "PeopleInstance", "Clothing Insulation",
                                           schedule);
    }

    void PeopleInstance_Impl::resetClothingInsulationSchedule() {
      OS_ASSERT(setString(openstudio::People_InstanceFields::ClothingInsulationScheduleName, ""));
    }

    boost::optional<Schedule> PeopleInstance_Impl::airVelocitySchedule() const {
      return getObject<ModelObject>().getModelObjectTarget<Schedule>(openstudio::People_InstanceFields::AirVelocityScheduleName);
    }

    bool PeopleInstance_Impl::setAirVelocitySchedule(Schedule& schedule) {
      return ModelObject_Impl::setSchedule(openstudio::People_InstanceFields::AirVelocityScheduleName, "PeopleInstance", "Air Velocity", schedule);
    }

    void PeopleInstance_Impl::resetAirVelocitySchedule() {
      OS_ASSERT(setString(openstudio::People_InstanceFields::AirVelocityScheduleName, ""));
    }

    boost::optional<Schedule> PeopleInstance_Impl::ankleLevelAirVelocitySchedule() const {
      return getObject<ModelObject>().getModelObjectTarget<Schedule>(openstudio::People_InstanceFields::AnkleLevelAirVelocityScheduleName);
    }

    bool PeopleInstance_Impl::setAnkleLevelAirVelocitySchedule(Schedule& schedule) {
      return ModelObject_Impl::setSchedule(openstudio::People_InstanceFields::AnkleLevelAirVelocityScheduleName, "PeopleInstance",
                                           "Ankle Level Air Velocity", schedule);
    }

    void PeopleInstance_Impl::resetAnkleLevelAirVelocitySchedule() {
      OS_ASSERT(setString(openstudio::People_InstanceFields::AnkleLevelAirVelocityScheduleName, ""));
    }

    boost::optional<ModelObject> PeopleInstance_Impl::surfaceNameAngleFactorListName() const {
      return getObject<ModelObject>().getModelObjectTarget<ModelObject>(openstudio::People_InstanceFields::SurfaceName_AngleFactorListName);
    }

    bool PeopleInstance_Impl::setSurfaceNameAngleFactorListName(const ModelObject& modelObject) {
      if (modelObject.model() != model()) {
        return false;
      }
      // The IDD object-list only accepts surfaces, sub surfaces, internal mass, and ComfortViewFactorAngles.
      if (!setPointer(openstudio::People_InstanceFields::SurfaceName_AngleFactorListName, modelObject.handle())) {
        return false;
      }
      const std::string mrtType = modelObject.optionalCast<ComfortViewFactorAngles>() ? "AngleFactor" : "SurfaceWeighted";
      OS_ASSERT(peopleDefinition().setMeanRadiantTemperatureCalculationType(mrtType));
      return true;
    }

    void PeopleInstance_Impl::resetSurfaceNameAngleFactorListName() {
      OS_ASSERT(setString(openstudio::People_InstanceFields::SurfaceName_AngleFactorListName, ""));
      peopleDefinition().resetMeanRadiantTemperatureCalculationType();
    }

    bool PeopleInstance_Impl::setMultiplier(double multiplier) {
      return setDouble(openstudio::People_InstanceFields::Multiplier, multiplier);
    }

    void PeopleInstance_Impl::resetMultiplier() {
      OS_ASSERT(setString(openstudio::People_InstanceFields::Multiplier, ""));
    }

    double PeopleInstance_Impl::coldStressTemperatureThreshold() const {
      auto value = getDouble(openstudio::People_InstanceFields::ColdStressTemperatureThreshold, true);
      OS_ASSERT(value);
      return *value;
    }

    bool PeopleInstance_Impl::isColdStressTemperatureThresholdDefaulted() const {
      return isEmpty(openstudio::People_InstanceFields::ColdStressTemperatureThreshold);
    }

    bool PeopleInstance_Impl::setColdStressTemperatureThreshold(double coldStressTemperatureThreshold) {
      return setDouble(openstudio::People_InstanceFields::ColdStressTemperatureThreshold, coldStressTemperatureThreshold);
    }

    void PeopleInstance_Impl::resetColdStressTemperatureThreshold() {
      OS_ASSERT(setString(openstudio::People_InstanceFields::ColdStressTemperatureThreshold, ""));
    }

    double PeopleInstance_Impl::heatStressTemperatureThreshold() const {
      auto value = getDouble(openstudio::People_InstanceFields::HeatStressTemperatureThreshold, true);
      OS_ASSERT(value);
      return *value;
    }

    bool PeopleInstance_Impl::isHeatStressTemperatureThresholdDefaulted() const {
      return isEmpty(openstudio::People_InstanceFields::HeatStressTemperatureThreshold);
    }

    bool PeopleInstance_Impl::setHeatStressTemperatureThreshold(double heatStressTemperatureThreshold) {
      return setDouble(openstudio::People_InstanceFields::HeatStressTemperatureThreshold, heatStressTemperatureThreshold);
    }

    void PeopleInstance_Impl::resetHeatStressTemperatureThreshold() {
      OS_ASSERT(setString(openstudio::People_InstanceFields::HeatStressTemperatureThreshold, ""));
    }

    boost::optional<double> PeopleInstance_Impl::numberOfPeople() const {
      if (auto value = peopleDefinition().numberofPeople()) {
        return *value * multiplier();
      }
      return boost::none;
    }

    boost::optional<double> PeopleInstance_Impl::peoplePerFloorArea() const {
      if (auto value = peopleDefinition().peopleperSpaceFloorArea()) {
        return *value * multiplier();
      }
      return boost::none;
    }

    boost::optional<double> PeopleInstance_Impl::spaceFloorAreaPerPerson() const {
      const double mult = multiplier();
      if (equal(mult, 0.0)) {
        return boost::none;
      }
      if (auto value = peopleDefinition().spaceFloorAreaperPerson()) {
        return *value / mult;
      }
      return boost::none;
    }

    double PeopleInstance_Impl::getNumberOfPeople(double floorArea) const {
      return peopleDefinition().getNumberOfPeople(floorArea) * multiplier();
    }

    double PeopleInstance_Impl::getPeoplePerFloorArea(double floorArea) const {
      return peopleDefinition().getPeoplePerFloorArea(floorArea) * multiplier();
    }

    double PeopleInstance_Impl::getFloorAreaPerPerson(double floorArea) const {
      const double mult = multiplier();
      if (equal(mult, 0.0)) {
        LOG_AND_THROW("Calculation would require division by zero.");
      }
      return peopleDefinition().getFloorAreaPerPerson(floorArea) / mult;
    }

    void PeopleInstance_Impl::doCanonicalize(LoadContext& context) {
      SpaceLoadInstance_Impl::doCanonicalize(context);
      if (!initialized()) {
        // Removed by SpaceLoadInstance_Impl because its definition is missing.
        return;
      }

      const std::string description = "People:Instance '" + nameString() + "'";

      constexpr auto numberofPeopleField = openstudio::People_InstanceFields::NumberofPeopleScheduleName;
      if (!numberofPeopleSchedule()) {
        const auto rawName = getString(numberofPeopleField, false, true).value_or("");
        if (!rawName.empty()) {
          addLoadWarning(context, "Preserved unresolved number of people schedule reference '" + rawName + "' on " + description + ".");
        } else if (!context.repairEnabled()) {
          addLoadWarning(context, description + " has a blank number of people schedule.");
        } else {
          auto schedule = model().alwaysOnDiscreteSchedule();
          if (setNumberofPeopleSchedule(schedule)) {
            addLoadInfo(context, "Attached the always-on discrete schedule to " + description + ".");
          } else {
            addLoadError(context, "Failed to attach the always-on discrete schedule to " + description + ".");
          }
        }
      }

      constexpr auto activityLevelField = openstudio::People_InstanceFields::ActivityLevelScheduleName;
      if (!activityLevelSchedule()) {
        const auto rawName = getString(activityLevelField, false, true).value_or("");
        if (!rawName.empty()) {
          addLoadWarning(context, "Preserved unresolved activity level schedule reference '" + rawName + "' on " + description + ".");
        } else if (!context.repairEnabled()) {
          addLoadWarning(context, description + " has a blank activity level schedule.");
        } else if (assignDefaultActivityLevelSchedule()) {
          // An assumed activity level changes the results, so this is a warning rather than an info.
          addLoadWarning(context, "Attached the default 120 W/person activity level schedule to " + description + ".");
        } else {
          addLoadError(context, "Failed to attach the default activity level schedule to " + description + ".");
        }
      }
    }

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio
