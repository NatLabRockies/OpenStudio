/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_LIGHTSINSTANCE_HPP
#define EPMODEL_LIGHTSINSTANCE_HPP

#include "EPModelAPI.hpp"
#include "SpaceLoadInstance.hpp"

#include <utilities/idd/IddEnums.hxx>

#include <boost/optional.hpp>

#include <memory>
#include <string>

namespace openstudio {
namespace epmodel {

  class LightsDefinition;
  class Schedule;

  namespace detail {
    class LightsInstance_Impl;
  }

  /** \brief Places lights, described by a LightsDefinition, in a space.
   *
   * \par EnergyPlus object
   * \epobject{group-internal-gains-people-lights-other.html#lightsinstance,Lights:Instance}
   *
   * \par Important behavior
   * New instances use the model's always-on discrete schedule. Loading attaches that schedule to an instance whose
   * schedule field is blank.
   *
   * \par OpenStudio Model API
   * The corresponding OpenStudio Model class is <code>openstudio::model::Lights</code>. EPModel keeps the
   * <code>Lights</code> name for the legacy combined EnergyPlus <code>Lights</code> object.
   * <b>Changed:</b> <code>schedule()</code> returns only the directly assigned schedule, since EPModel has no default
   * schedule sets. <code>resetSchedule()</code> assigns the always-on discrete schedule instead of leaving the required
   * field blank.
   * <b>Not yet available:</b> the life-cycle cost and EMS methods.
   *
   * \par Known limitations
   * See SpaceLoad for parent assignment limitations. The return air and exhaust air heat gain node fields are not exposed
   * yet.
   */
  class EPMODEL_API LightsInstance : public SpaceLoadInstance
  {
   public:
    explicit LightsInstance(const LightsDefinition& lightsDefinition);

    virtual ~LightsInstance() override = default;
    LightsInstance(const LightsInstance& other) = default;
    LightsInstance(LightsInstance&& other) = default;
    LightsInstance& operator=(const LightsInstance&) = default;
    LightsInstance& operator=(LightsInstance&&) = default;

    static IddObjectType iddObjectType();

    LightsDefinition lightsDefinition() const;
    bool setLightsDefinition(const LightsDefinition& definition);

    boost::optional<Schedule> schedule() const;
    bool isScheduleDefaulted() const;
    bool setSchedule(Schedule& schedule);
    void resetSchedule();

    double fractionReplaceable() const;
    bool isFractionReplaceableDefaulted() const;
    bool setFractionReplaceable(double fractionReplaceable);
    void resetFractionReplaceable();

    bool setMultiplier(double multiplier);
    void resetMultiplier();

    std::string endUseSubcategory() const;
    bool isEndUseSubcategoryDefaulted() const;
    bool setEndUseSubcategory(const std::string& endUseSubcategory);
    void resetEndUseSubcategory();

    /** Returns the lightingLevel if possible based on the underlying data of lightsDefinition(), times the multiplier. */
    boost::optional<double> lightingLevel() const;

    /** Returns the powerPerFloorArea if possible based on the underlying data of lightsDefinition(), times the multiplier. */
    boost::optional<double> powerPerFloorArea() const;

    /** Returns the powerPerPerson if possible based on the underlying data of lightsDefinition(), times the multiplier. */
    boost::optional<double> powerPerPerson() const;

    /** Returns the design level represented by this instance, assuming floorArea (m^2) and numPeople. */
    double getLightingPower(double floorArea, double numPeople) const;

    /** Returns the watts/m^2 represented by this instance, assuming floorArea (m^2) and numPeople. */
    double getPowerPerFloorArea(double floorArea, double numPeople) const;

    /** Returns the watts/person represented by this instance, assuming floorArea (m^2) and numPeople. */
    double getPowerPerPerson(double floorArea, double numPeople) const;

    // TODO: returnAirHeatGainNode() and exhaustAirHeatGainNode() (Return/Exhaust Air Heat Gain Node Name), not in model::Lights.

   protected:
    using ImplType = detail::LightsInstance_Impl;

    friend class Model;
    friend class openstudio::IdfObject;
    friend class openstudio::detail::IdfObject_Impl;

    explicit LightsInstance(std::shared_ptr<detail::LightsInstance_Impl> impl);
  };

}  // namespace epmodel
}  // namespace openstudio

#endif
