/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_YEARDESCRIPTION_HPP
#define EPMODEL_YEARDESCRIPTION_HPP

#include "EPModelAPI.hpp"
#include "Model.hpp"

#include "../utilities/core/Logger.hpp"
#include "../utilities/time/Date.hpp"

#include <boost/optional.hpp>

#include <string>
#include <vector>

namespace openstudio {
namespace epmodel {

  class RunPeriod;

  namespace detail {
    class RunPeriodControlDaylightSavingTime_Impl;
    class ScheduleRule_Impl;
  }  // namespace detail

  /** \brief Describes the calendar year that the simulation and the model's dates follow.
   *
   * \par EnergyPlus object
   * No standalone EnergyPlus object. The year and start weekday are the model's
   * \epobject{group-location-climate-weather-file-access.html#runperiod,RunPeriod} fields
   * <code>Begin Year</code>, <code>End Year</code>, and <code>Day of Week for Start Day</code>. This class reads and
   * writes those fields and is not saved itself.
   *
   * \par Important behavior
   * The year is the one EnergyPlus simulates from the stored fields: Begin Year when set; otherwise the year whose begin
   * date falls on the stored weekday, from EnergyPlus's lookup tables; otherwise 2017 (2012 for a Feb 29 begin date). So
   * with a blank Begin Year and a stored weekday, moving the begin date can change the year. A new RunPeriod stores Begin
   * Year 2009, End Year 2009, and Thursday, which is what the OpenStudio 3.x ForwardTranslator writes for a model without
   * a calendar year; loading never fills blank fields. Storing a year also stores End Year for the repeat count and the
   * begin-date weekday.
   *
   * <code>Model::getYearDescription()</code> creates the RunPeriod if the model has none, as Model creates its
   * YearDescription, so a year read from it is the year EnergyPlus simulates. <code>Model::yearDescription()</code>
   * returns no value without a RunPeriod. Schedule rule and daylight saving dates on a model without a RunPeriod use
   * 2009 and do not create one; EnergyPlus then runs only sizing periods, which use no calendar year. If the RunPeriod
   * is removed later, the getters here report 2009 and the setters create it again.
   *
   * \par OpenStudio Model API
   * The corresponding OpenStudio Model class is <code>openstudio::model::YearDescription</code>.
   * - <b>Not yet available:</b> the unique model object API of Model's <code>ParentObject</code>
   *   (<code>iddObjectType()</code>, <code>children()</code>, handle, <code>remove()</code>, <code>clone()</code>, and
   *   <code>Model::getUniqueModelObject<YearDescription>()</code>); the Model-level forwarding methods
   *   (<code>Model::calendarYear()</code>, <code>Model::setCalendarYear()</code>, <code>Model::makeDate()</code>, and the
   *   rest of that family); and Model's update of Feb 29 dates on other objects when the year stops being a leap year.
   * - <b>Changed:</b> <code>Model::getYearDescription()</code> creates a RunPeriod rather than a YearDescription object,
   *   and <code>Model::yearDescription()</code> returns a value whenever the model has a RunPeriod, including one loaded
   *   from an IDF or created directly. Reading ScheduleRule and RunPeriodControlDaylightSavingTime dates does not create
   *   a RunPeriod, where Model's date getters create its YearDescription.
   * - <b>Changed:</b> <code>calendarYear()</code> returns the RunPeriod's Begin Year, which is 2009 in the RunPeriod
   *   that <code>getYearDescription()</code> creates on a new model, where Model returns no value until a year is set. <code>dayofWeekforStartDay()</code> returns the Jan 1
   *   weekday of <code>assumedYear()</code> (for example Thursday) where Model returns <code>UseWeatherFile</code>, and
   *   <code>isDayofWeekforStartDayDefaulted()</code> is false. <code>assumedYear()</code> and the IDF match the
   *   OpenStudio 3.x ForwardTranslator.
   * - <b>Changed:</b> <code>resetCalendarYear()</code> stores Model's default year (2009, or 2008 for a Feb 29 begin
   *   date) and keeps the repeat count, so <code>calendarYear()</code> still returns a value.
   * - <b>Changed:</b> <code>setDayofWeekforStartDay()</code>, <code>setIsLeapYear()</code>, and their resets also work
   *   with a stored year, where Model returns false once a calendar year is set. They choose the year as Model does
   *   without a calendar year, counting back from 2009 (a year equal to Model's default for its leap-ness counts as no
   *   weekday, as on a new model), and store it, replacing the stored year. With a blank Begin Year,
   *   <code>setDayofWeekforStartDay()</code> stores the matching begin-date weekday and keeps the year blank;
   *   <code>setIsLeapYear()</code> stores a year, because only the year carries leap-ness.
   * - <b>Changed:</b> <code>setDayofWeekforStartDay()</code> rejects <code>UseWeatherFile</code>, which EnergyPlus has
   *   no value for, and <code>validDayofWeekforStartDayValues()</code> lists Sunday through Saturday only.
   *   <code>isIsLeapYearDefaulted()</code> is true when Begin Year is blank or the model has no RunPeriod.
   * - <b>Changed:</b> <code>setCalendarYear()</code> returns false for a year before 1583, which EnergyPlus rejects, or
   *   when the RunPeriod begin date is not a date in that year (Feb 29 of a non-leap year).
   *
   * \par Known limitations
   * Not available from C#, where the name conflicts with the utilities <code>openstudio::YearDescription</code>. A
   * RunPeriod whose begin date is not a valid date in its Begin Year keeps a stale weekday until the date or year
   * changes, and EnergyPlus rejects it. A loaded Begin Year that <code>openstudio::Date</code> cannot represent (before
   * 1400 or after 9999) makes the date methods here and on ScheduleRule throw; EnergyPlus rejects such a year too.
   */
  class EPMODEL_API YearDescription
  {
   public:
    /** @name Static Methods */
    //@{

    /// Sunday through Saturday
    static std::vector<std::string> validDayofWeekforStartDayValues();

    //@}
    /** @name Getters */
    //@{

    /// The stored Begin Year
    boost::optional<int> calendarYear() const;

    /// The weekday of Jan 1 in assumedYear()
    std::string dayofWeekforStartDay() const;

    bool isDayofWeekforStartDayDefaulted() const;

    bool isLeapYear() const;

    bool isIsLeapYearDefaulted() const;

    /// The year EnergyPlus simulates from the stored fields
    int assumedYear() const;

    Model model() const;

    //@}
    /** @name Setters */
    //@{

    bool setCalendarYear(int calendarYear);

    void resetCalendarYear();

    /// The weekday of Jan 1, as in Model
    bool setDayofWeekforStartDay(const std::string& dayofWeekforStartDay);

    void resetDayofWeekforStartDay();

    bool setIsLeapYear(bool isLeapYear);

    void resetIsLeapYear();

    //@}
    /** @name Other */
    //@{

    openstudio::Date makeDate(openstudio::MonthOfYear monthOfYear, unsigned dayOfMonth) const;

    openstudio::Date makeDate(unsigned monthOfYear, unsigned dayOfMonth) const;

    openstudio::Date makeDate(openstudio::NthDayOfWeekInMonth n, openstudio::DayOfWeek dayOfWeek, openstudio::MonthOfYear monthOfYear) const;

    openstudio::Date makeDate(unsigned dayOfYear) const;

    //@}

   protected:
    explicit YearDescription(const Model& model);

    friend class Model;
    // Read dates without creating a RunPeriod
    friend class detail::RunPeriodControlDaylightSavingTime_Impl;
    friend class detail::ScheduleRule_Impl;

   private:
    boost::optional<RunPeriod> runPeriod() const;

    // Creates the RunPeriod, with its new-model calendar, if the model has none
    RunPeriod getRunPeriod() const;

    // The year Model chooses without a calendar year, counting back from 2009
    static int modelAssumedYear(boost::optional<openstudio::DayOfWeek> jan1DayOfWeek, bool isLeapYear);

    Model m_model;

    REGISTER_LOGGER("openstudio.epmodel.YearDescription");
  };

}  // namespace epmodel
}  // namespace openstudio

#endif
