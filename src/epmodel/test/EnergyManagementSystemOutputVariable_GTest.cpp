/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include <gtest/gtest.h>

#include "EPModelFixture.hpp"
#include "../ModelObject/EnergyManagementSystemOutputVariable.hpp"
#include "../ModelObject/EnergyManagementSystemOutputVariable_Impl.hpp"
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

using namespace openstudio::epmodel;

TEST_F(EPModelFixture, EnergyManagementSystemOutputVariable_DefaultConstructor) {
  Model model;
  EnergyManagementSystemOutputVariable emsOutputVariable(model, "glob_var");

  EXPECT_EQ(EnergyManagementSystemOutputVariable::iddObjectType(), emsOutputVariable.iddObject().type());
  EXPECT_EQ("glob_var", emsOutputVariable.emsVariableName());
  EXPECT_EQ("Averaged", emsOutputVariable.typeOfDataInVariable());
  EXPECT_EQ("ZoneTimestep", emsOutputVariable.updateFrequency());
  EXPECT_TRUE(emsOutputVariable.units().empty());
}

TEST_F(EPModelFixture, EnergyManagementSystemOutputVariable_ScalarAccessors_RoundTrip) {
  Model model;
  EnergyManagementSystemOutputVariable emsOutputVariable(model, "glob_var");

  EXPECT_FALSE(EnergyManagementSystemOutputVariable::typeOfDataInVariableValues().empty());
  EXPECT_FALSE(EnergyManagementSystemOutputVariable::updateFrequencyValues().empty());

  EXPECT_TRUE(emsOutputVariable.setEMSVariableName("another_var"));
  EXPECT_EQ("another_var", emsOutputVariable.emsVariableName());

  EXPECT_TRUE(emsOutputVariable.setTypeOfDataInVariable("Summed"));
  EXPECT_EQ("Summed", emsOutputVariable.typeOfDataInVariable());

  EXPECT_TRUE(emsOutputVariable.setUpdateFrequency("SystemTimestep"));
  EXPECT_EQ("SystemTimestep", emsOutputVariable.updateFrequency());

  EXPECT_TRUE(emsOutputVariable.setUnits("W"));
  EXPECT_EQ("W", emsOutputVariable.units());

  emsOutputVariable.resetUnits();
  EXPECT_TRUE(emsOutputVariable.units().empty());
}

TEST_F(EPModelFixture, EnergyManagementSystemOutputVariable_EMSVariableObject) {
  Model model;
  EnergyManagementSystemSensor sensor(model, "Site Outdoor Air Drybulb Temperature");
  ASSERT_TRUE(sensor.setName("OATdb_Sensor"));
  EnergyManagementSystemGlobalVariable globalVariable(model, "glob_var");

  // The constructor that takes an EMS object writes its Erl name.
  EnergyManagementSystemOutputVariable variable(model, sensor);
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
  EXPECT_THROW(EnergyManagementSystemOutputVariable(model, otherSensor), std::runtime_error);
  EXPECT_EQ(1u, model.getConcreteModelObjects<EnergyManagementSystemOutputVariable>().size());
}

TEST_F(EPModelFixture, EnergyManagementSystemOutputVariable_EMSProgramOrSubroutine) {
  Model model;
  EnergyManagementSystemProgram program(model);
  ASSERT_TRUE(program.setName("my_program"));
  EnergyManagementSystemSubroutine subroutine(model);
  ASSERT_TRUE(subroutine.setName("my_subroutine"));

  EnergyManagementSystemOutputVariable variable(model, "local_var");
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
