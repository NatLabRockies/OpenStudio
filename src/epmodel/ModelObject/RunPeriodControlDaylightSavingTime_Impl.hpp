/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_RUNPERIODCONTROLDAYLIGHTSAVINGTIME_IMPL_HPP
#define EPMODEL_RUNPERIODCONTROLDAYLIGHTSAVINGTIME_IMPL_HPP

#include "ModelObject_Impl.hpp"

namespace openstudio {
namespace epmodel {

  namespace detail {

    class EPMODEL_API RunPeriodControlDaylightSavingTime_Impl : public ModelObject_Impl
    {
     public:
      using ModelObject_Impl::ModelObject_Impl;
      virtual ~RunPeriodControlDaylightSavingTime_Impl() override = default;

      openstudio::Date startDate() const;
      boost::optional<openstudio::NthDayOfWeekInMonth> startNthDayOfWeekInMonth() const;
      openstudio::Date endDate() const;
      boost::optional<openstudio::NthDayOfWeekInMonth> endNthDayOfWeekInMonth() const;

      bool setStartDate(const std::string& startDate);
      bool setStartDate(const openstudio::MonthOfYear& monthOfYear, unsigned day);
      bool setStartDate(const openstudio::NthDayOfWeekInMonth& nth, const openstudio::DayOfWeek& dayOfWeek, const openstudio::MonthOfYear& monthOfYear);
      bool setEndDate(const std::string& endDate);
      bool setEndDate(const openstudio::MonthOfYear& monthOfYear, unsigned day);
      bool setEndDate(const openstudio::NthDayOfWeekInMonth& nth, const openstudio::DayOfWeek& dayOfWeek, const openstudio::MonthOfYear& monthOfYear);

     private:
      // The date for EnergyPlus date text in the model's assumed year; throws for other text, as Model does
      openstudio::Date getDate(const std::string& text) const;

      REGISTER_LOGGER("openstudio.epmodel.RunPeriodControlDaylightSavingTime");
    };

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio

#endif
