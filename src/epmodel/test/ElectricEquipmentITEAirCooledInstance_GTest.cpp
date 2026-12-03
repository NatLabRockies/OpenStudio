/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include <gtest/gtest.h>

#include "EPModelFixture.hpp"
#include "../Curve/Curve_Impl.hpp"
#include "../Curve/CurveBiquadratic.hpp"
#include "../Curve/CurveBiquadratic_Impl.hpp"
#include "../Curve/CurveQuadratic.hpp"
#include "../Curve/CurveQuadratic_Impl.hpp"
#include "../HVACComponent/ThermalZone.hpp"
#include "../PlanarSurfaceGroup/Space.hpp"
#include "../PlanarSurfaceGroup/Space_Impl.hpp"
#include "../ResourceObject/ScheduleTypeLimits.hpp"
#include "../Schedule/Schedule_Impl.hpp"
#include "../Schedule/ScheduleConstant.hpp"
#include "../SpaceLoadDefinition/SpaceLoadDefinition_Impl.hpp"
#include "../SpaceLoadDefinition/ElectricEquipmentITEAirCooledDefinition.hpp"
#include "../SpaceLoadDefinition/ElectricEquipmentITEAirCooledDefinition_Impl.hpp"
#include "../SpaceLoadInstance/SpaceLoadInstance_Impl.hpp"
#include "../SpaceLoadInstance/ElectricEquipmentITEAirCooledInstance.hpp"
#include "../SpaceLoadInstance/ElectricEquipmentITEAirCooledInstance_Impl.hpp"
#include "../StraightComponent/Node.hpp"
#include "../StraightComponent/Node_Impl.hpp"

#include <utilities/core/Filesystem.hpp>
#include <utilities/core/UUID.hpp>
#include <utilities/idd/ElectricEquipment_ITE_AirCooled_Definition_FieldEnums.hxx>
#include <utilities/idd/ElectricEquipment_ITE_AirCooled_Instance_FieldEnums.hxx>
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

TEST_F(EPModelFixture, ElectricEquipmentITEAirCooledDefinition_DefaultConstructor) {
  Model model;
  ElectricEquipmentITEAirCooledDefinition definition(model);

  EXPECT_EQ(ElectricEquipmentITEAirCooledDefinition::iddObjectType(), definition.iddObject().type());
  EXPECT_EQ("FlowFromSystem", definition.airFlowCalculationMethod());
  EXPECT_EQ("EquipmentLevel", definition.designPowerInputCalculationMethod());
  ASSERT_TRUE(definition.designLevel());
  EXPECT_DOUBLE_EQ(0.0, definition.designLevel().get());
  EXPECT_FALSE(definition.wattsperSpaceFloorArea());

  EXPECT_TRUE(definition.cPUPowerInputFunctionofLoadingandAirTemperatureCurve().optionalCast<CurveBiquadratic>());
  EXPECT_TRUE(definition.airFlowFunctionofLoadingandAirTemperatureCurve().optionalCast<CurveBiquadratic>());
  EXPECT_TRUE(definition.fanPowerInputFunctionofFlowCurve().optionalCast<CurveQuadratic>());
  EXPECT_EQ(2u, model.getConcreteModelObjects<CurveBiquadratic>().size());
  EXPECT_EQ(1u, model.getConcreteModelObjects<CurveQuadratic>().size());

  ASSERT_TRUE(definition.designFanAirFlowRateperPowerInput());
  EXPECT_DOUBLE_EQ(0.0001, definition.designFanAirFlowRateperPowerInput().get());
  EXPECT_TRUE(definition.isDesignFanPowerInputFractionDefaulted());
  EXPECT_DOUBLE_EQ(0.0, definition.designFanPowerInputFraction());
  EXPECT_DOUBLE_EQ(15.0, definition.designEnteringAirTemperature());
  EXPECT_EQ("None", definition.environmentalClass());
  EXPECT_EQ("AdjustedSupply", definition.airInletConnectionType());
  EXPECT_DOUBLE_EQ(0.0, definition.designRecirculationFraction());
  EXPECT_FALSE(definition.recirculationFunctionofLoadingandSupplyTemperatureCurve());
  EXPECT_DOUBLE_EQ(1.0, definition.designElectricPowerSupplyEfficiency());
  EXPECT_FALSE(definition.electricPowerSupplyEfficiencyFunctionofPartLoadRatioCurve());
  EXPECT_DOUBLE_EQ(1.0, definition.fractionofElectricPowerSupplyLossestoZone());
  EXPECT_FALSE(definition.supplyTemperatureDifference());
  EXPECT_FALSE(definition.returnTemperatureDifference());
  EXPECT_TRUE(definition.instances().empty());
}

TEST_F(EPModelFixture, ElectricEquipmentITEAirCooledDefinition_CurveConstructor) {
  Model model;
  CurveBiquadratic cpuCurve(model);
  CurveBiquadratic airFlowCurve(model);
  CurveQuadratic fanCurve(model);
  ElectricEquipmentITEAirCooledDefinition definition(model, cpuCurve, airFlowCurve, fanCurve);

  EXPECT_EQ(cpuCurve.cast<Curve>(), definition.cPUPowerInputFunctionofLoadingandAirTemperatureCurve());
  EXPECT_EQ(airFlowCurve.cast<Curve>(), definition.airFlowFunctionofLoadingandAirTemperatureCurve());
  EXPECT_EQ(fanCurve.cast<Curve>(), definition.fanPowerInputFunctionofFlowCurve());
  EXPECT_EQ(2u, model.getConcreteModelObjects<CurveBiquadratic>().size());

  // The fan curve must be univariate.
  EXPECT_THROW(ElectricEquipmentITEAirCooledDefinition(model, cpuCurve, airFlowCurve, airFlowCurve), openstudio::Exception);
  EXPECT_EQ(1u, model.getConcreteModelObjects<ElectricEquipmentITEAirCooledDefinition>().size());

  Model otherModel;
  CurveQuadratic otherFanCurve(otherModel);
  EXPECT_FALSE(definition.setFanPowerInputFunctionofFlowCurve(otherFanCurve));
  EXPECT_EQ(fanCurve.cast<Curve>(), definition.fanPowerInputFunctionofFlowCurve());
}

TEST_F(EPModelFixture, ElectricEquipmentITEAirCooledDefinition_DesignPowerInput) {
  Model model;
  ElectricEquipmentITEAirCooledDefinition definition(model);

  EXPECT_TRUE(definition.setWattsperSpaceFloorArea(50.0));
  EXPECT_EQ("Watts/Area", definition.designPowerInputCalculationMethod());
  EXPECT_FALSE(definition.designLevel());
  EXPECT_DOUBLE_EQ(50.0, definition.wattsperSpaceFloorArea().get());
  EXPECT_DOUBLE_EQ(5000.0, definition.getDesignLevel(100.0));

  EXPECT_TRUE(definition.setDesignLevel(2000.0));
  EXPECT_EQ("EquipmentLevel", definition.designPowerInputCalculationMethod());
  EXPECT_FALSE(definition.wattsperSpaceFloorArea());
  EXPECT_DOUBLE_EQ(20.0, definition.getPowerPerFloorArea(100.0));
  EXPECT_THROW(definition.getPowerPerFloorArea(0.0), openstudio::Exception);

  EXPECT_FALSE(definition.setDesignLevel(-1.0));
  EXPECT_FALSE(definition.setWattsperSpaceFloorArea(-1.0));
  EXPECT_DOUBLE_EQ(2000.0, definition.designLevel().get());

  EXPECT_TRUE(definition.setDesignPowerInputCalculationMethod("Watts/Area", 100.0));
  EXPECT_DOUBLE_EQ(20.0, definition.wattsperSpaceFloorArea().get());
  // Watts/Unit is the OpenStudio Model name of EquipmentLevel.
  EXPECT_TRUE(definition.setDesignPowerInputCalculationMethod("Watts/Unit", 100.0));
  EXPECT_EQ("EquipmentLevel", definition.designPowerInputCalculationMethod());
  EXPECT_DOUBLE_EQ(2000.0, definition.designLevel().get());
  EXPECT_FALSE(definition.setDesignPowerInputCalculationMethod("Watts/Person", 100.0));
}

TEST_F(EPModelFixture, ElectricEquipmentITEAirCooledDefinition_AirFlowCalculationMethod) {
  Model model;
  ElectricEquipmentITEAirCooledDefinition definition(model);

  EXPECT_TRUE(definition.setAirFlowCalculationMethod("FlowControlWithApproachTemperatures"));
  EXPECT_EQ("FlowControlWithApproachTemperatures", definition.airFlowCalculationMethod());
  ASSERT_TRUE(definition.supplyTemperatureDifference());
  EXPECT_DOUBLE_EQ(5.0, definition.supplyTemperatureDifference().get());
  ASSERT_TRUE(definition.returnTemperatureDifference());
  EXPECT_DOUBLE_EQ(2.0, definition.returnTemperatureDifference().get());

  EXPECT_FALSE(definition.setAirFlowCalculationMethod("Bogus"));
  EXPECT_TRUE(definition.setAirFlowCalculationMethod("FlowFromSystem"));

  // A schedule satisfies EnergyPlus, so no value is filled in.
  definition.resetSupplyTemperatureDifference();
  definition.resetReturnTemperatureDifference();
  ScheduleConstant supplySchedule(model);
  ASSERT_TRUE(supplySchedule.setValue(4.0));
  EXPECT_TRUE(definition.setSupplyTemperatureDifferenceSchedule(supplySchedule));
  EXPECT_TRUE(definition.setAirFlowCalculationMethod("FlowControlWithApproachTemperatures"));
  EXPECT_FALSE(definition.supplyTemperatureDifference());
  EXPECT_DOUBLE_EQ(2.0, definition.returnTemperatureDifference().get());
  ASSERT_TRUE(definition.supplyTemperatureDifferenceSchedule());
  EXPECT_EQ("Temperature", definition.supplyTemperatureDifferenceSchedule()->scheduleTypeLimits()->unitType());

  definition.resetSupplyTemperatureDifferenceSchedule();
  EXPECT_FALSE(definition.supplyTemperatureDifferenceSchedule());

  ScheduleConstant returnSchedule(model);
  ASSERT_TRUE(returnSchedule.setValue(-1.0));
  EXPECT_TRUE(definition.setReturnTemperatureDifferenceSchedule(returnSchedule));
  ASSERT_TRUE(definition.returnTemperatureDifferenceSchedule());
  definition.resetReturnTemperatureDifferenceSchedule();
  EXPECT_FALSE(definition.returnTemperatureDifferenceSchedule());
}

TEST_F(EPModelFixture, ElectricEquipmentITEAirCooledDefinition_OtherFields) {
  Model model;
  ElectricEquipmentITEAirCooledDefinition definition(model);

  EXPECT_TRUE(definition.setDesignFanPowerInputFraction(0.4));
  EXPECT_DOUBLE_EQ(0.4, definition.designFanPowerInputFraction());
  EXPECT_FALSE(definition.setDesignFanPowerInputFraction(1.5));
  definition.resetDesignFanPowerInputFraction();
  EXPECT_TRUE(definition.isDesignFanPowerInputFractionDefaulted());

  EXPECT_TRUE(definition.setDesignFanAirFlowRateperPowerInput(0.0002));
  EXPECT_DOUBLE_EQ(0.0002, definition.designFanAirFlowRateperPowerInput().get());

  EXPECT_TRUE(definition.setDesignEnteringAirTemperature(20.0));
  EXPECT_DOUBLE_EQ(20.0, definition.designEnteringAirTemperature());
  definition.resetDesignEnteringAirTemperature();
  EXPECT_TRUE(definition.isDesignEnteringAirTemperatureDefaulted());

  EXPECT_TRUE(definition.setEnvironmentalClass("A3"));
  EXPECT_EQ("A3", definition.environmentalClass());
  EXPECT_FALSE(definition.setEnvironmentalClass("Z9"));

  EXPECT_TRUE(definition.setAirInletConnectionType("RoomAirModel"));
  EXPECT_EQ("RoomAirModel", definition.airInletConnectionType());
  EXPECT_FALSE(definition.setAirInletConnectionType("Bogus"));

  EXPECT_TRUE(definition.setDesignRecirculationFraction(0.3));
  EXPECT_DOUBLE_EQ(0.3, definition.designRecirculationFraction());
  EXPECT_FALSE(definition.setDesignRecirculationFraction(0.6));
  definition.resetDesignRecirculationFraction();
  EXPECT_TRUE(definition.isDesignRecirculationFractionDefaulted());

  CurveBiquadratic recirculationCurve(model);
  EXPECT_TRUE(definition.setRecirculationFunctionofLoadingandSupplyTemperatureCurve(recirculationCurve));
  ASSERT_TRUE(definition.recirculationFunctionofLoadingandSupplyTemperatureCurve());
  definition.resetRecirculationFunctionofLoadingandSupplyTemperatureCurve();
  EXPECT_FALSE(definition.recirculationFunctionofLoadingandSupplyTemperatureCurve());

  EXPECT_TRUE(definition.setDesignElectricPowerSupplyEfficiency(0.9));
  EXPECT_DOUBLE_EQ(0.9, definition.designElectricPowerSupplyEfficiency());
  EXPECT_FALSE(definition.setDesignElectricPowerSupplyEfficiency(0.0));
  definition.resetDesignElectricPowerSupplyEfficiency();
  EXPECT_TRUE(definition.isDesignElectricPowerSupplyEfficiencyDefaulted());

  CurveQuadratic efficiencyCurve(model);
  EXPECT_TRUE(definition.setElectricPowerSupplyEfficiencyFunctionofPartLoadRatioCurve(efficiencyCurve));
  ASSERT_TRUE(definition.electricPowerSupplyEfficiencyFunctionofPartLoadRatioCurve());
  definition.resetElectricPowerSupplyEfficiencyFunctionofPartLoadRatioCurve();
  EXPECT_FALSE(definition.electricPowerSupplyEfficiencyFunctionofPartLoadRatioCurve());

  EXPECT_TRUE(definition.setFractionofElectricPowerSupplyLossestoZone(0.5));
  EXPECT_DOUBLE_EQ(0.5, definition.fractionofElectricPowerSupplyLossestoZone());
  definition.resetFractionofElectricPowerSupplyLossestoZone();
  EXPECT_TRUE(definition.isFractionofElectricPowerSupplyLossestoZoneDefaulted());
}

TEST_F(EPModelFixture, ElectricEquipmentITEAirCooledInstance_DefaultConstructor) {
  Model model;
  ElectricEquipmentITEAirCooledDefinition definition(model);
  ElectricEquipmentITEAirCooledInstance instance(definition);

  EXPECT_EQ(ElectricEquipmentITEAirCooledInstance::iddObjectType(), instance.iddObject().type());
  EXPECT_EQ("Electric Equipment ITE Air Cooled 1", instance.nameString());
  EXPECT_EQ(definition, instance.electricEquipmentITEAirCooledDefinition());
  EXPECT_EQ(definition.cast<SpaceLoadDefinition>(), instance.definition());
  EXPECT_FALSE(instance.designPowerInputSchedule());
  EXPECT_TRUE(instance.isDesignPowerInputScheduleDefaulted());
  EXPECT_FALSE(instance.cPULoadingSchedule());
  EXPECT_TRUE(instance.isCPULoadingScheduleDefaulted());
  EXPECT_FALSE(instance.supplyAirNode());
  EXPECT_DOUBLE_EQ(1.0, instance.multiplier());
  EXPECT_EQ("ITE-CPU", instance.cPUEndUseSubcategory());
  EXPECT_EQ("ITE-Fans", instance.fanEndUseSubcategory());
  EXPECT_EQ("ITE-UPS", instance.electricPowerSupplyEndUseSubcategory());
  EXPECT_FALSE(instance.space());

  ASSERT_EQ(1u, definition.instances().size());
  EXPECT_EQ(instance.cast<SpaceLoadInstance>(), definition.instances().front());
}

TEST_F(EPModelFixture, ElectricEquipmentITEAirCooledInstance_SchedulesNodeAndSubcategories) {
  Model model;
  ElectricEquipmentITEAirCooledDefinition definition(model);
  ElectricEquipmentITEAirCooledInstance instance(definition);

  ScheduleConstant fraction(model);
  ASSERT_TRUE(fraction.setValue(0.8));
  EXPECT_TRUE(instance.setDesignPowerInputSchedule(fraction));
  EXPECT_TRUE(instance.setCPULoadingSchedule(fraction));
  EXPECT_EQ(fraction.cast<Schedule>(), instance.designPowerInputSchedule().get());
  EXPECT_EQ(fraction.cast<Schedule>(), instance.cPULoadingSchedule().get());

  ScheduleConstant temperature(model);
  ScheduleTypeLimits temperatureLimits(model);
  ASSERT_TRUE(temperatureLimits.setUnitType("Temperature"));
  ASSERT_TRUE(temperature.setScheduleTypeLimits(temperatureLimits));
  EXPECT_FALSE(instance.setCPULoadingSchedule(temperature));

  instance.resetDesignPowerInputSchedule();
  instance.resetCPULoadingSchedule();
  EXPECT_FALSE(instance.designPowerInputSchedule());
  EXPECT_FALSE(instance.cPULoadingSchedule());

  Node node(model);
  EXPECT_TRUE(instance.setSupplyAirNode(node));
  ASSERT_TRUE(instance.supplyAirNode());
  EXPECT_EQ(node, instance.supplyAirNode().get());
  Model otherModel;
  Node otherNode(otherModel);
  EXPECT_FALSE(instance.setSupplyAirNode(otherNode));
  instance.resetSupplyAirNode();
  EXPECT_FALSE(instance.supplyAirNode());

  EXPECT_TRUE(instance.setCPUEndUseSubcategory("Servers"));
  EXPECT_TRUE(instance.setFanEndUseSubcategory("Server Fans"));
  EXPECT_TRUE(instance.setElectricPowerSupplyEndUseSubcategory("UPS"));
  EXPECT_EQ("Servers", instance.cPUEndUseSubcategory());
  EXPECT_EQ("Server Fans", instance.fanEndUseSubcategory());
  EXPECT_EQ("UPS", instance.electricPowerSupplyEndUseSubcategory());
  instance.resetCPUEndUseSubcategory();
  instance.resetFanEndUseSubcategory();
  instance.resetElectricPowerSupplyEndUseSubcategory();
  EXPECT_TRUE(instance.isCPUEndUseSubcategoryDefaulted());
  EXPECT_TRUE(instance.isFanEndUseSubcategoryDefaulted());
  EXPECT_TRUE(instance.isElectricPowerSupplyEndUseSubcategoryDefaulted());
}

TEST_F(EPModelFixture, ElectricEquipmentITEAirCooledInstance_MultiplierSpaceAndSharing) {
  Model model;
  ThermalZone zone(model);
  Space space(model);
  ASSERT_TRUE(space.setThermalZone(zone));
  ElectricEquipmentITEAirCooledDefinition definition(model);
  ASSERT_TRUE(definition.setWattsperSpaceFloorArea(100.0));
  ElectricEquipmentITEAirCooledInstance instance1(definition);
  ElectricEquipmentITEAirCooledInstance instance2(definition);

  EXPECT_TRUE(instance1.setMultiplier(2.0));
  EXPECT_DOUBLE_EQ(200.0, instance1.powerPerFloorArea().get());
  EXPECT_FALSE(instance1.designLevel());
  EXPECT_DOUBLE_EQ(20000.0, instance1.getDesignLevel(100.0));
  EXPECT_DOUBLE_EQ(200.0, instance1.getPowerPerFloorArea(100.0));
  instance1.resetMultiplier();
  EXPECT_TRUE(instance1.isMultiplierDefaulted());

  EXPECT_TRUE(instance1.setSpace(space));
  EXPECT_EQ(space, instance1.space().get());

  instance1.makeUnique();
  EXPECT_NE(definition, instance1.electricEquipmentITEAirCooledDefinition());
  EXPECT_EQ(definition, instance2.electricEquipmentITEAirCooledDefinition());

  definition.remove();
  EXPECT_EQ(1u, model.getConcreteModelObjects<ElectricEquipmentITEAirCooledInstance>().size());
}

TEST_F(EPModelFixture, ElectricEquipmentITEAirCooledInstance_SurvivesSaveLoad) {
  const auto idfPath =
    openstudio::tempDir() / openstudio::toPath("epmodel-ite-aircooled-instance-" + openstudio::removeBraces(openstudio::createUUID()) + ".idf");
  const ScopedFileRemoval removeIdf(idfPath);

  Model model;
  ThermalZone zone(model);
  Space space(model);
  ASSERT_TRUE(space.setName("Roundtrip Space"));
  ASSERT_TRUE(space.setThermalZone(zone));
  ElectricEquipmentITEAirCooledDefinition definition(model);
  ASSERT_TRUE(definition.setName("Roundtrip Servers"));
  ASSERT_TRUE(definition.setWattsperSpaceFloorArea(80.0));
  ASSERT_TRUE(definition.setEnvironmentalClass("A2"));
  ElectricEquipmentITEAirCooledInstance instance(definition);
  ASSERT_TRUE(instance.setName("Roundtrip ITE"));
  ASSERT_TRUE(instance.setSpace(space));
  ASSERT_TRUE(instance.setMultiplier(3.0));
  ASSERT_TRUE(instance.setCPUEndUseSubcategory("Servers"));
  ASSERT_TRUE(model.save(idfPath, true));

  auto loadedModel = Model::load(idfPath);
  ASSERT_TRUE(loadedModel);
  auto loadedDefinition = loadedModel->getConcreteModelObjectByName<ElectricEquipmentITEAirCooledDefinition>("Roundtrip Servers");
  auto loadedInstance = loadedModel->getConcreteModelObjectByName<ElectricEquipmentITEAirCooledInstance>("Roundtrip ITE");
  ASSERT_TRUE(loadedDefinition);
  ASSERT_TRUE(loadedInstance);
  EXPECT_EQ(*loadedDefinition, loadedInstance->electricEquipmentITEAirCooledDefinition());
  EXPECT_DOUBLE_EQ(80.0, loadedDefinition->wattsperSpaceFloorArea().get());
  EXPECT_EQ("A2", loadedDefinition->environmentalClass());
  EXPECT_DOUBLE_EQ(0.0001, loadedDefinition->designFanAirFlowRateperPowerInput().get());
  EXPECT_NO_THROW(loadedDefinition->cPUPowerInputFunctionofLoadingandAirTemperatureCurve());
  EXPECT_NO_THROW(loadedDefinition->airFlowFunctionofLoadingandAirTemperatureCurve());
  EXPECT_NO_THROW(loadedDefinition->fanPowerInputFunctionofFlowCurve());
  EXPECT_DOUBLE_EQ(240.0, loadedInstance->powerPerFloorArea().get());
  EXPECT_EQ("Servers", loadedInstance->cPUEndUseSubcategory());
  ASSERT_TRUE(loadedInstance->space());
  EXPECT_EQ("Roundtrip Space", loadedInstance->space()->nameString());
}

TEST_F(EPModelFixture, ElectricEquipmentITEAirCooledInstance_LoadRepairsRawObjects) {
  openstudio::IdfFile idf(openstudio::IddFileType::EnergyPlus);

  openstudio::IdfObject blankDefinition(openstudio::IddObjectType::ElectricEquipment_ITE_AirCooled_Definition);
  ASSERT_TRUE(blankDefinition.setName("Blank Watts per Area"));
  ASSERT_TRUE(
    blankDefinition.setString(openstudio::ElectricEquipment_ITE_AirCooled_DefinitionFields::DesignPowerInputCalculationMethod, "Watts/Area"));
  idf.addObject(blankDefinition);

  openstudio::IdfObject instance(openstudio::IddObjectType::ElectricEquipment_ITE_AirCooled_Instance);
  ASSERT_TRUE(instance.setName("Instance"));
  ASSERT_TRUE(instance.setString(openstudio::ElectricEquipment_ITE_AirCooled_InstanceFields::ElectricEquipmentITEAirCooledDefinitionName,
                                 "Blank Watts per Area"));
  idf.addObject(instance);

  openstudio::IdfObject noDefinition(openstudio::IddObjectType::ElectricEquipment_ITE_AirCooled_Instance);
  ASSERT_TRUE(noDefinition.setName("No Definition"));
  ASSERT_TRUE(
    noDefinition.setString(openstudio::ElectricEquipment_ITE_AirCooled_InstanceFields::ElectricEquipmentITEAirCooledDefinitionName, "Missing"));
  idf.addObject(noDefinition);

  Model model(idf);

  auto definition = model.getConcreteModelObjectByName<ElectricEquipmentITEAirCooledDefinition>("Blank Watts per Area");
  ASSERT_TRUE(definition);
  ASSERT_TRUE(definition->wattsperSpaceFloorArea());
  EXPECT_DOUBLE_EQ(0.0, definition->wattsperSpaceFloorArea().get());
  // Missing required curves are reported, not invented.
  EXPECT_THROW(definition->fanPowerInputFunctionofFlowCurve(), openstudio::Exception);

  auto loadedInstance = model.getConcreteModelObjectByName<ElectricEquipmentITEAirCooledInstance>("Instance");
  ASSERT_TRUE(loadedInstance);
  EXPECT_EQ(*definition, loadedInstance->electricEquipmentITEAirCooledDefinition());

  EXPECT_FALSE(model.getConcreteModelObjectByName<ElectricEquipmentITEAirCooledInstance>("No Definition"));
  EXPECT_EQ(1u, model.getConcreteModelObjects<ElectricEquipmentITEAirCooledInstance>().size());
}
