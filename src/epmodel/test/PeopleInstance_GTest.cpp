/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include <gtest/gtest.h>

#include "EPModelFixture.hpp"
#include "../HVACComponent/ThermalZone.hpp"
#include "../PlanarSurfaceGroup/Space.hpp"
#include "../PlanarSurfaceGroup/Space_Impl.hpp"
#include "../ResourceObject/ScheduleTypeLimits.hpp"
#include "../Schedule/Schedule_Impl.hpp"
#include "../Schedule/ScheduleConstant.hpp"
#include "../Schedule/ScheduleConstant_Impl.hpp"
#include "../scaffolds/ComfortViewFactorAngles.hpp"
#include "../scaffolds/ComfortViewFactorAngles_Impl.hpp"
#include "../SpaceLoadDefinition/SpaceLoadDefinition_Impl.hpp"
#include "../SpaceLoadDefinition/PeopleDefinition.hpp"
#include "../SpaceLoadDefinition/PeopleDefinition_Impl.hpp"
#include "../SpaceLoadInstance/SpaceLoadInstance_Impl.hpp"
#include "../SpaceLoadInstance/PeopleInstance.hpp"
#include "../SpaceLoadInstance/PeopleInstance_Impl.hpp"

#include <utilities/core/Filesystem.hpp>
#include <utilities/core/UUID.hpp>
#include <utilities/idd/People_Definition_FieldEnums.hxx>
#include <utilities/idd/People_Instance_FieldEnums.hxx>
#include <utilities/idd/IddEnums.hxx>
#include <utilities/idf/IdfFile.hpp>
#include <utilities/idf/IdfObject.hpp>

#include <utility>

using namespace openstudio::epmodel;

namespace {

class ScopedFileRemoval
{
 public:
  explicit ScopedFileRemoval(openstudio::path path) : m_path(std::move(path)) {}

  ~ScopedFileRemoval() {
    boost::system::error_code error;
    boost::filesystem::remove(m_path, error);
  }

 private:
  openstudio::path m_path;
};

}  // namespace

TEST_F(EPModelFixture, PeopleDefinition_DefaultConstructor) {
  Model model;
  PeopleDefinition definition(model);

  EXPECT_EQ(PeopleDefinition::iddObjectType(), definition.iddObject().type());
  EXPECT_EQ("People", definition.numberofPeopleCalculationMethod());
  ASSERT_TRUE(definition.numberofPeople());
  EXPECT_DOUBLE_EQ(0.0, definition.numberofPeople().get());
  EXPECT_FALSE(definition.peopleperSpaceFloorArea());
  EXPECT_FALSE(definition.spaceFloorAreaperPerson());
  EXPECT_DOUBLE_EQ(0.3, definition.fractionRadiant());
  EXPECT_TRUE(definition.isSensibleHeatFractionDefaulted());
  EXPECT_TRUE(definition.isSensibleHeatFractionAutocalculated());
  EXPECT_FALSE(definition.sensibleHeatFraction());
  EXPECT_TRUE(definition.isCarbonDioxideGenerationRateDefaulted());
  EXPECT_DOUBLE_EQ(3.82E-8, definition.carbonDioxideGenerationRate());
  EXPECT_FALSE(definition.enableASHRAE55ComfortWarnings());
  EXPECT_EQ("EnclosureAveraged", definition.meanRadiantTemperatureCalculationType());
  EXPECT_EQ(0, definition.numThermalComfortModelTypes());
  EXPECT_TRUE(definition.instances().empty());
}

TEST_F(EPModelFixture, PeopleDefinition_SettersSelectMethod) {
  Model model;
  PeopleDefinition definition(model);

  EXPECT_TRUE(definition.setPeopleperSpaceFloorArea(0.05));
  EXPECT_EQ("People/Area", definition.numberofPeopleCalculationMethod());
  EXPECT_FALSE(definition.numberofPeople());
  ASSERT_TRUE(definition.peopleperSpaceFloorArea());
  EXPECT_DOUBLE_EQ(0.05, definition.peopleperSpaceFloorArea().get());
  EXPECT_FALSE(definition.spaceFloorAreaperPerson());

  EXPECT_TRUE(definition.setSpaceFloorAreaperPerson(20.0));
  EXPECT_EQ("Area/Person", definition.numberofPeopleCalculationMethod());
  EXPECT_FALSE(definition.numberofPeople());
  EXPECT_FALSE(definition.peopleperSpaceFloorArea());
  ASSERT_TRUE(definition.spaceFloorAreaperPerson());
  EXPECT_DOUBLE_EQ(20.0, definition.spaceFloorAreaperPerson().get());

  EXPECT_TRUE(definition.setNumberofPeople(12.0));
  EXPECT_EQ("People", definition.numberofPeopleCalculationMethod());
  ASSERT_TRUE(definition.numberofPeople());
  EXPECT_DOUBLE_EQ(12.0, definition.numberofPeople().get());
  EXPECT_FALSE(definition.peopleperSpaceFloorArea());
  EXPECT_FALSE(definition.spaceFloorAreaperPerson());

  EXPECT_FALSE(definition.setNumberofPeople(-1.0));
  EXPECT_FALSE(definition.setPeopleperSpaceFloorArea(-1.0));
  EXPECT_FALSE(definition.setSpaceFloorAreaperPerson(-1.0));
  EXPECT_EQ("People", definition.numberofPeopleCalculationMethod());
  EXPECT_DOUBLE_EQ(12.0, definition.numberofPeople().get());
}

TEST_F(EPModelFixture, PeopleDefinition_ConvertsBetweenMethods) {
  Model model;
  PeopleDefinition definition(model);
  ASSERT_TRUE(definition.setNumberofPeople(10.0));

  const double floorArea = 200.0;
  EXPECT_DOUBLE_EQ(10.0, definition.getNumberOfPeople(floorArea));
  EXPECT_DOUBLE_EQ(0.05, definition.getPeoplePerFloorArea(floorArea));
  EXPECT_DOUBLE_EQ(20.0, definition.getFloorAreaPerPerson(floorArea));

  EXPECT_TRUE(definition.setNumberOfPeopleCalculationMethod("People/Area", floorArea));
  EXPECT_EQ("People/Area", definition.numberofPeopleCalculationMethod());
  EXPECT_DOUBLE_EQ(0.05, definition.peopleperSpaceFloorArea().get());

  EXPECT_TRUE(definition.setNumberOfPeopleCalculationMethod("Area/Person", floorArea));
  EXPECT_EQ("Area/Person", definition.numberofPeopleCalculationMethod());
  EXPECT_DOUBLE_EQ(20.0, definition.spaceFloorAreaperPerson().get());

  EXPECT_TRUE(definition.setNumberOfPeopleCalculationMethod("People", floorArea));
  EXPECT_DOUBLE_EQ(10.0, definition.numberofPeople().get());

  EXPECT_FALSE(definition.setNumberOfPeopleCalculationMethod("People/Zone", floorArea));
  EXPECT_THROW(definition.getPeoplePerFloorArea(0.0), openstudio::Exception);

  ASSERT_TRUE(definition.setNumberofPeople(0.0));
  EXPECT_THROW(definition.getFloorAreaPerPerson(floorArea), openstudio::Exception);
}

TEST_F(EPModelFixture, PeopleDefinition_SensibleHeatFractionAndComfortSettings) {
  Model model;
  PeopleDefinition definition(model);

  EXPECT_TRUE(definition.setSensibleHeatFraction(0.6));
  ASSERT_TRUE(definition.sensibleHeatFraction());
  EXPECT_DOUBLE_EQ(0.6, definition.sensibleHeatFraction().get());
  EXPECT_FALSE(definition.isSensibleHeatFractionAutocalculated());
  EXPECT_FALSE(definition.setSensibleHeatFraction(1.5));

  definition.autocalculateSensibleHeatFraction();
  EXPECT_TRUE(definition.isSensibleHeatFractionAutocalculated());
  EXPECT_FALSE(definition.isSensibleHeatFractionDefaulted());
  EXPECT_FALSE(definition.sensibleHeatFraction());

  definition.resetSensibleHeatFraction();
  EXPECT_TRUE(definition.isSensibleHeatFractionDefaulted());

  EXPECT_TRUE(definition.setCarbonDioxideGenerationRate(5.0E-8));
  EXPECT_DOUBLE_EQ(5.0E-8, definition.carbonDioxideGenerationRate());
  EXPECT_FALSE(definition.setCarbonDioxideGenerationRate(1.0E-6));
  definition.resetCarbonDioxideGenerationRate();
  EXPECT_TRUE(definition.isCarbonDioxideGenerationRateDefaulted());

  EXPECT_TRUE(definition.setEnableASHRAE55ComfortWarnings(true));
  EXPECT_TRUE(definition.enableASHRAE55ComfortWarnings());
  definition.resetEnableASHRAE55ComfortWarnings();
  EXPECT_TRUE(definition.isEnableASHRAE55ComfortWarningsDefaulted());

  EXPECT_TRUE(definition.setMeanRadiantTemperatureCalculationType("SurfaceWeighted"));
  EXPECT_EQ("SurfaceWeighted", definition.meanRadiantTemperatureCalculationType());
  EXPECT_FALSE(definition.setMeanRadiantTemperatureCalculationType("Bogus"));
  definition.resetMeanRadiantTemperatureCalculationType();
  EXPECT_TRUE(definition.isMeanRadiantTemperatureCalculationTypeDefaulted());
}

TEST_F(EPModelFixture, PeopleDefinition_ThermalComfortModelTypes) {
  Model model;
  PeopleDefinition definition(model);

  const auto validValues = PeopleDefinition::thermalComfortModelTypeValues();
  ASSERT_EQ(7u, validValues.size());

  EXPECT_TRUE(definition.pushThermalComfortModelType("Fanger"));
  EXPECT_TRUE(definition.pushThermalComfortModelType("Pierce"));
  EXPECT_TRUE(definition.setThermalComfortModelType(2, "KSU"));
  EXPECT_EQ(3, definition.numThermalComfortModelTypes());
  EXPECT_EQ("Pierce", definition.getThermalComfortModelType(1).get());
  EXPECT_FALSE(definition.getThermalComfortModelType(3));

  EXPECT_TRUE(definition.setThermalComfortModelType(1, "AdaptiveASH55"));
  EXPECT_EQ("AdaptiveASH55", definition.getThermalComfortModelType(1).get());
  EXPECT_FALSE(definition.setThermalComfortModelType(5, "Fanger"));

  // Invalid keys are rejected and leave the list untouched.
  EXPECT_FALSE(definition.pushThermalComfortModelType("Bogus"));
  EXPECT_FALSE(definition.setThermalComfortModelType(0, "Bogus"));
  EXPECT_EQ(3, definition.numThermalComfortModelTypes());
  EXPECT_EQ("Fanger", definition.getThermalComfortModelType(0).get());

  // Erasing shifts the following types down.
  EXPECT_TRUE(definition.eraseThermalComfortModelType(0));
  EXPECT_EQ(2, definition.numThermalComfortModelTypes());
  EXPECT_EQ("AdaptiveASH55", definition.getThermalComfortModelType(0).get());
  EXPECT_EQ("KSU", definition.getThermalComfortModelType(1).get());
  EXPECT_FALSE(definition.eraseThermalComfortModelType(2));

  // EnergyPlus only has seven fields.
  while (definition.numThermalComfortModelTypes() < 7) {
    ASSERT_TRUE(definition.pushThermalComfortModelType("Fanger"));
  }
  EXPECT_FALSE(definition.pushThermalComfortModelType("Fanger"));
  EXPECT_EQ(7, definition.numThermalComfortModelTypes());
}

TEST_F(EPModelFixture, PeopleInstance_DefaultConstructor) {
  Model model;
  PeopleDefinition definition(model);
  PeopleInstance instance(definition);

  EXPECT_EQ(PeopleInstance::iddObjectType(), instance.iddObject().type());
  EXPECT_EQ(definition, instance.peopleDefinition());
  EXPECT_EQ(definition.cast<SpaceLoadDefinition>(), instance.definition());
  ASSERT_TRUE(instance.numberofPeopleSchedule());
  EXPECT_EQ(model.alwaysOnDiscreteSchedule(), instance.numberofPeopleSchedule().get());

  auto activity = instance.activityLevelSchedule();
  ASSERT_TRUE(activity);
  EXPECT_EQ(PeopleInstance::defaultActivityLevelScheduleName(), activity->nameString());
  auto activityConstant = activity->optionalCast<ScheduleConstant>();
  ASSERT_TRUE(activityConstant);
  EXPECT_DOUBLE_EQ(120.0, activityConstant->value());
  auto activityLimits = activity->scheduleTypeLimits();
  ASSERT_TRUE(activityLimits);
  EXPECT_EQ("ActivityLevel", activityLimits->unitType());

  EXPECT_FALSE(instance.workEfficiencySchedule());
  EXPECT_EQ("ClothingInsulationSchedule", instance.clothingInsulationCalculationMethod());
  EXPECT_FALSE(instance.surfaceNameAngleFactorListName());
  EXPECT_DOUBLE_EQ(1.0, instance.multiplier());
  EXPECT_DOUBLE_EQ(15.56, instance.coldStressTemperatureThreshold());
  EXPECT_DOUBLE_EQ(30.0, instance.heatStressTemperatureThreshold());
  EXPECT_FALSE(instance.space());

  ASSERT_EQ(1u, definition.instances().size());
  EXPECT_EQ(instance.cast<SpaceLoadInstance>(), definition.instances().front());
}

TEST_F(EPModelFixture, PeopleInstance_DefaultActivityLevelScheduleIsShared) {
  Model model;
  PeopleDefinition definition(model);
  PeopleInstance instance1(definition);
  PeopleInstance instance2(definition);

  EXPECT_EQ(instance1.activityLevelSchedule().get(), instance2.activityLevelSchedule().get());
  EXPECT_EQ(2u, model.getConcreteModelObjects<ScheduleConstant>().size());  // always-on and activity level

  ScheduleConstant activity(model);
  ASSERT_TRUE(activity.setValue(100.0));
  EXPECT_TRUE(instance1.setActivityLevelSchedule(activity));
  EXPECT_EQ(activity.cast<Schedule>(), instance1.activityLevelSchedule().get());

  instance1.resetActivityLevelSchedule();
  EXPECT_EQ(instance2.activityLevelSchedule().get(), instance1.activityLevelSchedule().get());
}

TEST_F(EPModelFixture, PeopleInstance_Schedules) {
  Model model;
  PeopleDefinition definition(model);
  PeopleInstance instance(definition);

  ScheduleConstant fraction(model);
  ASSERT_TRUE(fraction.setValue(0.5));
  EXPECT_TRUE(instance.setNumberofPeopleSchedule(fraction));
  EXPECT_EQ(fraction.cast<Schedule>(), instance.numberofPeopleSchedule().get());
  instance.resetNumberofPeopleSchedule();
  EXPECT_EQ(model.alwaysOnDiscreteSchedule(), instance.numberofPeopleSchedule().get());

  // A fractional schedule is not an activity level.
  EXPECT_FALSE(instance.setActivityLevelSchedule(fraction));

  ScheduleConstant workEfficiency(model);
  EXPECT_TRUE(instance.setWorkEfficiencySchedule(workEfficiency));
  ASSERT_TRUE(instance.workEfficiencySchedule());
  instance.resetWorkEfficiencySchedule();
  EXPECT_FALSE(instance.workEfficiencySchedule());

  ScheduleConstant clothing(model);
  ASSERT_TRUE(clothing.setValue(0.7));
  EXPECT_TRUE(instance.setClothingInsulationSchedule(clothing));
  ASSERT_TRUE(instance.clothingInsulationSchedule());
  EXPECT_EQ("ClothingInsulation", instance.clothingInsulationSchedule()->scheduleTypeLimits()->unitType());
  instance.resetClothingInsulationSchedule();
  EXPECT_FALSE(instance.clothingInsulationSchedule());

  ScheduleConstant method(model);
  ASSERT_TRUE(method.setValue(2.0));
  EXPECT_TRUE(instance.setClothingInsulationCalculationMethod("CalculationMethodSchedule"));
  EXPECT_TRUE(instance.setClothingInsulationCalculationMethodSchedule(method));
  ASSERT_TRUE(instance.clothingInsulationCalculationMethodSchedule());
  instance.resetClothingInsulationCalculationMethodSchedule();
  EXPECT_FALSE(instance.clothingInsulationCalculationMethodSchedule());
  EXPECT_FALSE(instance.setClothingInsulationCalculationMethod("Bogus"));
  EXPECT_EQ("CalculationMethodSchedule", instance.clothingInsulationCalculationMethod());

  ScheduleConstant velocity(model);
  ASSERT_TRUE(velocity.setValue(0.2));
  EXPECT_TRUE(instance.setAirVelocitySchedule(velocity));
  EXPECT_TRUE(instance.setAnkleLevelAirVelocitySchedule(velocity));
  EXPECT_EQ(velocity.cast<Schedule>(), instance.airVelocitySchedule().get());
  EXPECT_EQ(velocity.cast<Schedule>(), instance.ankleLevelAirVelocitySchedule().get());
  instance.resetAirVelocitySchedule();
  instance.resetAnkleLevelAirVelocitySchedule();
  EXPECT_FALSE(instance.airVelocitySchedule());
  EXPECT_FALSE(instance.ankleLevelAirVelocitySchedule());
}

TEST_F(EPModelFixture, PeopleInstance_MultiplierScalesDefinition) {
  Model model;
  PeopleDefinition definition(model);
  ASSERT_TRUE(definition.setSpaceFloorAreaperPerson(20.0));
  PeopleInstance instance(definition);

  EXPECT_TRUE(instance.setMultiplier(2.0));
  EXPECT_FALSE(instance.numberOfPeople());
  ASSERT_TRUE(instance.spaceFloorAreaPerPerson());
  EXPECT_DOUBLE_EQ(10.0, instance.spaceFloorAreaPerPerson().get());
  EXPECT_DOUBLE_EQ(20.0, instance.getNumberOfPeople(200.0));
  EXPECT_DOUBLE_EQ(0.1, instance.getPeoplePerFloorArea(200.0));
  EXPECT_DOUBLE_EQ(10.0, instance.getFloorAreaPerPerson(200.0));
  EXPECT_DOUBLE_EQ(20.0, definition.spaceFloorAreaperPerson().get());

  EXPECT_TRUE(instance.setMultiplier(0.0));
  EXPECT_FALSE(instance.spaceFloorAreaPerPerson());
  EXPECT_THROW(instance.getFloorAreaPerPerson(200.0), openstudio::Exception);

  instance.resetMultiplier();
  EXPECT_TRUE(instance.isMultiplierDefaulted());
}

TEST_F(EPModelFixture, PeopleInstance_StressThresholds) {
  Model model;
  PeopleDefinition definition(model);
  PeopleInstance instance(definition);

  EXPECT_TRUE(instance.isColdStressTemperatureThresholdDefaulted());
  EXPECT_TRUE(instance.setColdStressTemperatureThreshold(12.0));
  EXPECT_DOUBLE_EQ(12.0, instance.coldStressTemperatureThreshold());
  instance.resetColdStressTemperatureThreshold();
  EXPECT_TRUE(instance.isColdStressTemperatureThresholdDefaulted());

  EXPECT_TRUE(instance.isHeatStressTemperatureThresholdDefaulted());
  EXPECT_TRUE(instance.setHeatStressTemperatureThreshold(32.0));
  EXPECT_DOUBLE_EQ(32.0, instance.heatStressTemperatureThreshold());
  instance.resetHeatStressTemperatureThreshold();
  EXPECT_TRUE(instance.isHeatStressTemperatureThresholdDefaulted());
}

TEST_F(EPModelFixture, PeopleInstance_SurfaceNameAngleFactorList) {
  Model model;
  PeopleDefinition definition(model);
  PeopleInstance instance(definition);
  ComfortViewFactorAngles angles(model);

  EXPECT_TRUE(instance.setSurfaceNameAngleFactorListName(angles));
  ASSERT_TRUE(instance.surfaceNameAngleFactorListName());
  EXPECT_EQ(angles.cast<ModelObject>(), instance.surfaceNameAngleFactorListName().get());
  EXPECT_EQ("AngleFactor", definition.meanRadiantTemperatureCalculationType());

  // Not a surface or an angle factor list.
  EXPECT_FALSE(instance.setSurfaceNameAngleFactorListName(definition));
  EXPECT_EQ(angles.cast<ModelObject>(), instance.surfaceNameAngleFactorListName().get());

  instance.resetSurfaceNameAngleFactorListName();
  EXPECT_FALSE(instance.surfaceNameAngleFactorListName());
  EXPECT_TRUE(definition.isMeanRadiantTemperatureCalculationTypeDefaulted());
}

TEST_F(EPModelFixture, PeopleInstance_SpaceAndSharedDefinition) {
  Model model;
  ThermalZone zone(model);
  Space space(model);
  ASSERT_TRUE(space.setThermalZone(zone));
  PeopleDefinition definition(model);
  PeopleInstance instance1(definition);
  PeopleInstance instance2(definition);

  EXPECT_TRUE(instance1.setSpace(space));
  EXPECT_EQ(space, instance1.space().get());

  instance1.makeUnique();
  EXPECT_NE(definition, instance1.peopleDefinition());
  EXPECT_EQ(definition, instance2.peopleDefinition());
  EXPECT_EQ(2u, model.getConcreteModelObjects<PeopleDefinition>().size());

  definition.remove();
  EXPECT_EQ(1u, model.getConcreteModelObjects<PeopleInstance>().size());
}

TEST_F(EPModelFixture, PeopleInstance_SurvivesSaveLoad) {
  const auto idfPath =
    openstudio::tempDir() / openstudio::toPath("epmodel-people-instance-" + openstudio::removeBraces(openstudio::createUUID()) + ".idf");
  const ScopedFileRemoval removeIdf(idfPath);

  Model model;
  ThermalZone zone(model);
  Space space(model);
  ASSERT_TRUE(space.setName("Roundtrip Space"));
  ASSERT_TRUE(space.setThermalZone(zone));
  PeopleDefinition definition(model);
  ASSERT_TRUE(definition.setName("Roundtrip Occupants"));
  ASSERT_TRUE(definition.setPeopleperSpaceFloorArea(0.05));
  ASSERT_TRUE(definition.pushThermalComfortModelType("Fanger"));
  PeopleInstance instance(definition);
  ASSERT_TRUE(instance.setName("Roundtrip People"));
  ASSERT_TRUE(instance.setSpace(space));
  ASSERT_TRUE(instance.setMultiplier(2.0));
  ASSERT_TRUE(model.save(idfPath, true));

  auto loadedModel = Model::load(idfPath);
  ASSERT_TRUE(loadedModel);
  auto loadedDefinition = loadedModel->getConcreteModelObjectByName<PeopleDefinition>("Roundtrip Occupants");
  auto loadedInstance = loadedModel->getConcreteModelObjectByName<PeopleInstance>("Roundtrip People");
  ASSERT_TRUE(loadedDefinition);
  ASSERT_TRUE(loadedInstance);
  EXPECT_EQ(*loadedDefinition, loadedInstance->peopleDefinition());
  EXPECT_DOUBLE_EQ(0.05, loadedDefinition->peopleperSpaceFloorArea().get());
  EXPECT_EQ("Fanger", loadedDefinition->getThermalComfortModelType(0).get());
  EXPECT_DOUBLE_EQ(0.1, loadedInstance->peoplePerFloorArea().get());
  ASSERT_TRUE(loadedInstance->space());
  EXPECT_EQ("Roundtrip Space", loadedInstance->space()->nameString());
  ASSERT_TRUE(loadedInstance->activityLevelSchedule());
  EXPECT_EQ(PeopleInstance::defaultActivityLevelScheduleName(), loadedInstance->activityLevelSchedule()->nameString());
  ASSERT_TRUE(loadedInstance->numberofPeopleSchedule());
  EXPECT_EQ(loadedModel->alwaysOnDiscreteSchedule(), loadedInstance->numberofPeopleSchedule().get());
}

TEST_F(EPModelFixture, PeopleInstance_LoadRepairsRawObjects) {
  openstudio::IdfFile idf(openstudio::IddFileType::EnergyPlus);

  openstudio::IdfObject blankDefinition(openstudio::IddObjectType::People_Definition);
  ASSERT_TRUE(blankDefinition.setName("Blank People per Area"));
  ASSERT_TRUE(blankDefinition.setString(openstudio::People_DefinitionFields::NumberofPeopleCalculationMethod, "People/Area"));
  idf.addObject(blankDefinition);

  openstudio::IdfObject blankAreaPerPerson(openstudio::IddObjectType::People_Definition);
  ASSERT_TRUE(blankAreaPerPerson.setName("Blank Area per Person"));
  ASSERT_TRUE(blankAreaPerPerson.setString(openstudio::People_DefinitionFields::NumberofPeopleCalculationMethod, "Area/Person"));
  idf.addObject(blankAreaPerPerson);

  openstudio::IdfObject noSchedules(openstudio::IddObjectType::People_Instance);
  ASSERT_TRUE(noSchedules.setName("No Schedules"));
  ASSERT_TRUE(noSchedules.setString(openstudio::People_InstanceFields::PeopleDefinitionName, "Blank People per Area"));
  idf.addObject(noSchedules);

  openstudio::IdfObject noDefinition(openstudio::IddObjectType::People_Instance);
  ASSERT_TRUE(noDefinition.setName("No Definition"));
  ASSERT_TRUE(noDefinition.setString(openstudio::People_InstanceFields::PeopleDefinitionName, "Missing Definition"));
  idf.addObject(noDefinition);

  Model model(idf);

  auto definition = model.getConcreteModelObjectByName<PeopleDefinition>("Blank People per Area");
  ASSERT_TRUE(definition);
  ASSERT_TRUE(definition->peopleperSpaceFloorArea());
  EXPECT_DOUBLE_EQ(0.0, definition->peopleperSpaceFloorArea().get());

  // A zero Area/Person would be a division by zero: the blank value becomes zero occupants instead
  auto areaPerPerson = model.getConcreteModelObjectByName<PeopleDefinition>("Blank Area per Person");
  ASSERT_TRUE(areaPerPerson);
  EXPECT_EQ("People", areaPerPerson->numberofPeopleCalculationMethod());
  ASSERT_TRUE(areaPerPerson->numberofPeople());
  EXPECT_DOUBLE_EQ(0.0, areaPerPerson->numberofPeople().get());
  EXPECT_FALSE(areaPerPerson->spaceFloorAreaperPerson());
  EXPECT_DOUBLE_EQ(0.0, areaPerPerson->getNumberOfPeople(100.0));

  auto instance = model.getConcreteModelObjectByName<PeopleInstance>("No Schedules");
  ASSERT_TRUE(instance);
  ASSERT_TRUE(instance->numberofPeopleSchedule());
  EXPECT_EQ(model.alwaysOnDiscreteSchedule(), instance->numberofPeopleSchedule().get());
  ASSERT_TRUE(instance->activityLevelSchedule());
  EXPECT_EQ(PeopleInstance::defaultActivityLevelScheduleName(), instance->activityLevelSchedule()->nameString());

  EXPECT_FALSE(model.getConcreteModelObjectByName<PeopleInstance>("No Definition"));
  EXPECT_EQ(1u, model.getConcreteModelObjects<PeopleInstance>().size());
}
