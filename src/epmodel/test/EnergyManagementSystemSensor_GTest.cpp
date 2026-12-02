/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include <gtest/gtest.h>

#include "EPModelFixture.hpp"
#include "../ModelObject/EnergyManagementSystemSensor_Impl.hpp"
#include "../ModelObject/EnergyManagementSystemSensor.hpp"
#include "../ModelObject/OutputVariable.hpp"
#include "../scaffolds/OutputMeter.hpp"

#include <utilities/idf/IdfFile.hpp>

using namespace openstudio::epmodel;

TEST_F(EPModelFixture, EnergyManagementSystemSensor_DefaultConstructor) {
  Model model;
  EnergyManagementSystemSensor sensor(model);
  EXPECT_EQ(EnergyManagementSystemSensor::iddObjectType(), sensor.iddObject().type());
}

TEST_F(EPModelFixture, EnergyManagementSystemSensor_ScalarAccessors_RoundTrip) {
  Model model;
  EnergyManagementSystemSensor sensor(model);

  EXPECT_EQ("", sensor.keyName());
  EXPECT_TRUE(sensor.setKeyName("My Coil"));
  EXPECT_EQ("My Coil", sensor.keyName());
  sensor.resetKeyName();
  EXPECT_EQ("", sensor.keyName());

  EXPECT_TRUE(sensor.setOutputVariableOrMeterName("Cooling Coil Electric Energy"));
  EXPECT_EQ("Cooling Coil Electric Energy", sensor.outputVariableOrMeterName());
}

TEST_F(EPModelFixture, EnergyManagementSystemSensor_OutputVariableOrMeterNameConstructor) {
  Model model;
  EnergyManagementSystemSensor sensor(model, "Site Outdoor Air Drybulb Temperature");
  EXPECT_EQ("Site Outdoor Air Drybulb Temperature", sensor.outputVariableOrMeterName());
  EXPECT_EQ("", sensor.keyName());

  EXPECT_TRUE(sensor.setKeyName("Environment"));
  Model reloaded(model.toIdfFile());
  const auto sensors = reloaded.getConcreteModelObjects<EnergyManagementSystemSensor>();
  ASSERT_EQ(1u, sensors.size());
  EXPECT_EQ("Site Outdoor Air Drybulb Temperature", sensors.front().outputVariableOrMeterName());
  EXPECT_EQ("Environment", sensors.front().keyName());
}

TEST_F(EPModelFixture, EnergyManagementSystemSensor_OutputVariableAndMeter) {
  Model model;

  OutputVariable siteDrybulb("Site Outdoor Air Drybulb Temperature", model);
  EnergyManagementSystemSensor sensor(model, siteDrybulb);
  EXPECT_EQ("Site Outdoor Air Drybulb Temperature", sensor.outputVariableOrMeterName());
  // A defaulted key value does not narrow the sensor.
  EXPECT_EQ("", sensor.keyName());

  OutputVariable zoneTemperature("Zone Mean Air Temperature", model);
  ASSERT_TRUE(zoneTemperature.setKeyValue("Zone 1"));
  EnergyManagementSystemSensor keyedSensor(model, zoneTemperature);
  EXPECT_EQ("Zone Mean Air Temperature", keyedSensor.outputVariableOrMeterName());
  EXPECT_EQ("Zone 1", keyedSensor.keyName());

  // setOutputVariable changes only the variable name, as in OpenStudio Model.
  EXPECT_TRUE(keyedSensor.setOutputVariable(siteDrybulb));
  EXPECT_EQ("Site Outdoor Air Drybulb Temperature", keyedSensor.outputVariableOrMeterName());
  EXPECT_EQ("Zone 1", keyedSensor.keyName());

  OutputMeter meter(model);
  ASSERT_TRUE(meter.setKeyName("Electricity:Facility"));
  EnergyManagementSystemSensor meterSensor(model, meter);
  EXPECT_EQ("Electricity:Facility", meterSensor.outputVariableOrMeterName());
  EXPECT_TRUE(sensor.setOutputMeter(meter));
  EXPECT_EQ("Electricity:Facility", sensor.outputVariableOrMeterName());

  Model otherModel;
  OutputVariable otherVariable("Site Outdoor Air Wetbulb Temperature", otherModel);
  EXPECT_FALSE(sensor.setOutputVariable(otherVariable));
  EXPECT_EQ("Electricity:Facility", sensor.outputVariableOrMeterName());
}
