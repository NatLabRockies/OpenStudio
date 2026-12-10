/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include <gtest/gtest.h>

#include "EPModelFixture.hpp"
#include "../Generator/Generator.hpp"
#include "../Generator/Generator_Impl.hpp"
#include "../Generator/GeneratorFuelCell.hpp"
#include "../Generator/GeneratorMicroTurbine.hpp"
#include "../Generator/GeneratorPVWatts.hpp"
#include "../Generator/GeneratorPhotovoltaic.hpp"
#include "../Generator/GeneratorWindTurbine.hpp"
#include "../ModelObject/GeneratorFuelCellPowerModule.hpp"
#include "../ParentObject/ElectricLoadCenterDistribution.hpp"
#include "../ParentObject/ElectricLoadCenterDistribution_Impl.hpp"
#include "../ResourceObject/ScheduleTypeLimits.hpp"
#include "../Schedule/ScheduleConstant.hpp"
#include "../Schedule/Schedule.hpp"

#include <utilities/idd/ElectricLoadCenter_Distribution_FieldEnums.hxx>
#include <utilities/idd/ElectricLoadCenter_Generators_FieldEnums.hxx>
#include <utilities/idd/Generator_FuelCell_FieldEnums.hxx>
#include <utilities/idd/Generator_WindTurbine_FieldEnums.hxx>
#include <utilities/idd/IddEnums.hxx>
#include <utilities/idf/IdfObject.hpp>
#include <utilities/idf/WorkspaceExtensibleGroup.hpp>

using namespace openstudio::epmodel;

TEST_F(EPModelFixture, Generator_ConcreteGeneratorsCastToGenerator) {
  Model model;
  GeneratorFuelCell fuelCell(model);
  GeneratorMicroTurbine microTurbine(model);
  GeneratorPVWatts pvWatts(model);
  GeneratorPhotovoltaic photovoltaic(model);
  GeneratorWindTurbine windTurbine(model);

  EXPECT_EQ(5u, model.getModelObjects<Generator>().size());

  auto generator = microTurbine.optionalCast<Generator>();
  ASSERT_TRUE(generator);
  EXPECT_EQ("Generator:MicroTurbine", generator->generatorObjectType());
  EXPECT_EQ("Generator:FuelCell", fuelCell.generatorObjectType());
  EXPECT_EQ("Generator:PVWatts", pvWatts.generatorObjectType());
  EXPECT_EQ("Generator:Photovoltaic", photovoltaic.generatorObjectType());
  EXPECT_EQ("Generator:WindTurbine", windTurbine.generatorObjectType());
}

TEST_F(EPModelFixture, Generator_RatedElectricPowerOutput) {
  Model model;

  GeneratorMicroTurbine microTurbine(model);
  EXPECT_TRUE(microTurbine.setReferenceElectricalPowerOutput(50000.0));
  ASSERT_TRUE(microTurbine.ratedElectricPowerOutput());
  EXPECT_DOUBLE_EQ(50000.0, microTurbine.ratedElectricPowerOutput().get());

  GeneratorPVWatts pvWatts(model);
  EXPECT_TRUE(pvWatts.setDCSystemCapacity(5000.0));
  ASSERT_TRUE(pvWatts.ratedElectricPowerOutput());
  EXPECT_DOUBLE_EQ(5000.0, pvWatts.ratedElectricPowerOutput().get());

  GeneratorWindTurbine windTurbine(model);
  EXPECT_TRUE(windTurbine.setRatedPower(10000.0));
  ASSERT_TRUE(windTurbine.ratedElectricPowerOutput());
  EXPECT_DOUBLE_EQ(10000.0, windTurbine.ratedElectricPowerOutput().get());

  // Generator:Photovoltaic has no rated power field
  GeneratorPhotovoltaic photovoltaic(model);
  EXPECT_FALSE(photovoltaic.ratedElectricPowerOutput());

  // The fuel cell reports its power module's nominal electrical power; GeneratorFuelCell has no public power module setter
  GeneratorFuelCell fuelCell(model);
  EXPECT_FALSE(fuelCell.ratedElectricPowerOutput());
  GeneratorFuelCellPowerModule powerModule(model);
  EXPECT_TRUE(powerModule.setNominalElectricalPower(3000.0));
  ASSERT_TRUE(fuelCell.setPointer(openstudio::Generator_FuelCellFields::PowerModuleName, powerModule.handle()));
  ASSERT_TRUE(fuelCell.ratedElectricPowerOutput());
  EXPECT_DOUBLE_EQ(3000.0, fuelCell.ratedElectricPowerOutput().get());

  EXPECT_FALSE(microTurbine.ratedThermaltoElectricalPowerRatio());
  EXPECT_FALSE(fuelCell.ratedThermaltoElectricalPowerRatio());
}

TEST_F(EPModelFixture, Generator_RatedElectricPowerOutputBlank) {
  Model model;

  // The rated power fields are required with no default, so a new generator has none unless its constructor
  // sets Model's value: 65000 W for the micro turbine and 55000 W for the wind turbine.
  GeneratorMicroTurbine microTurbine(model);
  ASSERT_TRUE(microTurbine.ratedElectricPowerOutput());
  EXPECT_DOUBLE_EQ(65000.0, microTurbine.ratedElectricPowerOutput().get());
  GeneratorPVWatts pvWatts(model);
  EXPECT_FALSE(pvWatts.ratedElectricPowerOutput());
  GeneratorWindTurbine windTurbine(model);
  ASSERT_TRUE(windTurbine.ratedElectricPowerOutput());
  EXPECT_DOUBLE_EQ(55000.0, windTurbine.ratedElectricPowerOutput().get());

  // A power module with a blank nominal electrical power
  GeneratorFuelCell fuelCell(model);
  GeneratorFuelCellPowerModule powerModule(model);
  ASSERT_TRUE(fuelCell.setPointer(openstudio::Generator_FuelCellFields::PowerModuleName, powerModule.handle()));
  EXPECT_FALSE(fuelCell.ratedElectricPowerOutput());
}

TEST_F(EPModelFixture, Generator_AvailabilitySchedule) {
  Model model;

  // Only Generator:WindTurbine has an availability field. Like Model, the constructor sets the always-on schedule.
  GeneratorWindTurbine windTurbine(model);
  ASSERT_TRUE(windTurbine.availabilitySchedule());
  EXPECT_EQ(model.alwaysOnDiscreteSchedule(), windTurbine.availabilitySchedule().get());
  ScheduleConstant schedule(model);
  ASSERT_TRUE(windTurbine.setAvailabilitySchedule(schedule));
  ASSERT_TRUE(windTurbine.availabilitySchedule());
  EXPECT_EQ(schedule, windTurbine.availabilitySchedule().get());

  // Like Model, the schedule must be an availability schedule
  ScheduleConstant temperature(model);
  ScheduleTypeLimits temperatureLimits(model);
  ASSERT_TRUE(temperatureLimits.setUnitType("Temperature"));
  ASSERT_TRUE(temperature.setScheduleTypeLimits(temperatureLimits));
  EXPECT_FALSE(windTurbine.setAvailabilitySchedule(temperature));
  EXPECT_EQ(schedule, windTurbine.availabilitySchedule().get());

  GeneratorMicroTurbine microTurbine(model);
  EXPECT_FALSE(microTurbine.availabilitySchedule());
}

TEST_F(EPModelFixture, Generator_ElectricLoadCenterDistribution) {
  Model model;
  GeneratorMicroTurbine generator(model);
  EXPECT_FALSE(generator.electricLoadCenterDistribution());

  ElectricLoadCenterDistribution elcd(model);
  ASSERT_TRUE(elcd.addGenerator(generator));
  ASSERT_TRUE(generator.electricLoadCenterDistribution());
  EXPECT_EQ(elcd, generator.electricLoadCenterDistribution().get());

  // Like OpenStudio Model, a list shared by two load centers is ambiguous. addGenerator never shares a list, so build
  // that state directly.
  auto list = elcd.getTarget(openstudio::ElectricLoadCenter_DistributionFields::GeneratorListName);
  ASSERT_TRUE(list);
  ElectricLoadCenterDistribution other(model);
  ASSERT_TRUE(other.setPointer(openstudio::ElectricLoadCenter_DistributionFields::GeneratorListName, list->handle()));
  EXPECT_FALSE(generator.electricLoadCenterDistribution());

  // Removing the generator still takes it off the shared list, which goes with its last generator
  EXPECT_FALSE(generator.remove().empty());
  EXPECT_TRUE(model.getObjectsByType(openstudio::IddObjectType::ElectricLoadCenter_Generators).empty());
  EXPECT_TRUE(elcd.generators().empty());
  EXPECT_TRUE(other.generators().empty());
}

TEST_F(EPModelFixture, Generator_RemoveTakesItOffItsLoadCenter) {
  Model model;
  ElectricLoadCenterDistribution elcd(model);
  GeneratorMicroTurbine microTurbine(model);
  GeneratorPVWatts pvWatts(model, 5000.0);
  ASSERT_TRUE(elcd.addGenerator(microTurbine));
  ASSERT_TRUE(elcd.addGenerator(pvWatts));

  // The list does not keep a row with a blank generator name
  EXPECT_FALSE(microTurbine.remove().empty());
  ASSERT_EQ(1u, elcd.generators().size());
  EXPECT_EQ(pvWatts, elcd.generators()[0]);
  auto list = elcd.getTarget(openstudio::ElectricLoadCenter_DistributionFields::GeneratorListName);
  ASSERT_TRUE(list);
  EXPECT_EQ(1u, list->extensibleGroups().size());

  // EnergyPlus requires a generator in the list, so the list goes with the last one
  EXPECT_FALSE(pvWatts.remove().empty());
  EXPECT_TRUE(elcd.generators().empty());
  EXPECT_FALSE(elcd.getTarget(openstudio::ElectricLoadCenter_DistributionFields::GeneratorListName));
  EXPECT_TRUE(model.getObjectsByType(openstudio::IddObjectType::ElectricLoadCenter_Generators).empty());
}

TEST_F(EPModelFixture, Generator_RatedPowerSettersUpdateLoadCenterRows) {
  Model model;
  ElectricLoadCenterDistribution elcd(model);

  GeneratorPVWatts pvWatts(model, 5000.0);
  GeneratorMicroTurbine microTurbine(model);
  ASSERT_TRUE(microTurbine.setReferenceElectricalPowerOutput(65000.0));
  GeneratorWindTurbine windTurbine(model);
  ASSERT_TRUE(windTurbine.setRatedPower(10000.0));
  GeneratorFuelCell fuelCell(model);
  GeneratorFuelCellPowerModule powerModule(model);
  ASSERT_TRUE(powerModule.setNominalElectricalPower(3000.0));
  ASSERT_TRUE(fuelCell.setPointer(openstudio::Generator_FuelCellFields::PowerModuleName, powerModule.handle()));

  ASSERT_TRUE(elcd.addGenerator(pvWatts));
  ASSERT_TRUE(elcd.addGenerator(microTurbine));
  ASSERT_TRUE(elcd.addGenerator(windTurbine));
  ASSERT_TRUE(elcd.addGenerator(fuelCell));

  // EnergyPlus reads the rated power from the list rows, so they follow the generators
  EXPECT_TRUE(pvWatts.setDCSystemCapacity(8000.0));
  EXPECT_TRUE(microTurbine.setReferenceElectricalPowerOutput(30000.0));
  EXPECT_TRUE(windTurbine.setRatedPower(12000.0));
  EXPECT_TRUE(powerModule.setNominalElectricalPower(4000.0));
  ScheduleConstant availability(model);
  EXPECT_TRUE(windTurbine.setAvailabilitySchedule(availability));

  auto list = elcd.getTarget(openstudio::ElectricLoadCenter_DistributionFields::GeneratorListName);
  ASSERT_TRUE(list);
  auto rowPower = [&list](unsigned row) {
    return list->extensibleGroups()[row].getDouble(openstudio::ElectricLoadCenter_GeneratorsExtensibleFields::GeneratorRatedElectricPowerOutput);
  };
  ASSERT_EQ(4u, list->extensibleGroups().size());
  ASSERT_TRUE(rowPower(0));
  EXPECT_DOUBLE_EQ(8000.0, rowPower(0).get());
  ASSERT_TRUE(rowPower(1));
  EXPECT_DOUBLE_EQ(30000.0, rowPower(1).get());
  ASSERT_TRUE(rowPower(2));
  EXPECT_DOUBLE_EQ(12000.0, rowPower(2).get());
  auto rowSchedule = list->extensibleGroups()[2].cast<openstudio::WorkspaceExtensibleGroup>().getTarget(
    openstudio::ElectricLoadCenter_GeneratorsExtensibleFields::GeneratorAvailabilityScheduleName);
  ASSERT_TRUE(rowSchedule);
  // The row target is a WorkspaceObject, so compare handles
  EXPECT_EQ(availability.handle(), rowSchedule->handle());
  ASSERT_TRUE(rowPower(3));
  EXPECT_DOUBLE_EQ(4000.0, rowPower(3).get());

  powerModule.resetNominalElectricalPower();
  ASSERT_TRUE(rowPower(3));
  EXPECT_DOUBLE_EQ(fuelCell.ratedElectricPowerOutput().get(), rowPower(3).get());

  // A generator on no load center can still change
  elcd.resetGenerators();
  EXPECT_TRUE(pvWatts.setDCSystemCapacity(9000.0));
  EXPECT_DOUBLE_EQ(9000.0, pvWatts.dcSystemCapacity());
}
