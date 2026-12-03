/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include <gtest/gtest.h>

#include "EPModelFixture.hpp"
#include "../ResourceObject/ScheduleTypeLimits.hpp"
#include "../ResourceObject/ScheduleTypeLimits_Impl.hpp"
#include "../AvailabilityManager/AvailabilityManagerScheduledOn.hpp"
#include "../Schedule/ScheduleCompact.hpp"
#include "../Schedule/ScheduleCompact_Impl.hpp"

using namespace openstudio::epmodel;

TEST_F(EPModelFixture, ScheduleTypeLimits_DefaultConstructor) {
  Model model;
  ScheduleTypeLimits scheduleTypeLimits(model);
  EXPECT_EQ(ScheduleTypeLimits::iddObjectType(), scheduleTypeLimits.iddObject().type());
}

TEST_F(EPModelFixture, ScheduleTypeLimits_ScalarAccessors_RoundTrip) {
  Model model;
  ScheduleTypeLimits scheduleTypeLimits(model);

  EXPECT_TRUE(scheduleTypeLimits.setLowerLimitValue(-10.0));
  ASSERT_TRUE(scheduleTypeLimits.lowerLimitValue());
  EXPECT_DOUBLE_EQ(-10.0, scheduleTypeLimits.lowerLimitValue().get());

  EXPECT_TRUE(scheduleTypeLimits.setUpperLimitValue(75.0));
  ASSERT_TRUE(scheduleTypeLimits.upperLimitValue());
  EXPECT_DOUBLE_EQ(75.0, scheduleTypeLimits.upperLimitValue().get());

  EXPECT_TRUE(scheduleTypeLimits.setNumericType("Continuous"));
  ASSERT_TRUE(scheduleTypeLimits.numericType());
  EXPECT_EQ("Continuous", scheduleTypeLimits.numericType().get());

  EXPECT_TRUE(scheduleTypeLimits.setUnitType("Temperature"));
  EXPECT_EQ("Temperature", scheduleTypeLimits.unitType());
  EXPECT_FALSE(scheduleTypeLimits.isUnitTypeDefaulted());

  scheduleTypeLimits.resetNumericType();
  EXPECT_FALSE(scheduleTypeLimits.numericType());

  scheduleTypeLimits.resetLowerLimitValue();
  EXPECT_FALSE(scheduleTypeLimits.lowerLimitValue());

  scheduleTypeLimits.resetUpperLimitValue();
  EXPECT_FALSE(scheduleTypeLimits.upperLimitValue());

  scheduleTypeLimits.resetUnitType();
  EXPECT_TRUE(scheduleTypeLimits.isUnitTypeDefaulted());
}

TEST_F(EPModelFixture, ScheduleTypeLimits_DefaultLimitsAreReused) {
  Model model;
  // Uses the always-on schedule, which creates the "OnOff" limits
  AvailabilityManagerScheduledOn manager(model);
  auto alwaysOnLimits = model.alwaysOnDiscreteSchedule().scheduleTypeLimits();
  ASSERT_TRUE(alwaysOnLimits);
  EXPECT_EQ("OnOff", alwaysOnLimits->nameString());

  // A schedule without limits assigned to an availability field shares them, rather than getting a new "OnOff 1"
  ScheduleCompact schedule(model);
  ASSERT_TRUE(manager.setSchedule(schedule));
  ASSERT_TRUE(schedule.scheduleTypeLimits());
  EXPECT_EQ(*alwaysOnLimits, *schedule.scheduleTypeLimits());
  EXPECT_EQ(1, model.getConcreteModelObjects<ScheduleTypeLimits>().size());
}

TEST_F(EPModelFixture, ScheduleTypeLimits_DefaultNamedLimitsWithOtherBoundsAreNotReused) {
  Model model;
  ScheduleTypeLimits onOff(model);
  ASSERT_TRUE(onOff.setName("OnOff"));
  ASSERT_TRUE(onOff.setNumericType("Discrete"));
  ASSERT_TRUE(onOff.setUnitType("Availability"));
  ASSERT_TRUE(onOff.setLowerLimitValue(0.0));
  ASSERT_TRUE(onOff.setUpperLimitValue(0.5));

  ScheduleCompact schedule(model);
  AvailabilityManagerScheduledOn manager(model);
  ASSERT_TRUE(manager.setSchedule(schedule));
  ASSERT_TRUE(schedule.scheduleTypeLimits());
  EXPECT_NE(onOff, *schedule.scheduleTypeLimits());
}
