/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "YearDescription.hpp"

#include "Model.hpp"
#include "ParentObject/RunPeriod.hpp"
#include "ParentObject/RunPeriod_Impl.hpp"

#include <utilities/core/Compare.hpp>

#include <exception>

namespace openstudio {
namespace epmodel {

  namespace {

    // The year a new RunPeriod stores, as the OpenStudio 3.x ForwardTranslator writes for a model without a calendar year
    constexpr int newModelYear = 2009;

  }  // namespace

  YearDescription::YearDescription(const Model& model) : m_model(model) {}

  std::vector<std::string> YearDescription::validDayofWeekforStartDayValues() {
    return {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};
  }

  boost::optional<int> YearDescription::calendarYear() const {
    if (auto runPeriod = this->runPeriod()) {
      return runPeriod->getImpl<detail::RunPeriod_Impl>()->beginYear();
    }
    return boost::none;
  }

  std::string YearDescription::dayofWeekforStartDay() const {
    return openstudio::Date(openstudio::MonthOfYear::Jan, 1, assumedYear()).dayOfWeek().valueName();
  }

  bool YearDescription::isDayofWeekforStartDayDefaulted() const {
    if (auto runPeriod = this->runPeriod()) {
      return !runPeriod->getImpl<detail::RunPeriod_Impl>()->startDayOfWeek();
    }
    return true;
  }

  bool YearDescription::isLeapYear() const {
    return openstudio::Date::isLeapYear(assumedYear());
  }

  bool YearDescription::isIsLeapYearDefaulted() const {
    return !calendarYear();
  }

  int YearDescription::assumedYear() const {
    if (auto runPeriod = this->runPeriod()) {
      return runPeriod->getImpl<detail::RunPeriod_Impl>()->assumedYear();
    }
    return newModelYear;
  }

  Model YearDescription::model() const {
    return m_model;
  }

  bool YearDescription::setCalendarYear(int calendarYear) {
    auto runPeriod = getRunPeriod();
    if (!runPeriod.getImpl<detail::RunPeriod_Impl>()->setCalendar(calendarYear, runPeriod.getNumTimePeriodRepeats())) {
      LOG(Warn, "Cannot set calendar year " << calendarYear << ": EnergyPlus requires a year from 1583, and " << runPeriod.briefDescription()
                                            << " begins on " << runPeriod.getBeginMonth() << "/" << runPeriod.getBeginDayOfMonth()
                                            << ", which must be a date in that year.");
      return false;
    }
    return true;
  }

  void YearDescription::resetCalendarYear() {
    // Model's assumedYear() after a reset: setCalendarYear() cleared the weekday and leap flag
    auto runPeriod = getRunPeriod();
    const bool beginsOnLeapDay = (runPeriod.getBeginMonth() == 2) && (runPeriod.getBeginDayOfMonth() == 29);
    const int year = modelAssumedYear(boost::none, beginsOnLeapDay);
    if (!runPeriod.getImpl<detail::RunPeriod_Impl>()->setCalendar(year, runPeriod.getNumTimePeriodRepeats())) {
      LOG(Warn, "Cannot reset the calendar year because " << runPeriod.briefDescription() << " begins on " << runPeriod.getBeginMonth() << "/"
                                                           << runPeriod.getBeginDayOfMonth() << ", which is not a date in " << year << ".");
    }
  }

  bool YearDescription::setDayofWeekforStartDay(const std::string& dayofWeekforStartDay) {
    boost::optional<openstudio::DayOfWeek> jan1DayOfWeek;
    for (const auto& value : validDayofWeekforStartDayValues()) {
      if (openstudio::istringEqual(value, dayofWeekforStartDay)) {
        jan1DayOfWeek = openstudio::DayOfWeek(value);
        break;
      }
    }
    if (!jan1DayOfWeek) {
      LOG(Warn, "Cannot set the day of week for start day to '" << dayofWeekforStartDay
                                                                << "': EnergyPlus accepts Sunday through Saturday, and a blank value for its default.");
      return false;
    }

    auto runPeriod = getRunPeriod();
    auto impl = runPeriod.getImpl<detail::RunPeriod_Impl>();
    const int year = modelAssumedYear(jan1DayOfWeek, isLeapYear());
    bool result = false;
    if (impl->beginYear()) {
      result = impl->setCalendar(year, runPeriod.getNumTimePeriodRepeats());
    } else {
      // Store the weekday of the begin date in a year starting on that weekday; EnergyPlus then chooses a year with the
      // same calendar and the year stays blank
      const int month = runPeriod.getBeginMonth();
      const int day = runPeriod.getBeginDayOfMonth();
      try {
        result = impl->setStartDayOfWeek(openstudio::Date(openstudio::MonthOfYear(month), day, year).dayOfWeek().valueName());
      } catch (const std::exception&) {
        result = false;
      }
    }
    if (!result) {
      LOG(Warn, "Cannot set the day of week for start day to '" << dayofWeekforStartDay << "' because " << runPeriod.briefDescription()
                                                                << " begins on " << runPeriod.getBeginMonth() << "/"
                                                                << runPeriod.getBeginDayOfMonth() << ", which is not a date in " << year << ".");
    }
    return result;
  }

  void YearDescription::resetDayofWeekforStartDay() {
    auto runPeriod = this->runPeriod();
    if (!runPeriod) {
      return;
    }
    auto impl = runPeriod->getImpl<detail::RunPeriod_Impl>();
    if (!impl->beginYear()) {
      impl->resetStartDayOfWeek();
      return;
    }
    // Model's assumedYear() without a weekday
    const int year = modelAssumedYear(boost::none, isLeapYear());
    if (!impl->setCalendar(year, runPeriod->getNumTimePeriodRepeats())) {
      LOG(Warn, "Cannot reset the day of week for start day because " << runPeriod->briefDescription() << " begins on "
                                                                       << runPeriod->getBeginMonth() << "/" << runPeriod->getBeginDayOfMonth()
                                                                       << ", which is not a date in " << year << ".");
    }
  }

  bool YearDescription::setIsLeapYear(bool isLeapYear) {
    if (isLeapYear == this->isLeapYear()) {
      return true;
    }
    auto runPeriod = getRunPeriod();
    if (!isLeapYear && (runPeriod.getBeginMonth() == 2) && (runPeriod.getBeginDayOfMonth() == 29)) {
      LOG(Warn, "Cannot set a non-leap year because " << runPeriod.briefDescription() << " begins on Feb 29.");
      return false;
    }
    // Keep the Jan 1 weekday, as Model's assumedYear() does. Model's default year for the current leap-ness (2009 or
    // 2008) stands for Model without a weekday, as on a new model, so it picks the default year again. Only the year
    // carries leap-ness, so it is stored.
    const int currentYear = assumedYear();
    boost::optional<openstudio::DayOfWeek> jan1DayOfWeek;
    if (currentYear != modelAssumedYear(boost::none, this->isLeapYear())) {
      jan1DayOfWeek = openstudio::Date(openstudio::MonthOfYear::Jan, 1, currentYear).dayOfWeek();
    }
    const int year = modelAssumedYear(jan1DayOfWeek, isLeapYear);
    if (!runPeriod.getImpl<detail::RunPeriod_Impl>()->setCalendar(year, runPeriod.getNumTimePeriodRepeats())) {
      LOG(Warn, "Cannot set " << (isLeapYear ? "a leap" : "a non-leap") << " year because " << runPeriod.briefDescription() << " begins on "
                              << runPeriod.getBeginMonth() << "/" << runPeriod.getBeginDayOfMonth() << ", which is not a date in " << year << ".");
      return false;
    }
    return true;
  }

  void YearDescription::resetIsLeapYear() {
    if (isLeapYear()) {
      setIsLeapYear(false);
    }
  }

  openstudio::Date YearDescription::makeDate(openstudio::MonthOfYear monthOfYear, unsigned dayOfMonth) const {
    return {monthOfYear, dayOfMonth, assumedYear()};
  }

  openstudio::Date YearDescription::makeDate(unsigned monthOfYear, unsigned dayOfMonth) const {
    return makeDate(openstudio::MonthOfYear(monthOfYear), dayOfMonth);
  }

  openstudio::Date YearDescription::makeDate(openstudio::NthDayOfWeekInMonth n, openstudio::DayOfWeek dayOfWeek,
                                             openstudio::MonthOfYear monthOfYear) const {
    return openstudio::Date::fromNthDayOfMonth(n, dayOfWeek, monthOfYear, assumedYear());
  }

  openstudio::Date YearDescription::makeDate(unsigned dayOfYear) const {
    return openstudio::Date::fromDayOfYear(dayOfYear, assumedYear());
  }

  boost::optional<RunPeriod> YearDescription::runPeriod() const {
    return m_model.getOptionalUniqueModelObject<RunPeriod>();
  }

  RunPeriod YearDescription::getRunPeriod() const {
    Model model = m_model;
    return model.getUniqueModelObject<RunPeriod>();
  }

  int YearDescription::modelAssumedYear(boost::optional<openstudio::DayOfWeek> jan1DayOfWeek, bool isLeapYear) {
    openstudio::YearDescription yearDescription;
    yearDescription.isLeapYear = isLeapYear;
    yearDescription.yearStartsOnDayOfWeek = jan1DayOfWeek;
    return yearDescription.assumedYear();
  }

}  // namespace epmodel
}  // namespace openstudio
