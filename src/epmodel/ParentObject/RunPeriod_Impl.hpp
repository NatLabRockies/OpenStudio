/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_RUNPERIOD_IMPL_HPP
#define EPMODEL_RUNPERIOD_IMPL_HPP

#include "ParentObject/ParentObject_Impl.hpp"

#include <boost/optional.hpp>

#include <string>

namespace openstudio {
namespace epmodel {

  namespace detail {

    class EPMODEL_API RunPeriod_Impl : public ParentObject_Impl
    {
     public:
      using ParentObject_Impl::ParentObject_Impl;
      virtual ~RunPeriod_Impl() override = default;

      int getBeginMonth() const;
      bool setBeginMonth(int month);

      int getBeginDayOfMonth() const;
      bool setBeginDayOfMonth(int day);

      int getEndMonth() const;
      bool setEndMonth(int month);

      int getEndDayOfMonth() const;
      bool setEndDayOfMonth(int day);

      bool getUseWeatherFileHolidays() const;
      bool setUseWeatherFileHolidays(bool use);

      bool getUseWeatherFileDaylightSavings() const;
      bool setUseWeatherFileDaylightSavings(bool use);

      bool getApplyWeekendHolidayRule() const;
      bool setApplyWeekendHolidayRule(bool apply);

      bool getUseWeatherFileRainInd() const;
      bool setUseWeatherFileRainInd(bool rainInd);

      bool getUseWeatherFileSnowInd() const;
      bool setUseWeatherFileSnowInd(bool snowInd);

      int getNumTimePeriodRepeats() const;
      bool setNumTimePeriodRepeats(int numRepeats);

      void ensureNoLeapDays();

      bool isAnnual() const;
      bool isPartialYear() const;
      bool isRepeated() const;

      /** @name Calendar
       *  The year and start weekday behind epmodel::YearDescription. EnergyPlus stores them only on the RunPeriod. */
      //@{

      /// The stored Begin Year.
      boost::optional<int> beginYear() const;

      /// The stored Day of Week for Start Day: the weekday of the begin date, not of Jan 1.
      boost::optional<std::string> startDayOfWeek() const;

      /// The year EnergyPlus simulates from the stored fields: Begin Year when set, otherwise EnergyPlus's choice.
      int assumedYear() const;

      /// Writes Begin Year, End Year for the repeat count, and the begin-date weekday. Fails if the begin date is not a
      /// valid date in beginYear (for example Feb 29 of a non-leap year) or EnergyPlus rejects the year (before 1583).
      bool setCalendar(int beginYear, int numRepeats);

      /// Stores the begin-date weekday without a year.
      bool setStartDayOfWeek(const std::string& dayOfWeek);

      void resetStartDayOfWeek();

      //@}

     private:
      // The End Year that stores numRepeats for the current begin and end dates
      int endYearFor(int beginYear, int numRepeats) const;

      // Rewrites End Year and the weekday after a begin or end date change, keeping the repeat count
      void refreshCalendar(int numRepeats);

      // Also false for years that EnergyPlus or openstudio::Date reject
      static bool isValidDate(int month, int day, int year);
    };

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio

#endif
