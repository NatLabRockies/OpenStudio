/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "ZoneHVACComponent/FanZoneExhaust.hpp"
#include "ZoneHVACComponent/FanZoneExhaust_Impl.hpp"

#include "HVACComponent/ThermalZone.hpp"
#include "HVACComponent/ThermalZone_Impl.hpp"
#include "Model.hpp"
#include "ModelObject/ZoneHVACEquipmentConnections.hpp"
#include "ModelObject/ZoneHVACEquipmentConnections_Impl.hpp"
#include "ModelObject/ZoneHVACEquipmentList.hpp"
#include "Schedule/Schedule.hpp"
#include "Schedule/Schedule_Impl.hpp"
#include "StraightComponent/Node.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/idd/Fan_ZoneExhaust_FieldEnums.hxx>
#include <utilities/idd/IddEnums.hxx>
#include <utilities/idd/IddFactory.hxx>
#include <utilities/idd/IddObject.hpp>

#include <algorithm>

namespace openstudio {
namespace epmodel {

  FanZoneExhaust::FanZoneExhaust(const Model& model) : ZoneHVACComponent(FanZoneExhaust::iddObjectType(), model) {
    // Mirror openstudio::model constructor defaults for required scalar fields.
    OS_ASSERT(setFanTotalEfficiency(0.60));
    OS_ASSERT(setPressureRise(0.0));
    OS_ASSERT(setEndUseSubcategory("General"));
    // NOTE: [model-parity-override] System Availability Manager Coupling Mode: Model Decoupled, E+ default Coupled
    OS_ASSERT(setSystemAvailabilityManagerCouplingMode("Decoupled"));
  }

  FanZoneExhaust::FanZoneExhaust(std::shared_ptr<detail::FanZoneExhaust_Impl> impl) : ZoneHVACComponent(std::move(impl)) {}

  IddObjectType FanZoneExhaust::iddObjectType() {
    return IddObjectType::Fan_ZoneExhaust;
  }

  std::vector<std::string> FanZoneExhaust::systemAvailabilityManagerCouplingModeValues() {
    return getIddKeyNames(IddFactory::instance().getObject(iddObjectType()).get(),
                          openstudio::Fan_ZoneExhaustFields::SystemAvailabilityManagerCouplingMode);
  }

  boost::optional<Schedule> FanZoneExhaust::availabilitySchedule() const {
    return getImpl<detail::FanZoneExhaust_Impl>()->availabilitySchedule();
  }

  bool FanZoneExhaust::setAvailabilitySchedule(Schedule& schedule) {
    return getImpl<detail::FanZoneExhaust_Impl>()->setAvailabilitySchedule(schedule);
  }

  void FanZoneExhaust::resetAvailabilitySchedule() {
    getImpl<detail::FanZoneExhaust_Impl>()->resetAvailabilitySchedule();
  }

  double FanZoneExhaust::fanTotalEfficiency() const {
    return getImpl<detail::FanZoneExhaust_Impl>()->fanTotalEfficiency();
  }

  bool FanZoneExhaust::setFanTotalEfficiency(double fanTotalEfficiency) {
    return getImpl<detail::FanZoneExhaust_Impl>()->setFanTotalEfficiency(fanTotalEfficiency);
  }

  double FanZoneExhaust::fanEfficiency() const {
    return getImpl<detail::FanZoneExhaust_Impl>()->fanTotalEfficiency();
  }

  bool FanZoneExhaust::setFanEfficiency(double fanTotalEfficiency) {
    return getImpl<detail::FanZoneExhaust_Impl>()->setFanTotalEfficiency(fanTotalEfficiency);
  }

  double FanZoneExhaust::pressureRise() const {
    return getImpl<detail::FanZoneExhaust_Impl>()->pressureRise();
  }

  bool FanZoneExhaust::setPressureRise(double pressureRise) {
    return getImpl<detail::FanZoneExhaust_Impl>()->setPressureRise(pressureRise);
  }

  boost::optional<double> FanZoneExhaust::maximumFlowRate() const {
    return getImpl<detail::FanZoneExhaust_Impl>()->maximumFlowRate();
  }

  bool FanZoneExhaust::setMaximumFlowRate(double maximumFlowRate) {
    return getImpl<detail::FanZoneExhaust_Impl>()->setMaximumFlowRate(maximumFlowRate);
  }

  void FanZoneExhaust::resetMaximumFlowRate() {
    getImpl<detail::FanZoneExhaust_Impl>()->resetMaximumFlowRate();
  }

  std::string FanZoneExhaust::endUseSubcategory() const {
    return getImpl<detail::FanZoneExhaust_Impl>()->endUseSubcategory();
  }

  bool FanZoneExhaust::setEndUseSubcategory(const std::string& endUseSubcategory) {
    return getImpl<detail::FanZoneExhaust_Impl>()->setEndUseSubcategory(endUseSubcategory);
  }

  boost::optional<Schedule> FanZoneExhaust::flowFractionSchedule() const {
    return getImpl<detail::FanZoneExhaust_Impl>()->flowFractionSchedule();
  }

  bool FanZoneExhaust::setFlowFractionSchedule(Schedule& schedule) {
    return getImpl<detail::FanZoneExhaust_Impl>()->setFlowFractionSchedule(schedule);
  }

  void FanZoneExhaust::resetFlowFractionSchedule() {
    getImpl<detail::FanZoneExhaust_Impl>()->resetFlowFractionSchedule();
  }

  std::string FanZoneExhaust::systemAvailabilityManagerCouplingMode() const {
    return getImpl<detail::FanZoneExhaust_Impl>()->systemAvailabilityManagerCouplingMode();
  }

  bool FanZoneExhaust::setSystemAvailabilityManagerCouplingMode(const std::string& systemAvailabilityManagerCouplingMode) {
    return getImpl<detail::FanZoneExhaust_Impl>()->setSystemAvailabilityManagerCouplingMode(systemAvailabilityManagerCouplingMode);
  }

  boost::optional<Schedule> FanZoneExhaust::minimumZoneTemperatureLimitSchedule() const {
    return getImpl<detail::FanZoneExhaust_Impl>()->minimumZoneTemperatureLimitSchedule();
  }

  bool FanZoneExhaust::setMinimumZoneTemperatureLimitSchedule(Schedule& schedule) {
    return getImpl<detail::FanZoneExhaust_Impl>()->setMinimumZoneTemperatureLimitSchedule(schedule);
  }

  void FanZoneExhaust::resetMinimumZoneTemperatureLimitSchedule() {
    getImpl<detail::FanZoneExhaust_Impl>()->resetMinimumZoneTemperatureLimitSchedule();
  }

  boost::optional<Schedule> FanZoneExhaust::balancedExhaustFractionSchedule() const {
    return getImpl<detail::FanZoneExhaust_Impl>()->balancedExhaustFractionSchedule();
  }

  bool FanZoneExhaust::setBalancedExhaustFractionSchedule(Schedule& schedule) {
    return getImpl<detail::FanZoneExhaust_Impl>()->setBalancedExhaustFractionSchedule(schedule);
  }

  void FanZoneExhaust::resetBalancedExhaustFractionSchedule() {
    getImpl<detail::FanZoneExhaust_Impl>()->resetBalancedExhaustFractionSchedule();
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    const std::vector<std::string>& FanZoneExhaust_Impl::outputVariableNames() const {
      static const std::vector<std::string> results{
        "Fan Electricity Rate",   "Fan Rise in Air Temperature",       "Fan Heat Gain to Air",           "Fan Electricity Energy",
        "Fan Air Mass Flow Rate", "Fan Unbalanced Air Mass Flow Rate", "Fan Balanced Air Mass Flow Rate"};
      return results;
    }

    bool FanZoneExhaust_Impl::addToThermalZone(ThermalZone& thermalZone) {
      if (thermalZone.model() != model()) {
        return false;
      }

      removeFromThermalZone();
      thermalZone.setUseIdealAirLoads(false);

      auto zoneImpl = thermalZone.getImpl<detail::ThermalZone_Impl>();
      auto equipmentList = zoneImpl->getZoneHVACEquipmentList();
      OS_ASSERT(equipmentList.addEquipment(getObject<ModelObject>()));

      const auto objectName = getObject<ModelObject>().nameString();
      auto inlet = model().getOrCreateTransientByName<Node>(objectName + " Air Inlet Node");
      auto outlet = model().getOrCreateTransientByName<Node>(objectName + " Air Outlet Node");

      OS_ASSERT(setPointer(inletPort(), inlet.handle(), false));
      OS_ASSERT(setPointer(outletPort(), outlet.handle(), false));

      auto connections = zoneImpl->getZoneHVACEquipmentConnections();
      auto connectionsImpl = connections.getImpl<detail::ZoneHVACEquipmentConnections_Impl>();
      OS_ASSERT(connectionsImpl);
      OS_ASSERT(connectionsImpl->addZoneAirExhaustNode(inlet));
      return true;
    }

    void FanZoneExhaust_Impl::removeFromThermalZone() {
      auto zone = thermalZone();
      if (!zone) {
        disconnect();
        return;
      }

      auto inlet = inletNode();
      auto outlet = outletNode();

      auto zoneImpl = zone->getImpl<detail::ThermalZone_Impl>();
      if (auto connections = zoneImpl->zoneHVACEquipmentConnections()) {
        auto connectionsImpl = connections->getImpl<detail::ZoneHVACEquipmentConnections_Impl>();
        OS_ASSERT(connectionsImpl);
        if (inlet) {
          OS_ASSERT(connectionsImpl->removeZoneAirExhaustNode(*inlet));
        }
      }

      if (auto equipmentList = zoneImpl->zoneHVACEquipmentList()) {
        OS_ASSERT(equipmentList->removeEquipment(getObject<ModelObject>()));
      }

      if (inletPort() != 0u) {
        setPointer(inletPort(), Handle(), false);
      }
      if (outletPort() != 0u) {
        setPointer(outletPort(), Handle(), false);
      }

      disconnect();
      for (auto node : {inlet, outlet}) {
        if (node && node->sources().empty()) {
          node->remove();
        }
      }
    }

    unsigned FanZoneExhaust_Impl::inletPort() const {
      return openstudio::Fan_ZoneExhaustFields::AirInletNodeName;
    }

    unsigned FanZoneExhaust_Impl::outletPort() const {
      return openstudio::Fan_ZoneExhaustFields::AirOutletNodeName;
    }

    boost::optional<openstudio::epmodel::Schedule> FanZoneExhaust_Impl::availabilitySchedule() const {
      return getObject<ModelObject>().getModelObjectTarget<openstudio::epmodel::Schedule>(
        openstudio::Fan_ZoneExhaustFields::AvailabilityScheduleName);
    }

    bool FanZoneExhaust_Impl::setAvailabilitySchedule(openstudio::epmodel::Schedule& schedule) {
      return ModelObject_Impl::setSchedule(openstudio::Fan_ZoneExhaustFields::AvailabilityScheduleName, "FanZoneExhaust", "Availability", schedule);
    }

    void FanZoneExhaust_Impl::resetAvailabilitySchedule() {
      OS_ASSERT(setString(openstudio::Fan_ZoneExhaustFields::AvailabilityScheduleName, ""));
    }

    double FanZoneExhaust_Impl::fanTotalEfficiency() const {
      const auto value = getDouble(openstudio::Fan_ZoneExhaustFields::FanTotalEfficiency, true);
      OS_ASSERT(value);
      return *value;
    }

    bool FanZoneExhaust_Impl::setFanTotalEfficiency(double fanTotalEfficiency) {
      return setDouble(openstudio::Fan_ZoneExhaustFields::FanTotalEfficiency, fanTotalEfficiency);
    }

    double FanZoneExhaust_Impl::pressureRise() const {
      const auto value = getDouble(openstudio::Fan_ZoneExhaustFields::PressureRise, true);
      OS_ASSERT(value);
      return *value;
    }

    bool FanZoneExhaust_Impl::setPressureRise(double pressureRise) {
      const bool result = setDouble(openstudio::Fan_ZoneExhaustFields::PressureRise, pressureRise);
      OS_ASSERT(result);
      return result;
    }

    boost::optional<double> FanZoneExhaust_Impl::maximumFlowRate() const {
      return getDouble(openstudio::Fan_ZoneExhaustFields::MaximumFlowRate, true);
    }

    bool FanZoneExhaust_Impl::setMaximumFlowRate(double maximumFlowRate) {
      return setDouble(openstudio::Fan_ZoneExhaustFields::MaximumFlowRate, maximumFlowRate);
    }

    void FanZoneExhaust_Impl::resetMaximumFlowRate() {
      const bool result = setString(openstudio::Fan_ZoneExhaustFields::MaximumFlowRate, "");
      OS_ASSERT(result);
    }

    std::string FanZoneExhaust_Impl::endUseSubcategory() const {
      const auto value = getString(openstudio::Fan_ZoneExhaustFields::EndUseSubcategory, true);
      OS_ASSERT(value);
      return *value;
    }

    bool FanZoneExhaust_Impl::setEndUseSubcategory(const std::string& endUseSubcategory) {
      const bool result = setString(openstudio::Fan_ZoneExhaustFields::EndUseSubcategory, endUseSubcategory);
      OS_ASSERT(result);
      return result;
    }

    boost::optional<openstudio::epmodel::Schedule> FanZoneExhaust_Impl::flowFractionSchedule() const {
      return getObject<ModelObject>().getModelObjectTarget<openstudio::epmodel::Schedule>(
        openstudio::Fan_ZoneExhaustFields::FlowFractionScheduleName);
    }

    bool FanZoneExhaust_Impl::setFlowFractionSchedule(openstudio::epmodel::Schedule& schedule) {
      return ModelObject_Impl::setSchedule(openstudio::Fan_ZoneExhaustFields::FlowFractionScheduleName, "FanZoneExhaust", "Flow Fraction", schedule);
    }

    void FanZoneExhaust_Impl::resetFlowFractionSchedule() {
      OS_ASSERT(setString(openstudio::Fan_ZoneExhaustFields::FlowFractionScheduleName, ""));
    }

    std::string FanZoneExhaust_Impl::systemAvailabilityManagerCouplingMode() const {
      const auto value = getString(openstudio::Fan_ZoneExhaustFields::SystemAvailabilityManagerCouplingMode, true);
      OS_ASSERT(value);
      return *value;
    }

    bool FanZoneExhaust_Impl::setSystemAvailabilityManagerCouplingMode(const std::string& systemAvailabilityManagerCouplingMode) {
      return setString(openstudio::Fan_ZoneExhaustFields::SystemAvailabilityManagerCouplingMode, systemAvailabilityManagerCouplingMode);
    }

    boost::optional<openstudio::epmodel::Schedule> FanZoneExhaust_Impl::minimumZoneTemperatureLimitSchedule() const {
      return getObject<ModelObject>().getModelObjectTarget<openstudio::epmodel::Schedule>(
        openstudio::Fan_ZoneExhaustFields::MinimumZoneTemperatureLimitScheduleName);
    }

    bool FanZoneExhaust_Impl::setMinimumZoneTemperatureLimitSchedule(openstudio::epmodel::Schedule& schedule) {
      return ModelObject_Impl::setSchedule(openstudio::Fan_ZoneExhaustFields::MinimumZoneTemperatureLimitScheduleName, "FanZoneExhaust",
                                           "Minimum Zone Temperature Limit", schedule);
    }

    void FanZoneExhaust_Impl::resetMinimumZoneTemperatureLimitSchedule() {
      OS_ASSERT(setString(openstudio::Fan_ZoneExhaustFields::MinimumZoneTemperatureLimitScheduleName, ""));
    }

    boost::optional<openstudio::epmodel::Schedule> FanZoneExhaust_Impl::balancedExhaustFractionSchedule() const {
      return getObject<ModelObject>().getModelObjectTarget<openstudio::epmodel::Schedule>(
        openstudio::Fan_ZoneExhaustFields::BalancedExhaustFractionScheduleName);
    }

    bool FanZoneExhaust_Impl::setBalancedExhaustFractionSchedule(openstudio::epmodel::Schedule& schedule) {
      return ModelObject_Impl::setSchedule(openstudio::Fan_ZoneExhaustFields::BalancedExhaustFractionScheduleName, "FanZoneExhaust",
                                           "Balanced Exhaust Fraction", schedule);
    }

    void FanZoneExhaust_Impl::resetBalancedExhaustFractionSchedule() {
      OS_ASSERT(setString(openstudio::Fan_ZoneExhaustFields::BalancedExhaustFractionScheduleName, ""));
    }

    std::vector<std::string> FanZoneExhaust_Impl::systemAvailabilityManagerCouplingModeValues() const {
      return openstudio::epmodel::FanZoneExhaust::systemAvailabilityManagerCouplingModeValues();
    }

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio
