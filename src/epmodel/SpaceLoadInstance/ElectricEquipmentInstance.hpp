/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_ELECTRICEQUIPMENTINSTANCE_HPP
#define EPMODEL_ELECTRICEQUIPMENTINSTANCE_HPP

#include "EPModelAPI.hpp"
#include "SpaceLoadInstance.hpp"

#include <utilities/idd/IddEnums.hxx>

#include <boost/optional.hpp>

#include <memory>
#include <string>

namespace openstudio {
namespace epmodel {

  class ElectricEquipmentDefinition;
  class Schedule;

  namespace detail {
    class ElectricEquipmentInstance_Impl;
  }

  /** \brief Places electric equipment, described by an ElectricEquipmentDefinition, in a space.
   *
   * \par EnergyPlus object
   * \epobject{group-internal-gains-people-lights-other.html#electricequipmentinstance,ElectricEquipment:Instance}
   *
   * \par Important behavior
   * New instances use the model's always-on discrete schedule. Loading attaches that schedule to an instance whose
   * schedule field is blank.
   *
   * \par OpenStudio Model API
   * The corresponding OpenStudio Model class is <code>openstudio::model::ElectricEquipment</code>. EPModel keeps the
   * <code>ElectricEquipment</code> name for the legacy combined EnergyPlus <code>ElectricEquipment</code> object.
   * <b>Changed:</b> <code>schedule()</code> returns only the directly assigned schedule, since EPModel has no default
   * schedule sets. <code>resetSchedule()</code> assigns the always-on discrete schedule instead of leaving the required
   * field blank.
   * <b>Not yet available:</b> the life-cycle cost and EMS methods.
   *
   * \par Known limitations
   * See SpaceLoad for parent assignment limitations.
   */
  class EPMODEL_API ElectricEquipmentInstance : public SpaceLoadInstance
  {
   public:
    explicit ElectricEquipmentInstance(const ElectricEquipmentDefinition& electricEquipmentDefinition);

    virtual ~ElectricEquipmentInstance() override = default;
    ElectricEquipmentInstance(const ElectricEquipmentInstance& other) = default;
    ElectricEquipmentInstance(ElectricEquipmentInstance&& other) = default;
    ElectricEquipmentInstance& operator=(const ElectricEquipmentInstance&) = default;
    ElectricEquipmentInstance& operator=(ElectricEquipmentInstance&&) = default;

    static IddObjectType iddObjectType();

    ElectricEquipmentDefinition electricEquipmentDefinition() const;
    bool setElectricEquipmentDefinition(const ElectricEquipmentDefinition& definition);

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

    /** Returns the designLevel if possible based on the underlying data of electricEquipmentDefinition(), times the multiplier. */
    boost::optional<double> designLevel() const;

    /** Returns the powerPerFloorArea if possible based on the underlying data of electricEquipmentDefinition(), times the multiplier. */
    boost::optional<double> powerPerFloorArea() const;

    /** Returns the powerPerPerson if possible based on the underlying data of electricEquipmentDefinition(), times the multiplier. */
    boost::optional<double> powerPerPerson() const;

    /** Returns the design level represented by this instance, assuming floorArea (m^2) and numPeople. */
    double getDesignLevel(double floorArea, double numPeople) const;

    /** Returns the watts/m^2 represented by this instance, assuming floorArea (m^2) and numPeople. */
    double getPowerPerFloorArea(double floorArea, double numPeople) const;

    /** Returns the watts/person represented by this instance, assuming floorArea (m^2) and numPeople. */
    double getPowerPerPerson(double floorArea, double numPeople) const;

   protected:
    using ImplType = detail::ElectricEquipmentInstance_Impl;

    friend class Model;
    friend class openstudio::IdfObject;
    friend class openstudio::detail::IdfObject_Impl;

    explicit ElectricEquipmentInstance(std::shared_ptr<detail::ElectricEquipmentInstance_Impl> impl);
  };

}  // namespace epmodel
}  // namespace openstudio

#endif
