/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_OTHEREQUIPMENTINSTANCE_HPP
#define EPMODEL_OTHEREQUIPMENTINSTANCE_HPP

#include "EPModelAPI.hpp"
#include "SpaceLoadInstance.hpp"

#include <utilities/idd/IddEnums.hxx>

#include <boost/optional.hpp>

#include <memory>
#include <string>
#include <vector>

namespace openstudio {

class FuelType;

namespace epmodel {

  class OtherEquipmentDefinition;
  class Schedule;

  namespace detail {
    class OtherEquipmentInstance_Impl;
  }

  /** \brief Places other equipment, described by an OtherEquipmentDefinition, in a space.
   *
   * \par EnergyPlus object
   * \epobject{group-internal-gains-people-lights-other.html#otherequipmentinstance,OtherEquipment:Instance}
   *
   * \par Important behavior
   * New instances use the model's always-on discrete schedule. Loading attaches that schedule to an instance whose
   * schedule field is blank.
   *
   * \par OpenStudio Model API
   * The corresponding OpenStudio Model class is <code>openstudio::model::OtherEquipment</code>. EPModel keeps the
   * <code>OtherEquipment</code> name for the legacy combined EnergyPlus <code>OtherEquipment</code> object.
   * <b>Changed:</b> <code>schedule()</code> returns only the directly assigned schedule, since EPModel has no default
   * schedule sets. <code>resetSchedule()</code> assigns the always-on discrete schedule instead of leaving the required
   * field blank.
   * <b>Added:</b> <code>designLevel()</code>, <code>powerPerFloorArea()</code>, and <code>powerPerPerson()</code>.
   * <b>Not yet available:</b> the life-cycle cost and EMS methods.
   *
   * \par Known limitations
   * See SpaceLoad for parent assignment limitations.
   */
  class EPMODEL_API OtherEquipmentInstance : public SpaceLoadInstance
  {
   public:
    explicit OtherEquipmentInstance(const OtherEquipmentDefinition& otherEquipmentDefinition);

    virtual ~OtherEquipmentInstance() override = default;
    OtherEquipmentInstance(const OtherEquipmentInstance& other) = default;
    OtherEquipmentInstance(OtherEquipmentInstance&& other) = default;
    OtherEquipmentInstance& operator=(const OtherEquipmentInstance&) = default;
    OtherEquipmentInstance& operator=(OtherEquipmentInstance&&) = default;

    static IddObjectType iddObjectType();

    static std::vector<std::string> validFuelTypeValues();

    OtherEquipmentDefinition otherEquipmentDefinition() const;
    bool setOtherEquipmentDefinition(const OtherEquipmentDefinition& definition);

    boost::optional<Schedule> schedule() const;
    bool isScheduleDefaulted() const;
    bool setSchedule(Schedule& schedule);
    void resetSchedule();

    bool setMultiplier(double multiplier);
    void resetMultiplier();

    std::string endUseSubcategory() const;
    bool isEndUseSubcategoryDefaulted() const;
    bool setEndUseSubcategory(const std::string& endUseSubcategory);
    void resetEndUseSubcategory();

    std::string fuelType() const;
    bool isFuelTypeDefaulted() const;
    bool setFuelType(const FuelType& fuelType);
    /** Also accepts "None", which is not a FuelType. */
    bool setFuelType(const std::string& fuelType);
    void resetFuelType();

    /** Returns the designLevel if possible based on the underlying data of otherEquipmentDefinition(), times the multiplier. */
    boost::optional<double> designLevel() const;

    /** Returns the powerPerFloorArea if possible based on the underlying data of otherEquipmentDefinition(), times the multiplier. */
    boost::optional<double> powerPerFloorArea() const;

    /** Returns the powerPerPerson if possible based on the underlying data of otherEquipmentDefinition(), times the multiplier. */
    boost::optional<double> powerPerPerson() const;

    /** Returns the design level represented by this instance, assuming floorArea (m^2) and numPeople. */
    double getDesignLevel(double floorArea, double numPeople) const;

    /** Returns the watts/m^2 represented by this instance, assuming floorArea (m^2) and numPeople. */
    double getPowerPerFloorArea(double floorArea, double numPeople) const;

    /** Returns the watts/person represented by this instance, assuming floorArea (m^2) and numPeople. */
    double getPowerPerPerson(double floorArea, double numPeople) const;

   protected:
    using ImplType = detail::OtherEquipmentInstance_Impl;

    friend class Model;
    friend class openstudio::IdfObject;
    friend class openstudio::detail::IdfObject_Impl;

    explicit OtherEquipmentInstance(std::shared_ptr<detail::OtherEquipmentInstance_Impl> impl);
  };

}  // namespace epmodel
}  // namespace openstudio

#endif
