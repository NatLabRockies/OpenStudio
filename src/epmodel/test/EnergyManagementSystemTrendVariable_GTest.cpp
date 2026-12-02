/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include <gtest/gtest.h>

#include "EPModelFixture.hpp"
#include "../ModelObject/EnergyManagementSystemTrendVariable_Impl.hpp"
#include "../ModelObject/EnergyManagementSystemTrendVariable.hpp"
#include "../ModelObject/EnergyManagementSystemActuator.hpp"
#include "../ModelObject/EnergyManagementSystemConstructionIndexVariable.hpp"
#include "../ModelObject/EnergyManagementSystemCurveOrTableIndexVariable.hpp"
#include "../ModelObject/EnergyManagementSystemGlobalVariable.hpp"
#include "../ModelObject/EnergyManagementSystemInternalVariable.hpp"
#include "../ModelObject/EnergyManagementSystemProgram.hpp"
#include "../ModelObject/EnergyManagementSystemSensor.hpp"
#include "../ModelObject/EnergyManagementSystemSubroutine.hpp"

#include <stdexcept>

using namespace openstudio::epmodel;

TEST_F(EPModelFixture, EnergyManagementSystemTrendVariable_DefaultConstructor) {
  Model model;
  EnergyManagementSystemTrendVariable emsTrendVariable(model, "glob_var");

  EXPECT_EQ(EnergyManagementSystemTrendVariable::iddObjectType(), emsTrendVariable.iddObject().type());
  EXPECT_EQ("glob_var", emsTrendVariable.emsVariableName());
  EXPECT_EQ(1, emsTrendVariable.numberOfTimestepsToBeLogged());
}

TEST_F(EPModelFixture, EnergyManagementSystemTrendVariable_ScalarAccessors_RoundTrip) {
  Model model;
  EnergyManagementSystemTrendVariable emsTrendVariable(model, "glob_var");

  EXPECT_TRUE(emsTrendVariable.setEMSVariableName("glob_var_2"));
  EXPECT_EQ("glob_var_2", emsTrendVariable.emsVariableName());

  EXPECT_TRUE(emsTrendVariable.setNumberOfTimestepsToBeLogged(2));
  EXPECT_EQ(2, emsTrendVariable.numberOfTimestepsToBeLogged());
}

TEST_F(EPModelFixture, EnergyManagementSystemTrendVariable_EMSVariableObject) {
  Model model;
  EnergyManagementSystemSensor sensor(model, "Site Outdoor Air Drybulb Temperature");
  ASSERT_TRUE(sensor.setName("OATdb_Sensor"));
  EnergyManagementSystemGlobalVariable globalVariable(model, "glob_var");

  // The constructor that takes an EMS object writes its Erl name.
  EnergyManagementSystemTrendVariable variable(model, sensor);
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
  EXPECT_THROW(EnergyManagementSystemTrendVariable(model, otherSensor), std::runtime_error);
  EXPECT_EQ(1u, model.getConcreteModelObjects<EnergyManagementSystemTrendVariable>().size());
}
