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
#include "../Schedule/ScheduleConstant.hpp"

#include <utilities/idd/ElectricLoadCenter_Distribution_FieldEnums.hxx>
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
  EXPECT_TRUE(microTurbine.setReferenceElectricalPowerOutput(65000.0));
  ASSERT_TRUE(microTurbine.ratedElectricPowerOutput());
  EXPECT_DOUBLE_EQ(65000.0, microTurbine.ratedElectricPowerOutput().get());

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

  // The rated power fields are required with no default, so a new generator has none
  GeneratorMicroTurbine microTurbine(model);
  EXPECT_FALSE(microTurbine.ratedElectricPowerOutput());
  GeneratorPVWatts pvWatts(model);
  EXPECT_FALSE(pvWatts.ratedElectricPowerOutput());
  GeneratorWindTurbine windTurbine(model);
  EXPECT_FALSE(windTurbine.ratedElectricPowerOutput());

  // A power module with a blank nominal electrical power
  GeneratorFuelCell fuelCell(model);
  GeneratorFuelCellPowerModule powerModule(model);
  ASSERT_TRUE(fuelCell.setPointer(openstudio::Generator_FuelCellFields::PowerModuleName, powerModule.handle()));
  EXPECT_FALSE(fuelCell.ratedElectricPowerOutput());
}

TEST_F(EPModelFixture, Generator_AvailabilitySchedule) {
  Model model;

  // Only Generator:WindTurbine has an availability field; GeneratorWindTurbine has no public setter yet
  GeneratorWindTurbine windTurbine(model);
  EXPECT_FALSE(windTurbine.availabilitySchedule());
  ScheduleConstant schedule(model);
  ASSERT_TRUE(windTurbine.setPointer(openstudio::Generator_WindTurbineFields::AvailabilityScheduleName, schedule.handle()));
  ASSERT_TRUE(windTurbine.availabilitySchedule());
  EXPECT_EQ(schedule, windTurbine.availabilitySchedule().get());

  GeneratorMicroTurbine microTurbine(model);
  EXPECT_FALSE(microTurbine.availabilitySchedule());
}

TEST_F(EPModelFixture, Generator_ElectricLoadCenterDistribution) {
  Model model;
  GeneratorMicroTurbine generator(model);
  EXPECT_FALSE(generator.electricLoadCenterDistribution());

  // ElectricLoadCenterDistribution has no public generator API yet, so build the generator list directly
  auto list = model.addObject(openstudio::IdfObject(openstudio::IddObjectType::ElectricLoadCenter_Generators));
  ASSERT_TRUE(list);
  auto group = list->pushExtensibleGroup().cast<openstudio::WorkspaceExtensibleGroup>();
  ASSERT_TRUE(group.setPointer(0, generator.handle()));
  EXPECT_FALSE(generator.electricLoadCenterDistribution());

  ElectricLoadCenterDistribution elcd(model);
  ASSERT_TRUE(elcd.setPointer(openstudio::ElectricLoadCenter_DistributionFields::GeneratorListName, list->handle()));
  ASSERT_TRUE(generator.electricLoadCenterDistribution());
  EXPECT_EQ(elcd, generator.electricLoadCenterDistribution().get());

  // Like OpenStudio Model, a list shared by two load centers is ambiguous
  ElectricLoadCenterDistribution other(model);
  ASSERT_TRUE(other.setPointer(openstudio::ElectricLoadCenter_DistributionFields::GeneratorListName, list->handle()));
  EXPECT_FALSE(generator.electricLoadCenterDistribution());
}
