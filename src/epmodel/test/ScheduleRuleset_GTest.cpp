/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include <gtest/gtest.h>

#include "EPModelFixture.hpp"
#include "../Schedule/ScheduleRuleset.hpp"
#include "../ScheduleBase/ScheduleDay.hpp"
#include "../Schedule/ScheduleRule.hpp"
#include "../ResourceObject/ScheduleTypeLimits.hpp"

#include <utilities/time/Time.hpp>

using namespace openstudio::epmodel;

TEST_F(EPModelFixture, ScheduleRuleset_DefaultConstructor) {
  Model model;
  ScheduleRuleset schedule(model);

  EXPECT_EQ(ScheduleRuleset::iddObjectType(), schedule.iddObject().type());
  EXPECT_EQ(std::vector<openstudio::Time>{openstudio::Time(1, 0)}, schedule.defaultDaySchedule().times());
  EXPECT_EQ(std::vector<double>{0.0}, schedule.defaultDaySchedule().values());
  EXPECT_TRUE(schedule.isSummerDesignDayScheduleDefaulted());
  EXPECT_TRUE(schedule.isWinterDesignDayScheduleDefaulted());
  EXPECT_TRUE(schedule.isHolidayScheduleDefaulted());
  EXPECT_TRUE(schedule.isCustomDay1ScheduleDefaulted());
  EXPECT_TRUE(schedule.isCustomDay2ScheduleDefaulted());
  EXPECT_EQ(schedule.defaultDaySchedule(), schedule.summerDesignDaySchedule());
  EXPECT_EQ(schedule.defaultDaySchedule(), schedule.winterDesignDaySchedule());
  EXPECT_EQ(schedule.defaultDaySchedule(), schedule.holidaySchedule());
  EXPECT_EQ(schedule.defaultDaySchedule(), schedule.customDay1Schedule());
  EXPECT_EQ(schedule.defaultDaySchedule(), schedule.customDay2Schedule());
}

TEST_F(EPModelFixture, ScheduleRuleset_InitialValue) {
  Model model;
  ScheduleRuleset schedule(model, 0.75);

  EXPECT_EQ(std::vector<double>{0.75}, schedule.defaultDaySchedule().values());
}

TEST_F(EPModelFixture, ScheduleRuleset_SpecialDaySchedules) {
  Model model;
  ScheduleRuleset schedule(model);
  ScheduleDay summerSchedule(model);
  ASSERT_TRUE(summerSchedule.addValue(openstudio::Time(1, 0), 0.5));

  ASSERT_TRUE(schedule.setSummerDesignDaySchedule(summerSchedule));
  EXPECT_FALSE(schedule.isSummerDesignDayScheduleDefaulted());
  EXPECT_EQ(summerSchedule, schedule.summerDesignDaySchedule());

  schedule.resetSummerDesignDaySchedule();
  EXPECT_TRUE(schedule.isSummerDesignDayScheduleDefaulted());
  EXPECT_EQ(schedule.defaultDaySchedule(), schedule.summerDesignDaySchedule());
}

TEST_F(EPModelFixture, ScheduleRuleset_ScheduleTypeLimitsApplyToOwnedDaySchedules) {
  Model model;
  ScheduleRuleset ruleset(model);
  ScheduleDay summerDesignDay(model);
  ASSERT_TRUE(ruleset.setSummerDesignDaySchedule(summerDesignDay));
  ScheduleRule rule(ruleset);

  ScheduleTypeLimits limits(model);
  ASSERT_TRUE(ruleset.setScheduleTypeLimits(limits));

  // Like Model: the default day, the set special days, and the rules' days carry the ruleset's limits
  ASSERT_TRUE(ruleset.scheduleTypeLimits());
  EXPECT_EQ(limits, *ruleset.scheduleTypeLimits());
  ASSERT_TRUE(ruleset.defaultDaySchedule().scheduleTypeLimits());
  EXPECT_EQ(limits, *ruleset.defaultDaySchedule().scheduleTypeLimits());
  ASSERT_TRUE(ruleset.summerDesignDaySchedule().scheduleTypeLimits());
  EXPECT_EQ(limits, *ruleset.summerDesignDaySchedule().scheduleTypeLimits());
  ASSERT_TRUE(rule.daySchedule().scheduleTypeLimits());
  EXPECT_EQ(limits, *rule.daySchedule().scheduleTypeLimits());

  ASSERT_TRUE(ruleset.resetScheduleTypeLimits());
  EXPECT_FALSE(ruleset.scheduleTypeLimits());
  EXPECT_FALSE(ruleset.defaultDaySchedule().scheduleTypeLimits());
  EXPECT_FALSE(ruleset.summerDesignDaySchedule().scheduleTypeLimits());
  EXPECT_FALSE(rule.daySchedule().scheduleTypeLimits());
}
