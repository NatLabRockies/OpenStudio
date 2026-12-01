/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "ElectricEquipmentITEAirCooledInstance.hpp"
#include "ElectricEquipmentITEAirCooledInstance_Impl.hpp"
#include "SpaceLoadDefinition/ElectricEquipmentITEAirCooledDefinition.hpp"
#include "SpaceLoadDefinition/ElectricEquipmentITEAirCooledDefinition_Impl.hpp"
#include "Schedule/Schedule.hpp"
#include "Schedule/Schedule_Impl.hpp"
#include "StraightComponent/Node.hpp"
#include "StraightComponent/Node_Impl.hpp"

#include "Model.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/idd/ElectricEquipment_ITE_AirCooled_Instance_FieldEnums.hxx>
#include <utilities/idd/IddEnums.hxx>

namespace openstudio {
namespace epmodel {

  ElectricEquipmentITEAirCooledInstance::ElectricEquipmentITEAirCooledInstance(
    const ElectricEquipmentITEAirCooledDefinition& electricEquipmentITEAirCooledDefinition)
    : SpaceLoadInstance(ElectricEquipmentITEAirCooledInstance::iddObjectType(), electricEquipmentITEAirCooledDefinition) {}

  ElectricEquipmentITEAirCooledInstance::ElectricEquipmentITEAirCooledInstance(
    std::shared_ptr<detail::ElectricEquipmentITEAirCooledInstance_Impl> impl)
    : SpaceLoadInstance(std::move(impl)) {}

  IddObjectType ElectricEquipmentITEAirCooledInstance::iddObjectType() {
    return IddObjectType::ElectricEquipment_ITE_AirCooled_Instance;
  }

  ElectricEquipmentITEAirCooledDefinition ElectricEquipmentITEAirCooledInstance::electricEquipmentITEAirCooledDefinition() const {
    return getImpl<detail::ElectricEquipmentITEAirCooledInstance_Impl>()->electricEquipmentITEAirCooledDefinition();
  }

  bool ElectricEquipmentITEAirCooledInstance::setElectricEquipmentITEAirCooledDefinition(
    const ElectricEquipmentITEAirCooledDefinition& electricEquipmentITEAirCooledDefinition) {
    return getImpl<detail::ElectricEquipmentITEAirCooledInstance_Impl>()->setElectricEquipmentITEAirCooledDefinition(
      electricEquipmentITEAirCooledDefinition);
  }

  boost::optional<Schedule> ElectricEquipmentITEAirCooledInstance::designPowerInputSchedule() const {
    return getImpl<detail::ElectricEquipmentITEAirCooledInstance_Impl>()->designPowerInputSchedule();
  }

  bool ElectricEquipmentITEAirCooledInstance::isDesignPowerInputScheduleDefaulted() const {
    return getImpl<detail::ElectricEquipmentITEAirCooledInstance_Impl>()->isDesignPowerInputScheduleDefaulted();
  }

  bool ElectricEquipmentITEAirCooledInstance::setDesignPowerInputSchedule(Schedule& schedule) {
    return getImpl<detail::ElectricEquipmentITEAirCooledInstance_Impl>()->setDesignPowerInputSchedule(schedule);
  }

  void ElectricEquipmentITEAirCooledInstance::resetDesignPowerInputSchedule() {
    getImpl<detail::ElectricEquipmentITEAirCooledInstance_Impl>()->resetDesignPowerInputSchedule();
  }

  boost::optional<Schedule> ElectricEquipmentITEAirCooledInstance::cPULoadingSchedule() const {
    return getImpl<detail::ElectricEquipmentITEAirCooledInstance_Impl>()->cPULoadingSchedule();
  }

  bool ElectricEquipmentITEAirCooledInstance::isCPULoadingScheduleDefaulted() const {
    return getImpl<detail::ElectricEquipmentITEAirCooledInstance_Impl>()->isCPULoadingScheduleDefaulted();
  }

  bool ElectricEquipmentITEAirCooledInstance::setCPULoadingSchedule(Schedule& schedule) {
    return getImpl<detail::ElectricEquipmentITEAirCooledInstance_Impl>()->setCPULoadingSchedule(schedule);
  }

  void ElectricEquipmentITEAirCooledInstance::resetCPULoadingSchedule() {
    getImpl<detail::ElectricEquipmentITEAirCooledInstance_Impl>()->resetCPULoadingSchedule();
  }

  bool ElectricEquipmentITEAirCooledInstance::setMultiplier(double multiplier) {
    return getImpl<detail::ElectricEquipmentITEAirCooledInstance_Impl>()->setMultiplier(multiplier);
  }

  void ElectricEquipmentITEAirCooledInstance::resetMultiplier() {
    getImpl<detail::ElectricEquipmentITEAirCooledInstance_Impl>()->resetMultiplier();
  }

  boost::optional<Node> ElectricEquipmentITEAirCooledInstance::supplyAirNode() const {
    return getImpl<detail::ElectricEquipmentITEAirCooledInstance_Impl>()->supplyAirNode();
  }

  bool ElectricEquipmentITEAirCooledInstance::setSupplyAirNode(const Node& node) {
    return getImpl<detail::ElectricEquipmentITEAirCooledInstance_Impl>()->setSupplyAirNode(node);
  }

  void ElectricEquipmentITEAirCooledInstance::resetSupplyAirNode() {
    getImpl<detail::ElectricEquipmentITEAirCooledInstance_Impl>()->resetSupplyAirNode();
  }

  std::string ElectricEquipmentITEAirCooledInstance::cPUEndUseSubcategory() const {
    return getImpl<detail::ElectricEquipmentITEAirCooledInstance_Impl>()->cPUEndUseSubcategory();
  }

  bool ElectricEquipmentITEAirCooledInstance::isCPUEndUseSubcategoryDefaulted() const {
    return getImpl<detail::ElectricEquipmentITEAirCooledInstance_Impl>()->isCPUEndUseSubcategoryDefaulted();
  }

  bool ElectricEquipmentITEAirCooledInstance::setCPUEndUseSubcategory(const std::string& cPUEndUseSubcategory) {
    return getImpl<detail::ElectricEquipmentITEAirCooledInstance_Impl>()->setCPUEndUseSubcategory(cPUEndUseSubcategory);
  }

  void ElectricEquipmentITEAirCooledInstance::resetCPUEndUseSubcategory() {
    getImpl<detail::ElectricEquipmentITEAirCooledInstance_Impl>()->resetCPUEndUseSubcategory();
  }

  std::string ElectricEquipmentITEAirCooledInstance::fanEndUseSubcategory() const {
    return getImpl<detail::ElectricEquipmentITEAirCooledInstance_Impl>()->fanEndUseSubcategory();
  }

  bool ElectricEquipmentITEAirCooledInstance::isFanEndUseSubcategoryDefaulted() const {
    return getImpl<detail::ElectricEquipmentITEAirCooledInstance_Impl>()->isFanEndUseSubcategoryDefaulted();
  }

  bool ElectricEquipmentITEAirCooledInstance::setFanEndUseSubcategory(const std::string& fanEndUseSubcategory) {
    return getImpl<detail::ElectricEquipmentITEAirCooledInstance_Impl>()->setFanEndUseSubcategory(fanEndUseSubcategory);
  }

  void ElectricEquipmentITEAirCooledInstance::resetFanEndUseSubcategory() {
    getImpl<detail::ElectricEquipmentITEAirCooledInstance_Impl>()->resetFanEndUseSubcategory();
  }

  std::string ElectricEquipmentITEAirCooledInstance::electricPowerSupplyEndUseSubcategory() const {
    return getImpl<detail::ElectricEquipmentITEAirCooledInstance_Impl>()->electricPowerSupplyEndUseSubcategory();
  }

  bool ElectricEquipmentITEAirCooledInstance::isElectricPowerSupplyEndUseSubcategoryDefaulted() const {
    return getImpl<detail::ElectricEquipmentITEAirCooledInstance_Impl>()->isElectricPowerSupplyEndUseSubcategoryDefaulted();
  }

  bool ElectricEquipmentITEAirCooledInstance::setElectricPowerSupplyEndUseSubcategory(const std::string& electricPowerSupplyEndUseSubcategory) {
    return getImpl<detail::ElectricEquipmentITEAirCooledInstance_Impl>()->setElectricPowerSupplyEndUseSubcategory(
      electricPowerSupplyEndUseSubcategory);
  }

  void ElectricEquipmentITEAirCooledInstance::resetElectricPowerSupplyEndUseSubcategory() {
    getImpl<detail::ElectricEquipmentITEAirCooledInstance_Impl>()->resetElectricPowerSupplyEndUseSubcategory();
  }

  boost::optional<double> ElectricEquipmentITEAirCooledInstance::designLevel() const {
    return getImpl<detail::ElectricEquipmentITEAirCooledInstance_Impl>()->designLevel();
  }

  boost::optional<double> ElectricEquipmentITEAirCooledInstance::powerPerFloorArea() const {
    return getImpl<detail::ElectricEquipmentITEAirCooledInstance_Impl>()->powerPerFloorArea();
  }

  double ElectricEquipmentITEAirCooledInstance::getDesignLevel(double floorArea) const {
    return getImpl<detail::ElectricEquipmentITEAirCooledInstance_Impl>()->getDesignLevel(floorArea);
  }

  double ElectricEquipmentITEAirCooledInstance::getPowerPerFloorArea(double floorArea) const {
    return getImpl<detail::ElectricEquipmentITEAirCooledInstance_Impl>()->getPowerPerFloorArea(floorArea);
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    using ITEInstanceFields = openstudio::ElectricEquipment_ITE_AirCooled_InstanceFields;

    unsigned ElectricEquipmentITEAirCooledInstance_Impl::parentIndex() const {
      return ITEInstanceFields::ZoneorSpaceName;
    }

    unsigned ElectricEquipmentITEAirCooledInstance_Impl::definitionIndex() const {
      return ITEInstanceFields::ElectricEquipmentITEAirCooledDefinitionName;
    }

    unsigned ElectricEquipmentITEAirCooledInstance_Impl::multiplierIndex() const {
      return ITEInstanceFields::Multiplier;
    }

    ElectricEquipmentITEAirCooledDefinition ElectricEquipmentITEAirCooledInstance_Impl::electricEquipmentITEAirCooledDefinition() const {
      return definition().cast<ElectricEquipmentITEAirCooledDefinition>();
    }

    bool ElectricEquipmentITEAirCooledInstance_Impl::setElectricEquipmentITEAirCooledDefinition(
      const ElectricEquipmentITEAirCooledDefinition& electricEquipmentITEAirCooledDefinition) {
      if (electricEquipmentITEAirCooledDefinition.model() != model()) {
        return false;
      }
      return setPointer(definitionIndex(), electricEquipmentITEAirCooledDefinition.handle());
    }

    bool ElectricEquipmentITEAirCooledInstance_Impl::setDefinition(const SpaceLoadDefinition& definition) {
      if (auto iteDefinition = definition.optionalCast<ElectricEquipmentITEAirCooledDefinition>()) {
        return setElectricEquipmentITEAirCooledDefinition(*iteDefinition);
      }
      return false;
    }

    boost::optional<Schedule> ElectricEquipmentITEAirCooledInstance_Impl::designPowerInputSchedule() const {
      return getObject<ModelObject>().getModelObjectTarget<Schedule>(ITEInstanceFields::DesignPowerInputScheduleName);
    }

    bool ElectricEquipmentITEAirCooledInstance_Impl::isDesignPowerInputScheduleDefaulted() const {
      return isEmpty(ITEInstanceFields::DesignPowerInputScheduleName);
    }

    bool ElectricEquipmentITEAirCooledInstance_Impl::setDesignPowerInputSchedule(Schedule& schedule) {
      return ModelObject_Impl::setSchedule(ITEInstanceFields::DesignPowerInputScheduleName, "ElectricEquipmentITEAirCooledInstance",
                                           "Design Power Input", schedule);
    }

    void ElectricEquipmentITEAirCooledInstance_Impl::resetDesignPowerInputSchedule() {
      OS_ASSERT(setString(ITEInstanceFields::DesignPowerInputScheduleName, ""));
    }

    boost::optional<Schedule> ElectricEquipmentITEAirCooledInstance_Impl::cPULoadingSchedule() const {
      return getObject<ModelObject>().getModelObjectTarget<Schedule>(ITEInstanceFields::CPULoadingScheduleName);
    }

    bool ElectricEquipmentITEAirCooledInstance_Impl::isCPULoadingScheduleDefaulted() const {
      return isEmpty(ITEInstanceFields::CPULoadingScheduleName);
    }

    bool ElectricEquipmentITEAirCooledInstance_Impl::setCPULoadingSchedule(Schedule& schedule) {
      return ModelObject_Impl::setSchedule(ITEInstanceFields::CPULoadingScheduleName, "ElectricEquipmentITEAirCooledInstance", "CPU Loading",
                                           schedule);
    }

    void ElectricEquipmentITEAirCooledInstance_Impl::resetCPULoadingSchedule() {
      OS_ASSERT(setString(ITEInstanceFields::CPULoadingScheduleName, ""));
    }

    bool ElectricEquipmentITEAirCooledInstance_Impl::setMultiplier(double multiplier) {
      return setDouble(ITEInstanceFields::Multiplier, multiplier);
    }

    void ElectricEquipmentITEAirCooledInstance_Impl::resetMultiplier() {
      OS_ASSERT(setString(ITEInstanceFields::Multiplier, ""));
    }

    boost::optional<Node> ElectricEquipmentITEAirCooledInstance_Impl::supplyAirNode() const {
      return getObject<ModelObject>().getModelObjectTarget<Node>(ITEInstanceFields::SupplyAirNodeName);
    }

    bool ElectricEquipmentITEAirCooledInstance_Impl::setSupplyAirNode(const Node& node) {
      if (node.model() != model()) {
        return false;
      }
      return setPointer(ITEInstanceFields::SupplyAirNodeName, node.handle(), false);
    }

    void ElectricEquipmentITEAirCooledInstance_Impl::resetSupplyAirNode() {
      OS_ASSERT(setPointer(ITEInstanceFields::SupplyAirNodeName, openstudio::Handle(), false));
    }

    std::string ElectricEquipmentITEAirCooledInstance_Impl::cPUEndUseSubcategory() const {
      auto value = getString(ITEInstanceFields::CPUEndUseSubcategory, true);
      OS_ASSERT(value);
      return *value;
    }

    bool ElectricEquipmentITEAirCooledInstance_Impl::isCPUEndUseSubcategoryDefaulted() const {
      return isEmpty(ITEInstanceFields::CPUEndUseSubcategory);
    }

    bool ElectricEquipmentITEAirCooledInstance_Impl::setCPUEndUseSubcategory(const std::string& cPUEndUseSubcategory) {
      return setString(ITEInstanceFields::CPUEndUseSubcategory, cPUEndUseSubcategory);
    }

    void ElectricEquipmentITEAirCooledInstance_Impl::resetCPUEndUseSubcategory() {
      OS_ASSERT(setString(ITEInstanceFields::CPUEndUseSubcategory, ""));
    }

    std::string ElectricEquipmentITEAirCooledInstance_Impl::fanEndUseSubcategory() const {
      auto value = getString(ITEInstanceFields::FanEndUseSubcategory, true);
      OS_ASSERT(value);
      return *value;
    }

    bool ElectricEquipmentITEAirCooledInstance_Impl::isFanEndUseSubcategoryDefaulted() const {
      return isEmpty(ITEInstanceFields::FanEndUseSubcategory);
    }

    bool ElectricEquipmentITEAirCooledInstance_Impl::setFanEndUseSubcategory(const std::string& fanEndUseSubcategory) {
      return setString(ITEInstanceFields::FanEndUseSubcategory, fanEndUseSubcategory);
    }

    void ElectricEquipmentITEAirCooledInstance_Impl::resetFanEndUseSubcategory() {
      OS_ASSERT(setString(ITEInstanceFields::FanEndUseSubcategory, ""));
    }

    std::string ElectricEquipmentITEAirCooledInstance_Impl::electricPowerSupplyEndUseSubcategory() const {
      auto value = getString(ITEInstanceFields::ElectricPowerSupplyEndUseSubcategory, true);
      OS_ASSERT(value);
      return *value;
    }

    bool ElectricEquipmentITEAirCooledInstance_Impl::isElectricPowerSupplyEndUseSubcategoryDefaulted() const {
      return isEmpty(ITEInstanceFields::ElectricPowerSupplyEndUseSubcategory);
    }

    bool
      ElectricEquipmentITEAirCooledInstance_Impl::setElectricPowerSupplyEndUseSubcategory(const std::string& electricPowerSupplyEndUseSubcategory) {
      return setString(ITEInstanceFields::ElectricPowerSupplyEndUseSubcategory, electricPowerSupplyEndUseSubcategory);
    }

    void ElectricEquipmentITEAirCooledInstance_Impl::resetElectricPowerSupplyEndUseSubcategory() {
      OS_ASSERT(setString(ITEInstanceFields::ElectricPowerSupplyEndUseSubcategory, ""));
    }

    boost::optional<double> ElectricEquipmentITEAirCooledInstance_Impl::designLevel() const {
      if (auto value = electricEquipmentITEAirCooledDefinition().designLevel()) {
        return *value * multiplier();
      }
      return boost::none;
    }

    boost::optional<double> ElectricEquipmentITEAirCooledInstance_Impl::powerPerFloorArea() const {
      if (auto value = electricEquipmentITEAirCooledDefinition().wattsperSpaceFloorArea()) {
        return *value * multiplier();
      }
      return boost::none;
    }

    double ElectricEquipmentITEAirCooledInstance_Impl::getDesignLevel(double floorArea) const {
      return electricEquipmentITEAirCooledDefinition().getDesignLevel(floorArea) * multiplier();
    }

    double ElectricEquipmentITEAirCooledInstance_Impl::getPowerPerFloorArea(double floorArea) const {
      return electricEquipmentITEAirCooledDefinition().getPowerPerFloorArea(floorArea) * multiplier();
    }

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio
