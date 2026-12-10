/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "ParentObject/RunPeriod.hpp"
#include "ParentObject/RunPeriod_Impl.hpp"

#include "Model.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/core/Compare.hpp>
#include <utilities/idd/IddEnums.hxx>
#include <utilities/idd/RunPeriod_FieldEnums.hxx>
#include <utilities/time/Date.hpp>

#include <boost/date_time/gregorian/gregorian.hpp>

#include <array>

namespace openstudio {
namespace epmodel {

  RunPeriod::RunPeriod(const Model& model) : ParentObject(RunPeriod::iddObjectType(), model) {
    OS_ASSERT(getImpl<detail::RunPeriod_Impl>());
    OS_ASSERT(setBeginMonth(1));
    OS_ASSERT(setBeginDayOfMonth(1));
    OS_ASSERT(setEndMonth(12));
    OS_ASSERT(setEndDayOfMonth(31));
    // Like the OpenStudio 3.x ForwardTranslator for a model without a calendar year
    OS_ASSERT(getImpl<detail::RunPeriod_Impl>()->setCalendar(2009, 1));
  }

  RunPeriod::RunPeriod(std::shared_ptr<detail::RunPeriod_Impl> impl) : ParentObject(std::move(impl)) {}

  IddObjectType RunPeriod::iddObjectType() {
    return IddObjectType::RunPeriod;
  }

  int RunPeriod::getBeginMonth() const {
    return getImpl<detail::RunPeriod_Impl>()->getBeginMonth();
  }

  bool RunPeriod::setBeginMonth(int month) {
    return getImpl<detail::RunPeriod_Impl>()->setBeginMonth(month);
  }

  int RunPeriod::getBeginDayOfMonth() const {
    return getImpl<detail::RunPeriod_Impl>()->getBeginDayOfMonth();
  }

  bool RunPeriod::setBeginDayOfMonth(int day) {
    return getImpl<detail::RunPeriod_Impl>()->setBeginDayOfMonth(day);
  }

  int RunPeriod::getEndMonth() const {
    return getImpl<detail::RunPeriod_Impl>()->getEndMonth();
  }

  bool RunPeriod::setEndMonth(int month) {
    return getImpl<detail::RunPeriod_Impl>()->setEndMonth(month);
  }

  int RunPeriod::getEndDayOfMonth() const {
    return getImpl<detail::RunPeriod_Impl>()->getEndDayOfMonth();
  }

  bool RunPeriod::setEndDayOfMonth(int day) {
    return getImpl<detail::RunPeriod_Impl>()->setEndDayOfMonth(day);
  }

  bool RunPeriod::getUseWeatherFileHolidays() const {
    return getImpl<detail::RunPeriod_Impl>()->getUseWeatherFileHolidays();
  }

  bool RunPeriod::setUseWeatherFileHolidays(bool use) {
    return getImpl<detail::RunPeriod_Impl>()->setUseWeatherFileHolidays(use);
  }

  bool RunPeriod::getUseWeatherFileDaylightSavings() const {
    return getImpl<detail::RunPeriod_Impl>()->getUseWeatherFileDaylightSavings();
  }

  bool RunPeriod::setUseWeatherFileDaylightSavings(bool use) {
    return getImpl<detail::RunPeriod_Impl>()->setUseWeatherFileDaylightSavings(use);
  }

  bool RunPeriod::getApplyWeekendHolidayRule() const {
    return getImpl<detail::RunPeriod_Impl>()->getApplyWeekendHolidayRule();
  }

  bool RunPeriod::setApplyWeekendHolidayRule(bool apply) {
    return getImpl<detail::RunPeriod_Impl>()->setApplyWeekendHolidayRule(apply);
  }

  bool RunPeriod::getUseWeatherFileRainInd() const {
    return getImpl<detail::RunPeriod_Impl>()->getUseWeatherFileRainInd();
  }

  bool RunPeriod::setUseWeatherFileRainInd(bool rainInd) {
    return getImpl<detail::RunPeriod_Impl>()->setUseWeatherFileRainInd(rainInd);
  }

  bool RunPeriod::getUseWeatherFileSnowInd() const {
    return getImpl<detail::RunPeriod_Impl>()->getUseWeatherFileSnowInd();
  }

  bool RunPeriod::setUseWeatherFileSnowInd(bool snowInd) {
    return getImpl<detail::RunPeriod_Impl>()->setUseWeatherFileSnowInd(snowInd);
  }

  int RunPeriod::getNumTimePeriodRepeats() const {
    return getImpl<detail::RunPeriod_Impl>()->getNumTimePeriodRepeats();
  }

  bool RunPeriod::setNumTimePeriodRepeats(int numRepeats) {
    return getImpl<detail::RunPeriod_Impl>()->setNumTimePeriodRepeats(numRepeats);
  }

  void RunPeriod::ensureNoLeapDays() {
    getImpl<detail::RunPeriod_Impl>()->ensureNoLeapDays();
  }

  bool RunPeriod::isAnnual() const {
    return getImpl<detail::RunPeriod_Impl>()->isAnnual();
  }

  bool RunPeriod::isPartialYear() const {
    return getImpl<detail::RunPeriod_Impl>()->isPartialYear();
  }

  bool RunPeriod::isRepeated() const {
    return getImpl<detail::RunPeriod_Impl>()->isRepeated();
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    int RunPeriod_Impl::getBeginMonth() const {
      const auto value = getInt(openstudio::RunPeriodFields::BeginMonth, true);
      OS_ASSERT(value);
      return *value;
    }

    bool RunPeriod_Impl::setBeginMonth(int month) {
      const int numRepeats = getNumTimePeriodRepeats();
      const bool result = setInt(openstudio::RunPeriodFields::BeginMonth, month);
      if (result) {
        refreshCalendar(numRepeats);
      }
      return result;
    }

    int RunPeriod_Impl::getBeginDayOfMonth() const {
      const auto value = getInt(openstudio::RunPeriodFields::BeginDayofMonth, true);
      OS_ASSERT(value);
      return *value;
    }

    bool RunPeriod_Impl::setBeginDayOfMonth(int day) {
      const int numRepeats = getNumTimePeriodRepeats();
      const bool result = setInt(openstudio::RunPeriodFields::BeginDayofMonth, day);
      if (result) {
        refreshCalendar(numRepeats);
      }
      return result;
    }

    int RunPeriod_Impl::getEndMonth() const {
      const auto value = getInt(openstudio::RunPeriodFields::EndMonth, true);
      OS_ASSERT(value);
      return *value;
    }

    bool RunPeriod_Impl::setEndMonth(int month) {
      const int numRepeats = getNumTimePeriodRepeats();
      const bool result = setInt(openstudio::RunPeriodFields::EndMonth, month);
      if (result) {
        refreshCalendar(numRepeats);
      }
      return result;
    }

    int RunPeriod_Impl::getEndDayOfMonth() const {
      const auto value = getInt(openstudio::RunPeriodFields::EndDayofMonth, true);
      OS_ASSERT(value);
      return *value;
    }

    bool RunPeriod_Impl::setEndDayOfMonth(int day) {
      const int numRepeats = getNumTimePeriodRepeats();
      const bool result = setInt(openstudio::RunPeriodFields::EndDayofMonth, day);
      if (result) {
        refreshCalendar(numRepeats);
      }
      return result;
    }

    bool RunPeriod_Impl::getUseWeatherFileHolidays() const {
      const auto value = getString(openstudio::RunPeriodFields::UseWeatherFileHolidaysandSpecialDays, true);
      OS_ASSERT(value);
      return openstudio::istringEqual(*value, "Yes");
    }

    bool RunPeriod_Impl::setUseWeatherFileHolidays(bool use) {
      const bool result = setString(openstudio::RunPeriodFields::UseWeatherFileHolidaysandSpecialDays, use ? "Yes" : "No");
      OS_ASSERT(result);
      return result;
    }

    bool RunPeriod_Impl::getUseWeatherFileDaylightSavings() const {
      const auto value = getString(openstudio::RunPeriodFields::UseWeatherFileDaylightSavingPeriod, true);
      OS_ASSERT(value);
      return openstudio::istringEqual(*value, "Yes");
    }

    bool RunPeriod_Impl::setUseWeatherFileDaylightSavings(bool use) {
      const bool result = setString(openstudio::RunPeriodFields::UseWeatherFileDaylightSavingPeriod, use ? "Yes" : "No");
      OS_ASSERT(result);
      return result;
    }

    bool RunPeriod_Impl::getApplyWeekendHolidayRule() const {
      const auto value = getString(openstudio::RunPeriodFields::ApplyWeekendHolidayRule, true);
      OS_ASSERT(value);
      return openstudio::istringEqual(*value, "Yes");
    }

    bool RunPeriod_Impl::setApplyWeekendHolidayRule(bool apply) {
      const bool result = setString(openstudio::RunPeriodFields::ApplyWeekendHolidayRule, apply ? "Yes" : "No");
      OS_ASSERT(result);
      return result;
    }

    bool RunPeriod_Impl::getUseWeatherFileRainInd() const {
      const auto value = getString(openstudio::RunPeriodFields::UseWeatherFileRainIndicators, true);
      OS_ASSERT(value);
      return openstudio::istringEqual(*value, "Yes");
    }

    bool RunPeriod_Impl::setUseWeatherFileRainInd(bool rainInd) {
      const bool result = setString(openstudio::RunPeriodFields::UseWeatherFileRainIndicators, rainInd ? "Yes" : "No");
      OS_ASSERT(result);
      return result;
    }

    bool RunPeriod_Impl::getUseWeatherFileSnowInd() const {
      const auto value = getString(openstudio::RunPeriodFields::UseWeatherFileSnowIndicators, true);
      OS_ASSERT(value);
      return openstudio::istringEqual(*value, "Yes");
    }

    bool RunPeriod_Impl::setUseWeatherFileSnowInd(bool snowInd) {
      const bool result = setString(openstudio::RunPeriodFields::UseWeatherFileSnowIndicators, snowInd ? "Yes" : "No");
      OS_ASSERT(result);
      return result;
    }

    int RunPeriod_Impl::getNumTimePeriodRepeats() const {
      const auto beginYear = getInt(openstudio::RunPeriodFields::BeginYear, false);
      const auto endYear = getInt(openstudio::RunPeriodFields::EndYear, false);
      if (!beginYear || !endYear) {
        return 1;
      }

      const bool wrapsYear = (getEndMonth() < getBeginMonth()) || ((getEndMonth() == getBeginMonth()) && (getEndDayOfMonth() < getBeginDayOfMonth()));
      const int repeats = wrapsYear ? (*endYear - *beginYear) : (*endYear - *beginYear + 1);
      return repeats > 0 ? repeats : 1;
    }

    bool RunPeriod_Impl::setNumTimePeriodRepeats(int numRepeats) {
      if (numRepeats < 1) {
        return false;
      }

      // Repeats are stored as the span between Begin Year and End Year. A blank Begin Year takes the year EnergyPlus
      // would simulate, so storing it does not change the calendar.
      const int year = beginYear().value_or(assumedYear());
      if (setCalendar(year, numRepeats)) {
        return true;
      }
      // The begin date is not a valid date in the stored year (for example Feb 29 of a non-leap year): store the years only
      bool result = setInt(openstudio::RunPeriodFields::BeginYear, year);
      result = setInt(openstudio::RunPeriodFields::EndYear, endYearFor(year, numRepeats)) && result;
      return result;
    }

    void RunPeriod_Impl::ensureNoLeapDays() {
      if ((getBeginMonth() == 2) && (getBeginDayOfMonth() == 29)) {
        OS_ASSERT(setBeginDayOfMonth(28));
      }

      if ((getEndMonth() == 2) && (getEndDayOfMonth() == 29)) {
        OS_ASSERT(setEndDayOfMonth(28));
      }
    }

    bool RunPeriod_Impl::isAnnual() const {
      return (getBeginMonth() == 1) && (getBeginDayOfMonth() == 1) && (getEndMonth() == 12) && (getEndDayOfMonth() == 31);
    }

    bool RunPeriod_Impl::isPartialYear() const {
      return !isAnnual();
    }

    bool RunPeriod_Impl::isRepeated() const {
      return (getNumTimePeriodRepeats() > 1);
    }

    boost::optional<int> RunPeriod_Impl::beginYear() const {
      return getInt(openstudio::RunPeriodFields::BeginYear, false);
    }

    boost::optional<std::string> RunPeriod_Impl::startDayOfWeek() const {
      return getString(openstudio::RunPeriodFields::DayofWeekforStartDay, false, true);
    }

    int RunPeriod_Impl::assumedYear() const {
      if (auto year = beginYear()) {
        return *year;
      }

      // EnergyPlus's choice for a blank Begin Year (WeatherManager.cc): the year from its lookup table whose begin date
      // falls on the stored weekday, or 2017 (2012 for a Feb 29 begin date) without one. Each table holds one year per
      // Jan 1 weekday, so exactly one entry matches.
      const int month = getBeginMonth();
      const int day = getBeginDayOfMonth();
      const bool leapDay = (month == 2) && (day == 29);
      const int defaultYear = leapDay ? 2012 : 2017;
      if (auto weekday = startDayOfWeek(); weekday && isValidDate(month, day, defaultYear)) {
        static constexpr std::array<int, 7> years{2017, 2007, 2013, 2014, 2015, 2010, 2011};
        static constexpr std::array<int, 7> leapYears{2012, 1996, 2008, 1992, 2004, 2016, 2000};
        for (const int year : leapDay ? leapYears : years) {
          if (openstudio::istringEqual(openstudio::Date(openstudio::MonthOfYear(month), day, year).dayOfWeek().valueName(), *weekday)) {
            return year;
          }
        }
      }
      return defaultYear;
    }

    bool RunPeriod_Impl::setCalendar(int beginYear, int numRepeats) {
      const int month = getBeginMonth();
      const int day = getBeginDayOfMonth();
      if ((numRepeats < 1) || !isValidDate(month, day, beginYear)) {
        return false;
      }
      const std::string weekday = openstudio::Date(openstudio::MonthOfYear(month), day, beginYear).dayOfWeek().valueName();
      bool result = setInt(openstudio::RunPeriodFields::BeginYear, beginYear);
      result = setInt(openstudio::RunPeriodFields::EndYear, endYearFor(beginYear, numRepeats)) && result;
      result = setString(openstudio::RunPeriodFields::DayofWeekforStartDay, weekday) && result;
      return result;
    }

    bool RunPeriod_Impl::setStartDayOfWeek(const std::string& dayOfWeek) {
      return setString(openstudio::RunPeriodFields::DayofWeekforStartDay, dayOfWeek);
    }

    void RunPeriod_Impl::resetStartDayOfWeek() {
      const bool result = setString(openstudio::RunPeriodFields::DayofWeekforStartDay, "");
      OS_ASSERT(result);
    }

    int RunPeriod_Impl::endYearFor(int beginYear, int numRepeats) const {
      const bool wrapsYear = (getEndMonth() < getBeginMonth()) || ((getEndMonth() == getBeginMonth()) && (getEndDayOfMonth() < getBeginDayOfMonth()));
      return wrapsYear ? (beginYear + numRepeats) : (beginYear + numRepeats - 1);
    }

    void RunPeriod_Impl::refreshCalendar(int numRepeats) {
      const auto year = beginYear();
      if (!year || setCalendar(*year, numRepeats)) {
        return;
      }
      // The begin date is not a valid date in the stored year (for example Feb 29 of a non-leap year, or Apr 31 between
      // setting the month and the day), so the weekday cannot follow it. EnergyPlus rejects such a RunPeriod until the
      // date or year changes.
      const bool result = setInt(openstudio::RunPeriodFields::EndYear, endYearFor(*year, numRepeats));
      OS_ASSERT(result);
    }

    bool RunPeriod_Impl::isValidDate(int month, int day, int year) {
      // EnergyPlus rejects start years before the Gregorian calendar; openstudio::Date accepts years up to 9999
      if ((year < 1583) || (year > 9999) || (month < 1) || (month > 12) || (day < 1)) {
        return false;
      }
      return day <= static_cast<int>(boost::gregorian::gregorian_calendar::end_of_month_day(year, month));
    }

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio
