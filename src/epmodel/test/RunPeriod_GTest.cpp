/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include <gtest/gtest.h>

#include "EPModelFixture.hpp"
#include "../ModelObject/RunPeriodControlDaylightSavingTime.hpp"
#include "../ModelObject/RunPeriodControlDaylightSavingTime_Impl.hpp"
#include "../ModelObject/RunPeriodControlSpecialDays.hpp"
#include "../ParentObject/RunPeriod.hpp"
#include "../ParentObject/RunPeriod_Impl.hpp"
#include "../YearDescription.hpp"

#include <utilities/idd/RunPeriodControl_DaylightSavingTime_FieldEnums.hxx>
#include <utilities/time/Date.hpp>

using namespace openstudio::epmodel;

TEST_F(EPModelFixture, RunPeriod_DefaultConstructor) {
  Model model;
  auto runPeriod = model.getUniqueModelObject<RunPeriod>();
  EXPECT_EQ(RunPeriod::iddObjectType(), runPeriod.iddObject().type());
}

TEST_F(EPModelFixture, RunPeriod_ScalarAccessors_RoundTrip) {
  Model model;
  auto runPeriod = model.getUniqueModelObject<RunPeriod>();

  EXPECT_EQ(1, runPeriod.getBeginMonth());
  EXPECT_EQ(1, runPeriod.getBeginDayOfMonth());
  EXPECT_EQ(12, runPeriod.getEndMonth());
  EXPECT_EQ(31, runPeriod.getEndDayOfMonth());
  EXPECT_TRUE(runPeriod.isAnnual());
  EXPECT_FALSE(runPeriod.isPartialYear());

  EXPECT_TRUE(runPeriod.setBeginMonth(2));
  EXPECT_TRUE(runPeriod.setBeginDayOfMonth(29));
  EXPECT_TRUE(runPeriod.setEndMonth(2));
  EXPECT_TRUE(runPeriod.setEndDayOfMonth(29));
  runPeriod.ensureNoLeapDays();
  EXPECT_EQ(28, runPeriod.getBeginDayOfMonth());
  EXPECT_EQ(28, runPeriod.getEndDayOfMonth());

  EXPECT_TRUE(runPeriod.setUseWeatherFileHolidays(false));
  EXPECT_FALSE(runPeriod.getUseWeatherFileHolidays());

  EXPECT_TRUE(runPeriod.setUseWeatherFileDaylightSavings(true));
  EXPECT_TRUE(runPeriod.getUseWeatherFileDaylightSavings());

  EXPECT_TRUE(runPeriod.setApplyWeekendHolidayRule(false));
  EXPECT_FALSE(runPeriod.getApplyWeekendHolidayRule());

  EXPECT_TRUE(runPeriod.setUseWeatherFileRainInd(false));
  EXPECT_FALSE(runPeriod.getUseWeatherFileRainInd());

  EXPECT_TRUE(runPeriod.setUseWeatherFileSnowInd(true));
  EXPECT_TRUE(runPeriod.getUseWeatherFileSnowInd());

  EXPECT_TRUE(runPeriod.setNumTimePeriodRepeats(3));
  EXPECT_EQ(3, runPeriod.getNumTimePeriodRepeats());
  EXPECT_TRUE(runPeriod.isRepeated());

  EXPECT_FALSE(runPeriod.isAnnual());
  EXPECT_TRUE(runPeriod.isPartialYear());
}

TEST_F(EPModelFixture, RunPeriodControlDaylightSavingTime_DefaultConstructor) {
  Model model;
  auto runPeriodControlDaylightSavingTime = model.getUniqueModelObject<RunPeriodControlDaylightSavingTime>();
  EXPECT_EQ(RunPeriodControlDaylightSavingTime::iddObjectType(), runPeriodControlDaylightSavingTime.iddObject().type());
}

TEST_F(EPModelFixture, RunPeriodControlDaylightSavingTime_ScalarAccessors_RoundTrip) {
  Model model;
  auto runPeriodControlDaylightSavingTime = model.getUniqueModelObject<RunPeriodControlDaylightSavingTime>();
  const auto startText = [&]() {
    return runPeriodControlDaylightSavingTime.getString(openstudio::RunPeriodControl_DaylightSavingTimeFields::StartDate).get();
  };
  const auto endText = [&]() {
    return runPeriodControlDaylightSavingTime.getString(openstudio::RunPeriodControl_DaylightSavingTimeFields::EndDate).get();
  };

  // Without a RunPeriod the dates are in 2009
  EXPECT_EQ("2nd Sunday in March", startText());
  EXPECT_EQ("1st Sunday in November", endText());
  EXPECT_EQ(openstudio::Date(openstudio::MonthOfYear::Mar, 8, 2009), runPeriodControlDaylightSavingTime.startDate());
  EXPECT_EQ(openstudio::Date(openstudio::MonthOfYear::Nov, 1, 2009), runPeriodControlDaylightSavingTime.endDate());
  ASSERT_TRUE(runPeriodControlDaylightSavingTime.startNthDayOfWeekInMonth());
  EXPECT_EQ(openstudio::NthDayOfWeekInMonth::second, runPeriodControlDaylightSavingTime.startNthDayOfWeekInMonth()->value());
  ASSERT_TRUE(runPeriodControlDaylightSavingTime.endNthDayOfWeekInMonth());
  EXPECT_EQ(openstudio::NthDayOfWeekInMonth::first, runPeriodControlDaylightSavingTime.endNthDayOfWeekInMonth()->value());

  EXPECT_TRUE(runPeriodControlDaylightSavingTime.setStartDate("Last Sunday in March"));
  EXPECT_TRUE(runPeriodControlDaylightSavingTime.setEndDate("Last Sunday in October"));
  EXPECT_EQ("Last Sunday in March", startText());
  EXPECT_EQ("Last Sunday in October", endText());
  EXPECT_EQ(openstudio::Date(openstudio::MonthOfYear::Mar, 29, 2009), runPeriodControlDaylightSavingTime.startDate());
  EXPECT_EQ(openstudio::Date(openstudio::MonthOfYear::Oct, 25, 2009), runPeriodControlDaylightSavingTime.endDate());

  // EnergyPlus's month/day forms
  EXPECT_TRUE(runPeriodControlDaylightSavingTime.setStartDate("3/1"));
  EXPECT_TRUE(runPeriodControlDaylightSavingTime.setEndDate("Oct 1"));
  EXPECT_EQ("3/1", startText());
  EXPECT_EQ(openstudio::Date(openstudio::MonthOfYear::Mar, 1, 2009), runPeriodControlDaylightSavingTime.startDate());
  EXPECT_EQ(openstudio::Date(openstudio::MonthOfYear::Oct, 1, 2009), runPeriodControlDaylightSavingTime.endDate());
  EXPECT_FALSE(runPeriodControlDaylightSavingTime.startNthDayOfWeekInMonth());
  EXPECT_TRUE(runPeriodControlDaylightSavingTime.setStartDate("12 March"));
  EXPECT_EQ(openstudio::Date(openstudio::MonthOfYear::Mar, 12, 2009), runPeriodControlDaylightSavingTime.startDate());

  // Text that is not an EnergyPlus date is rejected
  EXPECT_FALSE(runPeriodControlDaylightSavingTime.setStartDate("Spring"));
  EXPECT_EQ("12 March", startText());

  // Model's typed overloads
  EXPECT_TRUE(runPeriodControlDaylightSavingTime.setStartDate(openstudio::MonthOfYear::Apr, 5));
  EXPECT_EQ("4/5", startText());
  EXPECT_TRUE(runPeriodControlDaylightSavingTime.setEndDate(openstudio::NthDayOfWeekInMonth::fifth, openstudio::DayOfWeek::Sunday,
                                                            openstudio::MonthOfYear::Oct));
  EXPECT_EQ("Last Sunday in October", endText());
  EXPECT_TRUE(runPeriodControlDaylightSavingTime.setStartDate(openstudio::NthDayOfWeekInMonth::second, openstudio::DayOfWeek::Sunday,
                                                              openstudio::MonthOfYear::Mar));
  EXPECT_EQ("2nd Sunday in March", startText());
  EXPECT_TRUE(runPeriodControlDaylightSavingTime.setEndDate(openstudio::MonthOfYear::Nov, 7));
  EXPECT_EQ("11/7", endText());

  // The dates follow the calendar year
  ASSERT_TRUE(model.getYearDescription().setCalendarYear(2020));
  EXPECT_EQ(openstudio::Date(openstudio::MonthOfYear::Mar, 8, 2020), runPeriodControlDaylightSavingTime.startDate());
  EXPECT_EQ(openstudio::Date(openstudio::MonthOfYear::Nov, 7, 2020), runPeriodControlDaylightSavingTime.endDate());
}

TEST_F(EPModelFixture, RunPeriodControlSpecialDays_DefaultConstructor) {
  Model model;
  RunPeriodControlSpecialDays runPeriodControlSpecialDays(model);
  EXPECT_EQ(RunPeriodControlSpecialDays::iddObjectType(), runPeriodControlSpecialDays.iddObject().type());
}

TEST_F(EPModelFixture, RunPeriodControlSpecialDays_ScalarAccessors_RoundTrip) {
  Model model;
  RunPeriodControlSpecialDays runPeriodControlSpecialDays(model);

  EXPECT_TRUE(runPeriodControlSpecialDays.setStartDate("4th Monday in February"));
  EXPECT_TRUE(runPeriodControlSpecialDays.setDuration(3));
  EXPECT_EQ("4th Monday in February", runPeriodControlSpecialDays.startDate());
  EXPECT_EQ(3u, runPeriodControlSpecialDays.duration());

  const auto values = RunPeriodControlSpecialDays::specialDayTypeValues();
  ASSERT_FALSE(values.empty());
  EXPECT_TRUE(runPeriodControlSpecialDays.setSpecialDayType(values.front()));
  EXPECT_EQ(values.front(), runPeriodControlSpecialDays.specialDayType());
}
