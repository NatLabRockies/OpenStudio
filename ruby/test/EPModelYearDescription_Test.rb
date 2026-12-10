########################################################################################################################
#  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
#  See also https://openstudio.net/license
########################################################################################################################

require 'openstudio'
require 'minitest/autorun'

# The year description calls that OpenStudio 3.x measures make on a Model, through the EPModel bindings
class EPModelYearDescription_Test < Minitest::Test
  def test_year_description
    model = OpenStudio::EPModel::Model.new
    assert(model.yearDescription.empty?)

    # getYearDescription creates the RunPeriod, which stores the year EnergyPlus simulates
    year_description = model.getYearDescription
    assert_kind_of(OpenStudio::EPModel::YearDescription, year_description)
    assert(model.getOptionalRunPeriod.is_initialized)
    assert_equal(2009, year_description.assumedYear)
    assert_equal(2009, year_description.calendarYear.get)

    assert(year_description.setCalendarYear(2020))
    assert_equal(2020, model.getYearDescription.calendarYear.get)
    assert_equal(2020, model.yearDescription.get.assumedYear)
    assert_equal('Wednesday', model.getYearDescription.dayofWeekforStartDay)
    assert(model.getYearDescription.isLeapYear)

    # The year and weekday are stored on the RunPeriod
    run_period = model.getRunPeriod
    assert_equal(2020, run_period.getInt(run_period.iddObject.getFieldIndex('Begin Year').get).get)
    assert_equal('Wednesday', run_period.getString(run_period.iddObject.getFieldIndex('Day of Week for Start Day').get).get)

    date = model.getYearDescription.makeDate(OpenStudio::MonthOfYear.new('Feb'), 29)
    assert_equal(2020, date.year)
  end

  def test_dates_follow_year
    model = OpenStudio::EPModel::Model.new
    assert(model.getYearDescription.setCalendarYear(2020))

    dst = model.getRunPeriodControlDaylightSavingTime
    assert(dst.setStartDate('Mar 12'))
    assert_equal(OpenStudio::Date.new(OpenStudio::MonthOfYear.new('Mar'), 12, 2020), dst.startDate)
    assert_equal(OpenStudio::Date.new(OpenStudio::MonthOfYear.new('Nov'), 1, 2020), dst.endDate)

    ruleset = OpenStudio::EPModel::ScheduleRuleset.new(model)
    rule = OpenStudio::EPModel::ScheduleRule.new(ruleset)
    assert(rule.addDateRange(OpenStudio::Date.new(OpenStudio::MonthOfYear.new('Jun'), 1), OpenStudio::Date.new(OpenStudio::MonthOfYear.new('Aug'), 31)))
    assert_equal(2020, rule.startDate.get.year)
  end
end
