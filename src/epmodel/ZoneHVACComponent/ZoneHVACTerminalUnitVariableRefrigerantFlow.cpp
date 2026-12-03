/***********************************************************************************************************************
 *  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
 *  See also https://openstudio.net/license
 ***********************************************************************************************************************/

#include "ZoneHVACComponent/ZoneHVACTerminalUnitVariableRefrigerantFlow.hpp"
#include "ZoneHVACComponent/ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl.hpp"

#include "HVACComponent.hpp"
#include "HVACComponent/AirLoopHVACOutdoorAirSystem.hpp"
#include "HVACComponent/AirLoopHVACOutdoorAirSystem_Impl.hpp"
#include "HVACComponent/AirConditionerVariableRefrigerantFlowFluidTemperatureControl.hpp"
#include "HVACComponent/AirConditionerVariableRefrigerantFlowFluidTemperatureControl_Impl.hpp"
#include "HVACComponent/AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR.hpp"
#include "HVACComponent/AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl.hpp"
#include "HVACComponent/ThermalZone.hpp"
#include "HVACComponent/ThermalZone_Impl.hpp"
#include "Branch.hpp"
#include "Branch_Impl.hpp"
#include "BranchList.hpp"
#include "Loop/AirLoopHVAC.hpp"
#include "Loop/AirLoopHVAC_Impl.hpp"
#include "Model.hpp"
#include "ModelObject.hpp"
#include "ModelObject/ModelObject_Impl.hpp"
#include "ModelObject/AirLoopHVACOutdoorAirSystemEquipmentList.hpp"
#include "ModelObject/AirLoopHVACOutdoorAirSystemEquipmentList_Impl.hpp"
#include "ModelObject/OutdoorAirMixer.hpp"
#include "ModelObject/OutdoorAirMixer_Impl.hpp"
#include "Schedule/Schedule.hpp"
#include "Schedule/Schedule_Impl.hpp"
#include "Schedule/ScheduleConstant.hpp"
#include "StraightComponent/AirConditionerVariableRefrigerantFlow.hpp"
#include "StraightComponent/AirConditionerVariableRefrigerantFlow_Impl.hpp"
#include "StraightComponent/CoilCoolingDXVariableRefrigerantFlow.hpp"
#include "StraightComponent/CoilCoolingDXVariableRefrigerantFlowFluidTemperatureControl.hpp"
#include "StraightComponent/CoilHeatingDXVariableRefrigerantFlow.hpp"
#include "StraightComponent/CoilHeatingDXVariableRefrigerantFlowFluidTemperatureControl.hpp"
#include "StraightComponent/FanOnOff.hpp"
#include "StraightComponent/FanSystemModel.hpp"
#include "StraightComponent/FanVariableVolume.hpp"
#include "StraightComponent/FanVariableVolume_Impl.hpp"
#include "StraightComponent/Node.hpp"
#include "StraightComponent/StraightComponent.hpp"
#include "StraightComponent/StraightComponent_Impl.hpp"
#include "WaterToAirComponent/WaterToAirComponent.hpp"
#include "WaterToAirComponent/WaterToAirComponent_Impl.hpp"

#include "../utilities/core/Assert.hpp"
#include "../utilities/core/Compare.hpp"
#include "../utilities/core/Logger.hpp"
#include "../utilities/core/StringHelpers.hpp"

#include <utilities/idd/IddFactory.hxx>
#include <utilities/idd/IddEnums.hxx>
#include <utilities/idd/OutdoorAir_Mixer_FieldEnums.hxx>
#include <utilities/idd/OutdoorAir_NodeList_FieldEnums.hxx>
#include <utilities/idd/ZoneHVAC_TerminalUnit_VariableRefrigerantFlow_FieldEnums.hxx>
#include <utilities/idf/IdfExtensibleGroup.hpp>
#include <utilities/idf/WorkspaceExtensibleGroup.hpp>
#include <utility>

namespace openstudio {
namespace epmodel {

  namespace {

    const Model& validateStandardVRFTerminalChildren(const Model& model, const CoilCoolingDXVariableRefrigerantFlow& coolingCoil,
                                                     const CoilHeatingDXVariableRefrigerantFlow& heatingCoil, const HVACComponent& fan) {
      if ((coolingCoil.model() != model) || (heatingCoil.model() != model) || (fan.model() != model)) {
        LOG_FREE_AND_THROW("openstudio.epmodel.ZoneHVACTerminalUnitVariableRefrigerantFlow",
                           "The supplied fan and coils must belong to the terminal's model.");
      }

      const auto fanType = fan.iddObject().type();
      if ((fanType != IddObjectType::OS_Fan_ConstantVolume) && (fanType != IddObjectType::OS_Fan_OnOff)
          && (fanType != IddObjectType::OS_Fan_SystemModel) && (fanType != IddObjectType::Fan_ConstantVolume) && (fanType != IddObjectType::Fan_OnOff)
          && (fanType != IddObjectType::Fan_SystemModel)) {
        LOG_FREE_AND_THROW("openstudio.epmodel.ZoneHVACTerminalUnitVariableRefrigerantFlow",
                           "A standard VRF terminal requires a FanConstantVolume, FanOnOff, or FanSystemModel supply fan, not "
                             << fan.briefDescription() << ".");
      }
      return model;
    }

    const Model& validateFluidVRFTerminalChildren(const Model& model, const CoilCoolingDXVariableRefrigerantFlowFluidTemperatureControl& coolingCoil,
                                                  const CoilHeatingDXVariableRefrigerantFlowFluidTemperatureControl& heatingCoil,
                                                  const HVACComponent& fan) {
      if ((coolingCoil.model() != model) || (heatingCoil.model() != model) || (fan.model() != model)) {
        LOG_FREE_AND_THROW("openstudio.epmodel.ZoneHVACTerminalUnitVariableRefrigerantFlow",
                           "The supplied fan and coils must belong to the terminal's model.");
      }

      const auto fanType = fan.iddObject().type();
      if ((fanType != IddObjectType::OS_Fan_SystemModel) && (fanType != IddObjectType::OS_Fan_VariableVolume)
          && (fanType != IddObjectType::Fan_SystemModel) && (fanType != IddObjectType::Fan_VariableVolume)) {
        LOG_FREE_AND_THROW("openstudio.epmodel.ZoneHVACTerminalUnitVariableRefrigerantFlow",
                           "A fluid-temperature-control VRF terminal requires a FanSystemModel or FanVariableVolume supply fan, not "
                             << fan.briefDescription() << ".");
      }
      return model;
    }

    void initializeVRFTerminalDefaults(ZoneHVACTerminalUnitVariableRefrigerantFlow& terminal, const Model& model) {
      auto alwaysOn = model.alwaysOnDiscreteSchedule();
      OS_ASSERT(terminal.setTerminalUnitAvailabilityschedule(alwaysOn));
      OS_ASSERT(terminal.setSupplyAirFanOperatingModeSchedule(alwaysOn));
      terminal.autosizeSupplyAirFlowRateDuringCoolingOperation();
      terminal.autosizeSupplyAirFlowRateWhenNoCoolingisNeeded();
      terminal.autosizeSupplyAirFlowRateDuringHeatingOperation();
      terminal.autosizeSupplyAirFlowRateWhenNoHeatingisNeeded();
      terminal.autosizeOutdoorAirFlowRateDuringCoolingOperation();
      terminal.autosizeOutdoorAirFlowRateDuringHeatingOperation();
      terminal.autosizeOutdoorAirFlowRateWhenNoCoolingorHeatingisNeeded();
      OS_ASSERT(terminal.setZoneTerminalUnitOnParasiticElectricEnergyUse(30.0));
      OS_ASSERT(terminal.setZoneTerminalUnitOffParasiticElectricEnergyUse(20.0));
      OS_ASSERT(terminal.setRatedTotalHeatingCapacitySizingRatio(1.0));
      terminal.autosizeMaximumSupplyAirTemperaturefromSupplementalHeater();
      OS_ASSERT(terminal.setMaximumOutdoorDryBulbTemperatureforSupplementalHeaterOperation(21.0));
      OS_ASSERT(terminal.setSupplyAirFanPlacement("DrawThrough"));
    }

    void reserveUniqueVRFTerminalName(ZoneHVACTerminalUnitVariableRefrigerantFlow& terminal, const Model& model) {
      // A caller may rename a terminal while its constructor-owned node names
      // remain unchanged. Do not let a later terminal reuse that vacated
      // default name and alias the first terminal's internal air path.
      const auto companionNameIsTaken = [&model](const std::string& terminalName) {
        return static_cast<bool>(model.getConcreteModelObjectByName<Node>(terminalName + " Air Inlet Node"))
               || static_cast<bool>(model.getConcreteModelObjectByName<Node>(terminalName + " Cooling Coil Outlet Node"))
               || static_cast<bool>(model.getConcreteModelObjectByName<OutdoorAirMixer>(terminalName + " OA Mixer"));
      };
      while (companionNameIsTaken(terminal.nameString())) {
        OS_ASSERT(terminal.setName(model.nextName(terminal.iddObjectType(), false)));
      }
    }

  }  // namespace

  ZoneHVACTerminalUnitVariableRefrigerantFlow::ZoneHVACTerminalUnitVariableRefrigerantFlow(const Model& model, bool isFluidTemperatureControl)
    : ZoneHVACComponent(ZoneHVACTerminalUnitVariableRefrigerantFlow::iddObjectType(), model) {
    OS_ASSERT(getImpl<detail::ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl>());
    initializeVRFTerminalDefaults(*this, model);
    reserveUniqueVRFTerminalName(*this, model);
    const auto baseName = nameString();
    if (isFluidTemperatureControl) {
      CoilCoolingDXVariableRefrigerantFlowFluidTemperatureControl coolingCoil(model);
      coolingCoil.setName(baseName + " Cooling Coil");
      CoilHeatingDXVariableRefrigerantFlowFluidTemperatureControl heatingCoil(model);
      heatingCoil.setName(baseName + " Heating Coil");
      FanSystemModel fan(model);
      fan.setName(baseName + " Fan");
      OS_ASSERT(setCoolingCoil(coolingCoil));
      OS_ASSERT(setHeatingCoil(heatingCoil));
      OS_ASSERT(setSupplyAirFan(fan));
    } else {
      auto alwaysOn = model.alwaysOnDiscreteSchedule();
      CoilCoolingDXVariableRefrigerantFlow coolingCoil(model);
      coolingCoil.setName(baseName + " Cooling Coil");
      CoilHeatingDXVariableRefrigerantFlow heatingCoil(model);
      heatingCoil.setName(baseName + " Heating Coil");
      FanOnOff fan(model, alwaysOn);
      fan.setName(baseName + " Fan");
      OS_ASSERT(setCoolingCoil(coolingCoil));
      OS_ASSERT(setHeatingCoil(heatingCoil));
      OS_ASSERT(setSupplyAirFan(fan));
    }
  }

  ZoneHVACTerminalUnitVariableRefrigerantFlow::ZoneHVACTerminalUnitVariableRefrigerantFlow(const Model& model,
                                                                                           const CoilCoolingDXVariableRefrigerantFlow& coolingCoil,
                                                                                           const CoilHeatingDXVariableRefrigerantFlow& heatingCoil,
                                                                                           const HVACComponent& fan)
    : ZoneHVACComponent(ZoneHVACTerminalUnitVariableRefrigerantFlow::iddObjectType(),
                        validateStandardVRFTerminalChildren(model, coolingCoil, heatingCoil, fan)) {
    OS_ASSERT(getImpl<detail::ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl>());
    initializeVRFTerminalDefaults(*this, model);
    reserveUniqueVRFTerminalName(*this, model);
    OS_ASSERT(setCoolingCoil(coolingCoil));
    OS_ASSERT(setHeatingCoil(heatingCoil));
    OS_ASSERT(setSupplyAirFan(fan));
  }

  ZoneHVACTerminalUnitVariableRefrigerantFlow::ZoneHVACTerminalUnitVariableRefrigerantFlow(
    const Model& model, const CoilCoolingDXVariableRefrigerantFlowFluidTemperatureControl& coolingCoil,
    const CoilHeatingDXVariableRefrigerantFlowFluidTemperatureControl& heatingCoil, const HVACComponent& fan)
    : ZoneHVACComponent(ZoneHVACTerminalUnitVariableRefrigerantFlow::iddObjectType(),
                        validateFluidVRFTerminalChildren(model, coolingCoil, heatingCoil, fan)) {
    OS_ASSERT(getImpl<detail::ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl>());
    initializeVRFTerminalDefaults(*this, model);
    reserveUniqueVRFTerminalName(*this, model);
    OS_ASSERT(setCoolingCoil(coolingCoil));
    OS_ASSERT(setHeatingCoil(heatingCoil));
    OS_ASSERT(setSupplyAirFan(fan));
  }

  ZoneHVACTerminalUnitVariableRefrigerantFlow::ZoneHVACTerminalUnitVariableRefrigerantFlow(
    std::shared_ptr<detail::ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl> impl)
    : ZoneHVACComponent(std::move(impl)) {}

  IddObjectType ZoneHVACTerminalUnitVariableRefrigerantFlow::iddObjectType() {
    return IddObjectType::ZoneHVAC_TerminalUnit_VariableRefrigerantFlow;
  }

  std::vector<std::string> ZoneHVACTerminalUnitVariableRefrigerantFlow::supplyAirFanPlacementValues() {
    return getIddKeyNames(IddFactory::instance().getObject(iddObjectType()).get(),
                          ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::SupplyAirFanPlacement);
  }

  Schedule ZoneHVACTerminalUnitVariableRefrigerantFlow::terminalUnitAvailabilityschedule() const {
    return getImpl<detail::ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl>()->terminalUnitAvailabilityschedule();
  }

  bool ZoneHVACTerminalUnitVariableRefrigerantFlow::setTerminalUnitAvailabilityschedule(Schedule& schedule) {
    return getImpl<detail::ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl>()->setTerminalUnitAvailabilityschedule(schedule);
  }

  namespace {

    const detail::ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl* impl(const ZoneHVACTerminalUnitVariableRefrigerantFlow* object) {
      return object->getImpl<detail::ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl>().get();
    }

    detail::ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl* impl(ZoneHVACTerminalUnitVariableRefrigerantFlow* object) {
      return object->getImpl<detail::ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl>().get();
    }

    // VRF terminals accept a small family of DX coil objects in both the
    // OpenStudio and EnergyPlus IDD spaces. Keeping that check local here
    // makes the setter rules explicit without pushing VRF-specific type
    // knowledge into the shared ZoneHVAC helpers.
    bool isVRFDXCoil(const HVACComponent& component) {
      const auto iddObjectType = component.iddObject().type();
      return (iddObjectType == IddObjectType::OS_Coil_Cooling_DX_VariableRefrigerantFlow)
             || (iddObjectType == IddObjectType::OS_Coil_Cooling_DX_VariableRefrigerantFlow_FluidTemperatureControl)
             || (iddObjectType == IddObjectType::OS_Coil_Heating_DX_VariableRefrigerantFlow)
             || (iddObjectType == IddObjectType::OS_Coil_Heating_DX_VariableRefrigerantFlow_FluidTemperatureControl)
             || (iddObjectType == IddObjectType::Coil_Cooling_DX_VariableRefrigerantFlow)
             || (iddObjectType == IddObjectType::Coil_Cooling_DX_VariableRefrigerantFlow_FluidTemperatureControl)
             || (iddObjectType == IddObjectType::Coil_Heating_DX_VariableRefrigerantFlow)
             || (iddObjectType == IddObjectType::Coil_Heating_DX_VariableRefrigerantFlow_FluidTemperatureControl);
    }

    // VRF terminal has one straight fan, VRF coils that epmodel now exposes as
    // straight components, and an optional water supplemental heater. Keeping
    // that supported child set local here still matters, but the actual port
    // lookup can now use the shared serial-air bases instead of hard-coding
    // each VRF coil field enum again.
    bool isVRFTerminalAirPathComponent(const HVACComponent& component) {
      return static_cast<bool>(component.optionalCast<StraightComponent>()) || static_cast<bool>(component.optionalCast<WaterToAirComponent>());
    }

    unsigned vrfTerminalAirInletPort(const HVACComponent& component) {
      if (auto straightComponent = component.optionalCast<StraightComponent>()) {
        return straightComponent->inletPort();
      }
      if (auto waterToAirComponent = component.optionalCast<WaterToAirComponent>()) {
        return waterToAirComponent->airInletPort();
      }
      return 0u;
    }

    unsigned vrfTerminalAirOutletPort(const HVACComponent& component) {
      if (auto straightComponent = component.optionalCast<StraightComponent>()) {
        return straightComponent->outletPort();
      }
      if (auto waterToAirComponent = component.optionalCast<WaterToAirComponent>()) {
        return waterToAirComponent->airOutletPort();
      }
      return 0u;
    }

    boost::optional<Node> vrfTerminalAirOutletNode(const HVACComponent& component) {
      const auto outletPort = vrfTerminalAirOutletPort(component);
      if (outletPort == 0u) {
        return boost::none;
      }
      return component.getImpl<detail::ModelObject_Impl>()->resolvedNodeTarget(outletPort);
    }

    OutdoorAirMixer getOrCreateOwnedOutdoorAirMixer(ModelObject& owner, unsigned fieldIndex, const std::string& preferredName) {
      if (auto existing = owner.getModelObjectTarget<OutdoorAirMixer>(fieldIndex)) {
        return *existing;
      }

      auto currentName = owner.getString(fieldIndex, true);
      if (currentName && !currentName->empty()) {
        if (auto existing = owner.model().getConcreteModelObjectByName<OutdoorAirMixer>(*currentName)) {
          return *existing;
        }
      }

      if (!preferredName.empty()) {
        if (auto existing = owner.model().getConcreteModelObjectByName<OutdoorAirMixer>(preferredName)) {
          return *existing;
        }
      }

      OutdoorAirMixer created(owner.model());
      if (!preferredName.empty() && !created.setName(preferredName)) {
        OS_ASSERT(created.setName(owner.model().nextName(OutdoorAirMixer::iddObjectType(), true)));
      }
      return created;
    }

    bool clearOwnedOutdoorAirMixer(ModelObject& owner, unsigned fieldIndex) {
      auto current = owner.getModelObjectTarget<OutdoorAirMixer>(fieldIndex);
      bool ownerIsOnlySource = false;
      if (current) {
        ownerIsOnlySource = true;
        for (const auto& source : current->sources()) {
          if (source.handle() != owner.handle()) {
            ownerIsOnlySource = false;
            break;
          }
        }
      }

      bool changed = owner.getImpl<detail::ModelObject_Impl>()->setPointer(fieldIndex, Handle(), false);
      if (current && ownerIsOnlySource && !current->remove().empty()) {
        changed = true;
      }
      return changed;
    }

    unsigned removeOutdoorAirNodeListEntries(const Model& model, const std::string& nodeName);

    bool ensureOutdoorAirNodeListEntry(const Model& model, const std::string& nodeName) {
      for (const auto& object : model.getObjectsByType(openstudio::IddObjectType::OutdoorAir_Node)) {
        if (openstudio::istringEqual(object.nameString(), nodeName)) {
          return removeOutdoorAirNodeListEntries(model, nodeName) > 0u;
        }
      }

      unsigned existingEntries = 0u;
      for (const auto& object : model.getObjectsByType(openstudio::IddObjectType::OutdoorAir_NodeList)) {
        for (const auto& group : object.extensibleGroups()) {
          auto workspaceGroup = group.optionalCast<openstudio::WorkspaceExtensibleGroup>();
          if (!workspaceGroup) {
            continue;
          }
          auto listedNodeName = workspaceGroup->getString(openstudio::OutdoorAir_NodeListExtensibleFields::NodeorNodeListName);
          if (listedNodeName && openstudio::istringEqual(*listedNodeName, nodeName)) {
            ++existingEntries;
          }
        }
      }

      if (existingEntries == 1u) {
        return false;
      }
      if (existingEntries > 1u) {
        removeOutdoorAirNodeListEntries(model, nodeName);
      }

      auto nodeList = ModelObject::create(openstudio::IddObjectType::OutdoorAir_NodeList, model);
      auto group = nodeList.pushExtensibleGroup().optionalCast<openstudio::WorkspaceExtensibleGroup>();
      if (!(group && group->setString(openstudio::OutdoorAir_NodeListExtensibleFields::NodeorNodeListName, nodeName))) {
        nodeList.remove();
        return false;
      }
      return true;
    }

    unsigned removeOutdoorAirNodeListEntries(const Model& model, const std::string& nodeName) {
      unsigned removedEntries = 0u;
      for (auto object : model.getObjectsByType(openstudio::IddObjectType::OutdoorAir_NodeList)) {
        const auto groups = object.extensibleGroups();
        std::vector<unsigned> matchingGroups;
        for (const auto& group : groups) {
          auto workspaceGroup = group.optionalCast<openstudio::WorkspaceExtensibleGroup>();
          if (!workspaceGroup) {
            continue;
          }
          auto listedNodeName = workspaceGroup->getString(openstudio::OutdoorAir_NodeListExtensibleFields::NodeorNodeListName);
          if (listedNodeName && openstudio::istringEqual(*listedNodeName, nodeName)) {
            matchingGroups.push_back(workspaceGroup->groupIndex());
          }
        }

        removedEntries += static_cast<unsigned>(matchingGroups.size());
        if (!matchingGroups.empty() && (matchingGroups.size() == groups.size())) {
          object.remove();
          continue;
        }
        for (auto it = matchingGroups.rbegin(); it != matchingGroups.rend(); ++it) {
          object.eraseExtensibleGroup(*it);
        }
      }
      return removedEntries;
    }

    unsigned removeUnusedOutdoorAirNodeListEntries(const Model& model, const std::string& nodeName) {
      if (nodeName.empty()) {
        return 0u;
      }

      // Outdoor-air declarations are shared model state. Remove the local
      // list entry only after every non-declaration NodeType field has stopped
      // using the same node.
      for (const auto& object : model.objects()) {
        if (object.iddObject().type() == openstudio::IddObjectType::OutdoorAir_NodeList) {
          continue;
        }
        for (unsigned fieldIndex = 0u; fieldIndex < object.numFields(); ++fieldIndex) {
          const auto iddField = object.iddObject().getField(fieldIndex);
          if (!(iddField && (iddField->properties().type == openstudio::IddFieldType::NodeType))) {
            continue;
          }
          const auto fieldValue = object.getString(fieldIndex);
          if (fieldValue && openstudio::istringEqual(*fieldValue, nodeName)) {
            return 0u;
          }
        }
      }

      return removeOutdoorAirNodeListEntries(model, nodeName);
    }

    void clearVRFTerminalAirNodes(ModelObject& owner, const std::vector<ModelObject>& children) {
      auto ownerImpl = owner.getImpl<detail::ModelObject_Impl>();
      OS_ASSERT(ownerImpl);
      OS_ASSERT(ownerImpl->setPointer(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::TerminalUnitAirInletNodeName, Handle(), false));
      OS_ASSERT(ownerImpl->setPointer(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::TerminalUnitAirOutletNodeName, Handle(), false));

      for (const auto& child : children) {
        auto component = child.optionalCast<HVACComponent>();
        if (!component || !isVRFTerminalAirPathComponent(*component)) {
          continue;
        }
        auto childImpl = component->getImpl<detail::ModelObject_Impl>();
        OS_ASSERT(childImpl);
        const auto inlet = vrfTerminalAirInletPort(*component);
        const auto outlet = vrfTerminalAirOutletPort(*component);
        if (inlet != 0u) {
          OS_ASSERT(childImpl->setPointer(inlet, Handle(), false));
        }
        if (outlet != 0u) {
          OS_ASSERT(childImpl->setPointer(outlet, Handle(), false));
        }
      }
    }

  }  // namespace

  boost::optional<double> ZoneHVACTerminalUnitVariableRefrigerantFlow::supplyAirFlowRateDuringCoolingOperation() const {
    return impl(this)->supplyAirFlowRateDuringCoolingOperation();
  }

  bool ZoneHVACTerminalUnitVariableRefrigerantFlow::isSupplyAirFlowRateDuringCoolingOperationAutosized() const {
    return impl(this)->isSupplyAirFlowRateDuringCoolingOperationAutosized();
  }

  bool ZoneHVACTerminalUnitVariableRefrigerantFlow::setSupplyAirFlowRateDuringCoolingOperation(double supplyAirFlowRateDuringCoolingOperation) {
    return impl(this)->setSupplyAirFlowRateDuringCoolingOperation(supplyAirFlowRateDuringCoolingOperation);
  }

  void ZoneHVACTerminalUnitVariableRefrigerantFlow::autosizeSupplyAirFlowRateDuringCoolingOperation() {
    impl(this)->autosizeSupplyAirFlowRateDuringCoolingOperation();
  }

  boost::optional<double> ZoneHVACTerminalUnitVariableRefrigerantFlow::autosizedSupplyAirFlowRateDuringCoolingOperation() const {
    return impl(this)->autosizedSupplyAirFlowRateDuringCoolingOperation();
  }

  boost::optional<double> ZoneHVACTerminalUnitVariableRefrigerantFlow::supplyAirFlowRateWhenNoCoolingisNeeded() const {
    return impl(this)->supplyAirFlowRateWhenNoCoolingisNeeded();
  }

  bool ZoneHVACTerminalUnitVariableRefrigerantFlow::isSupplyAirFlowRateWhenNoCoolingisNeededAutosized() const {
    return impl(this)->isSupplyAirFlowRateWhenNoCoolingisNeededAutosized();
  }

  bool ZoneHVACTerminalUnitVariableRefrigerantFlow::setSupplyAirFlowRateWhenNoCoolingisNeeded(double supplyAirFlowRateWhenNoCoolingisNeeded) {
    return impl(this)->setSupplyAirFlowRateWhenNoCoolingisNeeded(supplyAirFlowRateWhenNoCoolingisNeeded);
  }

  void ZoneHVACTerminalUnitVariableRefrigerantFlow::resetSupplyAirFlowRateWhenNoCoolingisNeeded() {
    impl(this)->resetSupplyAirFlowRateWhenNoCoolingisNeeded();
  }

  void ZoneHVACTerminalUnitVariableRefrigerantFlow::autosizeSupplyAirFlowRateWhenNoCoolingisNeeded() {
    impl(this)->autosizeSupplyAirFlowRateWhenNoCoolingisNeeded();
  }

  boost::optional<double> ZoneHVACTerminalUnitVariableRefrigerantFlow::autosizedSupplyAirFlowRateWhenNoCoolingisNeeded() const {
    return impl(this)->autosizedSupplyAirFlowRateWhenNoCoolingisNeeded();
  }

  boost::optional<double> ZoneHVACTerminalUnitVariableRefrigerantFlow::supplyAirFlowRateDuringHeatingOperation() const {
    return impl(this)->supplyAirFlowRateDuringHeatingOperation();
  }

  bool ZoneHVACTerminalUnitVariableRefrigerantFlow::isSupplyAirFlowRateDuringHeatingOperationAutosized() const {
    return impl(this)->isSupplyAirFlowRateDuringHeatingOperationAutosized();
  }

  bool ZoneHVACTerminalUnitVariableRefrigerantFlow::setSupplyAirFlowRateDuringHeatingOperation(double supplyAirFlowRateDuringHeatingOperation) {
    return impl(this)->setSupplyAirFlowRateDuringHeatingOperation(supplyAirFlowRateDuringHeatingOperation);
  }

  void ZoneHVACTerminalUnitVariableRefrigerantFlow::autosizeSupplyAirFlowRateDuringHeatingOperation() {
    impl(this)->autosizeSupplyAirFlowRateDuringHeatingOperation();
  }

  boost::optional<double> ZoneHVACTerminalUnitVariableRefrigerantFlow::autosizedSupplyAirFlowRateDuringHeatingOperation() const {
    return impl(this)->autosizedSupplyAirFlowRateDuringHeatingOperation();
  }

  boost::optional<double> ZoneHVACTerminalUnitVariableRefrigerantFlow::supplyAirFlowRateWhenNoHeatingisNeeded() const {
    return impl(this)->supplyAirFlowRateWhenNoHeatingisNeeded();
  }

  bool ZoneHVACTerminalUnitVariableRefrigerantFlow::isSupplyAirFlowRateWhenNoHeatingisNeededAutosized() const {
    return impl(this)->isSupplyAirFlowRateWhenNoHeatingisNeededAutosized();
  }

  bool ZoneHVACTerminalUnitVariableRefrigerantFlow::setSupplyAirFlowRateWhenNoHeatingisNeeded(double supplyAirFlowRateWhenNoHeatingisNeeded) {
    return impl(this)->setSupplyAirFlowRateWhenNoHeatingisNeeded(supplyAirFlowRateWhenNoHeatingisNeeded);
  }

  void ZoneHVACTerminalUnitVariableRefrigerantFlow::resetSupplyAirFlowRateWhenNoHeatingisNeeded() {
    impl(this)->resetSupplyAirFlowRateWhenNoHeatingisNeeded();
  }

  void ZoneHVACTerminalUnitVariableRefrigerantFlow::autosizeSupplyAirFlowRateWhenNoHeatingisNeeded() {
    impl(this)->autosizeSupplyAirFlowRateWhenNoHeatingisNeeded();
  }

  boost::optional<double> ZoneHVACTerminalUnitVariableRefrigerantFlow::autosizedSupplyAirFlowRateWhenNoHeatingisNeeded() const {
    return impl(this)->autosizedSupplyAirFlowRateWhenNoHeatingisNeeded();
  }

  boost::optional<double> ZoneHVACTerminalUnitVariableRefrigerantFlow::outdoorAirFlowRateDuringCoolingOperation() const {
    return impl(this)->outdoorAirFlowRateDuringCoolingOperation();
  }

  bool ZoneHVACTerminalUnitVariableRefrigerantFlow::isOutdoorAirFlowRateDuringCoolingOperationAutosized() const {
    return impl(this)->isOutdoorAirFlowRateDuringCoolingOperationAutosized();
  }

  bool ZoneHVACTerminalUnitVariableRefrigerantFlow::setOutdoorAirFlowRateDuringCoolingOperation(double outdoorAirFlowRateDuringCoolingOperation) {
    return impl(this)->setOutdoorAirFlowRateDuringCoolingOperation(outdoorAirFlowRateDuringCoolingOperation);
  }

  void ZoneHVACTerminalUnitVariableRefrigerantFlow::autosizeOutdoorAirFlowRateDuringCoolingOperation() {
    impl(this)->autosizeOutdoorAirFlowRateDuringCoolingOperation();
  }

  boost::optional<double> ZoneHVACTerminalUnitVariableRefrigerantFlow::autosizedOutdoorAirFlowRateDuringCoolingOperation() const {
    return impl(this)->autosizedOutdoorAirFlowRateDuringCoolingOperation();
  }

  boost::optional<double> ZoneHVACTerminalUnitVariableRefrigerantFlow::outdoorAirFlowRateDuringHeatingOperation() const {
    return impl(this)->outdoorAirFlowRateDuringHeatingOperation();
  }

  bool ZoneHVACTerminalUnitVariableRefrigerantFlow::isOutdoorAirFlowRateDuringHeatingOperationAutosized() const {
    return impl(this)->isOutdoorAirFlowRateDuringHeatingOperationAutosized();
  }

  bool ZoneHVACTerminalUnitVariableRefrigerantFlow::setOutdoorAirFlowRateDuringHeatingOperation(double outdoorAirFlowRateDuringHeatingOperation) {
    return impl(this)->setOutdoorAirFlowRateDuringHeatingOperation(outdoorAirFlowRateDuringHeatingOperation);
  }

  void ZoneHVACTerminalUnitVariableRefrigerantFlow::autosizeOutdoorAirFlowRateDuringHeatingOperation() {
    impl(this)->autosizeOutdoorAirFlowRateDuringHeatingOperation();
  }

  boost::optional<double> ZoneHVACTerminalUnitVariableRefrigerantFlow::autosizedOutdoorAirFlowRateDuringHeatingOperation() const {
    return impl(this)->autosizedOutdoorAirFlowRateDuringHeatingOperation();
  }

  boost::optional<double> ZoneHVACTerminalUnitVariableRefrigerantFlow::outdoorAirFlowRateWhenNoCoolingorHeatingisNeeded() const {
    return impl(this)->outdoorAirFlowRateWhenNoCoolingorHeatingisNeeded();
  }

  bool ZoneHVACTerminalUnitVariableRefrigerantFlow::isOutdoorAirFlowRateWhenNoCoolingorHeatingisNeededAutosized() const {
    return impl(this)->isOutdoorAirFlowRateWhenNoCoolingorHeatingisNeededAutosized();
  }

  bool ZoneHVACTerminalUnitVariableRefrigerantFlow::setOutdoorAirFlowRateWhenNoCoolingorHeatingisNeeded(
    double outdoorAirFlowRateWhenNoCoolingorHeatingisNeeded) {
    return impl(this)->setOutdoorAirFlowRateWhenNoCoolingorHeatingisNeeded(outdoorAirFlowRateWhenNoCoolingorHeatingisNeeded);
  }

  void ZoneHVACTerminalUnitVariableRefrigerantFlow::resetOutdoorAirFlowRateWhenNoCoolingorHeatingisNeeded() {
    impl(this)->resetOutdoorAirFlowRateWhenNoCoolingorHeatingisNeeded();
  }

  void ZoneHVACTerminalUnitVariableRefrigerantFlow::autosizeOutdoorAirFlowRateWhenNoCoolingorHeatingisNeeded() {
    impl(this)->autosizeOutdoorAirFlowRateWhenNoCoolingorHeatingisNeeded();
  }

  boost::optional<double> ZoneHVACTerminalUnitVariableRefrigerantFlow::autosizedOutdoorAirFlowRateWhenNoCoolingorHeatingisNeeded() const {
    return impl(this)->autosizedOutdoorAirFlowRateWhenNoCoolingorHeatingisNeeded();
  }

  double ZoneHVACTerminalUnitVariableRefrigerantFlow::zoneTerminalUnitOnParasiticElectricEnergyUse() const {
    return impl(this)->zoneTerminalUnitOnParasiticElectricEnergyUse();
  }

  bool ZoneHVACTerminalUnitVariableRefrigerantFlow::setZoneTerminalUnitOnParasiticElectricEnergyUse(
    double zoneTerminalUnitOnParasiticElectricEnergyUse) {
    return impl(this)->setZoneTerminalUnitOnParasiticElectricEnergyUse(zoneTerminalUnitOnParasiticElectricEnergyUse);
  }

  double ZoneHVACTerminalUnitVariableRefrigerantFlow::zoneTerminalUnitOffParasiticElectricEnergyUse() const {
    return impl(this)->zoneTerminalUnitOffParasiticElectricEnergyUse();
  }

  bool ZoneHVACTerminalUnitVariableRefrigerantFlow::setZoneTerminalUnitOffParasiticElectricEnergyUse(
    double zoneTerminalUnitOffParasiticElectricEnergyUse) {
    return impl(this)->setZoneTerminalUnitOffParasiticElectricEnergyUse(zoneTerminalUnitOffParasiticElectricEnergyUse);
  }

  double ZoneHVACTerminalUnitVariableRefrigerantFlow::ratedTotalHeatingCapacitySizingRatio() const {
    return impl(this)->ratedTotalHeatingCapacitySizingRatio();
  }

  bool ZoneHVACTerminalUnitVariableRefrigerantFlow::setRatedTotalHeatingCapacitySizingRatio(double ratedTotalHeatingCapacitySizingRatio) {
    return impl(this)->setRatedTotalHeatingCapacitySizingRatio(ratedTotalHeatingCapacitySizingRatio);
  }

  boost::optional<double> ZoneHVACTerminalUnitVariableRefrigerantFlow::maximumSupplyAirTemperaturefromSupplementalHeater() const {
    return impl(this)->maximumSupplyAirTemperaturefromSupplementalHeater();
  }

  bool ZoneHVACTerminalUnitVariableRefrigerantFlow::isMaximumSupplyAirTemperaturefromSupplementalHeaterAutosized() const {
    return impl(this)->isMaximumSupplyAirTemperaturefromSupplementalHeaterAutosized();
  }

  bool ZoneHVACTerminalUnitVariableRefrigerantFlow::setMaximumSupplyAirTemperaturefromSupplementalHeater(
    double maximumSupplyAirTemperaturefromSupplementalHeater) {
    return impl(this)->setMaximumSupplyAirTemperaturefromSupplementalHeater(maximumSupplyAirTemperaturefromSupplementalHeater);
  }

  void ZoneHVACTerminalUnitVariableRefrigerantFlow::autosizeMaximumSupplyAirTemperaturefromSupplementalHeater() {
    impl(this)->autosizeMaximumSupplyAirTemperaturefromSupplementalHeater();
  }

  double ZoneHVACTerminalUnitVariableRefrigerantFlow::maximumOutdoorDryBulbTemperatureforSupplementalHeaterOperation() const {
    return impl(this)->maximumOutdoorDryBulbTemperatureforSupplementalHeaterOperation();
  }

  bool ZoneHVACTerminalUnitVariableRefrigerantFlow::isMaximumOutdoorDryBulbTemperatureforSupplementalHeaterOperationDefaulted() const {
    return impl(this)->isMaximumOutdoorDryBulbTemperatureforSupplementalHeaterOperationDefaulted();
  }

  bool ZoneHVACTerminalUnitVariableRefrigerantFlow::setMaximumOutdoorDryBulbTemperatureforSupplementalHeaterOperation(
    double maximumOutdoorDryBulbTemperatureforSupplementalHeaterOperation) {
    return impl(this)->setMaximumOutdoorDryBulbTemperatureforSupplementalHeaterOperation(
      maximumOutdoorDryBulbTemperatureforSupplementalHeaterOperation);
  }

  void ZoneHVACTerminalUnitVariableRefrigerantFlow::resetMaximumOutdoorDryBulbTemperatureforSupplementalHeaterOperation() {
    impl(this)->resetMaximumOutdoorDryBulbTemperatureforSupplementalHeaterOperation();
  }

  std::string ZoneHVACTerminalUnitVariableRefrigerantFlow::supplyAirFanPlacement() const {
    return impl(this)->supplyAirFanPlacement();
  }

  bool ZoneHVACTerminalUnitVariableRefrigerantFlow::isSupplyAirFanPlacementDefaulted() const {
    return impl(this)->isSupplyAirFanPlacementDefaulted();
  }

  bool ZoneHVACTerminalUnitVariableRefrigerantFlow::setSupplyAirFanPlacement(const std::string& supplyAirFanPlacement) {
    return impl(this)->setSupplyAirFanPlacement(supplyAirFanPlacement);
  }

  void ZoneHVACTerminalUnitVariableRefrigerantFlow::resetSupplyAirFanPlacement() {
    impl(this)->resetSupplyAirFanPlacement();
  }

  HVACComponent ZoneHVACTerminalUnitVariableRefrigerantFlow::supplyAirFan() const {
    return impl(this)->supplyAirFan();
  }

  bool ZoneHVACTerminalUnitVariableRefrigerantFlow::setSupplyAirFan(const HVACComponent& fan) {
    return impl(this)->setSupplyAirFan(fan);
  }

  Schedule ZoneHVACTerminalUnitVariableRefrigerantFlow::supplyAirFanOperatingModeSchedule() const {
    return impl(this)->supplyAirFanOperatingModeSchedule();
  }

  bool ZoneHVACTerminalUnitVariableRefrigerantFlow::setSupplyAirFanOperatingModeSchedule(Schedule& schedule) {
    return impl(this)->setSupplyAirFanOperatingModeSchedule(schedule);
  }

  boost::optional<HVACComponent> ZoneHVACTerminalUnitVariableRefrigerantFlow::coolingCoil() const {
    return impl(this)->coolingCoil();
  }

  bool ZoneHVACTerminalUnitVariableRefrigerantFlow::setCoolingCoil(const HVACComponent& coil) {
    return impl(this)->setCoolingCoil(coil);
  }

  boost::optional<HVACComponent> ZoneHVACTerminalUnitVariableRefrigerantFlow::heatingCoil() const {
    return impl(this)->heatingCoil();
  }

  bool ZoneHVACTerminalUnitVariableRefrigerantFlow::setHeatingCoil(const HVACComponent& coil) {
    return impl(this)->setHeatingCoil(coil);
  }

  boost::optional<HVACComponent> ZoneHVACTerminalUnitVariableRefrigerantFlow::supplementalHeatingCoil() const {
    return impl(this)->supplementalHeatingCoil();
  }

  bool ZoneHVACTerminalUnitVariableRefrigerantFlow::setSupplementalHeatingCoil(const HVACComponent& coil) {
    return impl(this)->setSupplementalHeatingCoil(coil);
  }

  void ZoneHVACTerminalUnitVariableRefrigerantFlow::resetSupplementalHeatingCoil() {
    impl(this)->resetSupplementalHeatingCoil();
  }

  boost::optional<Node> ZoneHVACTerminalUnitVariableRefrigerantFlow::fanOutletNode() const {
    return impl(this)->fanOutletNode();
  }

  boost::optional<Node> ZoneHVACTerminalUnitVariableRefrigerantFlow::coolingCoilOutletNode() const {
    return impl(this)->coolingCoilOutletNode();
  }

  boost::optional<Node> ZoneHVACTerminalUnitVariableRefrigerantFlow::heatingCoilOutletNode() const {
    return impl(this)->heatingCoilOutletNode();
  }

  boost::optional<Node> ZoneHVACTerminalUnitVariableRefrigerantFlow::mixedAirNode() const {
    return impl(this)->mixedAirNode();
  }

  boost::optional<Node> ZoneHVACTerminalUnitVariableRefrigerantFlow::outdoorAirNode() const {
    return impl(this)->outdoorAirNode();
  }

  boost::optional<Node> ZoneHVACTerminalUnitVariableRefrigerantFlow::reliefAirNode() const {
    return impl(this)->reliefAirNode();
  }

  boost::optional<OutdoorAirMixer> ZoneHVACTerminalUnitVariableRefrigerantFlow::outdoorAirMixer() const {
    return impl(this)->outdoorAirMixer();
  }

  boost::optional<ThermalZone> ZoneHVACTerminalUnitVariableRefrigerantFlow::controllingZoneorThermostatLocation() const {
    return impl(this)->controllingZoneorThermostatLocation();
  }

  bool ZoneHVACTerminalUnitVariableRefrigerantFlow::setControllingZoneorThermostatLocation(const ThermalZone& thermalZone) {
    return impl(this)->setControllingZoneorThermostatLocation(thermalZone);
  }

  void ZoneHVACTerminalUnitVariableRefrigerantFlow::resetControllingZoneorThermostatLocation() {
    impl(this)->resetControllingZoneorThermostatLocation();
  }

  boost::optional<HVACComponent> ZoneHVACTerminalUnitVariableRefrigerantFlow::vrfSystem() const {
    return impl(this)->vrfSystem();
  }

  std::vector<ModelObject> ZoneHVACTerminalUnitVariableRefrigerantFlow::children() const {
    return impl(this)->children();
  }

  namespace detail {

    const std::vector<std::string>& ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::outputVariableNames() const {
      static const std::vector<std::string> result{
        "Zone VRF Air Terminal Total Cooling Rate",         "Zone VRF Air Terminal Total Cooling Energy",
        "Zone VRF Air Terminal Sensible Cooling Rate",      "Zone VRF Air Terminal Sensible Cooling Energy",
        "Zone VRF Air Terminal Latent Cooling Rate",        "Zone VRF Air Terminal Latent Cooling Energy",
        "Zone VRF Air Terminal Total Heating Rate",         "Zone VRF Air Terminal Total Heating Energy",
        "Zone VRF Air Terminal Sensible Heating Rate",      "Zone VRF Air Terminal Sensible Heating Energy",
        "Zone VRF Air Terminal Latent Heating Rate",        "Zone VRF Air Terminal Latent Heating Energy",
        "Zone VRF Air Terminal Cooling Electricity Rate",   "Zone VRF Air Terminal Cooling Electricity Energy",
        "Zone VRF Air Terminal Heating Electricity Rate",   "Zone VRF Air Terminal Heating Electricity Energy",
        "Zone VRF Air Terminal Fan Availability Status",    "Zone VRF Air Terminal Multispeed Fan Cycling Ratio",
        "Zone VRF Air Terminal Multispeed Fan Speed Level", "Zone VRF Air Terminal Multispeed Fan Speed Ratio"};
      return result;
    }

    Schedule ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::terminalUnitAvailabilityschedule() const {
      auto schedule = getObject<ModelObject>().getModelObjectTarget<Schedule>(
        ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::TerminalUnitAvailabilitySchedule);
      OS_ASSERT(schedule);
      return *schedule;
    }

    bool ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::setTerminalUnitAvailabilityschedule(Schedule& schedule) {
      return ModelObject_Impl::setSchedule(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::TerminalUnitAvailabilitySchedule,
                                           "ZoneHVACTerminalUnitVariableRefrigerantFlow", "Terminal Unit Availability", schedule);
    }

    boost::optional<double> ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::supplyAirFlowRateDuringCoolingOperation() const {
      return getDouble(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::CoolingSupplyAirFlowRate, true);
    }

    bool ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::isSupplyAirFlowRateDuringCoolingOperationAutosized() const {
      bool result = false;
      boost::optional<std::string> value = getString(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::CoolingSupplyAirFlowRate, true);
      if (value) {
        result = openstudio::istringEqual(value.get(), "Autosize");
      }
      return result;
    }

    bool ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::setSupplyAirFlowRateDuringCoolingOperation(
      boost::optional<double> supplyAirFlowRateDuringCoolingOperation) {
      const bool result = supplyAirFlowRateDuringCoolingOperation
                            ? setDouble(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::CoolingSupplyAirFlowRate,
                                        supplyAirFlowRateDuringCoolingOperation.get(), false)
                            : setString(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::CoolingSupplyAirFlowRate, "", false);
      OS_ASSERT(result);
      return result;
    }

    void ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::autosizeSupplyAirFlowRateDuringCoolingOperation() {
      bool result = setString(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::CoolingSupplyAirFlowRate, "Autosize", false);
      OS_ASSERT(result);
    }

    // epmodel does not currently resolve autosized values from SQL results.
    boost::optional<double> ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::autosizedSupplyAirFlowRateDuringCoolingOperation() const {
      return boost::none;
    }

    boost::optional<double> ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::supplyAirFlowRateWhenNoCoolingisNeeded() const {
      return getDouble(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::NoCoolingSupplyAirFlowRate, true);
    }

    bool ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::isSupplyAirFlowRateWhenNoCoolingisNeededAutosized() const {
      bool result = false;
      boost::optional<std::string> value = getString(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::NoCoolingSupplyAirFlowRate, true);
      if (value) {
        result = openstudio::istringEqual(value.get(), "Autosize");
      }
      return result;
    }

    bool ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::setSupplyAirFlowRateWhenNoCoolingisNeeded(
      boost::optional<double> supplyAirFlowRateWhenNoCoolingisNeeded) {
      const bool result = supplyAirFlowRateWhenNoCoolingisNeeded
                            ? setDouble(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::NoCoolingSupplyAirFlowRate,
                                        supplyAirFlowRateWhenNoCoolingisNeeded.get(), false)
                            : setString(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::NoCoolingSupplyAirFlowRate, "", false);
      OS_ASSERT(result);
      return result;
    }

    void ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::resetSupplyAirFlowRateWhenNoCoolingisNeeded() {
      bool result = setString(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::NoCoolingSupplyAirFlowRate, "", false);
      OS_ASSERT(result);
    }

    void ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::autosizeSupplyAirFlowRateWhenNoCoolingisNeeded() {
      bool result = setString(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::NoCoolingSupplyAirFlowRate, "Autosize", false);
      OS_ASSERT(result);
    }

    boost::optional<double> ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::autosizedSupplyAirFlowRateWhenNoCoolingisNeeded() const {
      return boost::none;
    }

    boost::optional<double> ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::supplyAirFlowRateDuringHeatingOperation() const {
      return getDouble(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::HeatingSupplyAirFlowRate, true);
    }

    bool ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::isSupplyAirFlowRateDuringHeatingOperationAutosized() const {
      bool result = false;
      boost::optional<std::string> value = getString(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::HeatingSupplyAirFlowRate, true);
      if (value) {
        result = openstudio::istringEqual(value.get(), "Autosize");
      }
      return result;
    }

    bool ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::setSupplyAirFlowRateDuringHeatingOperation(
      boost::optional<double> supplyAirFlowRateDuringHeatingOperation) {
      const bool result = supplyAirFlowRateDuringHeatingOperation
                            ? setDouble(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::HeatingSupplyAirFlowRate,
                                        supplyAirFlowRateDuringHeatingOperation.get(), false)
                            : setString(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::HeatingSupplyAirFlowRate, "", false);
      OS_ASSERT(result);
      return result;
    }

    void ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::autosizeSupplyAirFlowRateDuringHeatingOperation() {
      bool result = setString(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::HeatingSupplyAirFlowRate, "Autosize", false);
      OS_ASSERT(result);
    }

    boost::optional<double> ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::autosizedSupplyAirFlowRateDuringHeatingOperation() const {
      return boost::none;
    }

    boost::optional<double> ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::supplyAirFlowRateWhenNoHeatingisNeeded() const {
      return getDouble(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::NoHeatingSupplyAirFlowRate, true);
    }

    bool ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::isSupplyAirFlowRateWhenNoHeatingisNeededAutosized() const {
      bool result = false;
      boost::optional<std::string> value = getString(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::NoHeatingSupplyAirFlowRate, true);
      if (value) {
        result = openstudio::istringEqual(value.get(), "Autosize");
      }
      return result;
    }

    bool ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::setSupplyAirFlowRateWhenNoHeatingisNeeded(
      boost::optional<double> supplyAirFlowRateWhenNoHeatingisNeeded) {
      const bool result = supplyAirFlowRateWhenNoHeatingisNeeded
                            ? setDouble(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::NoHeatingSupplyAirFlowRate,
                                        supplyAirFlowRateWhenNoHeatingisNeeded.get(), false)
                            : setString(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::NoHeatingSupplyAirFlowRate, "", false);
      OS_ASSERT(result);
      return result;
    }

    void ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::resetSupplyAirFlowRateWhenNoHeatingisNeeded() {
      bool result = setString(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::NoHeatingSupplyAirFlowRate, "", false);
      OS_ASSERT(result);
    }

    void ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::autosizeSupplyAirFlowRateWhenNoHeatingisNeeded() {
      bool result = setString(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::NoHeatingSupplyAirFlowRate, "Autosize", false);
      OS_ASSERT(result);
    }

    boost::optional<double> ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::autosizedSupplyAirFlowRateWhenNoHeatingisNeeded() const {
      return boost::none;
    }

    boost::optional<double> ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::outdoorAirFlowRateDuringCoolingOperation() const {
      return getDouble(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::CoolingOutdoorAirFlowRate, true);
    }

    bool ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::isOutdoorAirFlowRateDuringCoolingOperationAutosized() const {
      bool result = false;
      boost::optional<std::string> value = getString(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::CoolingOutdoorAirFlowRate, true);
      if (value) {
        result = openstudio::istringEqual(value.get(), "Autosize");
      }
      return result;
    }

    bool ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::setOutdoorAirFlowRateDuringCoolingOperation(
      boost::optional<double> outdoorAirFlowRateDuringCoolingOperation) {
      const bool result = outdoorAirFlowRateDuringCoolingOperation
                            ? setDouble(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::CoolingOutdoorAirFlowRate,
                                        outdoorAirFlowRateDuringCoolingOperation.get(), false)
                            : setString(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::CoolingOutdoorAirFlowRate, "", false);
      OS_ASSERT(result);
      return result;
    }

    void ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::autosizeOutdoorAirFlowRateDuringCoolingOperation() {
      bool result = setString(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::CoolingOutdoorAirFlowRate, "Autosize", false);
      OS_ASSERT(result);
    }

    boost::optional<double> ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::autosizedOutdoorAirFlowRateDuringCoolingOperation() const {
      return boost::none;
    }

    boost::optional<double> ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::outdoorAirFlowRateDuringHeatingOperation() const {
      return getDouble(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::HeatingOutdoorAirFlowRate, true);
    }

    bool ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::isOutdoorAirFlowRateDuringHeatingOperationAutosized() const {
      bool result = false;
      boost::optional<std::string> value = getString(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::HeatingOutdoorAirFlowRate, true);
      if (value) {
        result = openstudio::istringEqual(value.get(), "Autosize");
      }
      return result;
    }

    bool ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::setOutdoorAirFlowRateDuringHeatingOperation(
      boost::optional<double> outdoorAirFlowRateDuringHeatingOperation) {
      const bool result = outdoorAirFlowRateDuringHeatingOperation
                            ? setDouble(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::HeatingOutdoorAirFlowRate,
                                        outdoorAirFlowRateDuringHeatingOperation.get(), false)
                            : setString(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::HeatingOutdoorAirFlowRate, "", false);
      OS_ASSERT(result);
      return result;
    }

    void ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::autosizeOutdoorAirFlowRateDuringHeatingOperation() {
      bool result = setString(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::HeatingOutdoorAirFlowRate, "Autosize", false);
      OS_ASSERT(result);
    }

    boost::optional<double> ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::autosizedOutdoorAirFlowRateDuringHeatingOperation() const {
      return boost::none;
    }

    boost::optional<double> ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::outdoorAirFlowRateWhenNoCoolingorHeatingisNeeded() const {
      return getDouble(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::NoLoadOutdoorAirFlowRate, true);
    }

    bool ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::isOutdoorAirFlowRateWhenNoCoolingorHeatingisNeededAutosized() const {
      bool result = false;
      boost::optional<std::string> value = getString(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::NoLoadOutdoorAirFlowRate, true);
      if (value) {
        result = openstudio::istringEqual(value.get(), "Autosize");
      }
      return result;
    }

    bool ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::setOutdoorAirFlowRateWhenNoCoolingorHeatingisNeeded(
      boost::optional<double> outdoorAirFlowRateWhenNoCoolingorHeatingisNeeded) {
      const bool result = outdoorAirFlowRateWhenNoCoolingorHeatingisNeeded
                            ? setDouble(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::NoLoadOutdoorAirFlowRate,
                                        outdoorAirFlowRateWhenNoCoolingorHeatingisNeeded.get(), false)
                            : setString(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::NoLoadOutdoorAirFlowRate, "", false);
      OS_ASSERT(result);
      return result;
    }

    void ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::resetOutdoorAirFlowRateWhenNoCoolingorHeatingisNeeded() {
      bool result = setString(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::NoLoadOutdoorAirFlowRate, "", false);
      OS_ASSERT(result);
    }

    void ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::autosizeOutdoorAirFlowRateWhenNoCoolingorHeatingisNeeded() {
      bool result = setString(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::NoLoadOutdoorAirFlowRate, "Autosize", false);
      OS_ASSERT(result);
    }

    boost::optional<double> ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::autosizedOutdoorAirFlowRateWhenNoCoolingorHeatingisNeeded() const {
      return boost::none;
    }

    double ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::zoneTerminalUnitOnParasiticElectricEnergyUse() const {
      boost::optional<double> value =
        getDouble(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::ZoneTerminalUnitOnParasiticElectricEnergyUse, true);
      OS_ASSERT(value);
      return value.get();
    }

    bool ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::setZoneTerminalUnitOnParasiticElectricEnergyUse(
      double zoneTerminalUnitOnParasiticElectricEnergyUse) {
      bool result = setDouble(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::ZoneTerminalUnitOnParasiticElectricEnergyUse,
                              zoneTerminalUnitOnParasiticElectricEnergyUse, false);
      OS_ASSERT(result);
      return result;
    }

    double ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::zoneTerminalUnitOffParasiticElectricEnergyUse() const {
      boost::optional<double> value =
        getDouble(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::ZoneTerminalUnitOffParasiticElectricEnergyUse, true);
      OS_ASSERT(value);
      return value.get();
    }

    bool ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::setZoneTerminalUnitOffParasiticElectricEnergyUse(
      double zoneTerminalUnitOffParasiticElectricEnergyUse) {
      bool result = setDouble(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::ZoneTerminalUnitOffParasiticElectricEnergyUse,
                              zoneTerminalUnitOffParasiticElectricEnergyUse, false);
      OS_ASSERT(result);
      return result;
    }

    double ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::ratedTotalHeatingCapacitySizingRatio() const {
      boost::optional<double> value = getDouble(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::RatedHeatingCapacitySizingRatio, true);
      OS_ASSERT(value);
      return value.get();
    }

    bool ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::setRatedTotalHeatingCapacitySizingRatio(double ratedTotalHeatingCapacitySizingRatio) {
      bool result =
        setDouble(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::RatedHeatingCapacitySizingRatio, ratedTotalHeatingCapacitySizingRatio, false);
      OS_ASSERT(result);
      return result;
    }

    boost::optional<double> ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::maximumSupplyAirTemperaturefromSupplementalHeater() const {
      return getDouble(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::MaximumSupplyAirTemperaturefromSupplementalHeater, false);
    }

    bool ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::isMaximumSupplyAirTemperaturefromSupplementalHeaterAutosized() const {
      bool result = false;
      boost::optional<std::string> value =
        getString(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::MaximumSupplyAirTemperaturefromSupplementalHeater, true);
      if (value) {
        result = openstudio::istringEqual(value.get(), "Autosize");
      }
      return result;
    }

    bool ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::setMaximumSupplyAirTemperaturefromSupplementalHeater(
      double maximumSupplyAirTemperaturefromSupplementalHeater) {
      bool result = setDouble(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::MaximumSupplyAirTemperaturefromSupplementalHeater,
                              maximumSupplyAirTemperaturefromSupplementalHeater, false);
      OS_ASSERT(result);
      return result;
    }

    void ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::autosizeMaximumSupplyAirTemperaturefromSupplementalHeater() {
      bool result =
        setString(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::MaximumSupplyAirTemperaturefromSupplementalHeater, "Autosize", false);
      OS_ASSERT(result);
    }

    double ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::maximumOutdoorDryBulbTemperatureforSupplementalHeaterOperation() const {
      boost::optional<double> value =
        getDouble(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::MaximumOutdoorDryBulbTemperatureforSupplementalHeaterOperation, true);
      OS_ASSERT(value);
      return value.get();
    }

    bool ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::isMaximumOutdoorDryBulbTemperatureforSupplementalHeaterOperationDefaulted() const {
      return isEmpty(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::MaximumOutdoorDryBulbTemperatureforSupplementalHeaterOperation);
    }

    bool ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::setMaximumOutdoorDryBulbTemperatureforSupplementalHeaterOperation(
      double maximumOutdoorDryBulbTemperatureforSupplementalHeaterOperation) {
      bool result = setDouble(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::MaximumOutdoorDryBulbTemperatureforSupplementalHeaterOperation,
                              maximumOutdoorDryBulbTemperatureforSupplementalHeaterOperation, false);
      OS_ASSERT(result);
      return result;
    }

    void ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::resetMaximumOutdoorDryBulbTemperatureforSupplementalHeaterOperation() {
      bool result =
        setString(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::MaximumOutdoorDryBulbTemperatureforSupplementalHeaterOperation, "", false);
      OS_ASSERT(result);
    }

    std::string ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::supplyAirFanPlacement() const {
      auto value = getString(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::SupplyAirFanPlacement);
      if (!value) {
        return {};
      }
      return value.get();
    }

    bool ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::isSupplyAirFanPlacementDefaulted() const {
      return isEmpty(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::SupplyAirFanPlacement);
    }

    bool ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::setSupplyAirFanPlacement(const std::string& supplyAirFanPlacement) {
      bool result = setString(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::SupplyAirFanPlacement, supplyAirFanPlacement, false);
      OS_ASSERT(result);
      if (result) {
        maintainContainedAirPath();
      }
      return result;
    }

    void ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::resetSupplyAirFanPlacement() {
      bool result = setString(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::SupplyAirFanPlacement, "", false);
      OS_ASSERT(result);
      maintainContainedAirPath();
    }

    HVACComponent ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::supplyAirFan() const {
      auto fan =
        getObject<ModelObject>().getModelObjectTarget<HVACComponent>(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::SupplyAirFanObjectName);
      OS_ASSERT(fan);
      return *fan;
    }

    bool ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::setSupplyAirFan(const HVACComponent& fan) {
      if (fan.model() != model()) {
        return false;
      }

      const auto iddObjectType = fan.iddObject().type();
      if (isFluidTemperatureControl()) {
        if ((iddObjectType != IddObjectType::OS_Fan_SystemModel) && (iddObjectType != IddObjectType::OS_Fan_VariableVolume)
            && (iddObjectType != IddObjectType::Fan_SystemModel) && (iddObjectType != IddObjectType::Fan_VariableVolume)) {
          return false;
        }
        if (auto variableVolumeFan = fan.optionalCast<FanVariableVolume>()) {
          auto convertedFan = variableVolumeFan->convertToFanSystemModel();
          const bool result = setPointer(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::SupplyAirFanObjectName, convertedFan.handle(), false);
          if (result) {
            maintainContainedAirPath();
          }
          return result;
        }
      } else if ((iddObjectType != IddObjectType::OS_Fan_ConstantVolume) && (iddObjectType != IddObjectType::OS_Fan_OnOff)
                 && (iddObjectType != IddObjectType::OS_Fan_SystemModel) && (iddObjectType != IddObjectType::Fan_ConstantVolume)
                 && (iddObjectType != IddObjectType::Fan_OnOff) && (iddObjectType != IddObjectType::Fan_SystemModel)) {
        return false;
      }

      const bool result = setPointer(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::SupplyAirFanObjectName, fan.handle(), false);
      if (result) {
        maintainContainedAirPath();
      }
      return result;
    }

    Schedule ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::supplyAirFanOperatingModeSchedule() const {
      auto schedule = getObject<ModelObject>().getModelObjectTarget<Schedule>(
        ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::SupplyAirFanOperatingModeScheduleName);
      OS_ASSERT(schedule);
      return *schedule;
    }

    bool ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::setSupplyAirFanOperatingModeSchedule(Schedule& schedule) {
      return ModelObject_Impl::setSchedule(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::SupplyAirFanOperatingModeScheduleName,
                                           "ZoneHVACTerminalUnitVariableRefrigerantFlow", "Supply Air Fan Operating Mode", schedule);
    }

    boost::optional<HVACComponent> ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::coolingCoil() const {
      return getObject<ModelObject>().getModelObjectTarget<HVACComponent>(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::CoolingCoilObjectName);
    }

    bool ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::setCoolingCoil(const HVACComponent& coil) {
      if ((coil.model() != model()) || !isVRFDXCoil(coil) || (vrfTerminalAirInletPort(coil) == 0u) || (vrfTerminalAirOutletPort(coil) == 0u)) {
        return false;
      }

      const auto iddObjectType = coil.iddObject().type();
      if ((iddObjectType != IddObjectType::OS_Coil_Cooling_DX_VariableRefrigerantFlow)
          && (iddObjectType != IddObjectType::OS_Coil_Cooling_DX_VariableRefrigerantFlow_FluidTemperatureControl)
          && (iddObjectType != IddObjectType::Coil_Cooling_DX_VariableRefrigerantFlow)
          && (iddObjectType != IddObjectType::Coil_Cooling_DX_VariableRefrigerantFlow_FluidTemperatureControl)) {
        return false;
      }

      if (auto heating = heatingCoil()) {
        const auto heatingType = heating->iddObject().type();
        const bool heatingFluidControl = (heatingType == IddObjectType::OS_Coil_Heating_DX_VariableRefrigerantFlow_FluidTemperatureControl)
                                         || (heatingType == IddObjectType::Coil_Heating_DX_VariableRefrigerantFlow_FluidTemperatureControl);
        const bool coolingFluidControl = (iddObjectType == IddObjectType::OS_Coil_Cooling_DX_VariableRefrigerantFlow_FluidTemperatureControl)
                                         || (iddObjectType == IddObjectType::Coil_Cooling_DX_VariableRefrigerantFlow_FluidTemperatureControl);
        if (heatingFluidControl != coolingFluidControl) {
          return false;
        }
      }

      const bool result = setPointer(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::CoolingCoilObjectName, coil.handle(), false);
      if (result) {
        maintainContainedAirPath();
      }
      return result;
    }

    boost::optional<HVACComponent> ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::heatingCoil() const {
      return getObject<ModelObject>().getModelObjectTarget<HVACComponent>(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::HeatingCoilObjectName);
    }

    bool ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::setHeatingCoil(const HVACComponent& coil) {
      if ((coil.model() != model()) || !isVRFDXCoil(coil) || (vrfTerminalAirInletPort(coil) == 0u) || (vrfTerminalAirOutletPort(coil) == 0u)) {
        return false;
      }

      const auto iddObjectType = coil.iddObject().type();
      if ((iddObjectType != IddObjectType::OS_Coil_Heating_DX_VariableRefrigerantFlow)
          && (iddObjectType != IddObjectType::OS_Coil_Heating_DX_VariableRefrigerantFlow_FluidTemperatureControl)
          && (iddObjectType != IddObjectType::Coil_Heating_DX_VariableRefrigerantFlow)
          && (iddObjectType != IddObjectType::Coil_Heating_DX_VariableRefrigerantFlow_FluidTemperatureControl)) {
        return false;
      }

      if (auto cooling = coolingCoil()) {
        const auto coolingType = cooling->iddObject().type();
        const bool coolingFluidControl = (coolingType == IddObjectType::OS_Coil_Cooling_DX_VariableRefrigerantFlow_FluidTemperatureControl)
                                         || (coolingType == IddObjectType::Coil_Cooling_DX_VariableRefrigerantFlow_FluidTemperatureControl);
        const bool heatingFluidControl = (iddObjectType == IddObjectType::OS_Coil_Heating_DX_VariableRefrigerantFlow_FluidTemperatureControl)
                                         || (iddObjectType == IddObjectType::Coil_Heating_DX_VariableRefrigerantFlow_FluidTemperatureControl);
        if (coolingFluidControl != heatingFluidControl) {
          return false;
        }
      }

      const bool result = setPointer(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::HeatingCoilObjectName, coil.handle(), false);
      if (result) {
        maintainContainedAirPath();
      }
      return result;
    }

    boost::optional<HVACComponent> ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::supplementalHeatingCoil() const {
      return getObject<ModelObject>().getModelObjectTarget<HVACComponent>(
        ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::SupplementalHeatingCoilName);
    }

    bool ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::setSupplementalHeatingCoil(const HVACComponent& coil) {
      if ((coil.model() != model()) || !isVRFTerminalAirPathComponent(coil)) {
        return false;
      }

      const auto iddObjectType = coil.iddObject().type();
      if ((iddObjectType != IddObjectType::OS_Coil_Heating_Gas) && (iddObjectType != IddObjectType::OS_Coil_Heating_Electric)
          && (iddObjectType != IddObjectType::OS_Coil_Heating_Water) && (iddObjectType != IddObjectType::Coil_Heating_Fuel)
          && (iddObjectType != IddObjectType::Coil_Heating_Electric) && (iddObjectType != IddObjectType::Coil_Heating_Water)) {
        return false;
      }

      const bool result = setPointer(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::SupplementalHeatingCoilName, coil.handle(), false);
      if (result) {
        maintainContainedAirPath();
      }
      return result;
    }

    void ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::resetSupplementalHeatingCoil() {
      bool result = setPointer(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::SupplementalHeatingCoilName, Handle(), false);
      OS_ASSERT(result);
      maintainContainedAirPath();
    }

    boost::optional<Node> ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::fanOutletNode() const {
      auto fanObject =
        getObject<ModelObject>().getModelObjectTarget<HVACComponent>(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::SupplyAirFanObjectName);
      auto fan = fanObject ? fanObject->optionalCast<StraightComponent>() : boost::none;
      if (!fan) {
        return boost::none;
      }

      auto fanOutlet = fan->outletModelObject();
      return fanOutlet ? fanOutlet->optionalCast<Node>() : boost::none;
    }

    boost::optional<Node> ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::coolingCoilOutletNode() const {
      auto cooling =
        getObject<ModelObject>().getModelObjectTarget<HVACComponent>(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::CoolingCoilObjectName);
      if (!cooling) {
        return boost::none;
      }
      return vrfTerminalAirOutletNode(*cooling);
    }

    boost::optional<Node> ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::heatingCoilOutletNode() const {
      auto heating =
        getObject<ModelObject>().getModelObjectTarget<HVACComponent>(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::HeatingCoilObjectName);
      if (!heating) {
        return boost::none;
      }
      return vrfTerminalAirOutletNode(*heating);
    }

    boost::optional<Node> ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::mixedAirNode() const {
      auto mixer = outdoorAirMixer();
      return mixer ? mixer->mixedAirNode() : boost::none;
    }

    boost::optional<Node> ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::outdoorAirNode() const {
      auto mixer = outdoorAirMixer();
      return mixer ? mixer->outdoorAirNode() : boost::none;
    }

    boost::optional<Node> ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::reliefAirNode() const {
      auto mixer = outdoorAirMixer();
      return mixer ? mixer->reliefAirNode() : boost::none;
    }

    boost::optional<OutdoorAirMixer> ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::outdoorAirMixer() const {
      return getObject<ModelObject>().getModelObjectTarget<OutdoorAirMixer>(
        ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::OutsideAirMixerObjectName);
    }

    boost::optional<ThermalZone> ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::controllingZoneorThermostatLocation() const {
      return getObject<ModelObject>().getModelObjectTarget<ThermalZone>(
        ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::ControllingZoneorThermostatLocation);
    }

    bool ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::setControllingZoneorThermostatLocation(const ThermalZone& thermalZone) {
      if (thermalZone.model() != model()) {
        return false;
      }
      return setPointer(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::ControllingZoneorThermostatLocation, thermalZone.handle(), false);
    }

    void ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::resetControllingZoneorThermostatLocation() {
      OS_ASSERT(setString(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::ControllingZoneorThermostatLocation, ""));
    }

    boost::optional<HVACComponent> ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::vrfSystem() const {
      for (const auto& system : model().getConcreteModelObjects<AirConditionerVariableRefrigerantFlow>()) {
        for (const auto& terminal : system.terminals()) {
          if (terminal.handle() == handle()) {
            return system.cast<HVACComponent>();
          }
        }
      }
      for (const auto& system : model().getConcreteModelObjects<AirConditionerVariableRefrigerantFlowFluidTemperatureControl>()) {
        for (const auto& terminal : system.terminals()) {
          if (terminal.handle() == handle()) {
            return system.cast<HVACComponent>();
          }
        }
      }
      for (const auto& system : model().getConcreteModelObjects<AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR>()) {
        for (const auto& terminal : system.terminals()) {
          if (terminal.handle() == handle()) {
            return system.cast<HVACComponent>();
          }
        }
      }
      return boost::none;
    }

    std::vector<ModelObject> ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::children() const {
      std::vector<ModelObject> result;

      if (auto fan =
            getObject<ModelObject>().getModelObjectTarget<ModelObject>(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::SupplyAirFanObjectName)) {
        result.push_back(*fan);
      }
      if (auto coil =
            getObject<ModelObject>().getModelObjectTarget<ModelObject>(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::CoolingCoilObjectName)) {
        result.push_back(*coil);
      }
      if (auto coil =
            getObject<ModelObject>().getModelObjectTarget<ModelObject>(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::HeatingCoilObjectName)) {
        result.push_back(*coil);
      }
      if (auto coil = getObject<ModelObject>().getModelObjectTarget<ModelObject>(
            ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::SupplementalHeatingCoilName)) {
        result.push_back(*coil);
      }
      if (auto mixer = getObject<ModelObject>().getModelObjectTarget<ModelObject>(
            ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::OutsideAirMixerObjectName)) {
        result.push_back(*mixer);
      }

      return result;
    }

    unsigned ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::inletPort() const {
      return ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::TerminalUnitAirInletNodeName;
    }

    unsigned ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::outletPort() const {
      return ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::TerminalUnitAirOutletNodeName;
    }

    bool ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::addToOutdoorAirSystem(AirLoopHVACOutdoorAirSystem& oaSystem, Node& node) {
      auto thisObject = getObject<ModelObject>();
      if (!thisObject.name()) {
        thisObject.createName();
      }
      if (!thisObject.name()) {
        return false;
      }
      if (!detail::AirLoopHVACOutdoorAirSystemEquipmentList_Impl::isValidOASystemEquipment(thisObject)) {
        return false;
      }

      auto oaSystemImpl = oaSystem.getImpl<detail::AirLoopHVACOutdoorAirSystem_Impl>();
      OS_ASSERT(oaSystemImpl);
      const auto path = oaSystemImpl->outdoorAirStreamComponents();
      const auto nodeIt = std::ranges::find_if(path, [&](const auto& object) { return object.handle() == node.handle(); });
      if (nodeIt == path.end() || !nodeIt->optionalCast<Node>()) {
        return false;
      }

      auto equipmentList = oaSystemImpl->airLoopHVACOutdoorAirSystemEquipmentList();
      auto equipmentListImpl = equipmentList.getImpl<detail::AirLoopHVACOutdoorAirSystemEquipmentList_Impl>();
      OS_ASSERT(equipmentListImpl);
      if (equipmentListImpl->containsEquipment(thisObject)) {
        return false;
      }
      const auto priorEquipment = equipmentList.equipment();
      const auto priorInlet = inletNode();
      const auto priorOutlet = outletNode();

      auto inletNode = node;
      auto outletNode = node;
      bool updateStreamBoundary = false;
      boost::optional<ModelObject> updatedNeighbor;
      bool updatedNeighborInlet = false;

      if (path.size() == 1u) {
        outletNode = model().getOrCreateTransientByName<Node>(node.nameString() + " - " + thisObject.nameString() + " Outlet");
        updateStreamBoundary = true;
      } else {
        const auto index = static_cast<std::size_t>(std::distance(path.begin(), nodeIt));
        const bool hasPreviousComponent = index >= 1u && !path[index - 1u].optionalCast<Node>();
        const bool hasNextComponent = (index + 1u) < path.size() && !path[index + 1u].optionalCast<Node>();
        if (!hasPreviousComponent && !hasNextComponent) {
          return false;
        }
        const auto connectorName = hasNextComponent ? thisObject.nameString() + " Outlet - " + path[index + 1u].nameString() + " Inlet"
                                                    : path[index - 1u].nameString() + " Outlet - " + thisObject.nameString() + " Inlet";
        auto connector = model().getOrCreateTransientByName<Node>(connectorName);

        if (!hasNextComponent && hasPreviousComponent) {
          inletNode = connector;
          updatedNeighbor = path[index - 1u];
        } else {
          outletNode = connector;
          updatedNeighbor = path[index + 1u];
          updatedNeighborInlet = true;
        }
      }

      bool streamChanged = false;
      bool success = equipmentListImpl->addEquipment(thisObject);
      if (success) {
        if (updateStreamBoundary) {
          success = oaSystemImpl->setOutdoorAirStreamNode(outletNode);
        } else if (updatedNeighborInlet) {
          success = oaSystemImpl->updateOutdoorAirStreamInletNode(*updatedNeighbor, outletNode);
        } else {
          success = oaSystemImpl->updateOutdoorAirStreamOutletNode(*updatedNeighbor, inletNode);
        }
        streamChanged = success;
      }
      if (success) {
        success = setPointer(inletPort(), inletNode.handle(), false) && setPointer(outletPort(), outletNode.handle(), false);
      }
      if (success) {
        success = oaSystemImpl->rewriteEquipmentListOrder();
      }

      if (!success) {
        OS_ASSERT(setPointer(inletPort(), priorInlet ? priorInlet->handle() : Handle(), false));
        OS_ASSERT(setPointer(outletPort(), priorOutlet ? priorOutlet->handle() : Handle(), false));
        if (streamChanged) {
          if (updateStreamBoundary) {
            OS_ASSERT(oaSystemImpl->setOutdoorAirStreamNode(node));
          } else if (updatedNeighborInlet) {
            OS_ASSERT(oaSystemImpl->updateOutdoorAirStreamInletNode(*updatedNeighbor, node));
          } else {
            OS_ASSERT(oaSystemImpl->updateOutdoorAirStreamOutletNode(*updatedNeighbor, node));
          }
        }
        while (!equipmentList.extensibleGroups().empty()) {
          equipmentList.eraseExtensibleGroup(static_cast<unsigned>(equipmentList.extensibleGroups().size() - 1u));
        }
        for (const auto& equipment : priorEquipment) {
          OS_ASSERT(equipmentListImpl->addEquipment(equipment));
        }
        return false;
      }

      maintainContainedAirPath();
      return true;
    }

    bool ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::removeFromOutdoorAirSystem(AirLoopHVACOutdoorAirSystem& oaSystem) {
      auto inlet = inletNode();
      auto outlet = outletNode();
      if (!inlet || !outlet) {
        return false;
      }

      auto oaSystemImpl = oaSystem.getImpl<detail::AirLoopHVACOutdoorAirSystem_Impl>();
      OS_ASSERT(oaSystemImpl);
      const auto path = oaSystemImpl->outdoorAirStreamComponents();
      const auto thisObject = getObject<ModelObject>();
      const auto it = std::ranges::find_if(path, [&](const auto& object) { return object.handle() == handle(); });
      if (it == path.end()) {
        return false;
      }

      auto equipmentList = oaSystemImpl->airLoopHVACOutdoorAirSystemEquipmentList();
      auto equipmentListImpl = equipmentList.getImpl<detail::AirLoopHVACOutdoorAirSystemEquipmentList_Impl>();
      OS_ASSERT(equipmentListImpl);
      if (!equipmentListImpl->containsEquipment(thisObject)) {
        return false;
      }
      const auto priorEquipment = equipmentList.equipment();

      const auto index = static_cast<std::size_t>(std::distance(path.begin(), it));
      if (index < 1u || (index + 1u) >= path.size()) {
        return false;
      }
      const bool updateStreamBoundary = (path.size() == 3u) || ((index + 2u) >= path.size());
      boost::optional<ModelObject> nextComponent;
      if (!updateStreamBoundary) {
        nextComponent = path[index + 2u];
      }
      auto previousNode = path[index - 1u].optionalCast<Node>();
      auto nextNode = path[index + 1u].optionalCast<Node>();
      if (!previousNode || !nextNode || (!updateStreamBoundary && !nextComponent)) {
        return false;
      }

      bool streamChanged = updateStreamBoundary ? oaSystemImpl->setOutdoorAirStreamNode(*previousNode)
                                                : oaSystemImpl->updateOutdoorAirStreamInletNode(*nextComponent, *previousNode);
      bool success = streamChanged;
      if (success) {
        success = equipmentListImpl->removeEquipment(thisObject);
      }
      if (success) {
        success = oaSystemImpl->rewriteEquipmentListOrder();
      }

      if (!success) {
        if (streamChanged) {
          if (updateStreamBoundary) {
            OS_ASSERT(oaSystemImpl->setOutdoorAirStreamNode(*outlet));
          } else {
            OS_ASSERT(oaSystemImpl->updateOutdoorAirStreamInletNode(*nextComponent, *nextNode));
          }
        }
        while (!equipmentList.extensibleGroups().empty()) {
          equipmentList.eraseExtensibleGroup(static_cast<unsigned>(equipmentList.extensibleGroups().size() - 1u));
        }
        for (const auto& equipment : priorEquipment) {
          OS_ASSERT(equipmentListImpl->addEquipment(equipment));
        }
        return false;
      }

      auto mutableObject = thisObject;
      const auto ownedChildren = children();
      clearVRFTerminalAirNodes(mutableObject, ownedChildren);
      clearOwnedOutdoorAirMixer(mutableObject, ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::OutsideAirMixerObjectName);
      OS_ASSERT(setString(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::OutsideAirMixerObjectType, ""));
      return true;
    }

    bool ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::addToNode(Node& node) {
      if (node.model() != model()) {
        return false;
      }

      // A failed destination splice must not detach a live terminal from its
      // current role. Callers can explicitly detach before moving it.
      if (airLoopHVAC()) {
        return false;
      }

      // Preserve the established inlet-side-mixer role. Direct supply-branch
      // placement is the separate fallback below.
      if (ZoneHVACComponent_Impl::addToNode(node)) {
        maintainContainedAirPath();
        return true;
      }

      if (auto oaSystem = node.airLoopHVACOutdoorAirSystem()) {
        const auto outboardOANode = oaSystem->outboardOANode();
        const bool onOutdoorAirStream = oaSystem->oaComponent(node.handle()).has_value() || (outboardOANode && (*outboardOANode == node));
        if (onOutdoorAirStream) {
          if (thermalZone()) {
            return false;
          }
          return addToOutdoorAirSystem(*oaSystem, node);
        }

        const auto outboardReliefNode = oaSystem->outboardReliefNode();
        const bool onReliefStream = oaSystem->reliefComponent(node.handle()).has_value() || (outboardReliefNode && (*outboardReliefNode == node));
        if (onReliefStream) {
          return false;
        }
      }

      auto airLoop = node.airLoopHVAC();
      if (!airLoop || airLoop->isDualDuct() || airLoop->demandComponent(node.handle())) {
        return false;
      }

      // Moving ordinary zone equipment onto a main branch is outside this
      // selected role. Require callers to detach it explicitly first.
      if (thermalZone()) {
        return false;
      }

      auto thisObject = getObject<ModelObject>();
      if (!thisObject.name()) {
        thisObject.createName();
      }
      if (!thisObject.name()) {
        return false;
      }

      auto airLoopImpl = airLoop->getImpl<AirLoopHVAC_Impl>();
      OS_ASSERT(airLoopImpl);
      auto branch = airLoopImpl->branchForSupplyNode(node);
      if (!branch) {
        return false;
      }

      const auto nodeName = node.name();
      if (!nodeName) {
        return false;
      }
      const auto thisName = thisObject.nameString();
      const auto components = branch->components();
      auto branchImpl = branch->getImpl<Branch_Impl>();
      OS_ASSERT(branchImpl);

      if (components.empty()) {
        const auto inletName = airLoop->supplyInletNode().nameString();
        const auto outletName = airLoop->supplyOutletNode().nameString();
        if (!branchImpl->appendComponent(thisObject, inletName, outletName)) {
          return false;
        }
        auto inlet = model().getOrCreateTransientByName<Node>(inletName);
        auto outlet = model().getOrCreateTransientByName<Node>(outletName);
        if (!setPointer(inletPort(), inlet.handle(), false) || !setPointer(outletPort(), outlet.handle(), false)) {
          return false;
        }
        maintainContainedAirPath();
        airLoopImpl->syncSetpointManagerMixedAirFanNodes();
        return true;
      }

      for (std::size_t i = 0; i < components.size(); ++i) {
        const auto componentInlet = branch->componentInletNode(static_cast<unsigned>(i));
        const auto componentOutlet = branch->componentOutletNode(static_cast<unsigned>(i));
        const bool matchesInlet = componentInlet && openstudio::istringEqual(componentInlet->nameString(), *nodeName);
        const bool matchesOutlet = componentOutlet && openstudio::istringEqual(componentOutlet->nameString(), *nodeName);
        if (!matchesInlet && !matchesOutlet) {
          continue;
        }

        const auto connectorName = matchesInlet ? thisName + " Outlet - " + components[i].nameString() + " Inlet"
                                                : components[i].nameString() + " Outlet - " + thisName + " Inlet";
        const auto insertIndex = matchesInlet ? static_cast<unsigned>(i) : static_cast<unsigned>(i + 1u);
        const bool appendingAtOutlet = matchesOutlet && (i + 1u == components.size());
        const auto inletName = appendingAtOutlet ? connectorName : *nodeName;
        const auto outletName = appendingAtOutlet ? *nodeName : connectorName;
        if (!branchImpl->insertComponent(insertIndex, thisObject, inletName, outletName)) {
          return false;
        }

        auto inlet = model().getOrCreateTransientByName<Node>(inletName);
        auto outlet = model().getOrCreateTransientByName<Node>(outletName);
        if (!setPointer(inletPort(), inlet.handle(), false) || !setPointer(outletPort(), outlet.handle(), false)) {
          return false;
        }

        auto connector = model().getOrCreateTransientByName<Node>(connectorName);
        if (matchesInlet) {
          if (!branchImpl->setComponentInletNode(insertIndex + 1u, connector)
              || !StraightComponent_Impl::updateAdjacentBranchComponentNode(components[i], connector, true, true)) {
            return false;
          }
        } else if (!branchImpl->setComponentOutletNode(insertIndex - 1u, connector)
                   || !StraightComponent_Impl::updateAdjacentBranchComponentNode(components[i], connector, false, true)) {
          return false;
        }

        maintainContainedAirPath();
        airLoopImpl->syncSetpointManagerMixedAirFanNodes();
        return true;
      }

      return false;
    }

    bool ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::setAirBoundaryNode(const Node& node, bool inlet) {
      if (node.model() != model()) {
        return false;
      }
      if (!setPointer(inlet ? inletPort() : outletPort(), node.handle(), false)) {
        return false;
      }
      maintainContainedAirPath();
      return true;
    }

    bool ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::addToThermalZone(ThermalZone& thermalZone) {
      if (!ZoneHVACComponent_Impl::addToThermalZone(thermalZone)) {
        return false;
      }
      maintainContainedAirPath();
      return true;
    }

    void ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::removeFromThermalZone() {
      const bool wasZoneEquipment = static_cast<bool>(thermalZone());
      ZoneHVACComponent_Impl::removeFromThermalZone();
      if (wasZoneEquipment) {
        maintainContainedAirPath();
      }
    }

    bool ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::removeFromAirLoopHVAC() {
      if (auto oaSystem = airLoopHVACOutdoorAirSystem()) {
        auto oaSystemImpl = oaSystem->getImpl<detail::AirLoopHVACOutdoorAirSystem_Impl>();
        OS_ASSERT(oaSystemImpl);
        if (oaSystemImpl->isOutdoorAirStreamComponent(handle())) {
          return removeFromOutdoorAirSystem(*oaSystem);
        }
        return false;
      }

      auto airLoop = airLoopHVAC();
      if (!airLoop) {
        return false;
      }

      auto airLoopImpl = airLoop->getImpl<AirLoopHVAC_Impl>();
      OS_ASSERT(airLoopImpl);
      boost::optional<Branch> owningBranch;
      std::vector<ModelObject> components;
      unsigned componentIndex = 0u;
      unsigned occurrences = 0u;
      for (const auto& candidate : airLoopImpl->branchList().branches()) {
        const auto candidateComponents = candidate.components();
        for (unsigned i = 0u; i < candidateComponents.size(); ++i) {
          if (candidateComponents[i].handle() != handle()) {
            continue;
          }
          owningBranch = candidate;
          components = candidateComponents;
          componentIndex = i;
          ++occurrences;
        }
      }
      if (!owningBranch || occurrences != 1u) {
        return false;
      }

      const auto inlet = owningBranch->componentInletNode(componentIndex);
      const auto outlet = owningBranch->componentOutletNode(componentIndex);
      if (!inlet || !outlet) {
        return false;
      }

      auto branchImpl = owningBranch->getImpl<Branch_Impl>();
      OS_ASSERT(branchImpl);
      if (componentIndex + 1u < components.size()) {
        if (!branchImpl->setComponentInletNode(componentIndex + 1u, *inlet)
            || !StraightComponent_Impl::updateAdjacentBranchComponentNode(components[componentIndex + 1u], *inlet, true, true)) {
          return false;
        }
      } else if (componentIndex > 0u) {
        if (!branchImpl->setComponentOutletNode(componentIndex - 1u, *outlet)
            || !StraightComponent_Impl::updateAdjacentBranchComponentNode(components[componentIndex - 1u], *outlet, false, true)) {
          return false;
        }
      }
      if (!branchImpl->removeComponent(componentIndex)) {
        return false;
      }

      auto thisObject = getObject<ModelObject>();
      const auto ownedChildren = children();
      clearVRFTerminalAirNodes(thisObject, ownedChildren);
      clearOwnedOutdoorAirMixer(thisObject, ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::OutsideAirMixerObjectName);
      OS_ASSERT(setString(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::OutsideAirMixerObjectType, ""));
      airLoopImpl->syncSetpointManagerMixedAirFanNodes();
      return true;
    }

    void ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::disconnect() {
      if (removeFromAirLoopHVAC()) {
        return;
      }
      auto thisObject = getObject<ModelObject>();
      const auto ownedChildren = children();
      clearVRFTerminalAirNodes(thisObject, ownedChildren);
    }

    std::vector<IdfObject> ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::remove() {
      if (!isRemovable()) {
        return {};
      }
      if (auto system = vrfSystem()) {
        if (auto standardSystem = system->optionalCast<AirConditionerVariableRefrigerantFlow>()) {
          auto terminal = getObject<ZoneHVACTerminalUnitVariableRefrigerantFlow>();
          standardSystem->removeTerminal(terminal);
        } else if (auto fluidSystem = system->optionalCast<AirConditionerVariableRefrigerantFlowFluidTemperatureControl>()) {
          auto terminal = getObject<ZoneHVACTerminalUnitVariableRefrigerantFlow>();
          fluidSystem->removeTerminal(terminal);
        } else if (auto heatRecoverySystem = system->optionalCast<AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR>()) {
          auto terminal = getObject<ZoneHVACTerminalUnitVariableRefrigerantFlow>();
          heatRecoverySystem->removeTerminal(terminal);
        }
      }
      const auto ownerModel = model();
      const auto ownedChildren = children();
      boost::optional<std::string> localOutdoorAirNodeName;
      if (auto mixer = outdoorAirMixer()) {
        if (auto node = mixer->outdoorAirNode()) {
          localOutdoorAirNodeName = node->nameString();
        }
      }
      auto removedParent = ZoneHVACComponent_Impl::remove();
      if (removedParent.empty()) {
        return {};
      }

      std::vector<IdfObject> result;
      for (auto child : ownedChildren) {
        auto removed = child.remove();
        result.insert(result.end(), removed.begin(), removed.end());
      }
      if (localOutdoorAirNodeName) {
        removeUnusedOutdoorAirNodeListEntries(ownerModel, *localOutdoorAirNodeName);
      }
      result.insert(result.end(), removedParent.begin(), removedParent.end());
      return result;
    }

    void ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::doCanonicalize(LoadContext& context) {
      repairContainedAirPath(context);
    }

    bool ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::isFluidTemperatureControl() const {
      const auto cooling =
        getObject<ModelObject>().getModelObjectTarget<HVACComponent>(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::CoolingCoilObjectName);
      const auto heating =
        getObject<ModelObject>().getModelObjectTarget<HVACComponent>(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::HeatingCoilObjectName);
      const auto isFluidTemp = [](const boost::optional<HVACComponent>& component) {
        if (!component) {
          return false;
        }
        const auto iddObjectType = component->iddObject().type();
        return (iddObjectType == IddObjectType::OS_Coil_Cooling_DX_VariableRefrigerantFlow_FluidTemperatureControl)
               || (iddObjectType == IddObjectType::OS_Coil_Heating_DX_VariableRefrigerantFlow_FluidTemperatureControl)
               || (iddObjectType == IddObjectType::Coil_Cooling_DX_VariableRefrigerantFlow_FluidTemperatureControl)
               || (iddObjectType == IddObjectType::Coil_Heating_DX_VariableRefrigerantFlow_FluidTemperatureControl);
      };
      return isFluidTemp(cooling) || isFluidTemp(heating);
    }

    bool ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::maintainContainedAirPath() {
      return reconcileContainedAirPath(false, nullptr);
    }

    bool ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::repairContainedAirPath(LoadContext& context) {
      return reconcileContainedAirPath(true, &context);
    }

    bool ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl::reconcileContainedAirPath(bool allowChildNodeRecovery, LoadContext* context) {
      // Valid VRF terminal air paths follow the same serial shapes as the
      // packaged terminal families:
      // cooling -> heating -> fan -> supplemental (draw-through)
      // fan -> cooling -> heating -> supplemental (blow-through)
      // When the owned local OA mixer is active, the first component sees a mixed
      // air node instead of the parent inlet. Ordinary owner mutations keep
      // that shape intact. Canonicalization may additionally preserve already
      // shared child nodes from imported raw state.
      auto thisObject = getObject<ModelObject>();
      if (!thisObject.name()) {
        thisObject.createName();
      }

      auto fanObject = thisObject.getModelObjectTarget<HVACComponent>(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::SupplyAirFanObjectName);
      auto coolingObject = thisObject.getModelObjectTarget<HVACComponent>(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::CoolingCoilObjectName);
      auto heatingObject = thisObject.getModelObjectTarget<HVACComponent>(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::HeatingCoilObjectName);
      auto supplementalObject =
        thisObject.getModelObjectTarget<HVACComponent>(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::SupplementalHeatingCoilName);

      auto fan = fanObject ? fanObject->optionalCast<StraightComponent>() : boost::none;
      auto cooling = (coolingObject && isVRFTerminalAirPathComponent(*coolingObject)) ? boost::optional<HVACComponent>(*coolingObject) : boost::none;
      auto heating = (heatingObject && isVRFTerminalAirPathComponent(*heatingObject)) ? boost::optional<HVACComponent>(*heatingObject) : boost::none;
      auto supplemental = (supplementalObject && isVRFTerminalAirPathComponent(*supplementalObject))
                            ? boost::optional<HVACComponent>(*supplementalObject)
                            : boost::none;

      bool changed = false;
      bool nodeWiringChanged = false;
      auto trackNodeChange = [&](bool value) {
        nodeWiringChanged = nodeWiringChanged || value;
        changed = changed || value;
        return value;
      };

      const auto syncTypeField = [&](unsigned fieldIndex, const boost::optional<HVACComponent>& component) {
        const auto currentValue = thisObject.getString(fieldIndex, true);
        const auto expectedValue = component ? boost::optional<std::string>(component->iddObject().name()) : boost::optional<std::string>();
        if (expectedValue) {
          if (!currentValue || !openstudio::istringEqual(*currentValue, *expectedValue)) {
            OS_ASSERT(thisObject.setString(fieldIndex, *expectedValue));
            changed = true;
          }
        } else if (currentValue && !currentValue->empty()) {
          OS_ASSERT(thisObject.setString(fieldIndex, ""));
          changed = true;
        }
      };

      syncTypeField(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::SupplyAirFanObjectType,
                    fanObject ? boost::optional<HVACComponent>(*fanObject) : boost::none);
      syncTypeField(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::CoolingCoilObjectType, cooling);
      syncTypeField(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::HeatingCoilObjectType, heating);
      syncTypeField(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::SupplementalHeatingCoilObjectType, supplemental);

      // The terminal owns this local OA mixer whenever it owns its own zone-side
      // air path. Zero OA flow still means a valid local mixer topology in
      // EnergyPlus; it should not make the topology object appear and disappear.
      const bool isAirLoopAttached = allowChildNodeRecovery ? hasManagedAirLoopPathReference() : static_cast<bool>(airLoopHVAC());
      const bool usesHiddenMixedAir = !isAirLoopAttached;

      if (!fan && !cooling && !heating && !supplemental) {
        return changed;
      }

      const auto baseName = thisObject.nameString();
      auto inletNode = resolvedOrCreatedNodeTarget(inletPort(), baseName + " Air Inlet Node");
      auto outletNode = resolvedOrCreatedNodeTarget(outletPort(), baseName + " Air Outlet Node");
      trackNodeChange(setPointer(inletPort(), inletNode.handle(), false));
      trackNodeChange(setPointer(outletPort(), outletNode.handle(), false));

      boost::optional<OutdoorAirMixer> outdoorAirMixer;
      boost::optional<Node> sourceNode;
      if (usesHiddenMixedAir) {
        sourceNode = model().getOrCreateTransientByName<Node>(baseName + " Mixer Outlet Node");
        outdoorAirMixer = getOrCreateOwnedOutdoorAirMixer(thisObject, ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::OutsideAirMixerObjectName,
                                                          baseName + " OA Mixer");
        boost::optional<std::string> previousOutdoorAirNodeName;
        if (auto node = outdoorAirMixer->outdoorAirNode()) {
          previousOutdoorAirNodeName = node->nameString();
        }
        changed = setPointer(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::OutsideAirMixerObjectName, outdoorAirMixer->handle()) || changed;

        const auto currentMixerType = thisObject.getString(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::OutsideAirMixerObjectType, true);
        const std::string expectedMixerType = outdoorAirMixer->iddObject().name();
        if (!currentMixerType || !openstudio::istringEqual(*currentMixerType, expectedMixerType)) {
          OS_ASSERT(thisObject.setString(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::OutsideAirMixerObjectType, expectedMixerType));
          changed = true;
        }

        auto outdoorAirNode = model().getOrCreateTransientByName<Node>(baseName + " Outdoor Air Node");
        auto reliefAirNode = model().getOrCreateTransientByName<Node>(baseName + " Relief Air Node");
        changed = outdoorAirMixer->setPointer(OutdoorAir_MixerFields::MixedAirNodeName, sourceNode->handle()) || changed;
        changed = outdoorAirMixer->setPointer(OutdoorAir_MixerFields::ReturnAirStreamNodeName, inletNode.handle()) || changed;
        changed = outdoorAirMixer->setPointer(OutdoorAir_MixerFields::OutdoorAirStreamNodeName, outdoorAirNode.handle()) || changed;
        changed = outdoorAirMixer->setPointer(OutdoorAir_MixerFields::ReliefAirStreamNodeName, reliefAirNode.handle()) || changed;
        changed = ensureOutdoorAirNodeListEntry(model(), outdoorAirNode.nameString()) || changed;
        if (previousOutdoorAirNodeName && !openstudio::istringEqual(*previousOutdoorAirNodeName, outdoorAirNode.nameString())) {
          changed = (removeUnusedOutdoorAirNodeListEntries(model(), *previousOutdoorAirNodeName) > 0u) || changed;
        }
      } else {
        boost::optional<std::string> oldOutdoorAirNodeName;
        if (auto mixer =
              thisObject.getModelObjectTarget<OutdoorAirMixer>(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::OutsideAirMixerObjectName)) {
          if (auto node = mixer->outdoorAirNode()) {
            oldOutdoorAirNodeName = node->nameString();
          }
        }
        const auto currentMixerType = thisObject.getString(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::OutsideAirMixerObjectType, true);
        if (currentMixerType && !currentMixerType->empty()) {
          OS_ASSERT(thisObject.setString(ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::OutsideAirMixerObjectType, ""));
          changed = true;
        }
        changed = clearOwnedOutdoorAirMixer(thisObject, ZoneHVAC_TerminalUnit_VariableRefrigerantFlowFields::OutsideAirMixerObjectName) || changed;
        if (oldOutdoorAirNodeName) {
          changed = (removeUnusedOutdoorAirNodeListEntries(model(), *oldOutdoorAirNodeName) > 0u) || changed;
        }
      }

      const bool blowThrough = openstudio::istringEqual(supplyAirFanPlacement(), "BlowThrough");
      std::vector<HVACComponent> orderedComponents;
      if (blowThrough) {
        if (fan) {
          orderedComponents.push_back(*fan);
        }
        if (cooling) {
          orderedComponents.push_back(*cooling);
        }
        if (heating) {
          orderedComponents.push_back(*heating);
        }
      } else {
        if (cooling) {
          orderedComponents.push_back(*cooling);
        }
        if (heating) {
          orderedComponents.push_back(*heating);
        }
        if (fan) {
          orderedComponents.push_back(*fan);
        }
      }
      if (supplemental) {
        orderedComponents.push_back(*supplemental);
      }

      if (orderedComponents.empty()) {
        return changed;
      }

      if (usesHiddenMixedAir) {
        const auto& firstComponent = orderedComponents.front();
        if (allowChildNodeRecovery) {
          // Canonicalization can preserve an existing mixed-air node when the
          // first child already points at one that is not a boundary node.
          if (auto candidate = firstComponent.getImpl<detail::ModelObject_Impl>()->resolvedNodeTarget(vrfTerminalAirInletPort(firstComponent))) {
            if ((*candidate != inletNode) && (*candidate != outletNode)) {
              sourceNode = candidate;
              changed = outdoorAirMixer->setPointer(OutdoorAir_MixerFields::MixedAirNodeName, sourceNode->handle()) || changed;
            }
          }
        }
      }

      Node upstreamNode = sourceNode ? *sourceNode : inletNode;
      auto& firstComponent = orderedComponents.front();
      trackNodeChange(
        firstComponent.getImpl<detail::ModelObject_Impl>()->setPointer(vrfTerminalAirInletPort(firstComponent), upstreamNode.handle(), false));

      for (size_t i = 0; i < orderedComponents.size(); ++i) {
        auto& component = orderedComponents[i];
        const bool hasNext = (i + 1u) < orderedComponents.size();
        if (!hasNext) {
          trackNodeChange(component.getImpl<detail::ModelObject_Impl>()->setPointer(vrfTerminalAirOutletPort(component), outletNode.handle(), false));
          continue;
        }

        auto& downstream = orderedComponents[i + 1u];
        boost::optional<Node> connectorNode;

        if (auto currentOutlet = component.getImpl<detail::ModelObject_Impl>()->resolvedNodeTarget(vrfTerminalAirOutletPort(component))) {
          if (auto downstreamInlet = downstream.getImpl<detail::ModelObject_Impl>()->resolvedNodeTarget(vrfTerminalAirInletPort(downstream))) {
            if ((*currentOutlet == *downstreamInlet) && (*currentOutlet != inletNode) && (*currentOutlet != outletNode)
                && (!sourceNode || (*currentOutlet != *sourceNode))) {
              connectorNode = currentOutlet;
            }
          } else if (allowChildNodeRecovery && (*currentOutlet != inletNode) && (*currentOutlet != outletNode)
                     && (!sourceNode || (*currentOutlet != *sourceNode))) {
            connectorNode = currentOutlet;
          }
        }

        if (!connectorNode && allowChildNodeRecovery) {
          // Canonicalization keeps an existing shared connector when adjacent
          // children already agree on it and it is not one of the parent-owned
          // boundary or mixed-air nodes.
          if (auto downstreamInlet = downstream.getImpl<detail::ModelObject_Impl>()->resolvedNodeTarget(vrfTerminalAirInletPort(downstream))) {
            if ((*downstreamInlet != inletNode) && (*downstreamInlet != outletNode) && (!sourceNode || (*downstreamInlet != *sourceNode))) {
              connectorNode = downstreamInlet;
            }
          }
        }

        if (!connectorNode) {
          std::string suggestedName;
          if (fan && component == *fan) {
            suggestedName = baseName + " Fan Outlet Node";
          } else if (cooling && component == *cooling) {
            suggestedName = baseName + " Cooling Coil Outlet Node";
          } else {
            suggestedName = baseName + " Heating Coil Outlet Node";
          }
          connectorNode = model().getOrCreateTransientByName<Node>(suggestedName);
        }

        trackNodeChange(
          component.getImpl<detail::ModelObject_Impl>()->setPointer(vrfTerminalAirOutletPort(component), connectorNode->handle(), false));
        trackNodeChange(
          downstream.getImpl<detail::ModelObject_Impl>()->setPointer(vrfTerminalAirInletPort(downstream), connectorNode->handle(), false));
      }

      if (nodeWiringChanged && context) {
        detail::addLoadInfo(*context, "Reconciled internal node wiring for ZoneHVAC:TerminalUnit:VariableRefrigerantFlow '" + baseName + "'.");
      }

      return changed;
    }

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio
