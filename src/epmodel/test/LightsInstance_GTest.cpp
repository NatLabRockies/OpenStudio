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
#include "../SpaceLoadDefinition/SpaceLoadDefinition_Impl.hpp"
#include "../SpaceLoadDefinition/LightsDefinition.hpp"
#include "../SpaceLoadDefinition/LightsDefinition_Impl.hpp"
#include "../SpaceLoadInstance/SpaceLoadInstance_Impl.hpp"
#include "../SpaceLoadInstance/LightsInstance.hpp"
#include "../SpaceLoadInstance/LightsInstance_Impl.hpp"

#include <utilities/core/Filesystem.hpp>
#include <utilities/core/UUID.hpp>
#include <utilities/idd/Lights_Definition_FieldEnums.hxx>
#include <utilities/idd/Lights_Instance_FieldEnums.hxx>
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

TEST_F(EPModelFixture, LightsDefinition_DefaultConstructor) {
  Model model;
  LightsDefinition definition(model);

  EXPECT_EQ(LightsDefinition::iddObjectType(), definition.iddObject().type());
  EXPECT_EQ("LightingLevel", definition.designLevelCalculationMethod());
  ASSERT_TRUE(definition.lightingLevel());
  EXPECT_DOUBLE_EQ(0.0, definition.lightingLevel().get());
  EXPECT_FALSE(definition.wattsperSpaceFloorArea());
  EXPECT_FALSE(definition.wattsperPerson());
  EXPECT_TRUE(definition.isReturnAirFractionDefaulted());
  EXPECT_TRUE(definition.isFractionRadiantDefaulted());
  EXPECT_TRUE(definition.isFractionVisibleDefaulted());
  EXPECT_TRUE(definition.instances().empty());
}

TEST_F(EPModelFixture, LightsDefinition_LightingLevelSettersSelectMethod) {
  Model model;
  LightsDefinition definition(model);

  EXPECT_TRUE(definition.setWattsperSpaceFloorArea(8.5));
  EXPECT_EQ("Watts/Area", definition.designLevelCalculationMethod());
  EXPECT_FALSE(definition.lightingLevel());
  ASSERT_TRUE(definition.wattsperSpaceFloorArea());
  EXPECT_DOUBLE_EQ(8.5, definition.wattsperSpaceFloorArea().get());
  EXPECT_FALSE(definition.wattsperPerson());

  EXPECT_TRUE(definition.setWattsperPerson(120.0));
  EXPECT_EQ("Watts/Person", definition.designLevelCalculationMethod());
  EXPECT_FALSE(definition.lightingLevel());
  EXPECT_FALSE(definition.wattsperSpaceFloorArea());
  ASSERT_TRUE(definition.wattsperPerson());
  EXPECT_DOUBLE_EQ(120.0, definition.wattsperPerson().get());

  EXPECT_TRUE(definition.setLightingLevel(1000.0));
  EXPECT_EQ("LightingLevel", definition.designLevelCalculationMethod());
  ASSERT_TRUE(definition.lightingLevel());
  EXPECT_DOUBLE_EQ(1000.0, definition.lightingLevel().get());
  EXPECT_FALSE(definition.wattsperSpaceFloorArea());
  EXPECT_FALSE(definition.wattsperPerson());

  EXPECT_FALSE(definition.setLightingLevel(-1.0));
  EXPECT_FALSE(definition.setWattsperSpaceFloorArea(-1.0));
  EXPECT_FALSE(definition.setWattsperPerson(-1.0));
  EXPECT_EQ("LightingLevel", definition.designLevelCalculationMethod());
  EXPECT_DOUBLE_EQ(1000.0, definition.lightingLevel().get());
}

TEST_F(EPModelFixture, LightsDefinition_ConvertsBetweenMethods) {
  Model model;
  LightsDefinition definition(model);
  ASSERT_TRUE(definition.setLightingLevel(1000.0));

  const double floorArea = 100.0;
  const double numPeople = 10.0;
  EXPECT_DOUBLE_EQ(1000.0, definition.getLightingPower(floorArea, numPeople));
  EXPECT_DOUBLE_EQ(10.0, definition.getPowerPerFloorArea(floorArea, numPeople));
  EXPECT_DOUBLE_EQ(100.0, definition.getPowerPerPerson(floorArea, numPeople));

  EXPECT_TRUE(definition.setDesignLevelCalculationMethod("Watts/Area", floorArea, numPeople));
  EXPECT_EQ("Watts/Area", definition.designLevelCalculationMethod());
  EXPECT_DOUBLE_EQ(10.0, definition.wattsperSpaceFloorArea().get());

  EXPECT_TRUE(definition.setDesignLevelCalculationMethod("Watts/Person", floorArea, numPeople));
  EXPECT_EQ("Watts/Person", definition.designLevelCalculationMethod());
  EXPECT_DOUBLE_EQ(100.0, definition.wattsperPerson().get());

  EXPECT_TRUE(definition.setDesignLevelCalculationMethod("LightingLevel", floorArea, numPeople));
  EXPECT_DOUBLE_EQ(1000.0, definition.lightingLevel().get());

  EXPECT_FALSE(definition.setDesignLevelCalculationMethod("Watts/Zone", floorArea, numPeople));
  EXPECT_THROW(definition.getPowerPerFloorArea(0.0, numPeople), openstudio::Exception);
}

TEST_F(EPModelFixture, LightsDefinition_FractionsCannotSumAboveOne) {
  Model model;
  LightsDefinition definition(model);

  EXPECT_TRUE(definition.setReturnAirFraction(0.3));
  EXPECT_TRUE(definition.setFractionRadiant(0.4));
  EXPECT_TRUE(definition.setFractionVisible(0.3));
  EXPECT_DOUBLE_EQ(0.3, definition.returnAirFraction());
  EXPECT_DOUBLE_EQ(0.4, definition.fractionRadiant());
  EXPECT_DOUBLE_EQ(0.3, definition.fractionVisible());

  EXPECT_FALSE(definition.setFractionVisible(0.4));
  EXPECT_DOUBLE_EQ(0.3, definition.fractionVisible());
  EXPECT_FALSE(definition.setReturnAirFraction(0.4));
  EXPECT_DOUBLE_EQ(0.3, definition.returnAirFraction());
  EXPECT_FALSE(definition.setFractionRadiant(0.5));
  EXPECT_DOUBLE_EQ(0.4, definition.fractionRadiant());

  definition.resetReturnAirFraction();
  definition.resetFractionRadiant();
  definition.resetFractionVisible();
  EXPECT_TRUE(definition.isReturnAirFractionDefaulted());
  EXPECT_TRUE(definition.isFractionRadiantDefaulted());
  EXPECT_TRUE(definition.isFractionVisibleDefaulted());
  EXPECT_DOUBLE_EQ(0.0, definition.returnAirFraction());
}

TEST_F(EPModelFixture, LightsInstance_DefaultConstructor) {
  Model model;
  LightsDefinition definition(model);
  LightsInstance instance(definition);

  EXPECT_EQ(LightsInstance::iddObjectType(), instance.iddObject().type());
  // Named like Model's Lights, without the IDD "Instance" suffix
  EXPECT_EQ("Lights 1", instance.nameString());
  EXPECT_EQ(definition, instance.lightsDefinition());
  EXPECT_EQ(definition.cast<SpaceLoadDefinition>(), instance.definition());
  ASSERT_TRUE(instance.schedule());
  EXPECT_EQ(model.alwaysOnDiscreteSchedule(), instance.schedule().get());
  EXPECT_FALSE(instance.isScheduleDefaulted());
  EXPECT_DOUBLE_EQ(1.0, instance.multiplier());
  EXPECT_TRUE(instance.isMultiplierDefaulted());
  EXPECT_EQ("General", instance.endUseSubcategory());
  EXPECT_FALSE(instance.space());

  ASSERT_EQ(1u, definition.instances().size());
  EXPECT_EQ(instance.cast<SpaceLoadInstance>(), definition.instances().front());
}

TEST_F(EPModelFixture, LightsInstance_MultiplierScalesDefinition) {
  Model model;
  LightsDefinition definition(model);
  ASSERT_TRUE(definition.setLightingLevel(500.0));
  LightsInstance instance(definition);

  EXPECT_TRUE(instance.setMultiplier(3.0));
  EXPECT_DOUBLE_EQ(3.0, instance.multiplier());
  EXPECT_FALSE(instance.isMultiplierDefaulted());
  ASSERT_TRUE(instance.lightingLevel());
  EXPECT_DOUBLE_EQ(1500.0, instance.lightingLevel().get());
  EXPECT_FALSE(instance.powerPerFloorArea());
  EXPECT_DOUBLE_EQ(15.0, instance.getPowerPerFloorArea(100.0, 10.0));
  // The definition itself is not touched by the instance multiplier.
  EXPECT_DOUBLE_EQ(500.0, definition.lightingLevel().get());

  EXPECT_FALSE(instance.setMultiplier(-1.0));
  EXPECT_DOUBLE_EQ(3.0, instance.multiplier());

  instance.resetMultiplier();
  EXPECT_TRUE(instance.isMultiplierDefaulted());
  EXPECT_DOUBLE_EQ(500.0, instance.lightingLevel().get());
}

TEST_F(EPModelFixture, LightsInstance_ScheduleRelationship) {
  Model model;
  LightsDefinition definition(model);
  LightsInstance instance(definition);

  ScheduleConstant fraction(model);
  ASSERT_TRUE(fraction.setValue(0.5));
  EXPECT_TRUE(instance.setSchedule(fraction));
  ASSERT_TRUE(instance.schedule());
  EXPECT_EQ(fraction.cast<Schedule>(), instance.schedule().get());
  ASSERT_TRUE(fraction.scheduleTypeLimits());

  ScheduleConstant temperature(model);
  ScheduleTypeLimits temperatureLimits(model);
  ASSERT_TRUE(temperatureLimits.setUnitType("Temperature"));
  ASSERT_TRUE(temperature.setScheduleTypeLimits(temperatureLimits));
  EXPECT_FALSE(instance.setSchedule(temperature));
  EXPECT_EQ(fraction.cast<Schedule>(), instance.schedule().get());

  instance.resetSchedule();
  ASSERT_TRUE(instance.schedule());
  EXPECT_EQ(model.alwaysOnDiscreteSchedule(), instance.schedule().get());
}

TEST_F(EPModelFixture, LightsInstance_SpaceRelationship) {
  Model model;
  ThermalZone zone(model);
  Space space(model);
  ASSERT_TRUE(space.setThermalZone(zone));
  LightsDefinition definition(model);
  LightsInstance instance(definition);

  EXPECT_TRUE(instance.setSpace(space));
  ASSERT_TRUE(instance.space());
  EXPECT_EQ(space, instance.space().get());

  Model otherModel;
  Space otherSpace(otherModel);
  EXPECT_FALSE(instance.setSpace(otherSpace));
  EXPECT_EQ(space, instance.space().get());

  instance.resetSpace();
  EXPECT_FALSE(instance.space());
}

TEST_F(EPModelFixture, LightsInstance_SharedDefinitionAndMakeUnique) {
  Model model;
  LightsDefinition definition(model);
  ASSERT_TRUE(definition.setWattsperSpaceFloorArea(10.0));
  LightsInstance instance1(definition);
  LightsInstance instance2(definition);
  EXPECT_EQ(2u, definition.instances().size());

  instance1.makeUnique();
  EXPECT_NE(definition, instance1.lightsDefinition());
  EXPECT_EQ(definition, instance2.lightsDefinition());
  EXPECT_EQ(1u, definition.instances().size());
  ASSERT_TRUE(instance1.lightsDefinition().wattsperSpaceFloorArea());
  EXPECT_DOUBLE_EQ(10.0, instance1.lightsDefinition().wattsperSpaceFloorArea().get());
  EXPECT_EQ(2u, model.getConcreteModelObjects<LightsDefinition>().size());

  // Already unique: no new definition is created.
  instance1.makeUnique();
  EXPECT_EQ(2u, model.getConcreteModelObjects<LightsDefinition>().size());

  EXPECT_TRUE(instance1.setDefinition(definition));
  EXPECT_EQ(definition, instance1.lightsDefinition());
  EXPECT_EQ(2u, definition.instances().size());
}

TEST_F(EPModelFixture, LightsDefinition_RemoveAlsoRemovesInstances) {
  Model model;
  LightsDefinition definition(model);
  LightsInstance instance1(definition);
  LightsInstance instance2(definition);

  definition.remove();
  EXPECT_TRUE(model.getConcreteModelObjects<LightsDefinition>().empty());
  EXPECT_TRUE(model.getConcreteModelObjects<LightsInstance>().empty());
}

TEST_F(EPModelFixture, LightsInstance_SurvivesSaveLoad) {
  const auto idfPath =
    openstudio::tempDir() / openstudio::toPath("epmodel-lights-instance-" + openstudio::removeBraces(openstudio::createUUID()) + ".idf");
  const ScopedFileRemoval removeIdf(idfPath);

  Model model;
  ThermalZone zone(model);
  Space space(model);
  ASSERT_TRUE(space.setName("Roundtrip Space"));
  ASSERT_TRUE(space.setThermalZone(zone));
  LightsDefinition definition(model);
  ASSERT_TRUE(definition.setName("Roundtrip Plug Loads"));
  ASSERT_TRUE(definition.setWattsperSpaceFloorArea(7.5));
  ASSERT_TRUE(definition.setFractionRadiant(0.3));
  LightsInstance instance1(definition);
  ASSERT_TRUE(instance1.setName("Roundtrip Instance 1"));
  ASSERT_TRUE(instance1.setSpace(space));
  ASSERT_TRUE(instance1.setMultiplier(2.0));
  ASSERT_TRUE(instance1.setEndUseSubcategory("Plugs"));
  LightsInstance instance2(definition);
  ASSERT_TRUE(instance2.setName("Roundtrip Instance 2"));
  ASSERT_TRUE(instance2.setSpace(space));
  ASSERT_TRUE(model.save(idfPath, true));

  auto loadedModel = Model::load(idfPath);
  ASSERT_TRUE(loadedModel);
  auto loadedDefinition = loadedModel->getConcreteModelObjectByName<LightsDefinition>("Roundtrip Plug Loads");
  auto loadedInstance1 = loadedModel->getConcreteModelObjectByName<LightsInstance>("Roundtrip Instance 1");
  auto loadedInstance2 = loadedModel->getConcreteModelObjectByName<LightsInstance>("Roundtrip Instance 2");
  auto loadedSpace = loadedModel->getConcreteModelObjectByName<Space>("Roundtrip Space");
  ASSERT_TRUE(loadedDefinition);
  ASSERT_TRUE(loadedInstance1);
  ASSERT_TRUE(loadedInstance2);
  ASSERT_TRUE(loadedSpace);

  EXPECT_EQ(2u, loadedDefinition->instances().size());
  EXPECT_EQ(*loadedDefinition, loadedInstance1->lightsDefinition());
  EXPECT_EQ(*loadedDefinition, loadedInstance2->lightsDefinition());
  ASSERT_TRUE(loadedDefinition->wattsperSpaceFloorArea());
  EXPECT_DOUBLE_EQ(7.5, loadedDefinition->wattsperSpaceFloorArea().get());
  EXPECT_DOUBLE_EQ(0.3, loadedDefinition->fractionRadiant());
  ASSERT_TRUE(loadedInstance1->space());
  EXPECT_EQ(*loadedSpace, loadedInstance1->space().get());
  EXPECT_DOUBLE_EQ(2.0, loadedInstance1->multiplier());
  EXPECT_DOUBLE_EQ(15.0, loadedInstance1->powerPerFloorArea().get());
  EXPECT_EQ("Plugs", loadedInstance1->endUseSubcategory());
  ASSERT_TRUE(loadedInstance1->schedule());
  EXPECT_EQ(loadedModel->alwaysOnDiscreteSchedule(), loadedInstance1->schedule().get());
}

TEST_F(EPModelFixture, LightsInstance_LoadRepairsRawObjects) {
  openstudio::IdfFile idf(openstudio::IddFileType::EnergyPlus);

  openstudio::IdfObject blankDefinition(openstudio::IddObjectType::Lights_Definition);
  ASSERT_TRUE(blankDefinition.setName("Blank Watts per Area"));
  ASSERT_TRUE(blankDefinition.setString(openstudio::Lights_DefinitionFields::DesignLevelCalculationMethod, "Watts/Area"));
  idf.addObject(blankDefinition);

  openstudio::IdfObject noSchedule(openstudio::IddObjectType::Lights_Instance);
  ASSERT_TRUE(noSchedule.setName("No Schedule"));
  ASSERT_TRUE(noSchedule.setString(openstudio::Lights_InstanceFields::LightsDefinitionName, "Blank Watts per Area"));
  idf.addObject(noSchedule);

  openstudio::IdfObject noDefinition(openstudio::IddObjectType::Lights_Instance);
  ASSERT_TRUE(noDefinition.setName("No Definition"));
  ASSERT_TRUE(noDefinition.setString(openstudio::Lights_InstanceFields::LightsDefinitionName, "Missing Definition"));
  idf.addObject(noDefinition);

  Model model(idf);

  auto definition = model.getConcreteModelObjectByName<LightsDefinition>("Blank Watts per Area");
  ASSERT_TRUE(definition);
  ASSERT_TRUE(definition->wattsperSpaceFloorArea());
  EXPECT_DOUBLE_EQ(0.0, definition->wattsperSpaceFloorArea().get());

  auto instance = model.getConcreteModelObjectByName<LightsInstance>("No Schedule");
  ASSERT_TRUE(instance);
  EXPECT_EQ(*definition, instance->lightsDefinition());
  ASSERT_TRUE(instance->schedule());
  EXPECT_EQ(model.alwaysOnDiscreteSchedule(), instance->schedule().get());

  EXPECT_FALSE(model.getConcreteModelObjectByName<LightsInstance>("No Definition"));
  EXPECT_EQ(1u, model.getConcreteModelObjects<LightsInstance>().size());
}

TEST_F(EPModelFixture, LightsDefinition_ReturnAirFractionFromPlenumTemperature) {
  Model model;
  LightsDefinition definition(model);

  EXPECT_FALSE(definition.returnAirFractionCalculatedfromPlenumTemperature());
  EXPECT_TRUE(definition.isReturnAirFractionCalculatedfromPlenumTemperatureDefaulted());
  EXPECT_DOUBLE_EQ(0.0, definition.returnAirFractionFunctionofPlenumTemperatureCoefficient1());
  EXPECT_TRUE(definition.isReturnAirFractionFunctionofPlenumTemperatureCoefficient1Defaulted());
  EXPECT_DOUBLE_EQ(0.0, definition.returnAirFractionFunctionofPlenumTemperatureCoefficient2());
  EXPECT_TRUE(definition.isReturnAirFractionFunctionofPlenumTemperatureCoefficient2Defaulted());

  EXPECT_TRUE(definition.setReturnAirFractionCalculatedfromPlenumTemperature(true));
  EXPECT_TRUE(definition.returnAirFractionCalculatedfromPlenumTemperature());
  EXPECT_FALSE(definition.isReturnAirFractionCalculatedfromPlenumTemperatureDefaulted());
  EXPECT_TRUE(definition.setReturnAirFractionFunctionofPlenumTemperatureCoefficient1(0.5));
  EXPECT_DOUBLE_EQ(0.5, definition.returnAirFractionFunctionofPlenumTemperatureCoefficient1());
  EXPECT_TRUE(definition.setReturnAirFractionFunctionofPlenumTemperatureCoefficient2(0.02));
  EXPECT_DOUBLE_EQ(0.02, definition.returnAirFractionFunctionofPlenumTemperatureCoefficient2());
  EXPECT_FALSE(definition.setReturnAirFractionFunctionofPlenumTemperatureCoefficient2(-0.02));
  EXPECT_DOUBLE_EQ(0.02, definition.returnAirFractionFunctionofPlenumTemperatureCoefficient2());

  EXPECT_TRUE(definition.setReturnAirFractionCalculatedfromPlenumTemperature(false));
  EXPECT_FALSE(definition.returnAirFractionCalculatedfromPlenumTemperature());

  definition.resetReturnAirFractionCalculatedfromPlenumTemperature();
  definition.resetReturnAirFractionFunctionofPlenumTemperatureCoefficient1();
  definition.resetReturnAirFractionFunctionofPlenumTemperatureCoefficient2();
  EXPECT_TRUE(definition.isReturnAirFractionCalculatedfromPlenumTemperatureDefaulted());
  EXPECT_TRUE(definition.isReturnAirFractionFunctionofPlenumTemperatureCoefficient1Defaulted());
  EXPECT_TRUE(definition.isReturnAirFractionFunctionofPlenumTemperatureCoefficient2Defaulted());
}

TEST_F(EPModelFixture, LightsInstance_FractionReplaceable) {
  Model model;
  LightsDefinition definition(model);
  LightsInstance instance(definition);

  EXPECT_TRUE(instance.isFractionReplaceableDefaulted());
  EXPECT_DOUBLE_EQ(1.0, instance.fractionReplaceable());

  EXPECT_TRUE(instance.setFractionReplaceable(0.0));
  EXPECT_FALSE(instance.isFractionReplaceableDefaulted());
  EXPECT_DOUBLE_EQ(0.0, instance.fractionReplaceable());
  EXPECT_FALSE(instance.setFractionReplaceable(1.5));
  EXPECT_DOUBLE_EQ(0.0, instance.fractionReplaceable());

  instance.resetFractionReplaceable();
  EXPECT_TRUE(instance.isFractionReplaceableDefaulted());
}
