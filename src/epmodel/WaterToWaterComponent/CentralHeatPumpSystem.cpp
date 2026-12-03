/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "WaterToWaterComponent/CentralHeatPumpSystem.hpp"
#include "WaterToWaterComponent/CentralHeatPumpSystem_Impl.hpp"

#include "Loop/PlantLoop.hpp"
#include "Loop/PlantLoop_Impl.hpp"
#include "Model.hpp"
#include "Schedule/Schedule.hpp"
#include "Schedule/Schedule_Impl.hpp"
#include "StraightComponent/Node.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/core/DeprecatedHelpers.hpp>
#include <utilities/core/StringHelpers.hpp>
#include <utilities/idd/CentralHeatPumpSystem_FieldEnums.hxx>
#include <utilities/idd/IddEnums.hxx>

namespace openstudio {
namespace epmodel {

  CentralHeatPumpSystem::CentralHeatPumpSystem(const Model& model) : WaterToWaterComponent(CentralHeatPumpSystem::iddObjectType(), model) {
    // Keep required scalar fields populated for strict non-optional getters.
    OS_ASSERT(setAncillaryPower(0.0));
  }

  CentralHeatPumpSystem::CentralHeatPumpSystem(std::shared_ptr<detail::CentralHeatPumpSystem_Impl> impl) : WaterToWaterComponent(std::move(impl)) {}

  IddObjectType CentralHeatPumpSystem::iddObjectType() {
    return IddObjectType::CentralHeatPumpSystem;
  }

  std::vector<std::string> CentralHeatPumpSystem::controlMethodValues() {
    DEPRECATED_AT_MSG(3, 12, 0, "The Control Method field was removed from CentralHeatPumpSystem in EnergyPlus; SmartMixing is the only valid value.");
    return {"SmartMixing"};
  }

  std::string CentralHeatPumpSystem::controlMethod() const {
    DEPRECATED_AT_MSG(3, 12, 0, "The Control Method field was removed from CentralHeatPumpSystem in EnergyPlus; this always returns SmartMixing.");
    return "SmartMixing";
  }

  bool CentralHeatPumpSystem::setControlMethod(const std::string& controlMethod) {
    DEPRECATED_AT_MSG(3, 12, 0, "The Control Method field was removed from CentralHeatPumpSystem in EnergyPlus; this accepts only SmartMixing.");
    return istringEqual(controlMethod, "SmartMixing");
  }

  double CentralHeatPumpSystem::ancillaryPower() const {
    return getImpl<detail::CentralHeatPumpSystem_Impl>()->ancillaryPower();
  }

  bool CentralHeatPumpSystem::setAncillaryPower(double ancillaryPower) {
    return getImpl<detail::CentralHeatPumpSystem_Impl>()->setAncillaryPower(ancillaryPower);
  }

  boost::optional<Schedule> CentralHeatPumpSystem::ancillaryOperationSchedule() const {
    return getImpl<detail::CentralHeatPumpSystem_Impl>()->ancillaryOperationSchedule();
  }

  bool CentralHeatPumpSystem::setAncillaryOperationSchedule(Schedule& schedule) {
    return getImpl<detail::CentralHeatPumpSystem_Impl>()->setAncillaryOperationSchedule(schedule);
  }

  void CentralHeatPumpSystem::resetAncillaryOperationSchedule() {
    getImpl<detail::CentralHeatPumpSystem_Impl>()->resetAncillaryOperationSchedule();
  }

  boost::optional<PlantLoop> CentralHeatPumpSystem::coolingPlantLoop() const {
    return getImpl<detail::CentralHeatPumpSystem_Impl>()->coolingPlantLoop();
  }

  boost::optional<PlantLoop> CentralHeatPumpSystem::sourcePlantLoop() const {
    return getImpl<detail::CentralHeatPumpSystem_Impl>()->sourcePlantLoop();
  }

  boost::optional<PlantLoop> CentralHeatPumpSystem::heatingPlantLoop() const {
    return getImpl<detail::CentralHeatPumpSystem_Impl>()->heatingPlantLoop();
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    const std::vector<std::string>& CentralHeatPumpSystem_Impl::outputVariableNames() const {
      static const std::vector<std::string> result{"Chiller Heater System Cooling Electricity Rate",
                                                   "Chiller Heater System Cooling Electricity Energy",
                                                   "Chiller Heater System Heating Electricity Rate",
                                                   "Chiller Heater System Heating Electricity Energy",
                                                   "Chiller Heater System Cooling Rate",
                                                   "Chiller Heater System Cooling Energy",
                                                   "Chiller Heater System Heating Rate",
                                                   "Chiller Heater System Heating Energy",
                                                   "Chiller Heater System Source Heat Transfer Rate",
                                                   "Chiller Heater System Source Heat Transfer Energy",
                                                   "Chiller Heater System Cooling Inlet Temperature",
                                                   "Chiller Heater System Cooling Outlet Temperature",
                                                   "Chiller Heater System Cooling Mass Flow Rate",
                                                   "Chiller Heater System Heating Inlet Temperature",
                                                   "Chiller Heater System Heating Outlet Temperature",
                                                   "Chiller Heater System Heating Mass Flow Rate",
                                                   "Chiller Heater System Source Inlet Temperature",
                                                   "Chiller Heater System Source Outlet Temperature",
                                                   "Chiller Heater System Source Mass Flow Rate"};
      return result;
    }

    double CentralHeatPumpSystem_Impl::ancillaryPower() const {
      const auto value = getDouble(openstudio::CentralHeatPumpSystemFields::AncillaryPower, true);
      OS_ASSERT(value);
      return *value;
    }

    bool CentralHeatPumpSystem_Impl::setAncillaryPower(double ancillaryPower) {
      return setDouble(openstudio::CentralHeatPumpSystemFields::AncillaryPower, ancillaryPower);
    }

    boost::optional<Schedule> CentralHeatPumpSystem_Impl::ancillaryOperationSchedule() const {
      return getObject<ModelObject>().getModelObjectTarget<Schedule>(openstudio::CentralHeatPumpSystemFields::AncillaryOperationScheduleName);
    }

    bool CentralHeatPumpSystem_Impl::setAncillaryOperationSchedule(Schedule& schedule) {
      return setSchedule(openstudio::CentralHeatPumpSystemFields::AncillaryOperationScheduleName, "CentralHeatPumpSystem", "Ancillary Operation",
                         schedule);
    }

    void CentralHeatPumpSystem_Impl::resetAncillaryOperationSchedule() {
      OS_ASSERT(setString(openstudio::CentralHeatPumpSystemFields::AncillaryOperationScheduleName, ""));
    }

    unsigned CentralHeatPumpSystem_Impl::supplyInletPort() const {
      return openstudio::CentralHeatPumpSystemFields::CoolingLoopInletNodeName;
    }

    unsigned CentralHeatPumpSystem_Impl::supplyOutletPort() const {
      return openstudio::CentralHeatPumpSystemFields::CoolingLoopOutletNodeName;
    }

    unsigned CentralHeatPumpSystem_Impl::demandInletPort() const {
      return openstudio::CentralHeatPumpSystemFields::SourceLoopInletNodeName;
    }

    unsigned CentralHeatPumpSystem_Impl::demandOutletPort() const {
      return openstudio::CentralHeatPumpSystemFields::SourceLoopOutletNodeName;
    }

    unsigned CentralHeatPumpSystem_Impl::tertiaryInletPort() const {
      return openstudio::CentralHeatPumpSystemFields::HeatingLoopInletNodeName;
    }

    unsigned CentralHeatPumpSystem_Impl::tertiaryOutletPort() const {
      return openstudio::CentralHeatPumpSystemFields::HeatingLoopOutletNodeName;
    }

    bool CentralHeatPumpSystem_Impl::addToNode(Node& node) {
      auto tPlantLoop = node.plantLoop();
      if (tPlantLoop && tPlantLoop->supplyComponent(node.handle())) {
        if (auto coolingPlant = coolingPlantLoop()) {
          if (tPlantLoop.get() != coolingPlant.get() && !heatingPlantLoop()) {
            return addToTertiaryNode(node);
          }
        }
      }
      return WaterToWaterComponent_Impl::addToNode(node);
    }

    bool CentralHeatPumpSystem_Impl::addToTertiaryNode(Node& node) {
      auto tPlantLoop = node.plantLoop();
      if (tPlantLoop && tPlantLoop->supplyComponent(node.handle())) {
        return WaterToWaterComponent_Impl::addToTertiaryNode(node);
      }
      return false;
    }

    boost::optional<PlantLoop> CentralHeatPumpSystem_Impl::coolingPlantLoop() const {
      return WaterToWaterComponent_Impl::plantLoop();
    }

    boost::optional<PlantLoop> CentralHeatPumpSystem_Impl::sourcePlantLoop() const {
      return WaterToWaterComponent_Impl::secondaryPlantLoop();
    }

    boost::optional<PlantLoop> CentralHeatPumpSystem_Impl::heatingPlantLoop() const {
      return WaterToWaterComponent_Impl::tertiaryPlantLoop();
    }

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio
