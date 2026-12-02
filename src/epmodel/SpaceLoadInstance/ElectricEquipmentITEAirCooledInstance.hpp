/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_ELECTRICEQUIPMENTITEAIRCOOLEDINSTANCE_HPP
#define EPMODEL_ELECTRICEQUIPMENTITEAIRCOOLEDINSTANCE_HPP

#include "EPModelAPI.hpp"
#include "SpaceLoadInstance.hpp"

#include <utilities/idd/IddEnums.hxx>

#include <boost/optional.hpp>

#include <memory>
#include <string>

namespace openstudio {
namespace epmodel {

  class ElectricEquipmentITEAirCooledDefinition;
  class Node;
  class Schedule;

  namespace detail {
    class ElectricEquipmentITEAirCooledInstance_Impl;
  }

  /** \brief Places air-cooled IT equipment, described by an ElectricEquipmentITEAirCooledDefinition, in a space.
   *
   * \par EnergyPlus object
   * \epobject{group-internal-gains-people-lights-other.html#electricequipmentiteaircooledinstance,ElectricEquipment:ITE:AirCooled:Instance}
   *
   * \par Important behavior
   * The design power input and CPU loading schedules are optional: EnergyPlus treats a blank schedule as always 1.0. With
   * the default AdjustedSupply air inlet connection type, EnergyPlus requires the supply air node to be one of the zone's
   * supply inlet nodes; EPModel does not fill it in.
   *
   * \par OpenStudio Model API
   * The corresponding OpenStudio Model class is <code>openstudio::model::ElectricEquipmentITEAirCooled</code>. EPModel keeps
   * the <code>ElectricEquipmentITEAirCooled</code> name for the legacy combined EnergyPlus
   * <code>ElectricEquipment:ITE:AirCooled</code> object.
   * <b>Changed:</b> the schedule getters return only the directly assigned schedule, since EPModel has no default schedule
   * sets.
   * <b>Added:</b> <code>supplyAirNode()</code>, <code>setSupplyAirNode()</code>, and <code>resetSupplyAirNode()</code>;
   * the OpenStudio ForwardTranslator fills that field from the zone's inlet node instead.
   * <b>Not yet available:</b> the deprecated Watts per Unit and Watts per Zone Floor Area methods, and the life-cycle cost
   * and EMS methods.
   *
   * \par Known limitations
   * See SpaceLoad for parent assignment limitations. The parent must be a space or zone, not a list. The air inlet and
   * outlet room air model node fields are not exposed yet.
   */
  class EPMODEL_API ElectricEquipmentITEAirCooledInstance : public SpaceLoadInstance
  {
   public:
    explicit ElectricEquipmentITEAirCooledInstance(const ElectricEquipmentITEAirCooledDefinition& electricEquipmentITEAirCooledDefinition);

    virtual ~ElectricEquipmentITEAirCooledInstance() override = default;
    ElectricEquipmentITEAirCooledInstance(const ElectricEquipmentITEAirCooledInstance& other) = default;
    ElectricEquipmentITEAirCooledInstance(ElectricEquipmentITEAirCooledInstance&& other) = default;
    ElectricEquipmentITEAirCooledInstance& operator=(const ElectricEquipmentITEAirCooledInstance&) = default;
    ElectricEquipmentITEAirCooledInstance& operator=(ElectricEquipmentITEAirCooledInstance&&) = default;

    static IddObjectType iddObjectType();

    ElectricEquipmentITEAirCooledDefinition electricEquipmentITEAirCooledDefinition() const;
    bool setElectricEquipmentITEAirCooledDefinition(const ElectricEquipmentITEAirCooledDefinition& electricEquipmentITEAirCooledDefinition);

    boost::optional<Schedule> designPowerInputSchedule() const;
    bool isDesignPowerInputScheduleDefaulted() const;
    bool setDesignPowerInputSchedule(Schedule& schedule);
    void resetDesignPowerInputSchedule();

    boost::optional<Schedule> cPULoadingSchedule() const;
    bool isCPULoadingScheduleDefaulted() const;
    bool setCPULoadingSchedule(Schedule& schedule);
    void resetCPULoadingSchedule();

    bool setMultiplier(double multiplier);
    void resetMultiplier();

    // TODO: airInletRoomAirModelNode() and airOutletRoomAirModelNode() (Air Inlet/Outlet Room Air Model Node Name), not in
    // model::ElectricEquipmentITEAirCooled. RoomAirNode is only a scaffold in EPModel.

    boost::optional<Node> supplyAirNode() const;
    bool setSupplyAirNode(const Node& node);
    void resetSupplyAirNode();

    std::string cPUEndUseSubcategory() const;
    bool isCPUEndUseSubcategoryDefaulted() const;
    bool setCPUEndUseSubcategory(const std::string& cPUEndUseSubcategory);
    void resetCPUEndUseSubcategory();

    std::string fanEndUseSubcategory() const;
    bool isFanEndUseSubcategoryDefaulted() const;
    bool setFanEndUseSubcategory(const std::string& fanEndUseSubcategory);
    void resetFanEndUseSubcategory();

    std::string electricPowerSupplyEndUseSubcategory() const;
    bool isElectricPowerSupplyEndUseSubcategoryDefaulted() const;
    bool setElectricPowerSupplyEndUseSubcategory(const std::string& electricPowerSupplyEndUseSubcategory);
    void resetElectricPowerSupplyEndUseSubcategory();

    /** Returns the designLevel if possible based on the underlying data of electricEquipmentITEAirCooledDefinition(), times
     *  the multiplier. */
    boost::optional<double> designLevel() const;

    /** Returns the powerPerFloorArea if possible based on the underlying data of electricEquipmentITEAirCooledDefinition(),
     *  times the multiplier. */
    boost::optional<double> powerPerFloorArea() const;

    /** Returns the design level represented by this instance, assuming floorArea (m^2). */
    double getDesignLevel(double floorArea) const;

    /** Returns the watts/m^2 represented by this instance, assuming floorArea (m^2). */
    double getPowerPerFloorArea(double floorArea) const;

   protected:
    using ImplType = detail::ElectricEquipmentITEAirCooledInstance_Impl;

    friend class Model;
    friend class openstudio::IdfObject;
    friend class openstudio::detail::IdfObject_Impl;

    explicit ElectricEquipmentITEAirCooledInstance(std::shared_ptr<detail::ElectricEquipmentITEAirCooledInstance_Impl> impl);
  };

}  // namespace epmodel
}  // namespace openstudio

#endif
