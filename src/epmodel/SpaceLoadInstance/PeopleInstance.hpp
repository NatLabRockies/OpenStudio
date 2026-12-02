/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_PEOPLEINSTANCE_HPP
#define EPMODEL_PEOPLEINSTANCE_HPP

#include "EPModelAPI.hpp"
#include "SpaceLoadInstance.hpp"

#include <utilities/idd/IddEnums.hxx>

#include <boost/optional.hpp>

#include <memory>
#include <string>
#include <vector>

namespace openstudio {
namespace epmodel {

  class PeopleDefinition;
  class Schedule;

  namespace detail {
    class PeopleInstance_Impl;
  }

  /** \brief Places occupants, described by a PeopleDefinition, in a space.
   *
   * \par EnergyPlus object
   * \epobject{group-internal-gains-people-lights-other.html#peopleinstance,People:Instance}
   *
   * \par Important behavior
   * EnergyPlus requires a number of people schedule and an activity level schedule. New instances use the model's always-on
   * discrete schedule for the number of people, and a shared constant activity level schedule of 120 W/person named
   * defaultActivityLevelScheduleName(). Loading attaches the same schedules to an instance whose fields are blank.
   *
   * \par OpenStudio Model API
   * The corresponding OpenStudio Model class is <code>openstudio::model::People</code>. EPModel keeps the
   * <code>People</code> name for the legacy combined EnergyPlus <code>People</code> object.
   * <b>Changed:</b> the schedule getters return only the directly assigned schedule, since EPModel has no default schedule
   * sets. <code>resetNumberofPeopleSchedule()</code> and <code>resetActivityLevelSchedule()</code> assign the defaults
   * above instead of leaving the required fields blank. <code>spaceFloorAreaPerPerson()</code> and
   * <code>getFloorAreaPerPerson()</code> divide by the multiplier.
   * <b>Added:</b> <code>defaultActivityLevelScheduleName()</code>.
   * <b>Not yet available:</b> the life-cycle cost and EMS methods.
   *
   * \par Known limitations
   * See SpaceLoad for parent assignment limitations. The 120 W/person activity level default is a placeholder until
   * EPModel has default schedule sets.
   */
  class EPMODEL_API PeopleInstance : public SpaceLoadInstance
  {
   public:
    explicit PeopleInstance(const PeopleDefinition& peopleDefinition);

    virtual ~PeopleInstance() override = default;
    PeopleInstance(const PeopleInstance& other) = default;
    PeopleInstance(PeopleInstance&& other) = default;
    PeopleInstance& operator=(const PeopleInstance&) = default;
    PeopleInstance& operator=(PeopleInstance&&) = default;

    static IddObjectType iddObjectType();

    static std::vector<std::string> clothingInsulationCalculationMethodValues();

    /** Name of the shared 120 W/person activity level schedule used when none is assigned. */
    static std::string defaultActivityLevelScheduleName();

    PeopleDefinition peopleDefinition() const;
    bool setPeopleDefinition(const PeopleDefinition& definition);

    boost::optional<Schedule> numberofPeopleSchedule() const;
    bool isNumberofPeopleScheduleDefaulted() const;
    bool setNumberofPeopleSchedule(Schedule& schedule);
    void resetNumberofPeopleSchedule();

    boost::optional<Schedule> activityLevelSchedule() const;
    bool isActivityLevelScheduleDefaulted() const;
    bool setActivityLevelSchedule(Schedule& schedule);
    void resetActivityLevelSchedule();

    boost::optional<Schedule> workEfficiencySchedule() const;
    bool setWorkEfficiencySchedule(Schedule& schedule);
    void resetWorkEfficiencySchedule();

    std::string clothingInsulationCalculationMethod() const;
    bool setClothingInsulationCalculationMethod(const std::string& clothingInsulationCalculationMethod);

    boost::optional<Schedule> clothingInsulationCalculationMethodSchedule() const;
    bool setClothingInsulationCalculationMethodSchedule(Schedule& schedule);
    void resetClothingInsulationCalculationMethodSchedule();

    boost::optional<Schedule> clothingInsulationSchedule() const;
    bool setClothingInsulationSchedule(Schedule& schedule);
    void resetClothingInsulationSchedule();

    boost::optional<Schedule> airVelocitySchedule() const;
    bool setAirVelocitySchedule(Schedule& schedule);
    void resetAirVelocitySchedule();

    boost::optional<Schedule> ankleLevelAirVelocitySchedule() const;
    bool setAnkleLevelAirVelocitySchedule(Schedule& schedule);
    void resetAnkleLevelAirVelocitySchedule();

    /** A surface, sub surface, internal mass, or ComfortViewFactorAngles object. */
    boost::optional<ModelObject> surfaceNameAngleFactorListName() const;
    /** Also sets the definition's mean radiant temperature calculation type to AngleFactor for a ComfortViewFactorAngles
     *  object, or SurfaceWeighted otherwise. The definition may be shared with other instances. */
    bool setSurfaceNameAngleFactorListName(const ModelObject& modelObject);
    /** Also resets the definition's mean radiant temperature calculation type. */
    void resetSurfaceNameAngleFactorListName();

    bool setMultiplier(double multiplier);
    void resetMultiplier();

    double coldStressTemperatureThreshold() const;
    bool isColdStressTemperatureThresholdDefaulted() const;
    bool setColdStressTemperatureThreshold(double coldStressTemperatureThreshold);
    void resetColdStressTemperatureThreshold();

    double heatStressTemperatureThreshold() const;
    bool isHeatStressTemperatureThresholdDefaulted() const;
    bool setHeatStressTemperatureThreshold(double heatStressTemperatureThreshold);
    void resetHeatStressTemperatureThreshold();

    /** Returns the number of people if possible based on the underlying data of peopleDefinition(), times the multiplier. */
    boost::optional<double> numberOfPeople() const;

    /** Returns the people/m^2 if possible based on the underlying data of peopleDefinition(), times the multiplier. */
    boost::optional<double> peoplePerFloorArea() const;

    /** Returns the m^2/person if possible based on the underlying data of peopleDefinition(), divided by the multiplier. */
    boost::optional<double> spaceFloorAreaPerPerson() const;

    /** Returns the number of people represented by this instance, assuming floorArea (m^2). */
    double getNumberOfPeople(double floorArea) const;

    /** Returns the people/m^2 represented by this instance, assuming floorArea (m^2). */
    double getPeoplePerFloorArea(double floorArea) const;

    /** Returns the m^2/person represented by this instance, assuming floorArea (m^2). */
    double getFloorAreaPerPerson(double floorArea) const;

   protected:
    using ImplType = detail::PeopleInstance_Impl;

    friend class Model;
    friend class openstudio::IdfObject;
    friend class openstudio::detail::IdfObject_Impl;

    explicit PeopleInstance(std::shared_ptr<detail::PeopleInstance_Impl> impl);
  };

}  // namespace epmodel
}  // namespace openstudio

#endif
