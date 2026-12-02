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
#include "../SpaceLoadDefinition/HotWaterEquipmentDefinition.hpp"
#include "../SpaceLoadDefinition/HotWaterEquipmentDefinition_Impl.hpp"
#include "../SpaceLoadInstance/SpaceLoadInstance_Impl.hpp"
#include "../SpaceLoadInstance/HotWaterEquipmentInstance.hpp"
#include "../SpaceLoadInstance/HotWaterEquipmentInstance_Impl.hpp"

#include <utilities/core/Filesystem.hpp>
#include <utilities/core/UUID.hpp>
#include <utilities/idd/HotWaterEquipment_Definition_FieldEnums.hxx>
#include <utilities/idd/HotWaterEquipment_Instance_FieldEnums.hxx>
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

TEST_F(EPModelFixture, HotWaterEquipmentDefinition_DefaultConstructor) {
  Model model;
  HotWaterEquipmentDefinition definition(model);

  EXPECT_EQ(HotWaterEquipmentDefinition::iddObjectType(), definition.iddObject().type());
  EXPECT_EQ("EquipmentLevel", definition.designLevelCalculationMethod());
  ASSERT_TRUE(definition.designLevel());
  EXPECT_DOUBLE_EQ(0.0, definition.designLevel().get());
  EXPECT_FALSE(definition.wattsperSpaceFloorArea());
  EXPECT_FALSE(definition.wattsperPerson());
  EXPECT_TRUE(definition.isFractionLatentDefaulted());
  EXPECT_TRUE(definition.isFractionRadiantDefaulted());
  EXPECT_TRUE(definition.isFractionLostDefaulted());
  EXPECT_TRUE(definition.instances().empty());
}

TEST_F(EPModelFixture, HotWaterEquipmentDefinition_DesignLevelSettersSelectMethod) {
  Model model;
  HotWaterEquipmentDefinition definition(model);

  EXPECT_TRUE(definition.setWattsperSpaceFloorArea(8.5));
  EXPECT_EQ("Watts/Area", definition.designLevelCalculationMethod());
  EXPECT_FALSE(definition.designLevel());
  ASSERT_TRUE(definition.wattsperSpaceFloorArea());
  EXPECT_DOUBLE_EQ(8.5, definition.wattsperSpaceFloorArea().get());
  EXPECT_FALSE(definition.wattsperPerson());

  EXPECT_TRUE(definition.setWattsperPerson(120.0));
  EXPECT_EQ("Watts/Person", definition.designLevelCalculationMethod());
  EXPECT_FALSE(definition.designLevel());
  EXPECT_FALSE(definition.wattsperSpaceFloorArea());
  ASSERT_TRUE(definition.wattsperPerson());
  EXPECT_DOUBLE_EQ(120.0, definition.wattsperPerson().get());

  EXPECT_TRUE(definition.setDesignLevel(1000.0));
  EXPECT_EQ("EquipmentLevel", definition.designLevelCalculationMethod());
  ASSERT_TRUE(definition.designLevel());
  EXPECT_DOUBLE_EQ(1000.0, definition.designLevel().get());
  EXPECT_FALSE(definition.wattsperSpaceFloorArea());
  EXPECT_FALSE(definition.wattsperPerson());

  EXPECT_FALSE(definition.setDesignLevel(-1.0));
  EXPECT_FALSE(definition.setWattsperSpaceFloorArea(-1.0));
  EXPECT_FALSE(definition.setWattsperPerson(-1.0));
  EXPECT_EQ("EquipmentLevel", definition.designLevelCalculationMethod());
  EXPECT_DOUBLE_EQ(1000.0, definition.designLevel().get());
}

TEST_F(EPModelFixture, HotWaterEquipmentDefinition_ConvertsBetweenMethods) {
  Model model;
  HotWaterEquipmentDefinition definition(model);
  ASSERT_TRUE(definition.setDesignLevel(1000.0));

  const double floorArea = 100.0;
  const double numPeople = 10.0;
  EXPECT_DOUBLE_EQ(1000.0, definition.getDesignLevel(floorArea, numPeople));
  EXPECT_DOUBLE_EQ(10.0, definition.getPowerPerFloorArea(floorArea, numPeople));
  EXPECT_DOUBLE_EQ(100.0, definition.getPowerPerPerson(floorArea, numPeople));

  EXPECT_TRUE(definition.setDesignLevelCalculationMethod("Watts/Area", floorArea, numPeople));
  EXPECT_EQ("Watts/Area", definition.designLevelCalculationMethod());
  EXPECT_DOUBLE_EQ(10.0, definition.wattsperSpaceFloorArea().get());

  EXPECT_TRUE(definition.setDesignLevelCalculationMethod("Watts/Person", floorArea, numPeople));
  EXPECT_EQ("Watts/Person", definition.designLevelCalculationMethod());
  EXPECT_DOUBLE_EQ(100.0, definition.wattsperPerson().get());

  EXPECT_TRUE(definition.setDesignLevelCalculationMethod("EquipmentLevel", floorArea, numPeople));
  EXPECT_DOUBLE_EQ(1000.0, definition.designLevel().get());

  EXPECT_FALSE(definition.setDesignLevelCalculationMethod("Watts/Zone", floorArea, numPeople));
  EXPECT_THROW(definition.getPowerPerFloorArea(0.0, numPeople), openstudio::Exception);
}

TEST_F(EPModelFixture, HotWaterEquipmentDefinition_FractionsCannotSumAboveOne) {
  Model model;
  HotWaterEquipmentDefinition definition(model);

  EXPECT_TRUE(definition.setFractionLatent(0.3));
  EXPECT_TRUE(definition.setFractionRadiant(0.4));
  EXPECT_TRUE(definition.setFractionLost(0.3));
  EXPECT_DOUBLE_EQ(0.3, definition.fractionLatent());
  EXPECT_DOUBLE_EQ(0.4, definition.fractionRadiant());
  EXPECT_DOUBLE_EQ(0.3, definition.fractionLost());

  EXPECT_FALSE(definition.setFractionLost(0.4));
  EXPECT_DOUBLE_EQ(0.3, definition.fractionLost());
  EXPECT_FALSE(definition.setFractionLatent(0.4));
  EXPECT_DOUBLE_EQ(0.3, definition.fractionLatent());
  EXPECT_FALSE(definition.setFractionRadiant(0.5));
  EXPECT_DOUBLE_EQ(0.4, definition.fractionRadiant());

  definition.resetFractionLatent();
  definition.resetFractionRadiant();
  definition.resetFractionLost();
  EXPECT_TRUE(definition.isFractionLatentDefaulted());
  EXPECT_TRUE(definition.isFractionRadiantDefaulted());
  EXPECT_TRUE(definition.isFractionLostDefaulted());
  EXPECT_DOUBLE_EQ(0.0, definition.fractionLatent());
}

TEST_F(EPModelFixture, HotWaterEquipmentInstance_DefaultConstructor) {
  Model model;
  HotWaterEquipmentDefinition definition(model);
  HotWaterEquipmentInstance instance(definition);

  EXPECT_EQ(HotWaterEquipmentInstance::iddObjectType(), instance.iddObject().type());
  EXPECT_EQ(definition, instance.hotWaterEquipmentDefinition());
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

TEST_F(EPModelFixture, HotWaterEquipmentInstance_MultiplierScalesDefinition) {
  Model model;
  HotWaterEquipmentDefinition definition(model);
  ASSERT_TRUE(definition.setDesignLevel(500.0));
  HotWaterEquipmentInstance instance(definition);

  EXPECT_TRUE(instance.setMultiplier(3.0));
  EXPECT_DOUBLE_EQ(3.0, instance.multiplier());
  EXPECT_FALSE(instance.isMultiplierDefaulted());
  ASSERT_TRUE(instance.designLevel());
  EXPECT_DOUBLE_EQ(1500.0, instance.designLevel().get());
  EXPECT_FALSE(instance.powerPerFloorArea());
  EXPECT_DOUBLE_EQ(15.0, instance.getPowerPerFloorArea(100.0, 10.0));
  // The definition itself is not touched by the instance multiplier.
  EXPECT_DOUBLE_EQ(500.0, definition.designLevel().get());

  EXPECT_FALSE(instance.setMultiplier(-1.0));
  EXPECT_DOUBLE_EQ(3.0, instance.multiplier());

  instance.resetMultiplier();
  EXPECT_TRUE(instance.isMultiplierDefaulted());
  EXPECT_DOUBLE_EQ(500.0, instance.designLevel().get());
}

TEST_F(EPModelFixture, HotWaterEquipmentInstance_ScheduleRelationship) {
  Model model;
  HotWaterEquipmentDefinition definition(model);
  HotWaterEquipmentInstance instance(definition);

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

TEST_F(EPModelFixture, HotWaterEquipmentInstance_SpaceRelationship) {
  Model model;
  ThermalZone zone(model);
  Space space(model);
  ASSERT_TRUE(space.setThermalZone(zone));
  HotWaterEquipmentDefinition definition(model);
  HotWaterEquipmentInstance instance(definition);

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

TEST_F(EPModelFixture, HotWaterEquipmentInstance_SharedDefinitionAndMakeUnique) {
  Model model;
  HotWaterEquipmentDefinition definition(model);
  ASSERT_TRUE(definition.setWattsperSpaceFloorArea(10.0));
  HotWaterEquipmentInstance instance1(definition);
  HotWaterEquipmentInstance instance2(definition);
  EXPECT_EQ(2u, definition.instances().size());

  instance1.makeUnique();
  EXPECT_NE(definition, instance1.hotWaterEquipmentDefinition());
  EXPECT_EQ(definition, instance2.hotWaterEquipmentDefinition());
  EXPECT_EQ(1u, definition.instances().size());
  ASSERT_TRUE(instance1.hotWaterEquipmentDefinition().wattsperSpaceFloorArea());
  EXPECT_DOUBLE_EQ(10.0, instance1.hotWaterEquipmentDefinition().wattsperSpaceFloorArea().get());
  EXPECT_EQ(2u, model.getConcreteModelObjects<HotWaterEquipmentDefinition>().size());

  // Already unique: no new definition is created.
  instance1.makeUnique();
  EXPECT_EQ(2u, model.getConcreteModelObjects<HotWaterEquipmentDefinition>().size());

  EXPECT_TRUE(instance1.setDefinition(definition));
  EXPECT_EQ(definition, instance1.hotWaterEquipmentDefinition());
  EXPECT_EQ(2u, definition.instances().size());
}

TEST_F(EPModelFixture, HotWaterEquipmentDefinition_RemoveAlsoRemovesInstances) {
  Model model;
  HotWaterEquipmentDefinition definition(model);
  HotWaterEquipmentInstance instance1(definition);
  HotWaterEquipmentInstance instance2(definition);

  definition.remove();
  EXPECT_TRUE(model.getConcreteModelObjects<HotWaterEquipmentDefinition>().empty());
  EXPECT_TRUE(model.getConcreteModelObjects<HotWaterEquipmentInstance>().empty());
}

TEST_F(EPModelFixture, HotWaterEquipmentInstance_SurvivesSaveLoad) {
  const auto idfPath =
    openstudio::tempDir() / openstudio::toPath("epmodel-hotwater-equipment-instance-" + openstudio::removeBraces(openstudio::createUUID()) + ".idf");
  const ScopedFileRemoval removeIdf(idfPath);

  Model model;
  ThermalZone zone(model);
  Space space(model);
  ASSERT_TRUE(space.setName("Roundtrip Space"));
  ASSERT_TRUE(space.setThermalZone(zone));
  HotWaterEquipmentDefinition definition(model);
  ASSERT_TRUE(definition.setName("Roundtrip Plug Loads"));
  ASSERT_TRUE(definition.setWattsperSpaceFloorArea(7.5));
  ASSERT_TRUE(definition.setFractionRadiant(0.3));
  HotWaterEquipmentInstance instance1(definition);
  ASSERT_TRUE(instance1.setName("Roundtrip Instance 1"));
  ASSERT_TRUE(instance1.setSpace(space));
  ASSERT_TRUE(instance1.setMultiplier(2.0));
  ASSERT_TRUE(instance1.setEndUseSubcategory("Plugs"));
  HotWaterEquipmentInstance instance2(definition);
  ASSERT_TRUE(instance2.setName("Roundtrip Instance 2"));
  ASSERT_TRUE(instance2.setSpace(space));
  ASSERT_TRUE(model.save(idfPath, true));

  auto loadedModel = Model::load(idfPath);
  ASSERT_TRUE(loadedModel);
  auto loadedDefinition = loadedModel->getConcreteModelObjectByName<HotWaterEquipmentDefinition>("Roundtrip Plug Loads");
  auto loadedInstance1 = loadedModel->getConcreteModelObjectByName<HotWaterEquipmentInstance>("Roundtrip Instance 1");
  auto loadedInstance2 = loadedModel->getConcreteModelObjectByName<HotWaterEquipmentInstance>("Roundtrip Instance 2");
  auto loadedSpace = loadedModel->getConcreteModelObjectByName<Space>("Roundtrip Space");
  ASSERT_TRUE(loadedDefinition);
  ASSERT_TRUE(loadedInstance1);
  ASSERT_TRUE(loadedInstance2);
  ASSERT_TRUE(loadedSpace);

  EXPECT_EQ(2u, loadedDefinition->instances().size());
  EXPECT_EQ(*loadedDefinition, loadedInstance1->hotWaterEquipmentDefinition());
  EXPECT_EQ(*loadedDefinition, loadedInstance2->hotWaterEquipmentDefinition());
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

TEST_F(EPModelFixture, HotWaterEquipmentInstance_LoadRepairsRawObjects) {
  openstudio::IdfFile idf(openstudio::IddFileType::EnergyPlus);

  openstudio::IdfObject blankDefinition(openstudio::IddObjectType::HotWaterEquipment_Definition);
  ASSERT_TRUE(blankDefinition.setName("Blank Watts per Area"));
  ASSERT_TRUE(blankDefinition.setString(openstudio::HotWaterEquipment_DefinitionFields::DesignLevelCalculationMethod, "Watts/Area"));
  idf.addObject(blankDefinition);

  openstudio::IdfObject noSchedule(openstudio::IddObjectType::HotWaterEquipment_Instance);
  ASSERT_TRUE(noSchedule.setName("No Schedule"));
  ASSERT_TRUE(noSchedule.setString(openstudio::HotWaterEquipment_InstanceFields::HotWaterEquipmentDefinitionName, "Blank Watts per Area"));
  idf.addObject(noSchedule);

  openstudio::IdfObject noDefinition(openstudio::IddObjectType::HotWaterEquipment_Instance);
  ASSERT_TRUE(noDefinition.setName("No Definition"));
  ASSERT_TRUE(noDefinition.setString(openstudio::HotWaterEquipment_InstanceFields::HotWaterEquipmentDefinitionName, "Missing Definition"));
  idf.addObject(noDefinition);

  Model model(idf);

  auto definition = model.getConcreteModelObjectByName<HotWaterEquipmentDefinition>("Blank Watts per Area");
  ASSERT_TRUE(definition);
  ASSERT_TRUE(definition->wattsperSpaceFloorArea());
  EXPECT_DOUBLE_EQ(0.0, definition->wattsperSpaceFloorArea().get());

  auto instance = model.getConcreteModelObjectByName<HotWaterEquipmentInstance>("No Schedule");
  ASSERT_TRUE(instance);
  EXPECT_EQ(*definition, instance->hotWaterEquipmentDefinition());
  ASSERT_TRUE(instance->schedule());
  EXPECT_EQ(model.alwaysOnDiscreteSchedule(), instance->schedule().get());

  EXPECT_FALSE(model.getConcreteModelObjectByName<HotWaterEquipmentInstance>("No Definition"));
  EXPECT_EQ(1u, model.getConcreteModelObjects<HotWaterEquipmentInstance>().size());
}

TEST_F(EPModelFixture, HotWaterEquipmentDefinition_PowerMethodsAreWattsAliases) {
  openstudio::IdfFile idf(openstudio::IddFileType::EnergyPlus);

  openstudio::IdfObject perPerson(openstudio::IddObjectType::HotWaterEquipment_Definition);
  ASSERT_TRUE(perPerson.setName("Power per Person"));
  ASSERT_TRUE(perPerson.setString(openstudio::HotWaterEquipment_DefinitionFields::DesignLevelCalculationMethod, "Power/Person"));
  ASSERT_TRUE(perPerson.setDouble(openstudio::HotWaterEquipment_DefinitionFields::PowerperPerson, 50.0));
  idf.addObject(perPerson);

  openstudio::IdfObject blankPerArea(openstudio::IddObjectType::HotWaterEquipment_Definition);
  ASSERT_TRUE(blankPerArea.setName("Blank Power per Area"));
  ASSERT_TRUE(blankPerArea.setString(openstudio::HotWaterEquipment_DefinitionFields::DesignLevelCalculationMethod, "Power/Area"));
  idf.addObject(blankPerArea);

  Model model(idf);

  auto definition = model.getConcreteModelObjectByName<HotWaterEquipmentDefinition>("Power per Person");
  ASSERT_TRUE(definition);
  EXPECT_EQ("Power/Person", definition->designLevelCalculationMethod());
  EXPECT_FALSE(definition->designLevel());
  EXPECT_FALSE(definition->wattsperSpaceFloorArea());
  ASSERT_TRUE(definition->wattsperPerson());
  EXPECT_DOUBLE_EQ(50.0, definition->wattsperPerson().get());
  EXPECT_DOUBLE_EQ(200.0, definition->getDesignLevel(100.0, 4.0));
  EXPECT_DOUBLE_EQ(2.0, definition->getPowerPerFloorArea(100.0, 4.0));

  EXPECT_TRUE(definition->setDesignLevelCalculationMethod("Power/Area", 100.0, 4.0));
  EXPECT_EQ("Watts/Area", definition->designLevelCalculationMethod());
  ASSERT_TRUE(definition->wattsperSpaceFloorArea());
  EXPECT_DOUBLE_EQ(2.0, definition->wattsperSpaceFloorArea().get());

  auto blank = model.getConcreteModelObjectByName<HotWaterEquipmentDefinition>("Blank Power per Area");
  ASSERT_TRUE(blank);
  ASSERT_TRUE(blank->wattsperSpaceFloorArea());
  EXPECT_DOUBLE_EQ(0.0, blank->wattsperSpaceFloorArea().get());
}
