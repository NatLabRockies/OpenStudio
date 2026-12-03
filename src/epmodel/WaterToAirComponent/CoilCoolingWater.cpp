/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "WaterToAirComponent/CoilCoolingWater.hpp"
#include "WaterToAirComponent/CoilCoolingWater_Impl.hpp"

#include "HVACComponent/ControllerWaterCoil.hpp"
#include "HVACComponent/ControllerWaterCoil_Impl.hpp"
#include "HVACComponent/AirLoopHVACOutdoorAirSystem.hpp"
#include "HVACComponent/AirLoopHVACOutdoorAirSystem_Impl.hpp"
#include "ModelObject/AirLoopHVACDedicatedOutdoorAirSystem.hpp"
#include "Loop/AirLoopHVAC.hpp"
#include "Loop/AirLoopHVAC_Impl.hpp"
#include "Model.hpp"
#include "ModelObject/AirflowNetworkDistributionComponentCoil.hpp"
#include "ModelObject/AirflowNetworkDistributionComponentCoil_Impl.hpp"
#include "Schedule/Schedule.hpp"
#include "Schedule/Schedule_Impl.hpp"
#include "StraightComponent/CoilSystemCoolingWater.hpp"
#include "StraightComponent/CoilSystemCoolingWater_Impl.hpp"
#include "StraightComponent/CoilSystemCoolingWaterHeatExchangerAssisted.hpp"
#include "StraightComponent/CoilSystemCoolingWaterHeatExchangerAssisted_Impl.hpp"
#include "StraightComponent/Node.hpp"
#include "ZoneHVACComponent/ZoneHVACComponent.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/core/StringHelpers.hpp>
#include <utilities/idd/AirflowNetwork_Distribution_Component_Coil_FieldEnums.hxx>
#include <utilities/idd/CoilSystem_Cooling_Water_FieldEnums.hxx>
#include <utilities/idd/CoilSystem_Cooling_Water_HeatExchangerAssisted_FieldEnums.hxx>
#include <utilities/idd/Coil_Cooling_Water_FieldEnums.hxx>
#include <utilities/idd/Controller_WaterCoil_FieldEnums.hxx>
#include <utilities/idd/IddEnums.hxx>
#include <utilities/idd/IddFactory.hxx>
#include <utilities/idd/IddObject.hpp>

namespace openstudio {
namespace epmodel {

  namespace {

    // EnergyPlus stores the controller-side relationship only through nodes.
    // The actuator node is stable while a plant-connected coil is detached or
    // moved on the air side. Prefer the exact two-node match, then accept one
    // unambiguous actuator-node match so the same controller survives the move.
    boost::optional<ControllerWaterCoil> inferControllerForCoil(const CoilCoolingWater& coil) {
      const auto waterInlet = coil.waterInletModelObject();
      const auto airOutlet = coil.airOutletModelObject();
      if (!waterInlet) {
        return boost::none;
      }

      boost::optional<ControllerWaterCoil> actuatorMatch;
      for (const auto& controller : coil.model().getConcreteModelObjects<ControllerWaterCoil>()) {
        const auto actuatorNode = controller.actuatorNode();
        const auto sensorNode = controller.sensorNode();
        if (!actuatorNode || actuatorNode->handle() != waterInlet->handle()) {
          continue;
        }
        if (airOutlet && sensorNode && sensorNode->handle() == airOutlet->handle()) {
          return controller;
        }
        if (actuatorMatch) {
          return boost::none;
        }
        actuatorMatch = controller;
      }

      return actuatorMatch;
    }

    // Canonical OpenStudio suppresses a dedicated ControllerWaterCoil when the
    // cooling coil is already contained by CoilSystemCoolingWater, either directly
    // or through CoilSystemCoolingWaterHeatExchangerAssisted. Epmodel does not yet
    // expose those child relationships as first-class wrapper APIs, so the
    // contained-system check follows the persisted EnergyPlus references instead.
    std::vector<AirflowNetworkDistributionComponentCoil> attachedAirflowNetworkDistributionComponentCoils(const ModelObject& object) {
      std::vector<AirflowNetworkDistributionComponentCoil> result;
      for (const auto& source : object.getSources(AirflowNetworkDistributionComponentCoil::iddObjectType())) {
        if (auto afnComponent = source.optionalCast<AirflowNetworkDistributionComponentCoil>()) {
          result.push_back(*afnComponent);
        }
      }
      return result;
    }

    bool isContainedByCoolingWaterSystem(const CoilCoolingWater& coil) {
      for (const auto& system : coil.model().getConcreteModelObjects<CoilSystemCoolingWater>()) {
        const auto directTarget = system.getModelObjectTarget<ModelObject>(openstudio::CoilSystem_Cooling_WaterFields::CoolingCoilName);
        if (directTarget && directTarget->handle() == coil.handle()) {
          return true;
        }

        const auto companionTarget =
          system.getModelObjectTarget<ModelObject>(openstudio::CoilSystem_Cooling_WaterFields::CompanionCoilUsedForHeatRecovery);
        if (companionTarget && companionTarget->handle() == coil.handle()) {
          return true;
        }

        const auto hxAssisted =
          system.getModelObjectTarget<CoilSystemCoolingWaterHeatExchangerAssisted>(openstudio::CoilSystem_Cooling_WaterFields::CoolingCoilName);
        if (!hxAssisted) {
          continue;
        }

        const auto nestedTarget =
          hxAssisted->getModelObjectTarget<ModelObject>(openstudio::CoilSystem_Cooling_Water_HeatExchangerAssistedFields::CoolingCoilName);
        if (nestedTarget && nestedTarget->handle() == coil.handle()) {
          return true;
        }
      }

      return false;
    }

    bool isCoolingCoilOfHeatExchangerAssisted(const CoilCoolingWater& coil) {
      for (const auto& hxAssisted : coil.model().getConcreteModelObjects<CoilSystemCoolingWaterHeatExchangerAssisted>()) {
        const auto coolingCoil =
          hxAssisted.getModelObjectTarget<ModelObject>(openstudio::CoilSystem_Cooling_Water_HeatExchangerAssistedFields::CoolingCoilName);
        if (coolingCoil && coolingCoil->handle() == coil.handle()) {
          return true;
        }
      }

      return false;
    }

    bool isPrimaryCoolingCoilOfCoolingWaterSystem(const CoilCoolingWater& coil) {
      for (const auto& system : coil.model().getConcreteModelObjects<CoilSystemCoolingWater>()) {
        const auto directTarget = system.getModelObjectTarget<ModelObject>(openstudio::CoilSystem_Cooling_WaterFields::CoolingCoilName);
        if (directTarget && directTarget->handle() == coil.handle()) {
          return true;
        }

        const auto hxAssisted =
          system.getModelObjectTarget<CoilSystemCoolingWaterHeatExchangerAssisted>(openstudio::CoilSystem_Cooling_WaterFields::CoolingCoilName);
        if (!hxAssisted) {
          continue;
        }

        const auto nestedTarget =
          hxAssisted->getModelObjectTarget<ModelObject>(openstudio::CoilSystem_Cooling_Water_HeatExchangerAssistedFields::CoolingCoilName);
        if (nestedTarget && nestedTarget->handle() == coil.handle()) {
          return true;
        }
      }

      return false;
    }

    void syncAirLoopWaterCoilControllers(const CoilCoolingWater& coil) {
      if (auto oaSystem = coil.airLoopHVACOutdoorAirSystem()) {
        OS_ASSERT(oaSystem->getImpl<detail::AirLoopHVACOutdoorAirSystem_Impl>()->syncWaterCoilControllers());
        return;
      }
      if (auto airLoop = coil.airLoopHVAC()) {
        airLoop->getImpl<detail::AirLoopHVAC_Impl>()->syncSupplyWaterCoilControllers();
        return;
      }
      for (const auto& assistedSystem : coil.model().getConcreteModelObjects<CoilSystemCoolingWaterHeatExchangerAssisted>()) {
        const auto coolingCoil =
          assistedSystem.getModelObjectTarget<ModelObject>(openstudio::CoilSystem_Cooling_Water_HeatExchangerAssistedFields::CoolingCoilName);
        if (!coolingCoil || coolingCoil->handle() != coil.handle()) {
          continue;
        }
        if (auto airLoop = assistedSystem.airLoopHVAC()) {
          airLoop->getImpl<detail::AirLoopHVAC_Impl>()->syncSupplyWaterCoilControllers();
        }
        return;
      }
    }

    void removeControllerWaterCoil(ControllerWaterCoil& controller) {
      // NodeType fields participate in epmodel's live pointer graph, but they
      // are not Workspace object-list fields and generic removal does not
      // clear their reverse pointers. Detach them explicitly before deleting
      // the controller so later loop traversal cannot encounter its handle.
      auto controllerImpl = controller.getImpl<detail::ControllerWaterCoil_Impl>();
      OS_ASSERT(controllerImpl);
      (void)controllerImpl->setPointer(openstudio::Controller_WaterCoilFields::SensorNodeName, openstudio::Handle(), false);
      (void)controllerImpl->setPointer(openstudio::Controller_WaterCoilFields::ActuatorNodeName, openstudio::Handle(), false);
      controller.remove();
    }

  }  // namespace

  CoilCoolingWater::CoilCoolingWater(const Model& model, Schedule& availabilitySchedule)
    : WaterToAirComponent(CoilCoolingWater::iddObjectType(), model) {
    OS_ASSERT(setAvailabilitySchedule(availabilitySchedule));
    // NOTE: [model-parity-override] Heat Exchanger Configuration: Model CrossFlow (OS:Coil:Cooling:Water default), E+ default CounterFlow
    OS_ASSERT(setHeatExchangerConfiguration("CrossFlow"));
  }

  CoilCoolingWater::CoilCoolingWater(const Model& model) : WaterToAirComponent(CoilCoolingWater::iddObjectType(), model) {
    auto schedule = model.alwaysOnDiscreteSchedule();
    OS_ASSERT(setAvailabilitySchedule(schedule));
    // NOTE: [model-parity-override] Heat Exchanger Configuration: Model CrossFlow (OS:Coil:Cooling:Water default), E+ default CounterFlow
    OS_ASSERT(setHeatExchangerConfiguration("CrossFlow"));
  }

  CoilCoolingWater::CoilCoolingWater(std::shared_ptr<detail::CoilCoolingWater_Impl> impl) : WaterToAirComponent(std::move(impl)) {}

  IddObjectType CoilCoolingWater::iddObjectType() {
    return IddObjectType::Coil_Cooling_Water;
  }

  std::vector<std::string> CoilCoolingWater::typeOfAnalysisValues() {
    return getIddKeyNames(IddFactory::instance().getObject(iddObjectType()).get(), openstudio::Coil_Cooling_WaterFields::TypeofAnalysis);
  }

  std::vector<std::string> CoilCoolingWater::heatExchangerConfigurationValues() {
    return getIddKeyNames(IddFactory::instance().getObject(iddObjectType()).get(), openstudio::Coil_Cooling_WaterFields::HeatExchangerConfiguration);
  }

  Schedule CoilCoolingWater::availabilitySchedule() const {
    return getImpl<detail::CoilCoolingWater_Impl>()->availabilitySchedule();
  }

  Schedule CoilCoolingWater::availableSchedule() const {
    return availabilitySchedule();
  }

  bool CoilCoolingWater::setAvailabilitySchedule(Schedule& schedule) {
    return getImpl<detail::CoilCoolingWater_Impl>()->setAvailabilitySchedule(schedule);
  }

  bool CoilCoolingWater::setAvailableSchedule(Schedule& schedule) {
    return setAvailabilitySchedule(schedule);
  }

  boost::optional<double> CoilCoolingWater::designWaterFlowRate() const {
    return getImpl<detail::CoilCoolingWater_Impl>()->designWaterFlowRate();
  }

  boost::optional<double> CoilCoolingWater::autosizedDesignWaterFlowRate() const {
    return getImpl<detail::CoilCoolingWater_Impl>()->autosizedDesignWaterFlowRate();
  }

  bool CoilCoolingWater::setDesignWaterFlowRate(double value) {
    return getImpl<detail::CoilCoolingWater_Impl>()->setDesignWaterFlowRate(value);
  }

  bool CoilCoolingWater::isDesignWaterFlowRateAutosized() const {
    return getImpl<detail::CoilCoolingWater_Impl>()->isDesignWaterFlowRateAutosized();
  }

  void CoilCoolingWater::autosizeDesignWaterFlowRate() {
    getImpl<detail::CoilCoolingWater_Impl>()->autosizeDesignWaterFlowRate();
  }

  boost::optional<double> CoilCoolingWater::designAirFlowRate() const {
    return getImpl<detail::CoilCoolingWater_Impl>()->designAirFlowRate();
  }

  boost::optional<double> CoilCoolingWater::autosizedDesignAirFlowRate() const {
    return getImpl<detail::CoilCoolingWater_Impl>()->autosizedDesignAirFlowRate();
  }

  bool CoilCoolingWater::setDesignAirFlowRate(double value) {
    return getImpl<detail::CoilCoolingWater_Impl>()->setDesignAirFlowRate(value);
  }

  bool CoilCoolingWater::isDesignAirFlowRateAutosized() const {
    return getImpl<detail::CoilCoolingWater_Impl>()->isDesignAirFlowRateAutosized();
  }

  void CoilCoolingWater::autosizeDesignAirFlowRate() {
    getImpl<detail::CoilCoolingWater_Impl>()->autosizeDesignAirFlowRate();
  }

  boost::optional<double> CoilCoolingWater::designInletWaterTemperature() const {
    return getImpl<detail::CoilCoolingWater_Impl>()->designInletWaterTemperature();
  }

  boost::optional<double> CoilCoolingWater::autosizedDesignInletWaterTemperature() const {
    return getImpl<detail::CoilCoolingWater_Impl>()->autosizedDesignInletWaterTemperature();
  }

  bool CoilCoolingWater::setDesignInletWaterTemperature(double value) {
    return getImpl<detail::CoilCoolingWater_Impl>()->setDesignInletWaterTemperature(value);
  }

  bool CoilCoolingWater::isDesignInletWaterTemperatureAutosized() const {
    return getImpl<detail::CoilCoolingWater_Impl>()->isDesignInletWaterTemperatureAutosized();
  }

  void CoilCoolingWater::autosizeDesignInletWaterTemperature() {
    getImpl<detail::CoilCoolingWater_Impl>()->autosizeDesignInletWaterTemperature();
  }

  boost::optional<double> CoilCoolingWater::designInletAirTemperature() const {
    return getImpl<detail::CoilCoolingWater_Impl>()->designInletAirTemperature();
  }

  boost::optional<double> CoilCoolingWater::autosizedDesignInletAirTemperature() const {
    return getImpl<detail::CoilCoolingWater_Impl>()->autosizedDesignInletAirTemperature();
  }

  bool CoilCoolingWater::setDesignInletAirTemperature(double value) {
    return getImpl<detail::CoilCoolingWater_Impl>()->setDesignInletAirTemperature(value);
  }

  bool CoilCoolingWater::isDesignInletAirTemperatureAutosized() const {
    return getImpl<detail::CoilCoolingWater_Impl>()->isDesignInletAirTemperatureAutosized();
  }

  void CoilCoolingWater::autosizeDesignInletAirTemperature() {
    getImpl<detail::CoilCoolingWater_Impl>()->autosizeDesignInletAirTemperature();
  }

  boost::optional<double> CoilCoolingWater::designOutletAirTemperature() const {
    return getImpl<detail::CoilCoolingWater_Impl>()->designOutletAirTemperature();
  }

  boost::optional<double> CoilCoolingWater::autosizedDesignOutletAirTemperature() const {
    return getImpl<detail::CoilCoolingWater_Impl>()->autosizedDesignOutletAirTemperature();
  }

  bool CoilCoolingWater::setDesignOutletAirTemperature(double value) {
    return getImpl<detail::CoilCoolingWater_Impl>()->setDesignOutletAirTemperature(value);
  }

  bool CoilCoolingWater::isDesignOutletAirTemperatureAutosized() const {
    return getImpl<detail::CoilCoolingWater_Impl>()->isDesignOutletAirTemperatureAutosized();
  }

  void CoilCoolingWater::autosizeDesignOutletAirTemperature() {
    getImpl<detail::CoilCoolingWater_Impl>()->autosizeDesignOutletAirTemperature();
  }

  boost::optional<double> CoilCoolingWater::designInletAirHumidityRatio() const {
    return getImpl<detail::CoilCoolingWater_Impl>()->designInletAirHumidityRatio();
  }

  boost::optional<double> CoilCoolingWater::autosizedDesignInletAirHumidityRatio() const {
    return getImpl<detail::CoilCoolingWater_Impl>()->autosizedDesignInletAirHumidityRatio();
  }

  bool CoilCoolingWater::setDesignInletAirHumidityRatio(double value) {
    return getImpl<detail::CoilCoolingWater_Impl>()->setDesignInletAirHumidityRatio(value);
  }

  bool CoilCoolingWater::isDesignInletAirHumidityRatioAutosized() const {
    return getImpl<detail::CoilCoolingWater_Impl>()->isDesignInletAirHumidityRatioAutosized();
  }

  void CoilCoolingWater::autosizeDesignInletAirHumidityRatio() {
    getImpl<detail::CoilCoolingWater_Impl>()->autosizeDesignInletAirHumidityRatio();
  }

  boost::optional<double> CoilCoolingWater::designOutletAirHumidityRatio() const {
    return getImpl<detail::CoilCoolingWater_Impl>()->designOutletAirHumidityRatio();
  }

  boost::optional<double> CoilCoolingWater::autosizedDesignOutletAirHumidityRatio() const {
    return getImpl<detail::CoilCoolingWater_Impl>()->autosizedDesignOutletAirHumidityRatio();
  }

  bool CoilCoolingWater::setDesignOutletAirHumidityRatio(double value) {
    return getImpl<detail::CoilCoolingWater_Impl>()->setDesignOutletAirHumidityRatio(value);
  }

  bool CoilCoolingWater::isDesignOutletAirHumidityRatioAutosized() const {
    return getImpl<detail::CoilCoolingWater_Impl>()->isDesignOutletAirHumidityRatioAutosized();
  }

  void CoilCoolingWater::autosizeDesignOutletAirHumidityRatio() {
    getImpl<detail::CoilCoolingWater_Impl>()->autosizeDesignOutletAirHumidityRatio();
  }

  std::string CoilCoolingWater::typeOfAnalysis() const {
    return getImpl<detail::CoilCoolingWater_Impl>()->typeOfAnalysis();
  }

  bool CoilCoolingWater::setTypeOfAnalysis(const std::string& value) {
    return getImpl<detail::CoilCoolingWater_Impl>()->setTypeOfAnalysis(value);
  }

  std::string CoilCoolingWater::heatExchangerConfiguration() const {
    return getImpl<detail::CoilCoolingWater_Impl>()->heatExchangerConfiguration();
  }

  bool CoilCoolingWater::setHeatExchangerConfiguration(const std::string& value) {
    return getImpl<detail::CoilCoolingWater_Impl>()->setHeatExchangerConfiguration(value);
  }

  boost::optional<ControllerWaterCoil> CoilCoolingWater::controllerWaterCoil() const {
    return inferControllerForCoil(*this);
  }

  AirflowNetworkDistributionComponentCoil CoilCoolingWater::getAirflowNetworkEquivalentDuct(double length, double diameter) {
    return getImpl<detail::CoilCoolingWater_Impl>()->getAirflowNetworkEquivalentDuct(length, diameter);
  }

  boost::optional<AirflowNetworkDistributionComponentCoil> CoilCoolingWater::airflowNetworkEquivalentDuct() const {
    return getImpl<detail::CoilCoolingWater_Impl>()->airflowNetworkEquivalentDuct();
  }

  boost::optional<double> CoilCoolingWater::autosizedDesignCoilLoad() const {
    return getImpl<detail::CoilCoolingWater_Impl>()->autosizedDesignCoilLoad();
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    const std::vector<std::string>& CoilCoolingWater_Impl::outputVariableNames() const {
      static const std::vector<std::string> result{"Cooling Coil Total Cooling Energy",
                                                   "Cooling Coil Sensible Cooling Energy",
                                                   "Cooling Coil Total Cooling Rate",
                                                   "Cooling Coil Sensible Cooling Rate",
                                                   "Cooling Coil Wetted Area Fraction",
                                                   "Cooling Coil Condensate Volume Flow Rate",
                                                   "Cooling Coil Source Side Heat Transfer Energy",
                                                   "Cooling Coil Condensate Volume"};
      return result;
    }

    unsigned CoilCoolingWater_Impl::airInletPort() const {
      return openstudio::Coil_Cooling_WaterFields::AirInletNodeName;
    }

    unsigned CoilCoolingWater_Impl::airOutletPort() const {
      return openstudio::Coil_Cooling_WaterFields::AirOutletNodeName;
    }

    unsigned CoilCoolingWater_Impl::waterInletPort() const {
      return openstudio::Coil_Cooling_WaterFields::WaterInletNodeName;
    }

    unsigned CoilCoolingWater_Impl::waterOutletPort() const {
      return openstudio::Coil_Cooling_WaterFields::WaterOutletNodeName;
    }

    bool CoilCoolingWater_Impl::addToNode(Node& node) {
      auto thisCoil = getObject<openstudio::epmodel::CoilCoolingWater>();
      if (node.airLoopHVAC()) {
        if (isCoolingCoilOfHeatExchangerAssisted(thisCoil)) {
          LOG_FREE(Warn, "openstudio.epmodel.CoilCoolingWater",
                   thisCoil.briefDescription()
                     << " cannot be connected directly to an AirLoopHVAC when it's part of a parent CoilSystemCoolingWaterHeatExchangerAssisted. "
                        "Please call CoilSystemCoolingWaterHeatExchangerAssisted::addToNode instead");
          return false;
        }

        if (isPrimaryCoolingCoilOfCoolingWaterSystem(thisCoil)) {
          LOG_FREE(Warn, "openstudio.epmodel.CoilCoolingWater",
                   thisCoil.briefDescription()
                     << " cannot be connected directly to an AirLoopHVAC when it's the primary cooling coil of a parent CoilSystemCoolingWater. "
                        "Please call CoilSystemCoolingWater::addToNode instead");
          return false;
        }
      }

      const bool success = WaterToAirComponent_Impl::addToNode(node);
      if (!success) {
        return false;
      }

      syncControllerAfterAirTopologyChange();
      return true;
    }

    void CoilCoolingWater_Impl::syncControllerAfterAirTopologyChange() {
      auto thisCoil = getObject<openstudio::epmodel::CoilCoolingWater>();
      if (containingZoneHVACComponent()) {
        return;
      }

      if (isContainedByCoolingWaterSystem(thisCoil)) {
        if (auto controller = inferControllerForCoil(thisCoil)) {
          removeControllerWaterCoil(*controller);
          syncAirLoopWaterCoilControllers(thisCoil);
        }
        return;
      }

      if (auto containingComponent = containingHVACComponent(); containingComponent) {
        const auto containingType = containingComponent->iddObject().name();
        if (containingType.starts_with("AirTerminal:") || containingType.starts_with("OS:AirTerminal:")) {
          if (auto controller = inferControllerForCoil(thisCoil)) {
            removeControllerWaterCoil(*controller);
            syncAirLoopWaterCoilControllers(thisCoil);
          }
          return;
        }
      }

      const auto waterInlet = thisCoil.waterInletModelObject();
      const auto airOutlet = thisCoil.airOutletModelObject();
      if (!waterInlet || !airOutlet) {
        if (auto controller = inferControllerForCoil(thisCoil)) {
          removeControllerWaterCoil(*controller);
          syncAirLoopWaterCoilControllers(thisCoil);
        }
        return;
      }
      const auto actuatorNode = waterInlet->optionalCast<Node>();
      const auto sensorNode = airOutlet->optionalCast<Node>();
      if (!actuatorNode || !sensorNode) {
        return;
      }

      if (auto controller = inferControllerForCoil(thisCoil)) {
        if (auto action = controller->action(); action && !openstudio::istringEqual(*action, "Reverse")) {
          LOG_FREE(Warn, "openstudio.epmodel.CoilCoolingWater",
                   thisCoil.briefDescription() << " has an existing ControllerWaterCoil with action set to something other than 'Reverse'.");
        }
        OS_ASSERT(controller->setActuatorNode(*actuatorNode));
        OS_ASSERT(controller->setSensorNode(*sensorNode));
        syncAirLoopWaterCoilControllers(thisCoil);
        return;
      }

      ControllerWaterCoil controller(model());
      OS_ASSERT(controller.setAction("Reverse"));
      OS_ASSERT(controller.setActuatorNode(*actuatorNode));
      OS_ASSERT(controller.setSensorNode(*sensorNode));
      syncAirLoopWaterCoilControllers(thisCoil);
    }

    std::vector<ModelObject> CoilCoolingWater_Impl::children() const {
      std::vector<ModelObject> result;
      for (const auto& afnComponent : attachedAirflowNetworkDistributionComponentCoils(getObject<ModelObject>())) {
        result.push_back(afnComponent);
      }
      return result;
    }

    std::vector<IdfObject> CoilCoolingWater_Impl::remove() {
      if (!isRemovable()) {
        return {};
      }

      if (auto controller = inferControllerForCoil(getObject<openstudio::epmodel::CoilCoolingWater>())) {
        removeControllerWaterCoil(*controller);
        syncAirLoopWaterCoilControllers(getObject<openstudio::epmodel::CoilCoolingWater>());
      }

      for (auto& afnComponent : attachedAirflowNetworkDistributionComponentCoils(getObject<ModelObject>())) {
        afnComponent.remove();
      }

      return WaterToAirComponent_Impl::remove();
    }

    bool CoilCoolingWater_Impl::removeFromPlantLoop() {
      if (auto controller = inferControllerForCoil(getObject<openstudio::epmodel::CoilCoolingWater>())) {
        removeControllerWaterCoil(*controller);
        syncAirLoopWaterCoilControllers(getObject<openstudio::epmodel::CoilCoolingWater>());
      }
      return WaterToAirComponent_Impl::removeFromPlantLoop();
    }

    Schedule CoilCoolingWater_Impl::availabilitySchedule() const {
      auto schedule = getObject<ModelObject>().getModelObjectTarget<Schedule>(openstudio::Coil_Cooling_WaterFields::AvailabilityScheduleName);
      if (!schedule) {
        LOG_FREE(Error, "openstudio.epmodel.CoilCoolingWater", "Required availability schedule not set, using 'Always On' schedule");
        schedule = model().alwaysOnDiscreteSchedule();
        OS_ASSERT(schedule);
        OS_ASSERT(const_cast<CoilCoolingWater_Impl*>(this)->setAvailabilitySchedule(*schedule));
        schedule = getObject<ModelObject>().getModelObjectTarget<Schedule>(openstudio::Coil_Cooling_WaterFields::AvailabilityScheduleName);
      }
      OS_ASSERT(schedule);
      return *schedule;
    }

    bool CoilCoolingWater_Impl::setAvailabilitySchedule(Schedule& schedule) {
      return setSchedule(openstudio::Coil_Cooling_WaterFields::AvailabilityScheduleName, "CoilCoolingWater", "Availability", schedule);
    }

    boost::optional<double> CoilCoolingWater_Impl::designWaterFlowRate() const {
      return getDouble(openstudio::Coil_Cooling_WaterFields::DesignWaterFlowRate, true);
    }

    boost::optional<double> CoilCoolingWater_Impl::autosizedDesignWaterFlowRate() const {
      return boost::none;
    }

    bool CoilCoolingWater_Impl::setDesignWaterFlowRate(double value) {
      return setDouble(openstudio::Coil_Cooling_WaterFields::DesignWaterFlowRate, value);
    }

    bool CoilCoolingWater_Impl::isDesignWaterFlowRateAutosized() const {
      if (const auto value = getString(openstudio::Coil_Cooling_WaterFields::DesignWaterFlowRate, true)) {
        return openstudio::istringEqual(*value, "autosize");
      }
      return false;
    }

    void CoilCoolingWater_Impl::autosizeDesignWaterFlowRate() {
      OS_ASSERT(setString(openstudio::Coil_Cooling_WaterFields::DesignWaterFlowRate, "autosize"));
    }

    boost::optional<double> CoilCoolingWater_Impl::designAirFlowRate() const {
      return getDouble(openstudio::Coil_Cooling_WaterFields::DesignAirFlowRate, true);
    }

    boost::optional<double> CoilCoolingWater_Impl::autosizedDesignAirFlowRate() const {
      return boost::none;
    }

    bool CoilCoolingWater_Impl::setDesignAirFlowRate(double value) {
      return setDouble(openstudio::Coil_Cooling_WaterFields::DesignAirFlowRate, value);
    }

    bool CoilCoolingWater_Impl::isDesignAirFlowRateAutosized() const {
      if (const auto value = getString(openstudio::Coil_Cooling_WaterFields::DesignAirFlowRate, true)) {
        return openstudio::istringEqual(*value, "autosize");
      }
      return false;
    }

    void CoilCoolingWater_Impl::autosizeDesignAirFlowRate() {
      OS_ASSERT(setString(openstudio::Coil_Cooling_WaterFields::DesignAirFlowRate, "autosize"));
    }

    boost::optional<double> CoilCoolingWater_Impl::designInletWaterTemperature() const {
      return getDouble(openstudio::Coil_Cooling_WaterFields::DesignInletWaterTemperature, true);
    }

    boost::optional<double> CoilCoolingWater_Impl::autosizedDesignInletWaterTemperature() const {
      return boost::none;
    }

    bool CoilCoolingWater_Impl::setDesignInletWaterTemperature(double value) {
      return setDouble(openstudio::Coil_Cooling_WaterFields::DesignInletWaterTemperature, value);
    }

    bool CoilCoolingWater_Impl::isDesignInletWaterTemperatureAutosized() const {
      if (const auto value = getString(openstudio::Coil_Cooling_WaterFields::DesignInletWaterTemperature, true)) {
        return openstudio::istringEqual(*value, "autosize");
      }
      return false;
    }

    void CoilCoolingWater_Impl::autosizeDesignInletWaterTemperature() {
      OS_ASSERT(setString(openstudio::Coil_Cooling_WaterFields::DesignInletWaterTemperature, "autosize"));
    }

    boost::optional<double> CoilCoolingWater_Impl::designInletAirTemperature() const {
      return getDouble(openstudio::Coil_Cooling_WaterFields::DesignInletAirTemperature, true);
    }

    boost::optional<double> CoilCoolingWater_Impl::autosizedDesignInletAirTemperature() const {
      return boost::none;
    }

    bool CoilCoolingWater_Impl::setDesignInletAirTemperature(double value) {
      return setDouble(openstudio::Coil_Cooling_WaterFields::DesignInletAirTemperature, value);
    }

    bool CoilCoolingWater_Impl::isDesignInletAirTemperatureAutosized() const {
      if (const auto value = getString(openstudio::Coil_Cooling_WaterFields::DesignInletAirTemperature, true)) {
        return openstudio::istringEqual(*value, "autosize");
      }
      return false;
    }

    void CoilCoolingWater_Impl::autosizeDesignInletAirTemperature() {
      OS_ASSERT(setString(openstudio::Coil_Cooling_WaterFields::DesignInletAirTemperature, "autosize"));
    }

    boost::optional<double> CoilCoolingWater_Impl::designOutletAirTemperature() const {
      return getDouble(openstudio::Coil_Cooling_WaterFields::DesignOutletAirTemperature, true);
    }

    boost::optional<double> CoilCoolingWater_Impl::autosizedDesignOutletAirTemperature() const {
      return boost::none;
    }

    bool CoilCoolingWater_Impl::setDesignOutletAirTemperature(double value) {
      return setDouble(openstudio::Coil_Cooling_WaterFields::DesignOutletAirTemperature, value);
    }

    bool CoilCoolingWater_Impl::isDesignOutletAirTemperatureAutosized() const {
      if (const auto value = getString(openstudio::Coil_Cooling_WaterFields::DesignOutletAirTemperature, true)) {
        return openstudio::istringEqual(*value, "autosize");
      }
      return false;
    }

    void CoilCoolingWater_Impl::autosizeDesignOutletAirTemperature() {
      OS_ASSERT(setString(openstudio::Coil_Cooling_WaterFields::DesignOutletAirTemperature, "autosize"));
    }

    boost::optional<double> CoilCoolingWater_Impl::designInletAirHumidityRatio() const {
      return getDouble(openstudio::Coil_Cooling_WaterFields::DesignInletAirHumidityRatio, true);
    }

    boost::optional<double> CoilCoolingWater_Impl::autosizedDesignInletAirHumidityRatio() const {
      return boost::none;
    }

    bool CoilCoolingWater_Impl::setDesignInletAirHumidityRatio(double value) {
      return setDouble(openstudio::Coil_Cooling_WaterFields::DesignInletAirHumidityRatio, value);
    }

    bool CoilCoolingWater_Impl::isDesignInletAirHumidityRatioAutosized() const {
      if (const auto value = getString(openstudio::Coil_Cooling_WaterFields::DesignInletAirHumidityRatio, true)) {
        return openstudio::istringEqual(*value, "autosize");
      }
      return false;
    }

    void CoilCoolingWater_Impl::autosizeDesignInletAirHumidityRatio() {
      OS_ASSERT(setString(openstudio::Coil_Cooling_WaterFields::DesignInletAirHumidityRatio, "autosize"));
    }

    boost::optional<double> CoilCoolingWater_Impl::designOutletAirHumidityRatio() const {
      return getDouble(openstudio::Coil_Cooling_WaterFields::DesignOutletAirHumidityRatio, true);
    }

    boost::optional<double> CoilCoolingWater_Impl::autosizedDesignOutletAirHumidityRatio() const {
      return boost::none;
    }

    bool CoilCoolingWater_Impl::setDesignOutletAirHumidityRatio(double value) {
      return setDouble(openstudio::Coil_Cooling_WaterFields::DesignOutletAirHumidityRatio, value);
    }

    bool CoilCoolingWater_Impl::isDesignOutletAirHumidityRatioAutosized() const {
      if (const auto value = getString(openstudio::Coil_Cooling_WaterFields::DesignOutletAirHumidityRatio, true)) {
        return openstudio::istringEqual(*value, "autosize");
      }
      return false;
    }

    void CoilCoolingWater_Impl::autosizeDesignOutletAirHumidityRatio() {
      OS_ASSERT(setString(openstudio::Coil_Cooling_WaterFields::DesignOutletAirHumidityRatio, "autosize"));
    }

    std::string CoilCoolingWater_Impl::typeOfAnalysis() const {
      const auto value = getString(openstudio::Coil_Cooling_WaterFields::TypeofAnalysis, true);
      OS_ASSERT(value);
      return *value;
    }

    bool CoilCoolingWater_Impl::setTypeOfAnalysis(const std::string& value) {
      return setString(openstudio::Coil_Cooling_WaterFields::TypeofAnalysis, value);
    }

    std::string CoilCoolingWater_Impl::heatExchangerConfiguration() const {
      const auto value = getString(openstudio::Coil_Cooling_WaterFields::HeatExchangerConfiguration, true);
      OS_ASSERT(value);
      return *value;
    }

    bool CoilCoolingWater_Impl::setHeatExchangerConfiguration(const std::string& value) {
      return setString(openstudio::Coil_Cooling_WaterFields::HeatExchangerConfiguration, value);
    }

    std::vector<std::string> CoilCoolingWater_Impl::typeOfAnalysisValues() const {
      return CoilCoolingWater::typeOfAnalysisValues();
    }

    std::vector<std::string> CoilCoolingWater_Impl::heatExchangerConfigurationValues() const {
      return CoilCoolingWater::heatExchangerConfigurationValues();
    }

    AirflowNetworkDistributionComponentCoil CoilCoolingWater_Impl::getAirflowNetworkEquivalentDuct(double length, double diameter) {
      constexpr const char* coilObjectType = "Coil:Cooling:Water";
      if (auto component = airflowNetworkEquivalentDuct()) {
        if (!openstudio::istringEqual(component->coilObjectType(), coilObjectType)) {
          OS_ASSERT(component->setCoilObjectType(coilObjectType));
        }
        if (component->airPathLength() != length) {
          component->setAirPathLength(length);
        }
        if (component->airPathHydraulicDiameter() != diameter) {
          component->setAirPathHydraulicDiameter(diameter);
        }
        return *component;
      }

      AirflowNetworkDistributionComponentCoil component(model());
      OS_ASSERT(component.setPointer(openstudio::AirflowNetwork_Distribution_Component_CoilFields::CoilName, handle()));
      OS_ASSERT(component.setCoilObjectType(coilObjectType));
      OS_ASSERT(component.setAirPathLength(length));
      OS_ASSERT(component.setAirPathHydraulicDiameter(diameter));
      return component;
    }

    boost::optional<AirflowNetworkDistributionComponentCoil> CoilCoolingWater_Impl::airflowNetworkEquivalentDuct() const {
      auto afnComponents = attachedAirflowNetworkDistributionComponentCoils(getObject<ModelObject>());
      if (afnComponents.size() == 1u) {
        return afnComponents.front();
      }
      if (afnComponents.size() > 1u) {
        LOG_FREE(Warn, "openstudio.epmodel.CoilCoolingWater",
                 briefDescription() << " has more than one AirflowNetwork distribution component coil attached, returning first.");
        return afnComponents.front();
      }
      return boost::none;
    }

    boost::optional<double> CoilCoolingWater_Impl::autosizedDesignCoilLoad() const {
      return boost::none;
    }

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio
