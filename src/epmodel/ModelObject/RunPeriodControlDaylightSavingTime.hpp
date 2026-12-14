/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_RUNPERIODCONTROLDAYLIGHTSAVINGTIME_HPP
#define EPMODEL_RUNPERIODCONTROLDAYLIGHTSAVINGTIME_HPP

#include "EPModelAPI.hpp"
#include "ModelObject.hpp"

#include <utilities/idd/IddEnums.hxx>
#include <utilities/time/Date.hpp>

#include <boost/optional.hpp>

#include <memory>
#include <string>

namespace openstudio {
namespace epmodel {

  class Model;

  namespace detail {
    class RunPeriodControlDaylightSavingTime_Impl;
  }

  /** \brief RunPeriodControlDaylightSavingTime.
   *
   * \par EnergyPlus object
   * \epobject{group-location-climate-weather-file-access.html#runperiodcontroldaylightsavingtime,RunPeriodControl:DaylightSavingTime}.
   *
   * \par Important behavior
   * The start and end dates are stored as EnergyPlus date text (for example <code>3/12</code>, <code>Mar 12</code>, or
   * <code>2nd Sunday in March</code>). The getters return them in the model's YearDescription::assumedYear(), or 2009
   * without a RunPeriod; reading them does not create a RunPeriod, where Model's getters create its YearDescription.
   *
   * \par OpenStudio Model API
   * The corresponding OpenStudio Model class is <code>openstudio::model::RunPeriodControlDaylightSavingTime</code>.
   * <code>ensureNoLeapDays()</code> is not exposed; Model's only logs that it is not implemented.
   *
   * \par Known limitations
   * As in Model, startDate() and endDate() throw for stored text that is not one of the EnergyPlus date forms, which
   * the string setters reject.
   */
  class EPMODEL_API RunPeriodControlDaylightSavingTime : public ModelObject
  {
   public:
    static constexpr bool is_unique = true;  // This is a Unique ModelObject

    virtual ~RunPeriodControlDaylightSavingTime() override = default;
    RunPeriodControlDaylightSavingTime(const RunPeriodControlDaylightSavingTime& other) = default;
    RunPeriodControlDaylightSavingTime(RunPeriodControlDaylightSavingTime&& other) = default;
    RunPeriodControlDaylightSavingTime& operator=(const RunPeriodControlDaylightSavingTime&) = default;
    RunPeriodControlDaylightSavingTime& operator=(RunPeriodControlDaylightSavingTime&&) = default;

    static IddObjectType iddObjectType();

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

   protected:
    explicit RunPeriodControlDaylightSavingTime(const Model& model);

    using ImplType = detail::RunPeriodControlDaylightSavingTime_Impl;

    friend class Model;
    friend class openstudio::IdfObject;
    friend class openstudio::detail::IdfObject_Impl;

    explicit RunPeriodControlDaylightSavingTime(std::shared_ptr<detail::RunPeriodControlDaylightSavingTime_Impl> impl);
  };

}  // namespace epmodel
}  // namespace openstudio

#endif
