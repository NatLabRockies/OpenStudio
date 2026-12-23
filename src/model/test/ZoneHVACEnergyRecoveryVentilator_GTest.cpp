/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include <gtest/gtest.h>
#include "ModelFixture.hpp"

#include "../ZoneHVACEnergyRecoveryVentilator.hpp"
#include "../ZoneHVACEnergyRecoveryVentilator_Impl.hpp"
#include "../FanOnOff.hpp"
#include "../FanSystemModel.hpp"
#include "../ThermalZone.hpp"

using namespace openstudio;
using namespace openstudio::model;

TEST_F(ModelFixture, ZoneHVACEnergyRecoveryVentilator) {
  ::testing::FLAGS_gtest_death_test_style = "threadsafe";

  ASSERT_EXIT(
    {
      Model m;
      ZoneHVACEnergyRecoveryVentilator zonehvac(m);

      exit(0);
    },
    ::testing::ExitedWithCode(0), "");
}

TEST_F(ModelFixture, ZoneHVACEnergyRecoveryVentilator_FanContainment) {
  Model m;
  ZoneHVACEnergyRecoveryVentilator erv(m);
  const auto supply = erv.supplyAirFan();
  const auto exhaust = erv.exhaustAirFan();
  const auto checkOwner = [&erv](const HVACComponent& fan) {
    const auto owner = fan.containingZoneHVACComponent();
    ASSERT_TRUE(owner);
    EXPECT_EQ(erv.handle(), owner->handle());
  };

  checkOwner(supply);
  checkOwner(exhaust);
  FanOnOff unrelated(m);
  EXPECT_FALSE(unrelated.containingZoneHVACComponent());

  FanSystemModel newSupply(m);
  FanSystemModel newExhaust(m);
  EXPECT_FALSE(newSupply.containingZoneHVACComponent());
  ASSERT_TRUE(erv.setSupplyAirFan(newSupply));
  checkOwner(newSupply);
  checkOwner(exhaust);
  EXPECT_FALSE(supply.containingZoneHVACComponent());

  ASSERT_TRUE(erv.setExhaustAirFan(newExhaust));
  checkOwner(newSupply);
  checkOwner(newExhaust);
  EXPECT_FALSE(exhaust.containingZoneHVACComponent());
}

TEST_F(ModelFixture, ZoneHVACEnergyRecoveryVentilator_AddAndRemove) {
  Model m;
  ZoneHVACEnergyRecoveryVentilator zonehvac(m);

  ThermalZone tz(m);
  ASSERT_TRUE(zonehvac.addToThermalZone(tz));
  ASSERT_TRUE(zonehvac.thermalZone());
  ASSERT_EQ(tz, zonehvac.thermalZone().get());
  ASSERT_EQ(1u, tz.equipment().size());
  zonehvac.removeFromThermalZone();
  ASSERT_EQ(0u, tz.equipment().size());

  ZoneHVACEnergyRecoveryVentilator zonehvac2(m);
  zonehvac2.addToThermalZone(tz);
  zonehvac2.remove();
  ASSERT_EQ(0u, tz.equipment().size());
}
