/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include <gtest/gtest.h>

#include "EPModelFixture.hpp"
#include "../ParentObject/ElectricLoadCenterDistribution.hpp"
#include "../ParentObject/ElectricLoadCenterDistribution_Impl.hpp"
#include "../ParentObject/ElectricLoadCenterStorageConverter.hpp"
#include "../ElectricalStorage/ElectricLoadCenterStorageLiIonNMCBattery.hpp"
#include "../ElectricalStorage/ElectricLoadCenterStorageSimple.hpp"
#include "../ElectricalStorage/ElectricLoadCenterStorageSimple_Impl.hpp"
#include "../Generator/Generator.hpp"
#include "../Generator/Generator_Impl.hpp"
#include "../Generator/GeneratorMicroTurbine.hpp"
#include "../Generator/GeneratorPVWatts.hpp"
#include "../Generator/GeneratorPVWatts_Impl.hpp"
#include "../Generator/GeneratorWindTurbine.hpp"
#include "../Inverter/ElectricLoadCenterInverterPVWatts.hpp"
#include "../Inverter/ElectricLoadCenterInverterPVWatts_Impl.hpp"
#include "../Inverter/ElectricLoadCenterInverterSimple.hpp"
#include "../ResourceObject/ScheduleTypeLimits.hpp"
#include "../Schedule/ScheduleConstant.hpp"
#include "../Schedule/Schedule.hpp"
#include "../Inverter/Inverter.hpp"
#include "../ElectricalStorage/ElectricalStorage.hpp"

#include <utilities/core/Path.hpp>
#include <utilities/idd/ElectricLoadCenter_Distribution_FieldEnums.hxx>
#include <utilities/idd/ElectricLoadCenter_Generators_FieldEnums.hxx>
#include <utilities/idd/IddEnums.hxx>
#include <utilities/idf/IdfExtensibleGroup.hpp>
#include <utilities/idf/WorkspaceExtensibleGroup.hpp>

using namespace openstudio::epmodel;

TEST_F(EPModelFixture, ElectricLoadCenterDistribution_DefaultConstructor) {
  Model model;
  ElectricLoadCenterDistribution elcd(model);
  EXPECT_EQ(ElectricLoadCenterDistribution::iddObjectType(), elcd.iddObject().type());

  // The blank scheme without an EnergyPlus IDD default reports Model's IDD default
  EXPECT_TRUE(elcd.isGeneratorOperationSchemeTypeDefaulted());
  EXPECT_EQ("Baseload", elcd.generatorOperationSchemeType());
}

TEST_F(EPModelFixture, ElectricLoadCenterDistribution_ScalarAccessors_RoundTrip) {
  Model model;
  ElectricLoadCenterDistribution elcd(model);

  const auto generatorOperationSchemeValues = ElectricLoadCenterDistribution::generatorOperationSchemeTypeValues();
  ASSERT_FALSE(generatorOperationSchemeValues.empty());
  ASSERT_TRUE(elcd.setGeneratorOperationSchemeType(generatorOperationSchemeValues.front()));
  EXPECT_EQ(generatorOperationSchemeValues.front(), elcd.generatorOperationSchemeType());

  const auto electricalBussTypeValues = ElectricLoadCenterDistribution::electricalBussTypeValues();
  ASSERT_FALSE(electricalBussTypeValues.empty());
  ASSERT_TRUE(elcd.setElectricalBussType(electricalBussTypeValues.front()));
  EXPECT_EQ(electricalBussTypeValues.front(), elcd.electricalBussType());

  const auto storageOperationSchemeValues = ElectricLoadCenterDistribution::storageOperationSchemeValues();
  ASSERT_FALSE(storageOperationSchemeValues.empty());
  ASSERT_TRUE(elcd.setStorageOperationScheme(storageOperationSchemeValues.front()));
  EXPECT_EQ(storageOperationSchemeValues.front(), elcd.storageOperationScheme());

  EXPECT_TRUE(elcd.setDemandLimitSchemePurchasedElectricDemandLimit(5400.0));
  ASSERT_TRUE(elcd.demandLimitSchemePurchasedElectricDemandLimit());
  EXPECT_DOUBLE_EQ(5400.0, *elcd.demandLimitSchemePurchasedElectricDemandLimit());

  EXPECT_TRUE(elcd.setTrackMeterSchemeMeterName("Electricity:Facility"));
  ASSERT_TRUE(elcd.trackMeterSchemeMeterName());
  EXPECT_EQ("Electricity:Facility", *elcd.trackMeterSchemeMeterName());

  EXPECT_TRUE(elcd.setStorageControlTrackMeterName("ElectricityPurchased:Facility"));
  ASSERT_TRUE(elcd.storageControlTrackMeterName());
  EXPECT_EQ("ElectricityPurchased:Facility", *elcd.storageControlTrackMeterName());

  ASSERT_TRUE(elcd.setMaximumStorageStateofChargeFraction(0.95));
  EXPECT_FALSE(elcd.isMaximumStorageStateofChargeFractionDefaulted());
  EXPECT_DOUBLE_EQ(0.95, elcd.maximumStorageStateofChargeFraction());

  ASSERT_TRUE(elcd.setMinimumStorageStateofChargeFraction(0.20));
  EXPECT_FALSE(elcd.isMinimumStorageStateofChargeFractionDefaulted());
  EXPECT_DOUBLE_EQ(0.20, elcd.minimumStorageStateofChargeFraction());

  EXPECT_TRUE(elcd.setDesignStorageControlChargePower(10000.0));
  ASSERT_TRUE(elcd.designStorageControlChargePower());
  EXPECT_DOUBLE_EQ(10000.0, *elcd.designStorageControlChargePower());

  EXPECT_TRUE(elcd.setDesignStorageControlDischargePower(15000.0));
  ASSERT_TRUE(elcd.designStorageControlDischargePower());
  EXPECT_DOUBLE_EQ(15000.0, *elcd.designStorageControlDischargePower());

  EXPECT_TRUE(elcd.setStorageControlUtilityDemandTarget(18000.0));
  ASSERT_TRUE(elcd.storageControlUtilityDemandTarget());
  EXPECT_DOUBLE_EQ(18000.0, *elcd.storageControlUtilityDemandTarget());

  elcd.resetGeneratorOperationSchemeType();
  EXPECT_TRUE(elcd.isGeneratorOperationSchemeTypeDefaulted());

  elcd.resetElectricalBussType();
  EXPECT_TRUE(elcd.isElectricalBussTypeDefaulted());

  elcd.resetStorageOperationScheme();
  EXPECT_TRUE(elcd.isStorageOperationSchemeDefaulted());

  elcd.resetDemandLimitSchemePurchasedElectricDemandLimit();
  EXPECT_FALSE(elcd.demandLimitSchemePurchasedElectricDemandLimit());

  elcd.resetTrackMeterSchemeMeterName();
  EXPECT_FALSE(elcd.trackMeterSchemeMeterName());

  elcd.resetStorageControlTrackMeterName();
  EXPECT_FALSE(elcd.storageControlTrackMeterName());

  elcd.resetMaximumStorageStateofChargeFraction();
  EXPECT_TRUE(elcd.isMaximumStorageStateofChargeFractionDefaulted());

  elcd.resetMinimumStorageStateofChargeFraction();
  EXPECT_TRUE(elcd.isMinimumStorageStateofChargeFractionDefaulted());

  elcd.resetDesignStorageControlChargePower();
  EXPECT_FALSE(elcd.designStorageControlChargePower());

  elcd.resetDesignStorageControlDischargePower();
  EXPECT_FALSE(elcd.designStorageControlDischargePower());

  elcd.resetStorageControlUtilityDemandTarget();
  EXPECT_FALSE(elcd.storageControlUtilityDemandTarget());
}

TEST_F(EPModelFixture, ElectricLoadCenterDistribution_Generators) {
  Model model;
  ElectricLoadCenterDistribution elcd(model);
  elcd.setName("Load Center");
  EXPECT_TRUE(elcd.generators().empty());
  EXPECT_TRUE(elcd.isGeneratorOperationSchemeTypeDefaulted());

  GeneratorMicroTurbine microTurbine(model);
  ASSERT_TRUE(microTurbine.setReferenceElectricalPowerOutput(65000.0));
  GeneratorPVWatts pvWatts(model, 5000.0);

  EXPECT_TRUE(elcd.addGenerator(microTurbine));
  EXPECT_TRUE(elcd.addGenerator(pvWatts));
  ASSERT_EQ(2u, elcd.generators().size());
  EXPECT_EQ(microTurbine, elcd.generators()[0]);
  EXPECT_EQ(pvWatts, elcd.generators()[1]);
  ASSERT_TRUE(microTurbine.electricLoadCenterDistribution());
  EXPECT_EQ(elcd, microTurbine.electricLoadCenterDistribution().get());

  // Like the Model ForwardTranslator, the load center gets a named list with one row per generator. A new list
  // gets no empty first row: each generator pushes its own. No wrapper exposes the list, so these checks
  // read the persisted rows.
  auto list = elcd.getTarget(openstudio::ElectricLoadCenter_DistributionFields::GeneratorListName);
  ASSERT_TRUE(list);
  EXPECT_EQ(openstudio::IddObjectType(openstudio::IddObjectType::ElectricLoadCenter_Generators), list->iddObject().type());
  EXPECT_EQ("Load Center Generators", list->nameString());
  const auto groups = list->extensibleGroups();
  ASSERT_EQ(2u, groups.size());
  EXPECT_EQ("Generator:MicroTurbine", groups[0].getString(openstudio::ElectricLoadCenter_GeneratorsExtensibleFields::GeneratorObjectType).get());
  EXPECT_DOUBLE_EQ(65000.0, groups[0].getDouble(openstudio::ElectricLoadCenter_GeneratorsExtensibleFields::GeneratorRatedElectricPowerOutput).get());
  EXPECT_EQ("Generator:PVWatts", groups[1].getString(openstudio::ElectricLoadCenter_GeneratorsExtensibleFields::GeneratorObjectType).get());
  EXPECT_DOUBLE_EQ(5000.0, groups[1].getDouble(openstudio::ElectricLoadCenter_GeneratorsExtensibleFields::GeneratorRatedElectricPowerOutput).get());
  EXPECT_TRUE(groups[1].isEmpty(openstudio::ElectricLoadCenter_GeneratorsExtensibleFields::GeneratorAvailabilityScheduleName));

  // Like Model's default, which EnergyPlus requires once there is a generator list
  EXPECT_FALSE(elcd.isGeneratorOperationSchemeTypeDefaulted());
  EXPECT_EQ("Baseload", elcd.generatorOperationSchemeType());

  // A generator cannot be added twice
  EXPECT_FALSE(elcd.addGenerator(microTurbine));
  EXPECT_EQ(2u, elcd.generators().size());

  EXPECT_TRUE(elcd.removeGenerator(microTurbine));
  ASSERT_EQ(1u, elcd.generators().size());
  EXPECT_EQ(pvWatts, elcd.generators()[0]);
  EXPECT_FALSE(elcd.removeGenerator(microTurbine));
  EXPECT_FALSE(microTurbine.electricLoadCenterDistribution());

  // EnergyPlus requires a generator in the list, so the list goes with the last one
  EXPECT_TRUE(elcd.removeGenerator(pvWatts));
  EXPECT_TRUE(elcd.generators().empty());
  EXPECT_FALSE(elcd.getTarget(openstudio::ElectricLoadCenter_DistributionFields::GeneratorListName));
  EXPECT_TRUE(model.getObjectsByType(openstudio::IddObjectType::ElectricLoadCenter_Generators).empty());

  EXPECT_TRUE(elcd.addGenerator(microTurbine));
  EXPECT_TRUE(elcd.addGenerator(pvWatts));
  elcd.resetGenerators();
  EXPECT_TRUE(elcd.generators().empty());
  EXPECT_TRUE(model.getObjectsByType(openstudio::IddObjectType::ElectricLoadCenter_Generators).empty());
  EXPECT_EQ(2u, model.getModelObjects<Generator>().size());
  EXPECT_EQ("Baseload", elcd.generatorOperationSchemeType());
}

TEST_F(EPModelFixture, ElectricLoadCenterDistribution_AddGenerator_KeepsSchemeAndCopiesAvailability) {
  Model model;
  ElectricLoadCenterDistribution elcd(model);
  ASSERT_TRUE(elcd.setGeneratorOperationSchemeType("TrackElectrical"));

  GeneratorWindTurbine windTurbine(model);
  ScheduleConstant schedule(model);
  ASSERT_TRUE(windTurbine.setAvailabilitySchedule(schedule));

  EXPECT_TRUE(elcd.addGenerator(windTurbine));
  EXPECT_EQ("TrackElectrical", elcd.generatorOperationSchemeType());
  auto list = elcd.getTarget(openstudio::ElectricLoadCenter_DistributionFields::GeneratorListName);
  ASSERT_TRUE(list);
  ASSERT_EQ(1u, list->extensibleGroups().size());
  auto target = list->extensibleGroups()[0].cast<openstudio::WorkspaceExtensibleGroup>().getTarget(
    openstudio::ElectricLoadCenter_GeneratorsExtensibleFields::GeneratorAvailabilityScheduleName);
  ASSERT_TRUE(target);
  // The row target is a WorkspaceObject, so compare handles
  EXPECT_EQ(schedule.handle(), target->handle());
}

TEST_F(EPModelFixture, ElectricLoadCenterDistribution_AddGenerator_MovesItFromAnotherLoadCenter) {
  Model model;
  ElectricLoadCenterDistribution elcd1(model);
  ElectricLoadCenterDistribution elcd2(model);
  GeneratorPVWatts pvWatts(model, 5000.0);

  EXPECT_TRUE(elcd1.addGenerator(pvWatts));
  EXPECT_TRUE(elcd2.addGenerator(pvWatts));
  EXPECT_TRUE(elcd1.generators().empty());
  EXPECT_FALSE(elcd1.getTarget(openstudio::ElectricLoadCenter_DistributionFields::GeneratorListName));
  ASSERT_EQ(1u, elcd2.generators().size());
  ASSERT_TRUE(pvWatts.electricLoadCenterDistribution());
  EXPECT_EQ(elcd2, pvWatts.electricLoadCenterDistribution().get());
}

TEST_F(EPModelFixture, ElectricLoadCenterDistribution_Inverter) {
  Model model;
  ElectricLoadCenterDistribution elcd(model);
  ElectricLoadCenterInverterPVWatts inverter(model);
  EXPECT_FALSE(elcd.inverter());
  EXPECT_TRUE(elcd.isElectricalBussTypeDefaulted());

  // Like Model's default bus type, which EnergyPlus needs to use the inverter
  EXPECT_TRUE(elcd.setInverter(inverter));
  ASSERT_TRUE(elcd.inverter());
  EXPECT_EQ(inverter, elcd.inverter().get());
  EXPECT_EQ("DirectCurrentWithInverter", elcd.electricalBussType());

  // A bus type that was given is kept
  ElectricLoadCenterDistribution storageElcd(model);
  ASSERT_TRUE(storageElcd.setElectricalBussType("DirectCurrentWithInverterDCStorage"));
  ElectricLoadCenterInverterSimple simpleInverter(model);
  EXPECT_TRUE(storageElcd.setInverter(simpleInverter));
  EXPECT_EQ("DirectCurrentWithInverterDCStorage", storageElcd.electricalBussType());

  // An inverter belongs to one load center
  EXPECT_TRUE(storageElcd.setInverter(inverter));
  EXPECT_FALSE(elcd.inverter());
  ASSERT_TRUE(inverter.electricLoadCenterDistribution());
  EXPECT_EQ(storageElcd, inverter.electricLoadCenterDistribution().get());

  storageElcd.resetInverter();
  EXPECT_FALSE(storageElcd.inverter());
  EXPECT_EQ("DirectCurrentWithInverterDCStorage", storageElcd.electricalBussType());
}

TEST_F(EPModelFixture, ElectricLoadCenterDistribution_ElectricalStorageAndConverter) {
  Model model;
  ElectricLoadCenterDistribution elcd(model);
  ElectricLoadCenterStorageLiIonNMCBattery battery(model);
  ElectricLoadCenterStorageConverter converter(model);
  EXPECT_FALSE(elcd.electricalStorage());
  EXPECT_FALSE(elcd.storageConverter());

  // Like Model, these leave the bus type and storage operation scheme alone
  EXPECT_TRUE(elcd.setElectricalStorage(battery));
  ASSERT_TRUE(elcd.electricalStorage());
  EXPECT_EQ(battery, elcd.electricalStorage().get());
  EXPECT_TRUE(elcd.setStorageConverter(converter));
  ASSERT_TRUE(elcd.storageConverter());
  EXPECT_EQ(converter, elcd.storageConverter().get());
  EXPECT_TRUE(elcd.isElectricalBussTypeDefaulted());
  EXPECT_TRUE(elcd.isStorageOperationSchemeDefaulted());

  ElectricLoadCenterStorageSimple simpleStorage(model);
  EXPECT_TRUE(elcd.setElectricalStorage(simpleStorage));
  ASSERT_TRUE(elcd.electricalStorage());
  EXPECT_EQ(simpleStorage, elcd.electricalStorage().get());

  elcd.resetElectricalStorage();
  EXPECT_FALSE(elcd.electricalStorage());
  elcd.resetStorageConverter();
  EXPECT_FALSE(elcd.storageConverter());
}

TEST_F(EPModelFixture, ElectricLoadCenterDistribution_StoragePowerFractionSchedules) {
  Model model;
  ElectricLoadCenterDistribution elcd(model);
  ScheduleConstant charge(model);
  ScheduleConstant discharge(model);
  EXPECT_FALSE(elcd.storageChargePowerFractionSchedule());
  EXPECT_FALSE(elcd.storageDischargePowerFractionSchedule());

  // Like Model, schedules without type limits get Fractional limits
  EXPECT_TRUE(elcd.setStorageChargePowerFractionSchedule(charge));
  ASSERT_TRUE(elcd.storageChargePowerFractionSchedule());
  EXPECT_EQ(charge, elcd.storageChargePowerFractionSchedule().get());
  EXPECT_TRUE(elcd.setStorageDischargePowerFractionSchedule(discharge));
  ASSERT_TRUE(elcd.storageDischargePowerFractionSchedule());
  EXPECT_EQ(discharge, elcd.storageDischargePowerFractionSchedule().get());
  for (const auto& schedule : {charge, discharge}) {
    auto limits = schedule.scheduleTypeLimits();
    ASSERT_TRUE(limits);
    ASSERT_TRUE(limits->lowerLimitValue());
    EXPECT_DOUBLE_EQ(0.0, limits->lowerLimitValue().get());
    ASSERT_TRUE(limits->upperLimitValue());
    EXPECT_DOUBLE_EQ(1.0, limits->upperLimitValue().get());
  }

  ScheduleConstant temperature(model);
  ScheduleTypeLimits temperatureLimits(model);
  ASSERT_TRUE(temperatureLimits.setUnitType("Temperature"));
  ASSERT_TRUE(temperature.setScheduleTypeLimits(temperatureLimits));
  EXPECT_FALSE(elcd.setStorageChargePowerFractionSchedule(temperature));
  EXPECT_FALSE(elcd.setStorageDischargePowerFractionSchedule(temperature));
  EXPECT_EQ(charge, elcd.storageChargePowerFractionSchedule().get());

  elcd.resetStorageChargePowerFractionSchedule();
  EXPECT_FALSE(elcd.storageChargePowerFractionSchedule());
  elcd.resetStorageDischargePowerFractionSchedule();
  EXPECT_FALSE(elcd.storageDischargePowerFractionSchedule());
}

TEST_F(EPModelFixture, ElectricLoadCenterDistribution_RejectsObjectsFromAnotherModel) {
  Model model;
  Model otherModel;
  ElectricLoadCenterDistribution elcd(model);

  GeneratorPVWatts pvWatts(otherModel, 5000.0);
  ElectricLoadCenterInverterPVWatts inverter(otherModel);
  ElectricLoadCenterStorageSimple storage(otherModel);
  ElectricLoadCenterStorageConverter converter(otherModel);
  ScheduleConstant schedule(otherModel);

  EXPECT_FALSE(elcd.addGenerator(pvWatts));
  EXPECT_FALSE(elcd.removeGenerator(pvWatts));
  EXPECT_FALSE(elcd.setInverter(inverter));
  EXPECT_FALSE(elcd.setElectricalStorage(storage));
  EXPECT_FALSE(elcd.setStorageConverter(converter));
  EXPECT_FALSE(elcd.setStorageChargePowerFractionSchedule(schedule));
  EXPECT_FALSE(elcd.setStorageDischargePowerFractionSchedule(schedule));

  EXPECT_TRUE(elcd.generators().empty());
  EXPECT_TRUE(model.getObjectsByType(openstudio::IddObjectType::ElectricLoadCenter_Generators).empty());
  EXPECT_FALSE(elcd.inverter());
  EXPECT_TRUE(elcd.isElectricalBussTypeDefaulted());
  EXPECT_TRUE(elcd.isGeneratorOperationSchemeTypeDefaulted());
  EXPECT_FALSE(elcd.electricalStorage());
  EXPECT_FALSE(elcd.storageConverter());
}

TEST_F(EPModelFixture, ElectricLoadCenterDistribution_Remove) {
  Model model;
  ElectricLoadCenterDistribution elcd(model);
  GeneratorPVWatts pvWatts(model, 5000.0);
  ElectricLoadCenterInverterPVWatts inverter(model);
  ElectricLoadCenterStorageSimple storage(model);
  ASSERT_TRUE(elcd.addGenerator(pvWatts));
  ASSERT_TRUE(elcd.setInverter(inverter));
  ASSERT_TRUE(elcd.setElectricalStorage(storage));

  // The generator list goes with the load center; the objects it references stay
  EXPECT_FALSE(elcd.remove().empty());
  EXPECT_TRUE(model.getObjectsByType(openstudio::IddObjectType::ElectricLoadCenter_Generators).empty());
  EXPECT_EQ(1u, model.getConcreteModelObjects<GeneratorPVWatts>().size());
  EXPECT_EQ(1u, model.getConcreteModelObjects<ElectricLoadCenterInverterPVWatts>().size());
  EXPECT_EQ(1u, model.getConcreteModelObjects<ElectricLoadCenterStorageSimple>().size());
  EXPECT_FALSE(pvWatts.electricLoadCenterDistribution());
}

TEST_F(EPModelFixture, ElectricLoadCenterDistribution_SaveLoadRoundTrip) {
  const auto idfPath = openstudio::tempDir() / openstudio::toPath("epmodel-electric-load-center.idf");
  {
    Model model;
    ElectricLoadCenterDistribution elcd(model);
    elcd.setName("Load Center");
    GeneratorMicroTurbine microTurbine(model);
    microTurbine.setName("Microturbine");
    ASSERT_TRUE(microTurbine.setReferenceElectricalPowerOutput(65000.0));
    GeneratorPVWatts pvWatts(model, 5000.0);
    pvWatts.setName("PV");
    ElectricLoadCenterInverterPVWatts inverter(model);
    inverter.setName("Inverter");
    ElectricLoadCenterStorageLiIonNMCBattery battery(model);
    battery.setName("Battery");
    ElectricLoadCenterStorageConverter converter(model);
    converter.setName("Converter");
    ScheduleConstant charge(model);
    charge.setName("Charge");
    ScheduleConstant discharge(model);
    discharge.setName("Discharge");

    ASSERT_TRUE(elcd.addGenerator(microTurbine));
    ASSERT_TRUE(elcd.addGenerator(pvWatts));
    ASSERT_TRUE(elcd.setInverter(inverter));
    ASSERT_TRUE(elcd.setElectricalStorage(battery));
    ASSERT_TRUE(elcd.setStorageConverter(converter));
    ASSERT_TRUE(elcd.setStorageChargePowerFractionSchedule(charge));
    ASSERT_TRUE(elcd.setStorageDischargePowerFractionSchedule(discharge));
    ASSERT_TRUE(model.save(idfPath, true));
  }

  auto loadedModel = Model::load(idfPath);
  ASSERT_TRUE(loadedModel);
  auto elcd = loadedModel->getConcreteModelObjectByName<ElectricLoadCenterDistribution>("Load Center");
  ASSERT_TRUE(elcd);
  const auto generators = elcd->generators();
  ASSERT_EQ(2u, generators.size());
  EXPECT_EQ("Microturbine", generators[0].nameString());
  EXPECT_EQ("PV", generators[1].nameString());
  EXPECT_EQ("Baseload", elcd->generatorOperationSchemeType());
  EXPECT_EQ("DirectCurrentWithInverter", elcd->electricalBussType());
  ASSERT_TRUE(elcd->inverter());
  EXPECT_EQ("Inverter", elcd->inverter()->nameString());
  ASSERT_TRUE(elcd->electricalStorage());
  EXPECT_EQ("Battery", elcd->electricalStorage()->nameString());
  ASSERT_TRUE(elcd->storageConverter());
  EXPECT_EQ("Converter", elcd->storageConverter()->nameString());
  ASSERT_TRUE(elcd->storageChargePowerFractionSchedule());
  EXPECT_EQ("Charge", elcd->storageChargePowerFractionSchedule()->nameString());
  ASSERT_TRUE(elcd->storageDischargePowerFractionSchedule());
  EXPECT_EQ("Discharge", elcd->storageDischargePowerFractionSchedule()->nameString());

  // Adding to the loaded list appends a row
  GeneratorPVWatts morePv(*loadedModel, 2000.0);
  EXPECT_TRUE(elcd->addGenerator(morePv));
  EXPECT_EQ(3u, elcd->generators().size());

  openstudio::filesystem::remove(idfPath);
}

TEST_F(EPModelFixture, ElectricLoadCenterDistribution_TrackScheduleSchemeSchedule) {
  Model model;
  ElectricLoadCenterDistribution elcd(model);
  EXPECT_FALSE(elcd.trackScheduleSchemeSchedule());

  ScheduleConstant schedule(model);
  EXPECT_TRUE(elcd.setTrackScheduleSchemeSchedule(schedule));
  ASSERT_TRUE(elcd.trackScheduleSchemeSchedule());
  EXPECT_EQ(schedule, elcd.trackScheduleSchemeSchedule().get());

  elcd.resetTrackScheduleSchemeSchedule();
  EXPECT_FALSE(elcd.trackScheduleSchemeSchedule());
}

TEST_F(EPModelFixture, ElectricLoadCenterDistribution_StorageControlUtilityDemandTargetFractionSchedule) {
  Model model;
  ElectricLoadCenterDistribution elcd(model);

  // A blank field means always on
  EXPECT_TRUE(elcd.isStorageControlUtilityDemandTargetFractionScheduleDefaulted());
  EXPECT_EQ(model.alwaysOnDiscreteSchedule(), elcd.storageControlUtilityDemandTargetFractionSchedule());

  ScheduleConstant schedule(model);
  EXPECT_TRUE(elcd.setStorageControlUtilityDemandTargetFractionSchedule(schedule));
  EXPECT_FALSE(elcd.isStorageControlUtilityDemandTargetFractionScheduleDefaulted());
  EXPECT_EQ(schedule, elcd.storageControlUtilityDemandTargetFractionSchedule());

  ScheduleConstant temperature(model);
  ScheduleTypeLimits temperatureLimits(model);
  ASSERT_TRUE(temperatureLimits.setUnitType("Temperature"));
  ASSERT_TRUE(temperature.setScheduleTypeLimits(temperatureLimits));
  EXPECT_FALSE(elcd.setStorageControlUtilityDemandTargetFractionSchedule(temperature));
  EXPECT_EQ(schedule, elcd.storageControlUtilityDemandTargetFractionSchedule());

  elcd.resetStorageControlUtilityDemandTargetFractionSchedule();
  EXPECT_TRUE(elcd.isStorageControlUtilityDemandTargetFractionScheduleDefaulted());
}

TEST_F(EPModelFixture, ElectricLoadCenterDistribution_SchedulesAcceptAlwaysOn) {
  Model model;
  ElectricLoadCenterDistribution elcd(model);

  // Like Model, these continuous schedules accept a discrete schedule such as the always-on schedule that the
  // utility demand target getter returns for a blank field
  auto alwaysOn = model.alwaysOnDiscreteSchedule();
  EXPECT_TRUE(elcd.setTrackScheduleSchemeSchedule(alwaysOn));
  EXPECT_TRUE(elcd.setStorageChargePowerFractionSchedule(alwaysOn));
  EXPECT_TRUE(elcd.setStorageDischargePowerFractionSchedule(alwaysOn));
  EXPECT_TRUE(elcd.setStorageControlUtilityDemandTargetFractionSchedule(alwaysOn));
  EXPECT_EQ(alwaysOn, elcd.storageControlUtilityDemandTargetFractionSchedule());
}

TEST_F(EPModelFixture, ElectricLoadCenterDistribution_ValidityCheck) {
  Model model;
  ElectricLoadCenterDistribution elcd(model);
  EXPECT_TRUE(elcd.validityCheck());

  // A bus type with an inverter requires one
  ASSERT_TRUE(elcd.setElectricalBussType("DirectCurrentWithInverter"));
  EXPECT_FALSE(elcd.validityCheck());
  ElectricLoadCenterInverterSimple inverter(model);
  ASSERT_TRUE(elcd.setInverter(inverter));
  EXPECT_TRUE(elcd.validityCheck());

  // A bus type with storage requires it; unlike Model, the check fails without it
  ASSERT_TRUE(elcd.setElectricalBussType("DirectCurrentWithInverterDCStorage"));
  EXPECT_FALSE(elcd.validityCheck());
  ElectricLoadCenterStorageSimple storage(model);
  ASSERT_TRUE(elcd.setElectricalStorage(storage));
  EXPECT_TRUE(elcd.validityCheck());

  ASSERT_TRUE(elcd.setStorageOperationScheme("TrackMeterDemandStoreExcessOnSite"));
  EXPECT_FALSE(elcd.validityCheck());
  ASSERT_TRUE(elcd.setStorageControlTrackMeterName("Electricity:Facility"));
  EXPECT_TRUE(elcd.validityCheck());

  ASSERT_TRUE(elcd.setStorageOperationScheme("TrackChargeDischargeSchedules"));
  EXPECT_FALSE(elcd.validityCheck());
  ElectricLoadCenterStorageConverter converter(model);
  ASSERT_TRUE(elcd.setStorageConverter(converter));
  ASSERT_TRUE(elcd.setDesignStorageControlChargePower(10000.0));
  ASSERT_TRUE(elcd.setDesignStorageControlDischargePower(10000.0));
  ScheduleConstant charge(model);
  ASSERT_TRUE(elcd.setStorageChargePowerFractionSchedule(charge));
  EXPECT_FALSE(elcd.validityCheck());
  ScheduleConstant discharge(model);
  ASSERT_TRUE(elcd.setStorageDischargePowerFractionSchedule(discharge));
  EXPECT_TRUE(elcd.validityCheck());

  ASSERT_TRUE(elcd.setStorageOperationScheme("FacilityDemandLeveling"));
  EXPECT_FALSE(elcd.validityCheck());
  ASSERT_TRUE(elcd.setStorageControlUtilityDemandTarget(5000.0));
  EXPECT_TRUE(elcd.validityCheck());

  // Storage or an inverter that the bus type ignores only logs a warning
  ASSERT_TRUE(elcd.setElectricalBussType("AlternatingCurrent"));
  EXPECT_TRUE(elcd.validityCheck());
}
