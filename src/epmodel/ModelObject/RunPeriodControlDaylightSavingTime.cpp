/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "RunPeriodControlDaylightSavingTime.hpp"
#include "RunPeriodControlDaylightSavingTime_Impl.hpp"

#include "Model.hpp"
#include "YearDescription.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/idd/IddEnums.hxx>
#include <utilities/idd/RunPeriodControl_DaylightSavingTime_FieldEnums.hxx>

#include <boost/lexical_cast.hpp>
#include <boost/regex.hpp>

#include <sstream>

namespace openstudio {
namespace epmodel {

  RunPeriodControlDaylightSavingTime::RunPeriodControlDaylightSavingTime(const Model& model)
    : ModelObject(RunPeriodControlDaylightSavingTime::iddObjectType(), model) {
    OS_ASSERT(getImpl<detail::RunPeriodControlDaylightSavingTime_Impl>());
    OS_ASSERT(setStartDate("2nd Sunday in March"));
    OS_ASSERT(setEndDate("1st Sunday in November"));
  }

  RunPeriodControlDaylightSavingTime::RunPeriodControlDaylightSavingTime(std::shared_ptr<detail::RunPeriodControlDaylightSavingTime_Impl> impl)
    : ModelObject(std::move(impl)) {}

  IddObjectType RunPeriodControlDaylightSavingTime::iddObjectType() {
    return IddObjectType::RunPeriodControl_DaylightSavingTime;
  }

  openstudio::Date RunPeriodControlDaylightSavingTime::startDate() const {
    return getImpl<detail::RunPeriodControlDaylightSavingTime_Impl>()->startDate();
  }

  boost::optional<openstudio::NthDayOfWeekInMonth> RunPeriodControlDaylightSavingTime::startNthDayOfWeekInMonth() const {
    return getImpl<detail::RunPeriodControlDaylightSavingTime_Impl>()->startNthDayOfWeekInMonth();
  }

  openstudio::Date RunPeriodControlDaylightSavingTime::endDate() const {
    return getImpl<detail::RunPeriodControlDaylightSavingTime_Impl>()->endDate();
  }

  boost::optional<openstudio::NthDayOfWeekInMonth> RunPeriodControlDaylightSavingTime::endNthDayOfWeekInMonth() const {
    return getImpl<detail::RunPeriodControlDaylightSavingTime_Impl>()->endNthDayOfWeekInMonth();
  }

  bool RunPeriodControlDaylightSavingTime::setStartDate(const std::string& startDate) {
    return getImpl<detail::RunPeriodControlDaylightSavingTime_Impl>()->setStartDate(startDate);
  }

  bool RunPeriodControlDaylightSavingTime::setStartDate(const openstudio::MonthOfYear& monthOfYear, unsigned day) {
    return getImpl<detail::RunPeriodControlDaylightSavingTime_Impl>()->setStartDate(monthOfYear, day);
  }

  bool RunPeriodControlDaylightSavingTime::setStartDate(const openstudio::NthDayOfWeekInMonth& nth, const openstudio::DayOfWeek& dayOfWeek,
                                                        const openstudio::MonthOfYear& monthOfYear) {
    return getImpl<detail::RunPeriodControlDaylightSavingTime_Impl>()->setStartDate(nth, dayOfWeek, monthOfYear);
  }

  bool RunPeriodControlDaylightSavingTime::setEndDate(const std::string& endDate) {
    return getImpl<detail::RunPeriodControlDaylightSavingTime_Impl>()->setEndDate(endDate);
  }

  bool RunPeriodControlDaylightSavingTime::setEndDate(const openstudio::MonthOfYear& monthOfYear, unsigned day) {
    return getImpl<detail::RunPeriodControlDaylightSavingTime_Impl>()->setEndDate(monthOfYear, day);
  }

  bool RunPeriodControlDaylightSavingTime::setEndDate(const openstudio::NthDayOfWeekInMonth& nth, const openstudio::DayOfWeek& dayOfWeek,
                                                      const openstudio::MonthOfYear& monthOfYear) {
    return getImpl<detail::RunPeriodControlDaylightSavingTime_Impl>()->setEndDate(nth, dayOfWeek, monthOfYear);
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    namespace {

      constexpr const char* monthPattern =
        "Jan|Feb|Mar|Apr|May|Jun|Jul|Aug|Sep|Oct|Nov|Dec|January|February|March|April|May|June|July|August|September|October|"
        "November|December";

      // <Nth> <Weekday> in <Month>
      const boost::regex& nthDayPattern() {
        static const boost::regex result(std::string("(1|2|3|4|5|1st|2nd|3rd|4th|5th|Last)\\s+(Sun|Mon|Tue|Wed|Thu|Fri|Sat|Sunday|Monday|"
                                                     "Tuesday|Wednesday|Thursday|Friday|Saturday)\\s+in\\s+(")
                                           + monthPattern + ")",
                                         boost::regex::icase);
        return result;
      }

      boost::optional<openstudio::NthDayOfWeekInMonth> nthDayOfWeekInMonthFor(const std::string& text) {
        boost::smatch matches;
        if (boost::regex_search(text, matches, nthDayPattern())) {
          return openstudio::nthDayOfWeekInMonth(std::string(matches[1].first, matches[1].second));
        }
        return boost::none;
      }

      std::string nthDayText(const openstudio::NthDayOfWeekInMonth& nth, const openstudio::DayOfWeek& dayOfWeek,
                             const openstudio::MonthOfYear& monthOfYear) {
        std::stringstream ss;
        switch (nth.value()) {
          case openstudio::NthDayOfWeekInMonth::first:
            ss << "1st";
            break;
          case openstudio::NthDayOfWeekInMonth::second:
            ss << "2nd";
            break;
          case openstudio::NthDayOfWeekInMonth::third:
            ss << "3rd";
            break;
          case openstudio::NthDayOfWeekInMonth::fourth:
            ss << "4th";
            break;
          case openstudio::NthDayOfWeekInMonth::fifth:
            ss << "Last";
            break;
          default:
            OS_ASSERT(false);
        }
        ss << " " << dayOfWeek.valueName() << " in " << monthOfYear.valueDescription();
        return ss.str();
      }

    }  // namespace

    openstudio::Date RunPeriodControlDaylightSavingTime_Impl::startDate() const {
      const auto text = getString(openstudio::RunPeriodControl_DaylightSavingTimeFields::StartDate, true);
      OS_ASSERT(text);
      return getDate(*text);
    }

    boost::optional<openstudio::NthDayOfWeekInMonth> RunPeriodControlDaylightSavingTime_Impl::startNthDayOfWeekInMonth() const {
      const auto text = getString(openstudio::RunPeriodControl_DaylightSavingTimeFields::StartDate, true);
      OS_ASSERT(text);
      return nthDayOfWeekInMonthFor(*text);
    }

    openstudio::Date RunPeriodControlDaylightSavingTime_Impl::endDate() const {
      const auto text = getString(openstudio::RunPeriodControl_DaylightSavingTimeFields::EndDate, true);
      OS_ASSERT(text);
      return getDate(*text);
    }

    boost::optional<openstudio::NthDayOfWeekInMonth> RunPeriodControlDaylightSavingTime_Impl::endNthDayOfWeekInMonth() const {
      const auto text = getString(openstudio::RunPeriodControl_DaylightSavingTimeFields::EndDate, true);
      OS_ASSERT(text);
      return nthDayOfWeekInMonthFor(*text);
    }

    bool RunPeriodControlDaylightSavingTime_Impl::setStartDate(const std::string& startDate) {
      try {
        getDate(startDate);
      } catch (const std::exception&) {
        return false;
      }
      return setString(openstudio::RunPeriodControl_DaylightSavingTimeFields::StartDate, startDate);
    }

    bool RunPeriodControlDaylightSavingTime_Impl::setStartDate(const openstudio::MonthOfYear& monthOfYear, unsigned day) {
      std::stringstream ss;
      ss << monthOfYear.value() << "/" << day;
      return setString(openstudio::RunPeriodControl_DaylightSavingTimeFields::StartDate, ss.str());
    }

    bool RunPeriodControlDaylightSavingTime_Impl::setStartDate(const openstudio::NthDayOfWeekInMonth& nth, const openstudio::DayOfWeek& dayOfWeek,
                                                               const openstudio::MonthOfYear& monthOfYear) {
      return setString(openstudio::RunPeriodControl_DaylightSavingTimeFields::StartDate, nthDayText(nth, dayOfWeek, monthOfYear));
    }

    bool RunPeriodControlDaylightSavingTime_Impl::setEndDate(const std::string& endDate) {
      try {
        getDate(endDate);
      } catch (const std::exception&) {
        return false;
      }
      return setString(openstudio::RunPeriodControl_DaylightSavingTimeFields::EndDate, endDate);
    }

    bool RunPeriodControlDaylightSavingTime_Impl::setEndDate(const openstudio::MonthOfYear& monthOfYear, unsigned day) {
      std::stringstream ss;
      ss << monthOfYear.value() << "/" << day;
      return setString(openstudio::RunPeriodControl_DaylightSavingTimeFields::EndDate, ss.str());
    }

    bool RunPeriodControlDaylightSavingTime_Impl::setEndDate(const openstudio::NthDayOfWeekInMonth& nth, const openstudio::DayOfWeek& dayOfWeek,
                                                             const openstudio::MonthOfYear& monthOfYear) {
      return setString(openstudio::RunPeriodControl_DaylightSavingTimeFields::EndDate, nthDayText(nth, dayOfWeek, monthOfYear));
    }

    openstudio::Date RunPeriodControlDaylightSavingTime_Impl::getDate(const std::string& text) const {
      // The EnergyPlus date forms, parsed as Model does
      const auto yearDescription = model().getYearDescription();
      boost::smatch matches;
      if (boost::regex_search(text, matches, boost::regex("(\\d+)\\s?\\/\\s?(\\d+)"))) {
        const auto month = boost::lexical_cast<unsigned>(std::string(matches[1].first, matches[1].second));
        const auto day = boost::lexical_cast<unsigned>(std::string(matches[2].first, matches[2].second));
        return yearDescription.makeDate(openstudio::MonthOfYear(month), day);
      }
      if (boost::regex_search(text, matches, boost::regex(std::string("(\\d+)\\s+(") + monthPattern + ")", boost::regex::icase))) {
        const auto day = boost::lexical_cast<unsigned>(std::string(matches[1].first, matches[1].second));
        return yearDescription.makeDate(openstudio::monthOfYear(std::string(matches[2].first, matches[2].second)), day);
      }
      if (boost::regex_search(text, matches, boost::regex(std::string("(") + monthPattern + ")\\s+(\\d+)", boost::regex::icase))) {
        const auto day = boost::lexical_cast<unsigned>(std::string(matches[2].first, matches[2].second));
        return yearDescription.makeDate(openstudio::monthOfYear(std::string(matches[1].first, matches[1].second)), day);
      }
      if (boost::regex_search(text, matches, nthDayPattern())) {
        return yearDescription.makeDate(openstudio::nthDayOfWeekInMonth(std::string(matches[1].first, matches[1].second)),
                                        openstudio::dayOfWeek(std::string(matches[2].first, matches[2].second)),
                                        openstudio::monthOfYear(std::string(matches[3].first, matches[3].second)));
      }
      LOG_AND_THROW("Could not determine a date for '" << text << "' on " << briefDescription() << ".");
      return {};
    }

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio
