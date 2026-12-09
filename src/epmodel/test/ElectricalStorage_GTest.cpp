/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include <gtest/gtest.h>

#include "EPModelFixture.hpp"
#include "../ElectricalStorage/ElectricalStorage.hpp"
#include "../ElectricalStorage/ElectricalStorage_Impl.hpp"
#include "../ElectricalStorage/ElectricLoadCenterStorageSimple.hpp"
#include "../ElectricalStorage/ElectricLoadCenterStorageLiIonNMCBattery.hpp"
#include "../HVACComponent/ThermalZone.hpp"
#include "../ParentObject/ElectricLoadCenterDistribution.hpp"
#include "../ParentObject/ElectricLoadCenterDistribution_Impl.hpp"

#include <utilities/idd/ElectricLoadCenter_Distribution_FieldEnums.hxx>

using namespace openstudio::epmodel;

TEST_F(EPModelFixture, ElectricalStorage_ConcreteTypesCastToElectricalStorage) {
  Model model;
  ElectricLoadCenterStorageSimple object0(model);
  ElectricLoadCenterStorageLiIonNMCBattery object1(model);

  EXPECT_EQ(2u, model.getModelObjects<ElectricalStorage>().size());
  EXPECT_TRUE(object0.optionalCast<ElectricalStorage>());
}

TEST_F(EPModelFixture, ElectricalStorage_ThermalZone) {
  Model model;
  ThermalZone zone(model);

  ElectricLoadCenterStorageSimple electricLoadCenterStorageSimple(model);
  EXPECT_FALSE(electricLoadCenterStorageSimple.thermalZone());
  EXPECT_TRUE(electricLoadCenterStorageSimple.setThermalZone(zone));
  ASSERT_TRUE(electricLoadCenterStorageSimple.thermalZone());
  EXPECT_EQ(zone, electricLoadCenterStorageSimple.thermalZone().get());
  electricLoadCenterStorageSimple.resetThermalZone();
  EXPECT_FALSE(electricLoadCenterStorageSimple.thermalZone());

  ElectricLoadCenterStorageLiIonNMCBattery electricLoadCenterStorageLiIonNMCBattery(model);
  EXPECT_FALSE(electricLoadCenterStorageLiIonNMCBattery.thermalZone());
  EXPECT_TRUE(electricLoadCenterStorageLiIonNMCBattery.setThermalZone(zone));
  ASSERT_TRUE(electricLoadCenterStorageLiIonNMCBattery.thermalZone());
  EXPECT_EQ(zone, electricLoadCenterStorageLiIonNMCBattery.thermalZone().get());
  electricLoadCenterStorageLiIonNMCBattery.resetThermalZone();
  EXPECT_FALSE(electricLoadCenterStorageLiIonNMCBattery.thermalZone());

  // A zone from another model is rejected
  Model otherModel;
  ThermalZone otherZone(otherModel);
  EXPECT_FALSE(electricLoadCenterStorageSimple.setThermalZone(otherZone));
  EXPECT_FALSE(electricLoadCenterStorageSimple.thermalZone());
}

TEST_F(EPModelFixture, ElectricalStorage_ElectricLoadCenterDistribution) {
  Model model;
  ElectricLoadCenterStorageSimple object(model);
  EXPECT_FALSE(object.electricLoadCenterDistribution());

  // ElectricLoadCenterDistribution has no public setter for this relationship yet
  ElectricLoadCenterDistribution elcd(model);
  ASSERT_TRUE(elcd.setPointer(openstudio::ElectricLoadCenter_DistributionFields::ElectricalStorageObjectName, object.handle()));
  ASSERT_TRUE(object.electricLoadCenterDistribution());
  EXPECT_EQ(elcd, object.electricLoadCenterDistribution().get());

  // Like OpenStudio Model, an object referenced by two load centers is ambiguous
  ElectricLoadCenterDistribution other(model);
  ASSERT_TRUE(other.setPointer(openstudio::ElectricLoadCenter_DistributionFields::ElectricalStorageObjectName, object.handle()));
  EXPECT_FALSE(object.electricLoadCenterDistribution());
}
