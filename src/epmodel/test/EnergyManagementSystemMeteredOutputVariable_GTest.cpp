/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include <gtest/gtest.h>

#include "EPModelFixture.hpp"
#include "../ModelObject/EnergyManagementSystemMeteredOutputVariable.hpp"
#include "../ModelObject/EnergyManagementSystemMeteredOutputVariable_Impl.hpp"
#include "../ModelObject/EnergyManagementSystemActuator.hpp"
#include "../ModelObject/EnergyManagementSystemConstructionIndexVariable.hpp"
#include "../ModelObject/EnergyManagementSystemCurveOrTableIndexVariable.hpp"
#include "../ModelObject/EnergyManagementSystemGlobalVariable.hpp"
#include "../ModelObject/EnergyManagementSystemInternalVariable.hpp"
#include "../ModelObject/EnergyManagementSystemProgram.hpp"
#include "../ModelObject/EnergyManagementSystemSensor.hpp"
#include "../ModelObject/EnergyManagementSystemSubroutine.hpp"
#include "../ModelObject/EnergyManagementSystemTrendVariable.hpp"

#include <stdexcept>

#include <utilities/data/DataEnums.hpp>

using namespace openstudio::epmodel;

TEST_F(EPModelFixture, EnergyManagementSystemMeteredOutputVariable_DefaultConstructor) {
  Model model;
  EnergyManagementSystemMeteredOutputVariable emsMeteredOutputVariable(model, "Plant Heating Comp Electricity Consumption");

  EXPECT_EQ(EnergyManagementSystemMeteredOutputVariable::iddObjectType(), emsMeteredOutputVariable.iddObject().type());
  EXPECT_EQ("Plant Heating Comp Electricity Consumption", emsMeteredOutputVariable.emsVariableName());
  EXPECT_EQ("SystemTimestep", emsMeteredOutputVariable.updateFrequency());
  EXPECT_EQ("Electricity", emsMeteredOutputVariable.resourceType());
  EXPECT_EQ("Building", emsMeteredOutputVariable.groupType());
  EXPECT_EQ("Fans", emsMeteredOutputVariable.endUseCategory());
}

TEST_F(EPModelFixture, EnergyManagementSystemMeteredOutputVariable_ScalarAccessors_RoundTrip) {
  Model model;
  EnergyManagementSystemMeteredOutputVariable emsMeteredOutputVariable(model, "Plant Heating Comp Electricity Consumption");

  EXPECT_FALSE(EnergyManagementSystemMeteredOutputVariable::updateFrequencyValues().empty());
  EXPECT_FALSE(EnergyManagementSystemMeteredOutputVariable::resourceTypeValues().empty());
  EXPECT_FALSE(EnergyManagementSystemMeteredOutputVariable::groupTypeValues().empty());
  EXPECT_FALSE(EnergyManagementSystemMeteredOutputVariable::endUseCategoryValues().empty());

  EXPECT_TRUE(emsMeteredOutputVariable.setEMSVariableName("Plant Cooling Comp Electricity Consumption"));
  EXPECT_EQ("Plant Cooling Comp Electricity Consumption", emsMeteredOutputVariable.emsVariableName());

  EXPECT_TRUE(emsMeteredOutputVariable.setUpdateFrequency("ZoneTimestep"));
  EXPECT_EQ("ZoneTimestep", emsMeteredOutputVariable.updateFrequency());

  EXPECT_TRUE(emsMeteredOutputVariable.setResourceType("NaturalGas"));
  EXPECT_EQ("NaturalGas", emsMeteredOutputVariable.resourceType());

  EXPECT_TRUE(emsMeteredOutputVariable.setGroupType("HVAC"));
  EXPECT_EQ("HVAC", emsMeteredOutputVariable.groupType());

  EXPECT_TRUE(emsMeteredOutputVariable.setEndUseCategory("Heating"));
  EXPECT_EQ("Heating", emsMeteredOutputVariable.endUseCategory());

  EXPECT_TRUE(emsMeteredOutputVariable.setEndUseSubcategory("BoilerLoop"));
  EXPECT_EQ("BoilerLoop", emsMeteredOutputVariable.endUseSubcategory());

  emsMeteredOutputVariable.resetEndUseSubcategory();
  EXPECT_TRUE(emsMeteredOutputVariable.endUseSubcategory().empty());

  EXPECT_TRUE(emsMeteredOutputVariable.setUnits("J"));
  EXPECT_EQ("J", emsMeteredOutputVariable.units());

  emsMeteredOutputVariable.resetUnits();
  EXPECT_TRUE(emsMeteredOutputVariable.units().empty());
}

TEST_F(EPModelFixture, EnergyManagementSystemMeteredOutputVariable_EMSVariableObject) {
  Model model;
  EnergyManagementSystemSensor sensor(model, "Site Outdoor Air Drybulb Temperature");
  ASSERT_TRUE(sensor.setName("OATdb_Sensor"));
  EnergyManagementSystemGlobalVariable globalVariable(model, "glob_var");

  // The constructor that takes an EMS object writes its Erl name.
  EnergyManagementSystemMeteredOutputVariable variable(model, sensor);
  EXPECT_EQ("OATdb_Sensor", variable.emsVariableName());
  ASSERT_TRUE(variable.emsSensor());
  EXPECT_EQ(sensor, *variable.emsSensor());
  ASSERT_TRUE(variable.emsVariableObject());
  EXPECT_EQ(sensor.handle(), variable.emsVariableObject()->handle());
  EXPECT_FALSE(variable.emsGlobalVariable());
  EXPECT_FALSE(variable.emsActuator());

  // A global variable is found by its Erl variable name.
  EXPECT_TRUE(variable.setEMSVariableName(globalVariable));
  EXPECT_EQ("glob_var", variable.emsVariableName());
  ASSERT_TRUE(variable.emsGlobalVariable());
  EXPECT_EQ(globalVariable, *variable.emsGlobalVariable());
  EXPECT_FALSE(variable.emsSensor());

  EnergyManagementSystemInternalVariable internalVariable(model, "Zone Air Volume");
  ASSERT_TRUE(internalVariable.setName("zone_volume"));
  EXPECT_TRUE(variable.setEMSVariableName(internalVariable));
  ASSERT_TRUE(variable.emsInternalVariable());
  EXPECT_EQ(internalVariable, *variable.emsInternalVariable());

  // A name that is not an EMS object, such as an Erl local variable, has no object.
  EXPECT_TRUE(variable.setEMSVariableName("local_var"));
  EXPECT_FALSE(variable.emsVariableObject());

  // The name is text: renaming the EMS object does not change it.
  EXPECT_TRUE(variable.setEMSVariableName(sensor));
  ASSERT_TRUE(sensor.setName("Renamed_Sensor"));
  EXPECT_EQ("OATdb_Sensor", variable.emsVariableName());
  EXPECT_FALSE(variable.emsSensor());

  // An object in another model is refused.
  Model otherModel;
  EnergyManagementSystemSensor otherSensor(otherModel, "Site Outdoor Air Drybulb Temperature");
  EXPECT_FALSE(variable.setEMSVariableName(otherSensor));
  EXPECT_EQ("OATdb_Sensor", variable.emsVariableName());
  EXPECT_THROW(EnergyManagementSystemMeteredOutputVariable(model, otherSensor), std::runtime_error);
  EXPECT_EQ(1u, model.getConcreteModelObjects<EnergyManagementSystemMeteredOutputVariable>().size());
}

TEST_F(EPModelFixture, EnergyManagementSystemMeteredOutputVariable_EMSProgramOrSubroutine) {
  Model model;
  EnergyManagementSystemProgram program(model);
  ASSERT_TRUE(program.setName("my_program"));
  EnergyManagementSystemSubroutine subroutine(model);
  ASSERT_TRUE(subroutine.setName("my_subroutine"));

  EnergyManagementSystemMeteredOutputVariable variable(model, "local_var");
  EXPECT_EQ("", variable.emsProgramOrSubroutineName());
  EXPECT_FALSE(variable.emsProgram());
  EXPECT_FALSE(variable.emsSubroutine());

  EXPECT_TRUE(variable.setEMSProgramOrSubroutineName(program));
  EXPECT_EQ("my_program", variable.emsProgramOrSubroutineName());
  ASSERT_TRUE(variable.emsProgram());
  EXPECT_EQ(program, *variable.emsProgram());
  EXPECT_FALSE(variable.emsSubroutine());

  EXPECT_TRUE(variable.setEMSProgramOrSubroutineName(subroutine));
  EXPECT_EQ("my_subroutine", variable.emsProgramOrSubroutineName());
  ASSERT_TRUE(variable.emsSubroutine());
  EXPECT_EQ(subroutine, *variable.emsSubroutine());
  EXPECT_FALSE(variable.emsProgram());

  variable.resetEMSProgramOrSubroutineName();
  EXPECT_EQ("", variable.emsProgramOrSubroutineName());
  EXPECT_FALSE(variable.emsSubroutine());

  Model otherModel;
  EnergyManagementSystemProgram otherProgram(otherModel);
  EXPECT_FALSE(variable.setEMSProgramOrSubroutineName(otherProgram));
  EXPECT_EQ("", variable.emsProgramOrSubroutineName());
}

TEST_F(EPModelFixture, EnergyManagementSystemMeteredOutputVariable_FuelTypes) {
  Model model;
  EnergyManagementSystemMeteredOutputVariable variable(model, "my_var");

  // The constructor defaults, Electricity and Fans, are neither heating nor cooling.
  EXPECT_EQ(openstudio::ComponentType(openstudio::ComponentType::None), variable.componentType());
  EXPECT_TRUE(variable.heatingFuelTypes().empty());
  EXPECT_TRUE(variable.coolingFuelTypes().empty());

  EXPECT_TRUE(variable.setEndUseCategory("Heating"));
  EXPECT_TRUE(variable.setResourceType("NaturalGas"));
  EXPECT_EQ(openstudio::ComponentType(openstudio::ComponentType::Heating), variable.componentType());
  ASSERT_EQ(1u, variable.heatingFuelTypes().size());
  EXPECT_EQ(openstudio::FuelType(openstudio::FuelType::Gas), variable.heatingFuelTypes().front());
  ASSERT_EQ(1u, variable.appGHeatingFuelTypes().size());
  EXPECT_EQ(openstudio::AppGFuelType(openstudio::AppGFuelType::Fuel), variable.appGHeatingFuelTypes().front());
  EXPECT_TRUE(variable.coolingFuelTypes().empty());

  EXPECT_TRUE(variable.setEndUseCategory("Cooling"));
  EXPECT_TRUE(variable.setResourceType("Electricity"));
  EXPECT_EQ(openstudio::ComponentType(openstudio::ComponentType::Cooling), variable.componentType());
  ASSERT_EQ(1u, variable.coolingFuelTypes().size());
  EXPECT_EQ(openstudio::FuelType(openstudio::FuelType::Electricity), variable.coolingFuelTypes().front());
  EXPECT_TRUE(variable.heatingFuelTypes().empty());

  // OnSiteGeneration counts as heating, and water resources have no fuel type.
  EXPECT_TRUE(variable.setEndUseCategory("OnSiteGeneration"));
  EXPECT_EQ(openstudio::ComponentType(openstudio::ComponentType::Heating), variable.componentType());
  EXPECT_TRUE(variable.setResourceType("WaterUse"));
  EXPECT_TRUE(variable.heatingFuelTypes().empty());
}
