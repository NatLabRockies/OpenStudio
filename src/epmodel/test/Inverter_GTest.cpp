/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include <gtest/gtest.h>

#include "EPModelFixture.hpp"
#include "../Inverter/Inverter.hpp"
#include "../Inverter/Inverter_Impl.hpp"
#include "../Inverter/ElectricLoadCenterInverterSimple.hpp"
#include "../Inverter/ElectricLoadCenterInverterLookUpTable.hpp"
#include "../Inverter/ElectricLoadCenterInverterPVWatts.hpp"
#include "../HVACComponent/ThermalZone.hpp"
#include "../ParentObject/ElectricLoadCenterDistribution.hpp"
#include "../ParentObject/ElectricLoadCenterDistribution_Impl.hpp"

#include <utilities/idd/ElectricLoadCenter_Distribution_FieldEnums.hxx>

using namespace openstudio::epmodel;

TEST_F(EPModelFixture, Inverter_ConcreteTypesCastToInverter) {
  Model model;
  ElectricLoadCenterInverterSimple object0(model);
  ElectricLoadCenterInverterLookUpTable object1(model);
  ElectricLoadCenterInverterPVWatts object2(model);

  EXPECT_EQ(3u, model.getModelObjects<Inverter>().size());
  EXPECT_TRUE(object0.optionalCast<Inverter>());
}

TEST_F(EPModelFixture, Inverter_ThermalZone) {
  Model model;
  ThermalZone zone(model);

  ElectricLoadCenterInverterSimple electricLoadCenterInverterSimple(model);
  EXPECT_FALSE(electricLoadCenterInverterSimple.thermalZone());
  EXPECT_TRUE(electricLoadCenterInverterSimple.setThermalZone(zone));
  ASSERT_TRUE(electricLoadCenterInverterSimple.thermalZone());
  EXPECT_EQ(zone, electricLoadCenterInverterSimple.thermalZone().get());
  electricLoadCenterInverterSimple.resetThermalZone();
  EXPECT_FALSE(electricLoadCenterInverterSimple.thermalZone());

  ElectricLoadCenterInverterLookUpTable electricLoadCenterInverterLookUpTable(model);
  EXPECT_FALSE(electricLoadCenterInverterLookUpTable.thermalZone());
  EXPECT_TRUE(electricLoadCenterInverterLookUpTable.setThermalZone(zone));
  ASSERT_TRUE(electricLoadCenterInverterLookUpTable.thermalZone());
  EXPECT_EQ(zone, electricLoadCenterInverterLookUpTable.thermalZone().get());
  electricLoadCenterInverterLookUpTable.resetThermalZone();
  EXPECT_FALSE(electricLoadCenterInverterLookUpTable.thermalZone());

  // A zone from another model is rejected
  Model otherModel;
  ThermalZone otherZone(otherModel);
  EXPECT_FALSE(electricLoadCenterInverterSimple.setThermalZone(otherZone));
  EXPECT_FALSE(electricLoadCenterInverterSimple.thermalZone());

  // Like OpenStudio Model, a type with no zone field has no thermal zone
  ElectricLoadCenterInverterPVWatts electricLoadCenterInverterPVWatts(model);
  EXPECT_FALSE(electricLoadCenterInverterPVWatts.setThermalZone(zone));
  EXPECT_FALSE(electricLoadCenterInverterPVWatts.thermalZone());
  electricLoadCenterInverterPVWatts.resetThermalZone();
}

TEST_F(EPModelFixture, Inverter_ElectricLoadCenterDistribution) {
  Model model;
  ElectricLoadCenterInverterSimple object(model);
  EXPECT_FALSE(object.electricLoadCenterDistribution());

  // ElectricLoadCenterDistribution has no public setter for this relationship yet
  ElectricLoadCenterDistribution elcd(model);
  ASSERT_TRUE(elcd.setPointer(openstudio::ElectricLoadCenter_DistributionFields::InverterName, object.handle()));
  ASSERT_TRUE(object.electricLoadCenterDistribution());
  EXPECT_EQ(elcd, object.electricLoadCenterDistribution().get());

  // Like OpenStudio Model, an object referenced by two load centers is ambiguous
  ElectricLoadCenterDistribution other(model);
  ASSERT_TRUE(other.setPointer(openstudio::ElectricLoadCenter_DistributionFields::InverterName, object.handle()));
  EXPECT_FALSE(object.electricLoadCenterDistribution());
}
