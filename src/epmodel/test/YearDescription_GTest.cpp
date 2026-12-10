/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include <gtest/gtest.h>

#include "EPModelFixture.hpp"
#include "../YearDescription.hpp"
#include "../ModelObject/RunPeriodControlDaylightSavingTime.hpp"
#include "../ModelObject/RunPeriodControlDaylightSavingTime_Impl.hpp"
#include "../ParentObject/RunPeriod.hpp"
#include "../ParentObject/RunPeriod_Impl.hpp"
#include "../Schedule/ScheduleRule.hpp"
#include "../Schedule/ScheduleRuleset.hpp"
#include "../Schedule/ScheduleRuleset_Impl.hpp"

#include <utilities/idd/RunPeriod_FieldEnums.hxx>
#include <utilities/time/Date.hpp>

using namespace openstudio::epmodel;

namespace {

// Blanks the calendar fields the way an IDF that did not come from OpenStudio leaves them
void blankCalendar(RunPeriod& runPeriod) {
  ASSERT_TRUE(runPeriod.setString(openstudio::RunPeriodFields::BeginYear, ""));
  ASSERT_TRUE(runPeriod.setString(openstudio::RunPeriodFields::EndYear, ""));
  ASSERT_TRUE(runPeriod.setString(openstudio::RunPeriodFields::DayofWeekforStartDay, ""));
}

boost::optional<int> storedEndYear(const RunPeriod& runPeriod) {
  return runPeriod.getInt(openstudio::RunPeriodFields::EndYear);
}

std::string storedWeekday(const RunPeriod& runPeriod) {
  return runPeriod.getString(openstudio::RunPeriodFields::DayofWeekforStartDay, false, false).value_or(std::string());
}

}  // namespace

TEST_F(EPModelFixture, YearDescription_WithoutRunPeriod) {
  Model model;
  ASSERT_FALSE(model.getOptionalUniqueModelObject<RunPeriod>());
  EXPECT_FALSE(model.yearDescription());

  // Schedule rule and daylight saving dates use 2009 and do not create a RunPeriod
  ScheduleRuleset scheduleRuleset(model);
  ScheduleRule rule(scheduleRuleset);
  ASSERT_TRUE(rule.setStartDate(openstudio::Date(openstudio::MonthOfYear::Jun, 1)));
  EXPECT_EQ(openstudio::Date(openstudio::MonthOfYear::Jun, 1, 2009), rule.startDate().get());
  auto dst = model.getUniqueModelObject<RunPeriodControlDaylightSavingTime>();
  EXPECT_EQ(openstudio::Date(openstudio::MonthOfYear::Mar, 8, 2009), dst.startDate());
  EXPECT_FALSE(model.getOptionalUniqueModelObject<RunPeriod>());

  // getYearDescription() creates the RunPeriod, as Model creates its YearDescription, so EnergyPlus simulates the year
  auto yearDescription = model.getYearDescription();
  auto runPeriod = model.getOptionalUniqueModelObject<RunPeriod>();
  ASSERT_TRUE(runPeriod);
  EXPECT_EQ(2009, runPeriod->getInt(openstudio::RunPeriodFields::BeginYear).get());
  ASSERT_TRUE(yearDescription.calendarYear());
  EXPECT_EQ(2009, yearDescription.calendarYear().get());
  EXPECT_EQ(2009, yearDescription.assumedYear());
  EXPECT_EQ("Thursday", yearDescription.dayofWeekforStartDay());
  EXPECT_FALSE(yearDescription.isDayofWeekforStartDayDefaulted());
  EXPECT_FALSE(yearDescription.isLeapYear());
  EXPECT_FALSE(yearDescription.isIsLeapYearDefaulted());
  EXPECT_EQ(model, yearDescription.model());
  ASSERT_TRUE(model.yearDescription());
  EXPECT_EQ(2009, model.yearDescription()->assumedYear());

  // After the RunPeriod is removed, the getters report 2009 and a setter creates it again
  runPeriod->remove();
  EXPECT_FALSE(model.yearDescription());
  EXPECT_FALSE(yearDescription.calendarYear());
  EXPECT_EQ(2009, yearDescription.assumedYear());
  ASSERT_TRUE(yearDescription.setCalendarYear(2020));
  ASSERT_TRUE(model.getOptionalUniqueModelObject<RunPeriod>());
  EXPECT_EQ(2020, yearDescription.assumedYear());

  EXPECT_EQ((std::vector<std::string>{"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"}),
            YearDescription::validDayofWeekforStartDayValues());
}

TEST_F(EPModelFixture, YearDescription_NewRunPeriodMatchesOpenStudio3) {
  Model model;
  auto runPeriod = model.getUniqueModelObject<RunPeriod>();

  // What the OpenStudio 3.x ForwardTranslator writes for a model without a calendar year
  EXPECT_EQ(2009, runPeriod.getInt(openstudio::RunPeriodFields::BeginYear).get());
  EXPECT_EQ(2009, storedEndYear(runPeriod).get());
  EXPECT_EQ("Thursday", storedWeekday(runPeriod));
  EXPECT_EQ(1, runPeriod.getNumTimePeriodRepeats());

  auto yearDescription = model.getYearDescription();
  ASSERT_TRUE(yearDescription.calendarYear());
  EXPECT_EQ(2009, yearDescription.calendarYear().get());
  EXPECT_EQ(2009, yearDescription.assumedYear());
  EXPECT_EQ("Thursday", yearDescription.dayofWeekforStartDay());
  EXPECT_FALSE(yearDescription.isDayofWeekforStartDayDefaulted());
}

TEST_F(EPModelFixture, YearDescription_BlankFieldsFollowEnergyPlus) {
  Model model;
  auto runPeriod = model.getUniqueModelObject<RunPeriod>();
  blankCalendar(runPeriod);
  auto yearDescription = model.getYearDescription();

  // No year, no weekday: 2017, a Sunday-start year
  EXPECT_FALSE(yearDescription.calendarYear());
  EXPECT_EQ(2017, yearDescription.assumedYear());
  EXPECT_EQ("Sunday", yearDescription.dayofWeekforStartDay());
  EXPECT_TRUE(yearDescription.isDayofWeekforStartDayDefaulted());

  // A weekday describes the begin date, not Jan 1: Jul 1 2013 is a Monday, and Jan 1 2013 a Tuesday
  ASSERT_TRUE(runPeriod.setBeginMonth(7));
  ASSERT_TRUE(runPeriod.setString(openstudio::RunPeriodFields::DayofWeekforStartDay, "Monday"));
  EXPECT_EQ(2013, yearDescription.assumedYear());
  EXPECT_EQ("Tuesday", yearDescription.dayofWeekforStartDay());
  EXPECT_FALSE(yearDescription.calendarYear());

  // A Feb 29 begin date takes a leap year
  ASSERT_TRUE(runPeriod.setBeginMonth(2));
  ASSERT_TRUE(runPeriod.setBeginDayOfMonth(29));
  ASSERT_TRUE(runPeriod.setString(openstudio::RunPeriodFields::DayofWeekforStartDay, ""));
  EXPECT_EQ(2012, yearDescription.assumedYear());
  ASSERT_TRUE(runPeriod.setString(openstudio::RunPeriodFields::DayofWeekforStartDay, "Wednesday"));
  EXPECT_EQ(2012, yearDescription.assumedYear());
  EXPECT_TRUE(yearDescription.isLeapYear());

  // The date setters leave a blank year blank
  EXPECT_FALSE(yearDescription.calendarYear());
  EXPECT_FALSE(storedEndYear(runPeriod));
}

TEST_F(EPModelFixture, YearDescription_LoadKeepsBlankFields) {
  const auto idfPath = openstudio::tempDir() / openstudio::toPath("epmodel-year-description.idf");
  {
    Model model;
    auto runPeriod = model.getUniqueModelObject<RunPeriod>();
    blankCalendar(runPeriod);
    ASSERT_TRUE(model.save(idfPath, true));
  }
  {
    auto loadedModel = Model::load(idfPath);
    ASSERT_TRUE(loadedModel);
    auto runPeriod = loadedModel->getOptionalUniqueModelObject<RunPeriod>();
    ASSERT_TRUE(runPeriod);
    EXPECT_FALSE(loadedModel->getYearDescription().calendarYear());
    EXPECT_FALSE(storedEndYear(*runPeriod));
    EXPECT_EQ("", storedWeekday(*runPeriod));
    EXPECT_EQ(2017, loadedModel->getYearDescription().assumedYear());

    ASSERT_TRUE(loadedModel->getYearDescription().setCalendarYear(2020));
    ASSERT_TRUE(loadedModel->save(idfPath, true));
  }
  {
    auto loadedModel = Model::load(idfPath);
    ASSERT_TRUE(loadedModel);
    ASSERT_TRUE(loadedModel->getYearDescription().calendarYear());
    EXPECT_EQ(2020, loadedModel->getYearDescription().calendarYear().get());
    EXPECT_EQ("Wednesday", loadedModel->getYearDescription().dayofWeekforStartDay());
  }
  openstudio::filesystem::remove(idfPath);
}

TEST_F(EPModelFixture, YearDescription_SetCalendarYear) {
  Model model;
  auto yearDescription = model.getYearDescription();
  auto runPeriod = model.getUniqueModelObject<RunPeriod>();
  ASSERT_TRUE(runPeriod.setNumTimePeriodRepeats(3));
  EXPECT_EQ(2011, storedEndYear(runPeriod).get());

  ASSERT_TRUE(yearDescription.setCalendarYear(2020));
  EXPECT_EQ(2020, yearDescription.calendarYear().get());
  EXPECT_EQ(2020, yearDescription.assumedYear());
  EXPECT_EQ(2022, storedEndYear(runPeriod).get());
  EXPECT_EQ(3, runPeriod.getNumTimePeriodRepeats());
  EXPECT_EQ("Wednesday", storedWeekday(runPeriod));
  EXPECT_EQ("Wednesday", yearDescription.dayofWeekforStartDay());
  EXPECT_TRUE(yearDescription.isLeapYear());
  EXPECT_FALSE(yearDescription.isIsLeapYearDefaulted());

  // Reset stores the new-model year and keeps the repeat count
  yearDescription.resetCalendarYear();
  EXPECT_EQ(2009, yearDescription.calendarYear().get());
  EXPECT_EQ(2011, storedEndYear(runPeriod).get());
  EXPECT_EQ(3, runPeriod.getNumTimePeriodRepeats());
  EXPECT_EQ("Thursday", storedWeekday(runPeriod));

  // Feb 29 is not in 2019
  ASSERT_TRUE(runPeriod.setNumTimePeriodRepeats(1));
  ASSERT_TRUE(yearDescription.setCalendarYear(2020));
  ASSERT_TRUE(runPeriod.setBeginMonth(2));
  ASSERT_TRUE(runPeriod.setBeginDayOfMonth(29));
  EXPECT_EQ("Saturday", storedWeekday(runPeriod));
  EXPECT_FALSE(yearDescription.setCalendarYear(2019));
  EXPECT_EQ(2020, yearDescription.calendarYear().get());
  yearDescription.resetCalendarYear();
  EXPECT_EQ(2008, yearDescription.calendarYear().get());

  // EnergyPlus rejects years before 1583, and openstudio::Date years after 9999
  EXPECT_FALSE(yearDescription.setCalendarYear(1500));
  EXPECT_FALSE(yearDescription.setCalendarYear(10000));
  EXPECT_EQ(2008, yearDescription.calendarYear().get());
}

TEST_F(EPModelFixture, YearDescription_RunPeriodDateSettersKeepCalendar) {
  Model model;
  auto runPeriod = model.getUniqueModelObject<RunPeriod>();

  // Jul 1 2009 is a Wednesday
  ASSERT_TRUE(runPeriod.setBeginMonth(7));
  EXPECT_EQ("Wednesday", storedWeekday(runPeriod));
  EXPECT_EQ(2009, storedEndYear(runPeriod).get());

  // Jul 1 - Jun 30 wraps into 2010 and stays one period
  ASSERT_TRUE(runPeriod.setEndMonth(6));
  ASSERT_TRUE(runPeriod.setEndDayOfMonth(30));
  EXPECT_EQ(2010, storedEndYear(runPeriod).get());
  EXPECT_EQ(1, runPeriod.getNumTimePeriodRepeats());

  ASSERT_TRUE(runPeriod.setNumTimePeriodRepeats(2));
  EXPECT_EQ(2011, storedEndYear(runPeriod).get());
  ASSERT_TRUE(runPeriod.setEndMonth(12));
  ASSERT_TRUE(runPeriod.setEndDayOfMonth(31));
  EXPECT_EQ(2010, storedEndYear(runPeriod).get());
  EXPECT_EQ(2, runPeriod.getNumTimePeriodRepeats());

  // Feb 29 is not in 2009: the weekday is left alone, and EnergyPlus rejects the RunPeriod until the date changes
  ASSERT_TRUE(runPeriod.setBeginMonth(2));
  ASSERT_TRUE(runPeriod.setBeginDayOfMonth(29));
  EXPECT_EQ(2009, model.getYearDescription().calendarYear().get());
  runPeriod.ensureNoLeapDays();
  EXPECT_EQ(28, runPeriod.getBeginDayOfMonth());
  EXPECT_EQ("Saturday", storedWeekday(runPeriod));

  // Apr 31 between setting the month and the day keeps the weekday until the date is valid
  ASSERT_TRUE(runPeriod.setBeginMonth(1));
  ASSERT_TRUE(runPeriod.setBeginDayOfMonth(31));
  ASSERT_TRUE(runPeriod.setBeginMonth(4));
  EXPECT_EQ("Saturday", storedWeekday(runPeriod));
  ASSERT_TRUE(runPeriod.setBeginDayOfMonth(30));
  EXPECT_EQ("Thursday", storedWeekday(runPeriod));
  EXPECT_EQ(2, runPeriod.getNumTimePeriodRepeats());
}

TEST_F(EPModelFixture, YearDescription_RepeatsOnBlankYearUseEnergyPlusYear) {
  Model model;
  auto runPeriod = model.getUniqueModelObject<RunPeriod>();
  blankCalendar(runPeriod);

  ASSERT_TRUE(runPeriod.setNumTimePeriodRepeats(2));
  EXPECT_EQ(2017, model.getYearDescription().calendarYear().get());
  EXPECT_EQ(2018, storedEndYear(runPeriod).get());
  EXPECT_EQ("Sunday", storedWeekday(runPeriod));
}

TEST_F(EPModelFixture, YearDescription_DayOfWeekForStartDay) {
  Model model;
  auto yearDescription = model.getYearDescription();

  // A stored year is re-chosen as Model chooses one without a calendar year: Jan 1 2007 is a Monday
  ASSERT_TRUE(yearDescription.setDayofWeekforStartDay("monday"));
  EXPECT_EQ(2007, yearDescription.calendarYear().get());
  EXPECT_EQ("Monday", yearDescription.dayofWeekforStartDay());
  auto runPeriod = model.getUniqueModelObject<RunPeriod>();
  EXPECT_EQ("Monday", storedWeekday(runPeriod));

  EXPECT_FALSE(yearDescription.setDayofWeekforStartDay("UseWeatherFile"));
  EXPECT_EQ(2007, yearDescription.calendarYear().get());

  yearDescription.resetDayofWeekforStartDay();
  EXPECT_EQ(2009, yearDescription.calendarYear().get());

  // With a blank year, the begin-date weekday is stored and the year stays blank: Jan 1 Monday puts Jul 1 on a Sunday
  blankCalendar(runPeriod);
  ASSERT_TRUE(runPeriod.setBeginMonth(7));
  ASSERT_TRUE(yearDescription.setDayofWeekforStartDay("Monday"));
  EXPECT_FALSE(yearDescription.calendarYear());
  EXPECT_EQ("Sunday", storedWeekday(runPeriod));
  EXPECT_EQ("Monday", yearDescription.dayofWeekforStartDay());
  EXPECT_FALSE(yearDescription.isDayofWeekforStartDayDefaulted());

  yearDescription.resetDayofWeekforStartDay();
  EXPECT_EQ("", storedWeekday(runPeriod));
  EXPECT_TRUE(yearDescription.isDayofWeekforStartDayDefaulted());
  EXPECT_FALSE(yearDescription.calendarYear());
}

TEST_F(EPModelFixture, YearDescription_LeapYear) {
  Model model;
  auto yearDescription = model.getYearDescription();

  // A new model has no weekday in OpenStudio 3.x, which then picks 2008
  ASSERT_TRUE(yearDescription.setIsLeapYear(true));
  EXPECT_EQ(2008, yearDescription.calendarYear().get());
  EXPECT_TRUE(yearDescription.isLeapYear());
  EXPECT_EQ("Tuesday", yearDescription.dayofWeekforStartDay());
  EXPECT_TRUE(yearDescription.setIsLeapYear(true));

  yearDescription.resetIsLeapYear();
  EXPECT_EQ(2009, yearDescription.calendarYear().get());
  EXPECT_FALSE(yearDescription.isLeapYear());

  // A chosen weekday is kept: 1996 is the leap year before 2009 that starts on a Monday
  ASSERT_TRUE(yearDescription.setDayofWeekforStartDay("Monday"));
  ASSERT_TRUE(yearDescription.setIsLeapYear(true));
  EXPECT_EQ(1996, yearDescription.calendarYear().get());
  yearDescription.resetIsLeapYear();
  EXPECT_EQ(2007, yearDescription.calendarYear().get());

  // Only the year carries leap-ness, so a blank year becomes stored
  auto runPeriod = model.getUniqueModelObject<RunPeriod>();
  blankCalendar(runPeriod);
  ASSERT_TRUE(yearDescription.setIsLeapYear(true));
  ASSERT_TRUE(yearDescription.calendarYear());
  EXPECT_TRUE(openstudio::Date::isLeapYear(yearDescription.calendarYear().get()));
  EXPECT_EQ("Sunday", yearDescription.dayofWeekforStartDay());

  // A Feb 29 begin date needs a leap year
  ASSERT_TRUE(runPeriod.setBeginMonth(2));
  ASSERT_TRUE(runPeriod.setBeginDayOfMonth(29));
  EXPECT_FALSE(yearDescription.setIsLeapYear(false));
  EXPECT_TRUE(yearDescription.isLeapYear());
}

TEST_F(EPModelFixture, YearDescription_MakeDate) {
  Model model;
  auto yearDescription = model.getYearDescription();
  ASSERT_TRUE(yearDescription.setCalendarYear(2020));

  EXPECT_EQ(openstudio::Date(openstudio::MonthOfYear::Feb, 29, 2020), yearDescription.makeDate(openstudio::MonthOfYear::Feb, 29));
  EXPECT_EQ(openstudio::Date(openstudio::MonthOfYear::Mar, 1, 2020), yearDescription.makeDate(3, 1));
  EXPECT_EQ(openstudio::Date(openstudio::MonthOfYear::Mar, 8, 2020),
            yearDescription.makeDate(openstudio::NthDayOfWeekInMonth::second, openstudio::DayOfWeek::Sunday, openstudio::MonthOfYear::Mar));
  EXPECT_EQ(openstudio::Date(openstudio::MonthOfYear::Feb, 29, 2020), yearDescription.makeDate(60));
}

TEST_F(EPModelFixture, YearDescription_ScheduleRuleDatesFollowYear) {
  Model model;
  ScheduleRuleset scheduleRuleset(model);
  ScheduleRule rule(scheduleRuleset);
  ASSERT_TRUE(rule.setApplyAllDays(true));
  ASSERT_TRUE(rule.addDateRange(openstudio::Date(openstudio::MonthOfYear::Dec, 31), openstudio::Date(openstudio::MonthOfYear::Jan, 1)));

  ASSERT_TRUE(model.getYearDescription().setCalendarYear(2020));
  ASSERT_TRUE(rule.startDate());
  EXPECT_EQ(openstudio::Date(openstudio::MonthOfYear::Dec, 31, 2020), rule.startDate().get());
  EXPECT_EQ(openstudio::Date(openstudio::MonthOfYear::Jan, 1, 2020), rule.endDate().get());

  // A range that wraps past Dec 31 covers both ends of the year
  const auto startDate = openstudio::Date(openstudio::MonthOfYear::Dec, 30, 2020);
  const auto endDate = openstudio::Date(openstudio::MonthOfYear::Jan, 2, 2020);
  EXPECT_EQ((std::vector<int>{-1, 0, 0, -1}), scheduleRuleset.getActiveRuleIndices(startDate, endDate));

  // A Feb 29 rule outside a leap year falls in the most recent leap year
  ASSERT_TRUE(model.getYearDescription().setCalendarYear(2021));
  rule.resetDateRanges();
  ASSERT_TRUE(rule.addSpecificDate(openstudio::Date(openstudio::MonthOfYear::Feb, 29, 2020)));
  EXPECT_EQ(openstudio::Date(openstudio::MonthOfYear::Feb, 29, 2020), rule.startDate().get());
}

TEST_F(EPModelFixture, YearDescription_DaylightSavingTimeDatesFollowYear) {
  Model model;
  ASSERT_TRUE(model.getYearDescription().setCalendarYear(2020));
  auto dst = model.getUniqueModelObject<RunPeriodControlDaylightSavingTime>();

  EXPECT_EQ(openstudio::Date(openstudio::MonthOfYear::Mar, 8, 2020), dst.startDate());
  EXPECT_EQ(openstudio::Date(openstudio::MonthOfYear::Nov, 1, 2020), dst.endDate());

  ASSERT_TRUE(model.getYearDescription().setCalendarYear(2021));
  EXPECT_EQ(openstudio::Date(openstudio::MonthOfYear::Mar, 14, 2021), dst.startDate());
}
