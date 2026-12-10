/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include <gtest/gtest.h>

#include "EPModelFixture.hpp"
#include "ScopedTestFailure.hpp"
#include "../Loop/AirLoopHVAC.hpp"
#include "../Loop/AirLoopHVAC_Impl.hpp"
#include "../ModelObject/Branch.hpp"
#include "../ModelObject/Branch_Impl.hpp"
#include "../ModelObject/BranchList.hpp"
#include "../ModelObject/BranchList_Impl.hpp"
#include "../ModelObject/AirLoopHVACReturnPath.hpp"
#include "../ModelObject/AirLoopHVACReturnPath_Impl.hpp"
#include "../ModelObject/AirLoopHVACSupplyPath.hpp"
#include "../ModelObject/AirLoopHVACSupplyPath_Impl.hpp"
#include "../ModelObject/NodeList.hpp"
#include "../ModelObject/NodeList_Impl.hpp"
#include "../ModelObject/SizingSystem.hpp"
#include "../ModelObject/SizingSystem_Impl.hpp"
#include "../AvailabilityManager/AvailabilityManagerScheduled.hpp"
#include "../AvailabilityManager/AvailabilityManagerScheduled_Impl.hpp"
#include "../AvailabilityManager/AvailabilityManagerScheduledOn_Impl.hpp"
#include "../ResourceObject/ScheduleTypeLimits.hpp"
#include "../AvailabilityManager/AvailabilityManagerNightCycle.hpp"
#include "../AvailabilityManager/AvailabilityManagerNightCycle_Impl.hpp"
#include "../HVACComponent/ControllerWaterCoil.hpp"
#include "../HVACComponent/ControllerWaterCoil_Impl.hpp"
#include "../Mixer/AirLoopHVACZoneMixer.hpp"
#include "../Mixer/AirLoopHVACZoneMixer_Impl.hpp"
#include "../Mixer/AirLoopHVACReturnPlenum.hpp"
#include "../Mixer/AirLoopHVACReturnPlenum_Impl.hpp"
#include "../Splitter/AirLoopHVACSupplyPlenum.hpp"
#include "../Splitter/AirLoopHVACSupplyPlenum_Impl.hpp"
#include "../Loop/PlantLoop.hpp"
#include "../Loop/PlantLoop_Impl.hpp"
#include "../ModelObject/AirLoopHVACControllerList.hpp"
#include "../ModelObject/AirLoopHVACControllerList_Impl.hpp"
#include "../ParentObject/ControllerOutdoorAir.hpp"
#include "../Mixer/AirTerminalDualDuctConstantVolume.hpp"
#include "../Mixer/AirTerminalDualDuctConstantVolume_Impl.hpp"
#include "../Splitter/AirLoopHVACZoneSplitter.hpp"
#include "../Splitter/AirLoopHVACZoneSplitter_Impl.hpp"
#include "../StraightComponent/AirTerminalSingleDuctConstantVolumeNoReheat.hpp"
#include "../StraightComponent/AirTerminalSingleDuctConstantVolumeNoReheat_Impl.hpp"
#include "../StraightComponent/AirTerminalSingleDuctConstantVolumeReheat.hpp"
#include "../StraightComponent/AirTerminalSingleDuctConstantVolumeReheat_Impl.hpp"
#include "../StraightComponent/AirTerminalSingleDuctConstantVolumeCooledBeam.hpp"
#include "../StraightComponent/AirTerminalSingleDuctConstantVolumeCooledBeam_Impl.hpp"
#include "../StraightComponent/AirTerminalSingleDuctConstantVolumeFourPipeBeam.hpp"
#include "../StraightComponent/AirTerminalSingleDuctConstantVolumeFourPipeBeam_Impl.hpp"
#include "../StraightComponent/AirTerminalSingleDuctConstantVolumeFourPipeInduction.hpp"
#include "../StraightComponent/AirTerminalSingleDuctConstantVolumeFourPipeInduction_Impl.hpp"
#include "../StraightComponent/AirTerminalSingleDuctInletSideMixer.hpp"
#include "../StraightComponent/AirTerminalSingleDuctInletSideMixer_Impl.hpp"
#include "../scaffolds/AirTerminalSingleDuctUserDefined.hpp"
#include "../StraightComponent/AirTerminalSingleDuctParallelPIUReheat.hpp"
#include "../StraightComponent/AirTerminalSingleDuctParallelPIUReheat_Impl.hpp"
#include "../StraightComponent/AirTerminalSingleDuctSeriesPIUReheat.hpp"
#include "../StraightComponent/AirTerminalSingleDuctSeriesPIUReheat_Impl.hpp"
#include "../scaffolds/AirTerminalSingleDuctVAVReheatVariableSpeedFan.hpp"
#include "../scaffolds/AirTerminalSingleDuctVAVReheatVariableSpeedFan_Impl.hpp"
#include "../StraightComponent/AirTerminalSingleDuctVAVReheat.hpp"
#include "../StraightComponent/AirTerminalSingleDuctVAVReheat_Impl.hpp"
#include "../StraightComponent/AirTerminalSingleDuctVAVNoReheat.hpp"
#include "../StraightComponent/AirTerminalSingleDuctVAVNoReheat_Impl.hpp"
#include "../StraightComponent/AirTerminalSingleDuctVAVHeatAndCoolNoReheat.hpp"
#include "../StraightComponent/AirTerminalSingleDuctVAVHeatAndCoolReheat.hpp"
#include "../StraightComponent/AirTerminalSingleDuctVAVHeatAndCoolReheat_Impl.hpp"
#include "../StraightComponent/AirLoopHVACUnitaryHeatCoolVAVChangeoverBypass.hpp"
#include "../StraightComponent/AirLoopHVACUnitaryHeatCoolVAVChangeoverBypass_Impl.hpp"
#include "../StraightComponent/FanComponentModel.hpp"
#include "../StraightComponent/FanConstantVolume.hpp"
#include "../StraightComponent/FanSystemModel.hpp"
#include "../StraightComponent/FanVariableVolume.hpp"
#include "../StraightComponent/CoilHeatingElectric.hpp"
#include "../StraightComponent/CoilCoolingCooledBeam.hpp"
#include "../StraightComponent/CoilCoolingFourPipeBeam.hpp"
#include "../StraightComponent/CoilHeatingFourPipeBeam.hpp"
#include "../StraightComponent/Node.hpp"
#include "../StraightComponent/Node_Impl.hpp"
#include "../HVACComponent/AirLoopHVACOutdoorAirSystem.hpp"
#include "../StraightComponent/EvaporativeCoolerDirectResearchSpecial.hpp"
#include "../StraightComponent/EvaporativeCoolerDirectResearchSpecial_Impl.hpp"
#include "../HVACComponent/ThermalZone.hpp"
#include "../HVACComponent/ThermalZone_Impl.hpp"
#include "../WaterToAirComponent/CoilCoolingWater.hpp"
#include "../WaterToAirComponent/CoilCoolingWater_Impl.hpp"
#include "../WaterToAirComponent/CoilHeatingWater.hpp"
#include "../WaterToAirComponent/CoilHeatingWater_Impl.hpp"
#include "../Schedule/ScheduleCompact.hpp"
#include "../Schedule/ScheduleConstant.hpp"
#include "../Schedule/ScheduleConstant_Impl.hpp"
#include "../Schedule/ScheduleYear.hpp"
#include "../SetpointManager/SetpointManagerMixedAir.hpp"
#include "../SetpointManager/SetpointManagerSingleZoneReheat.hpp"
#include "../SetpointManager/SetpointManagerSingleZoneReheat_Impl.hpp"
#include "../ModelObject/ZoneHVACAirDistributionUnit.hpp"
#include "../ModelObject/ZoneHVACAirDistributionUnit_Impl.hpp"
#include "../ModelObject/ZoneHVACEquipmentConnections.hpp"
#include "../ModelObject/ZoneHVACEquipmentConnections_Impl.hpp"
#include "../ModelObject/ZoneHVACEquipmentList.hpp"
#include "../ModelObject/ZoneHVACEquipmentList_Impl.hpp"
#include <utilities/idd/AirLoopHVAC_FieldEnums.hxx>
#include <utilities/idd/AirLoopHVAC_ReturnPath_FieldEnums.hxx>
#include <utilities/idd/AirTerminal_SingleDuct_ConstantVolume_FourPipeInduction_FieldEnums.hxx>
#include <utilities/idd/AirTerminal_SingleDuct_ParallelPIU_Reheat_FieldEnums.hxx>
#include <utilities/idd/AirTerminal_SingleDuct_SeriesPIU_Reheat_FieldEnums.hxx>
#include <utilities/idd/AirTerminal_SingleDuct_VAV_Reheat_FieldEnums.hxx>
#include <utilities/idd/Coil_Heating_Electric_FieldEnums.hxx>
#include <utilities/idd/Coil_Heating_Water_FieldEnums.hxx>
#include <utilities/idd/IddEnums.hxx>
#include <utilities/idd/Sizing_System_FieldEnums.hxx>
#include <utilities/idd/ZoneHVAC_AirDistributionUnit_FieldEnums.hxx>
#include <utilities/idd/ZoneHVAC_EquipmentConnections_FieldEnums.hxx>
#include <utilities/idf/WorkspaceObject_Impl.hpp>
#include <utilities/idf/WorkspaceExtensibleGroup.hpp>
#include <fmt/format.h>
#include <fmt/ranges.h>
#include <algorithm>
#include <set>

using namespace openstudio::epmodel;

std::string getObjectNames(const auto& comps) {
  std::vector<std::string> names;
  names.reserve(comps.size());
  std::transform(comps.cbegin(), comps.cend(), std::back_inserter(names),
                 [](const auto& obj) { return fmt::format("{}({})", obj.iddObject().type().valueDescription(), obj.nameString()); });
  return fmt::format("{}", names);
}

namespace {

unsigned demandCount(const AirLoopHVAC& airLoop, openstudio::IddObjectType type) {
  return static_cast<unsigned>(airLoop.demandComponents(type).size());
}

unsigned matchingSupplyPathCount(const Model& model, const AirLoopHVAC& airLoop) {
  unsigned count = 0u;
  for (const auto& supplyPath : model.getConcreteModelObjects<AirLoopHVACSupplyPath>()) {
    auto inletNode = supplyPath.getImpl<detail::AirLoopHVACSupplyPath_Impl>()->supplyAirPathInletNode();
    if (inletNode && *inletNode == airLoop.demandInletNode()) {
      ++count;
    }
  }
  return count;
}

unsigned matchingReturnPathCount(const Model& model, const AirLoopHVAC& airLoop) {
  unsigned count = 0u;
  for (const auto& returnPath : model.getConcreteModelObjects<AirLoopHVACReturnPath>()) {
    auto outletNode = returnPath.getImpl<detail::AirLoopHVACReturnPath_Impl>()->returnAirPathOutletNode();
    if (outletNode && *outletNode == airLoop.demandOutletNode()) {
      ++count;
    }
  }
  return count;
}

unsigned matchingZoneSplitterCount(const Model& model, const AirLoopHVAC& airLoop) {
  unsigned count = 0u;
  for (const auto& zoneSplitter : model.getConcreteModelObjects<AirLoopHVACZoneSplitter>()) {
    auto inletNode = zoneSplitter.getImpl<detail::AirLoopHVACZoneSplitter_Impl>()->inletNode();
    if (inletNode && *inletNode == airLoop.demandInletNode()) {
      ++count;
    }
  }
  return count;
}

unsigned matchingZoneMixerCount(const Model& model, const AirLoopHVAC& airLoop) {
  unsigned count = 0u;
  for (const auto& zoneMixer : model.getConcreteModelObjects<AirLoopHVACZoneMixer>()) {
    auto outletNode = zoneMixer.getImpl<detail::AirLoopHVACZoneMixer_Impl>()->outletNode();
    if (outletNode && *outletNode == airLoop.demandOutletNode()) {
      ++count;
    }
  }
  return count;
}

unsigned matchingSizingSystemCount(const Model& model, const AirLoopHVAC& airLoop) {
  unsigned count = 0u;
  for (const auto& sizingSystem : model.getConcreteModelObjects<SizingSystem>()) {
    auto linkedAirLoop = sizingSystem.getModelObjectTarget<AirLoopHVAC>(openstudio::Sizing_SystemFields::AirLoopName);
    if (linkedAirLoop && *linkedAirLoop == airLoop) {
      ++count;
    }
  }
  return count;
}

void expectDemandBranchParity(const AirLoopHVAC& airLoop) {
  EXPECT_EQ(airLoop.zoneSplitter().outletModelObjects().size(), airLoop.zoneMixer().inletModelObjects().size());
}

std::set<openstudio::Handle> zoneHandles(const AirLoopHVAC& airLoop) {
  std::set<openstudio::Handle> handles;
  for (const auto& zone : airLoop.thermalZones()) {
    handles.insert(zone.handle());
  }
  return handles;
}

std::set<openstudio::Handle> nodeHandles(const Model& model) {
  std::set<openstudio::Handle> handles;
  for (const auto& node : model.getModelObjects<Node>()) {
    handles.insert(node.handle());
  }
  return handles;
}

std::set<openstudio::Handle> workspaceHandles(const Model& model) {
  std::set<openstudio::Handle> handles;
  for (const auto& object : model.objects()) {
    handles.insert(object.handle());
  }
  return handles;
}

std::vector<openstudio::Handle> objectHandles(const std::vector<ModelObject>& objects) {
  std::vector<openstudio::Handle> handles;
  handles.reserve(objects.size());
  std::ranges::transform(objects, std::back_inserter(handles), [](const ModelObject& object) { return object.handle(); });
  return handles;
}

template <typename Terminal>
void expectTerminalReplacementAtSecondSupplyPlenumOutlet() {
  Model model;
  AirLoopHVAC airLoop(model);
  ThermalZone firstZone(model);
  ThermalZone targetZone(model);
  ThermalZone supplyPlenumZone(model);
  AirTerminalSingleDuctConstantVolumeNoReheat firstTerminal(model);
  AirTerminalSingleDuctConstantVolumeNoReheat originalTerminal(model);

  ASSERT_TRUE(airLoop.addBranchForZone(firstZone, firstTerminal));
  ASSERT_TRUE(airLoop.addBranchForZone(targetZone, originalTerminal));
  ASSERT_TRUE(firstZone.setSupplyPlenum(supplyPlenumZone));
  ASSERT_TRUE(targetZone.setSupplyPlenum(supplyPlenumZone));
  const auto supplyPlenums = model.getConcreteModelObjects<AirLoopHVACSupplyPlenum>();
  ASSERT_EQ(1u, supplyPlenums.size());

  ASSERT_TRUE(firstTerminal.inletModelObject());
  ASSERT_TRUE(firstTerminal.outletModelObject());
  ASSERT_TRUE(originalTerminal.outletModelObject());
  const auto firstInletHandle = firstTerminal.inletModelObject()->handle();
  const auto firstOutletHandle = firstTerminal.outletModelObject()->handle();
  auto targetZoneInlet = originalTerminal.outletModelObject()->cast<Node>();
  ASSERT_TRUE(originalTerminal.removeFromLoop());
  ASSERT_TRUE(targetZone.equipment().empty());

  const auto splitterBefore = objectHandles(airLoop.zoneSplitter().outletModelObjects());
  const auto mixerBefore = objectHandles(airLoop.zoneMixer().inletModelObjects());
  const auto supplyPlenumOutletsBefore = objectHandles(supplyPlenums.front().outletModelObjects());
  const auto firstEquipmentBefore = objectHandles(firstZone.equipment());
  const auto targetOutletIt = std::ranges::find(supplyPlenumOutletsBefore, targetZoneInlet.handle());
  ASSERT_NE(supplyPlenumOutletsBefore.end(), targetOutletIt);
  const auto targetPlenumOrdinal = static_cast<std::size_t>(std::distance(supplyPlenumOutletsBefore.begin(), targetOutletIt));
  ASSERT_EQ(1u, targetPlenumOrdinal);
  ASSERT_EQ(1u, splitterBefore.size());
  ASSERT_EQ(2u, supplyPlenumOutletsBefore.size());

  Terminal replacement(model);
  ASSERT_TRUE(airLoop.addBranchForZone(targetZone, replacement));
  ASSERT_TRUE(replacement.inletModelObject());
  ASSERT_TRUE(replacement.outletModelObject());

  auto expectedSupplyPlenumOutlets = supplyPlenumOutletsBefore;
  expectedSupplyPlenumOutlets[targetPlenumOrdinal] = replacement.inletModelObject()->handle();
  EXPECT_EQ(expectedSupplyPlenumOutlets, objectHandles(supplyPlenums.front().outletModelObjects()));
  EXPECT_EQ(splitterBefore, objectHandles(airLoop.zoneSplitter().outletModelObjects()));
  EXPECT_EQ(mixerBefore, objectHandles(airLoop.zoneMixer().inletModelObjects()));
  ASSERT_TRUE(firstTerminal.inletModelObject());
  ASSERT_TRUE(firstTerminal.outletModelObject());
  EXPECT_EQ(firstInletHandle, firstTerminal.inletModelObject()->handle());
  EXPECT_EQ(firstOutletHandle, firstTerminal.outletModelObject()->handle());
  EXPECT_EQ(firstEquipmentBefore, objectHandles(firstZone.equipment()));
  ASSERT_EQ(1u, targetZone.equipment().size());
  EXPECT_EQ(replacement.template cast<ModelObject>(), targetZone.equipment().front());
  EXPECT_EQ(targetZoneInlet.handle(), replacement.outletModelObject()->handle());

  const auto report = model.canonicalize();
  EXPECT_EQ(0u, report.errorCount);
}

}  // namespace

TEST_F(EPModelFixture, AirLoopHVAC_DefaultConstructor) {
  Model model;
  AirLoopHVAC airLoop(model);
  EXPECT_EQ(openstudio::IddObjectType(openstudio::IddObjectType::AirLoopHVAC), airLoop.iddObject().type());
  EXPECT_FALSE(airLoop.nameString().empty());
  EXPECT_TRUE(airLoop.isDesignSupplyAirFlowRateAutosized());
  EXPECT_DOUBLE_EQ(1.0, airLoop.designReturnAirFlowFractionofSupplyAirFlow());
}

TEST_F(EPModelFixture, AirLoopHVAC_DualDuctConstructorBuildsSupplySplitter) {
  Model model;
  AirLoopHVAC airLoop(model, true);

  EXPECT_TRUE(airLoop.isDualDuct());
  ASSERT_TRUE(airLoop.supplySplitter());
  ASSERT_TRUE(airLoop.supplySplitterInletNode());
  EXPECT_EQ(airLoop.supplyInletNode(), airLoop.supplySplitterInletNode().get());
  EXPECT_EQ(2u, airLoop.supplyOutletNodes().size());
  EXPECT_EQ(2u, airLoop.supplySplitterOutletNodes().size());

  auto outlets = airLoop.supplyOutletNodes();
  FanConstantVolume hotFan(model);
  FanConstantVolume coldFan(model);
  EXPECT_TRUE(hotFan.addToNode(outlets[0]));
  EXPECT_TRUE(coldFan.addToNode(outlets[1]));

  const auto fans = airLoop.supplyComponents(FanConstantVolume::iddObjectType());
  ASSERT_EQ(2u, fans.size());
  EXPECT_EQ(hotFan.handle(), fans[0].handle());
  EXPECT_EQ(coldFan.handle(), fans[1].handle());
}

TEST_F(EPModelFixture, AirLoopHVAC_DualDuctTerminalCanAttachToLaterZoneBranch) {
  Model model;
  AirLoopHVAC airLoop(model, true);
  ThermalZone zone1(model);
  ThermalZone zone2(model);
  AirTerminalDualDuctConstantVolume terminal1(model);
  AirTerminalDualDuctConstantVolume terminal2(model);

  ASSERT_TRUE(airLoop.addBranchForZone(zone1, terminal1));
  ASSERT_TRUE(airLoop.addBranchForZone(zone2, terminal2));

  EXPECT_EQ(2u, airLoop.thermalZones().size());
  EXPECT_EQ(2u, airLoop.demandComponents(AirTerminalDualDuctConstantVolume::iddObjectType()).size());
  EXPECT_TRUE(terminal2.hotAirInletNode());
  EXPECT_TRUE(terminal2.coldAirInletNode());
}

TEST_F(EPModelFixture, AirLoopHVAC_RemoveBranchForZone_DualDuctMaintainsBothDemandSplitters) {
  Model model;
  AirLoopHVAC airLoop(model, true);
  ThermalZone zone1(model);
  ThermalZone zone2(model);
  AirTerminalDualDuctConstantVolume terminal1(model);
  AirTerminalDualDuctConstantVolume terminal2(model);
  const auto terminal1Handle = terminal1.handle();
  const auto terminal2Handle = terminal2.handle();

  ASSERT_TRUE(airLoop.addBranchForZone(zone1, terminal1));
  ASSERT_TRUE(airLoop.addBranchForZone(zone2, terminal2));
  ASSERT_EQ(2u, airLoop.demandInletNodes().size());
  ASSERT_EQ(2u, airLoop.demandComponents(AirTerminalDualDuctConstantVolume::iddObjectType()).size());

  const auto secondaryDemandInlet = airLoop.demandInletNodes()[1];
  const auto secondaryDemandInletHandle = secondaryDemandInlet.handle();
  boost::optional<AirLoopHVACZoneSplitter> secondarySplitter;
  for (const auto& splitter : model.getConcreteModelObjects<AirLoopHVACZoneSplitter>()) {
    auto inletNode = splitter.getImpl<detail::AirLoopHVACZoneSplitter_Impl>()->inletNode();
    if (inletNode && *inletNode == secondaryDemandInlet) {
      secondarySplitter = splitter;
      break;
    }
  }
  ASSERT_TRUE(secondarySplitter);
  const auto secondarySplitterHandle = secondarySplitter->handle();
  ASSERT_EQ(2u, secondarySplitter->outletModelObjects().size());

  boost::optional<AirLoopHVACSupplyPath> secondarySupplyPath;
  for (const auto& supplyPath : model.getConcreteModelObjects<AirLoopHVACSupplyPath>()) {
    auto inletNode = supplyPath.getImpl<detail::AirLoopHVACSupplyPath_Impl>()->supplyAirPathInletNode();
    if (inletNode && *inletNode == secondaryDemandInlet) {
      secondarySupplyPath = supplyPath;
      break;
    }
  }
  ASSERT_TRUE(secondarySupplyPath);
  const auto secondarySupplyPathHandle = secondarySupplyPath->handle();

  ASSERT_TRUE(airLoop.removeBranchForZone(zone2));
  expectDemandBranchParity(airLoop);
  EXPECT_EQ(1u, airLoop.thermalZones().size());
  EXPECT_EQ(1u, airLoop.demandComponents(AirTerminalDualDuctConstantVolume::iddObjectType()).size());
  EXPECT_FALSE(model.getObject(terminal2Handle));
  ASSERT_EQ(2u, airLoop.demandInletNodes().size());
  EXPECT_TRUE(model.getObject(secondaryDemandInletHandle));
  EXPECT_TRUE(model.getObject(secondarySupplyPathHandle));
  EXPECT_TRUE(model.getObject(secondarySplitterHandle));
  EXPECT_EQ(1u, secondarySplitter->outletModelObjects().size());

  ASSERT_TRUE(airLoop.removeBranchForZone(zone1));
  expectDemandBranchParity(airLoop);
  EXPECT_TRUE(airLoop.thermalZones().empty());
  EXPECT_EQ(0u, airLoop.demandComponents(AirTerminalDualDuctConstantVolume::iddObjectType()).size());
  EXPECT_FALSE(model.getObject(terminal1Handle));
  EXPECT_EQ(1u, airLoop.demandInletNodes().size());
  EXPECT_FALSE(model.getObject(secondaryDemandInletHandle));
  EXPECT_FALSE(model.getObject(secondarySupplyPathHandle));
  EXPECT_FALSE(model.getObject(secondarySplitterHandle));
}

TEST_F(EPModelFixture, AirLoopHVAC_DualDuctDirectRemoveFirstTerminalPreservesSecondBranchIdentity) {
  Model model;
  AirLoopHVAC airLoop(model, true);
  ThermalZone zone1(model);
  ThermalZone zone2(model);
  AirTerminalDualDuctConstantVolume terminal1(model);
  AirTerminalDualDuctConstantVolume terminal2(model);

  ASSERT_TRUE(airLoop.addBranchForZone(zone1, terminal1));
  ASSERT_TRUE(airLoop.addBranchForZone(zone2, terminal2));
  ASSERT_TRUE(terminal2.hotAirInletNode());
  ASSERT_TRUE(terminal2.coldAirInletNode());
  const auto terminal1Handle = terminal1.handle();
  const auto terminal2Handle = terminal2.handle();
  const auto terminal2HotInletHandle = terminal2.hotAirInletNode()->handle();
  const auto terminal2ColdInletHandle = terminal2.coldAirInletNode()->handle();

  terminal1.remove();
  EXPECT_FALSE(model.getObject(terminal1Handle));
  ASSERT_TRUE(terminal2.hotAirInletNode());
  ASSERT_TRUE(terminal2.coldAirInletNode());
  EXPECT_EQ(terminal2HotInletHandle, terminal2.hotAirInletNode()->handle());
  EXPECT_EQ(terminal2ColdInletHandle, terminal2.coldAirInletNode()->handle());

  AirTerminalDualDuctConstantVolume replacement(model);
  const auto replacementHandle = replacement.handle();
  ASSERT_TRUE(airLoop.addBranchForZone(zone1, replacement));
  ASSERT_TRUE(replacement.hotAirInletNode());
  ASSERT_TRUE(replacement.coldAirInletNode());
  ASSERT_TRUE(terminal2.hotAirInletNode());
  ASSERT_TRUE(terminal2.coldAirInletNode());
  EXPECT_EQ(terminal2HotInletHandle, terminal2.hotAirInletNode()->handle());
  EXPECT_EQ(terminal2ColdInletHandle, terminal2.coldAirInletNode()->handle());
  EXPECT_EQ(2u, airLoop.demandComponents(AirTerminalDualDuctConstantVolume::iddObjectType()).size());

  replacement.remove();
  EXPECT_FALSE(model.getObject(replacementHandle));
  EXPECT_TRUE(model.getObject(terminal2Handle));
  ASSERT_TRUE(terminal2.hotAirInletNode());
  ASSERT_TRUE(terminal2.coldAirInletNode());
  EXPECT_EQ(terminal2HotInletHandle, terminal2.hotAirInletNode()->handle());
  EXPECT_EQ(terminal2ColdInletHandle, terminal2.coldAirInletNode()->handle());
  EXPECT_EQ(2u, airLoop.demandInletNodes().size());

  terminal2.remove();
  EXPECT_FALSE(model.getObject(terminal2Handle));
  EXPECT_EQ(1u, airLoop.demandInletNodes().size());
  EXPECT_EQ(0u, airLoop.demandComponents(AirTerminalDualDuctConstantVolume::iddObjectType()).size());
}

TEST_F(EPModelFixture, AirLoopHVAC_RemoveFirstZoneAfterDirectDualDuctTerminalRemovalPreservesSecondTerminal) {
  Model model;
  AirLoopHVAC airLoop(model, true);
  ThermalZone zone1(model);
  ThermalZone zone2(model);
  AirTerminalDualDuctConstantVolume terminal1(model);
  AirTerminalDualDuctConstantVolume terminal2(model);

  ASSERT_TRUE(airLoop.addBranchForZone(zone1, terminal1));
  ASSERT_TRUE(airLoop.addBranchForZone(zone2, terminal2));
  ASSERT_TRUE(terminal2.hotAirInletNode());
  ASSERT_TRUE(terminal2.coldAirInletNode());
  const auto terminal2Handle = terminal2.handle();
  const auto terminal2HotInletHandle = terminal2.hotAirInletNode()->handle();
  const auto terminal2ColdInletHandle = terminal2.coldAirInletNode()->handle();

  terminal1.remove();
  ASSERT_TRUE(airLoop.removeBranchForZone(zone1));
  expectDemandBranchParity(airLoop);
  EXPECT_TRUE(model.getObject(terminal2Handle));
  ASSERT_TRUE(terminal2.hotAirInletNode());
  ASSERT_TRUE(terminal2.coldAirInletNode());
  EXPECT_EQ(terminal2HotInletHandle, terminal2.hotAirInletNode()->handle());
  EXPECT_EQ(terminal2ColdInletHandle, terminal2.coldAirInletNode()->handle());
  EXPECT_EQ(1u, airLoop.thermalZones().size());
  EXPECT_EQ(2u, airLoop.demandInletNodes().size());

  ASSERT_TRUE(airLoop.removeBranchForZone(zone2));
  expectDemandBranchParity(airLoop);
  EXPECT_FALSE(model.getObject(terminal2Handle));
  EXPECT_TRUE(airLoop.thermalZones().empty());
  EXPECT_EQ(1u, airLoop.demandInletNodes().size());
}

TEST_F(EPModelFixture, AirLoopHVAC_DualDuctMalformedConnectedRemovalRetainsTerminalAndTopology) {
  Model model;
  AirLoopHVAC airLoop(model, true);
  ThermalZone zone(model);
  AirTerminalDualDuctConstantVolume terminal(model);

  ASSERT_TRUE(airLoop.addBranchForZone(zone, terminal));
  ASSERT_TRUE(terminal.hotAirInletNode());
  ASSERT_TRUE(terminal.coldAirInletNode());
  ASSERT_TRUE(terminal.outletModelObject());
  const auto terminalHandle = terminal.handle();
  const auto hotInletHandle = terminal.hotAirInletNode()->handle();
  const auto coldInletHandle = terminal.coldAirInletNode()->handle();
  const auto outletHandle = terminal.outletModelObject()->handle();
  auto equipmentList = zone.getImpl<detail::ThermalZone_Impl>()->getZoneHVACEquipmentList();
  ASSERT_EQ(1u, equipmentList.equipment().size());
  const auto airDistributionUnits = terminal.getSources(openstudio::IddObjectType::ZoneHVAC_AirDistributionUnit);
  ASSERT_EQ(1u, airDistributionUnits.size());
  const auto airDistributionUnitHandle = airDistributionUnits.front().handle();

  const auto secondaryDemandInlet = airLoop.demandInletNodes()[1];
  boost::optional<AirLoopHVACZoneSplitter> secondarySplitter;
  for (const auto& splitter : model.getConcreteModelObjects<AirLoopHVACZoneSplitter>()) {
    auto inletNode = splitter.getImpl<detail::AirLoopHVACZoneSplitter_Impl>()->inletNode();
    if (inletNode && *inletNode == secondaryDemandInlet) {
      secondarySplitter = splitter;
      break;
    }
  }
  ASSERT_TRUE(secondarySplitter);
  ASSERT_EQ(1u, secondarySplitter->outletModelObjects().size());
  secondarySplitter->removePortForBranch(0u);

  EXPECT_TRUE(terminal.remove().empty());
  EXPECT_TRUE(model.getObject(terminalHandle));
  ASSERT_TRUE(terminal.hotAirInletNode());
  ASSERT_TRUE(terminal.coldAirInletNode());
  ASSERT_TRUE(terminal.outletModelObject());
  EXPECT_EQ(hotInletHandle, terminal.hotAirInletNode()->handle());
  EXPECT_EQ(coldInletHandle, terminal.coldAirInletNode()->handle());
  EXPECT_EQ(outletHandle, terminal.outletModelObject()->handle());
  ASSERT_EQ(1u, equipmentList.equipment().size());
  EXPECT_EQ(terminalHandle, equipmentList.equipment().front().handle());
  EXPECT_TRUE(model.getObject(airDistributionUnitHandle));
  EXPECT_EQ(2u, airLoop.demandInletNodes().size());

  ASSERT_TRUE(secondarySplitter->setOutletModelObject(0u, terminal.coldAirInletNode()->cast<ModelObject>()));
  EXPECT_FALSE(terminal.remove().empty());
  EXPECT_FALSE(model.getObject(terminalHandle));
  EXPECT_EQ(1u, airLoop.demandInletNodes().size());
}

TEST_F(EPModelFixture, AirLoopHVAC_DualDuctMalformedRemoveBranchForZoneRetainsOwnershipUntilRepair) {
  Model model;
  AirLoopHVAC airLoop(model, true);
  ThermalZone zone(model);
  AirTerminalDualDuctConstantVolume terminal(model);

  ASSERT_TRUE(airLoop.addBranchForZone(zone, terminal));
  ASSERT_TRUE(terminal.hotAirInletNode());
  ASSERT_TRUE(terminal.coldAirInletNode());
  ASSERT_TRUE(terminal.outletModelObject());
  const auto terminalHandle = terminal.handle();
  const auto hotInletHandle = terminal.hotAirInletNode()->handle();
  const auto coldInletHandle = terminal.coldAirInletNode()->handle();
  const auto outletHandle = terminal.outletModelObject()->handle();
  auto connections = zone.getImpl<detail::ThermalZone_Impl>()->zoneHVACEquipmentConnections();
  ASSERT_TRUE(connections);
  auto equipmentList = connections->zoneHVACEquipmentList();
  ASSERT_EQ(1u, equipmentList.equipment().size());
  ASSERT_EQ(1u, connections->zoneAirInletNodes().size());
  ASSERT_EQ(1u, connections->zoneReturnAirNodes().size());
  const auto airDistributionUnits = terminal.getSources(openstudio::IddObjectType::ZoneHVAC_AirDistributionUnit);
  ASSERT_EQ(1u, airDistributionUnits.size());
  const auto airDistributionUnitHandle = airDistributionUnits.front().handle();

  const auto secondaryDemandInlet = airLoop.demandInletNodes()[1];
  boost::optional<AirLoopHVACZoneSplitter> secondarySplitter;
  for (const auto& splitter : model.getConcreteModelObjects<AirLoopHVACZoneSplitter>()) {
    auto inletNode = splitter.getImpl<detail::AirLoopHVACZoneSplitter_Impl>()->inletNode();
    if (inletNode && *inletNode == secondaryDemandInlet) {
      secondarySplitter = splitter;
      break;
    }
  }
  ASSERT_TRUE(secondarySplitter);
  ASSERT_EQ(1u, secondarySplitter->outletModelObjects().size());
  secondarySplitter->removePortForBranch(0u);

  EXPECT_FALSE(airLoop.removeBranchForZone(zone));
  EXPECT_TRUE(model.getObject(terminalHandle));
  ASSERT_TRUE(terminal.hotAirInletNode());
  ASSERT_TRUE(terminal.coldAirInletNode());
  ASSERT_TRUE(terminal.outletModelObject());
  EXPECT_EQ(hotInletHandle, terminal.hotAirInletNode()->handle());
  EXPECT_EQ(coldInletHandle, terminal.coldAirInletNode()->handle());
  EXPECT_EQ(outletHandle, terminal.outletModelObject()->handle());
  ASSERT_EQ(1u, equipmentList.equipment().size());
  EXPECT_EQ(terminalHandle, equipmentList.equipment().front().handle());
  EXPECT_TRUE(model.getObject(airDistributionUnitHandle));
  EXPECT_EQ(1u, connections->zoneAirInletNodes().size());
  EXPECT_EQ(1u, connections->zoneReturnAirNodes().size());
  EXPECT_EQ(1u, airLoop.thermalZones().size());
  EXPECT_EQ(2u, airLoop.demandInletNodes().size());
  expectDemandBranchParity(airLoop);

  ASSERT_TRUE(secondarySplitter->setOutletModelObject(0u, terminal.coldAirInletNode()->cast<ModelObject>()));
  ASSERT_TRUE(airLoop.removeBranchForZone(zone));
  EXPECT_FALSE(model.getObject(terminalHandle));
  EXPECT_FALSE(model.getObject(airDistributionUnitHandle));
  EXPECT_TRUE(equipmentList.equipment().empty());
  EXPECT_TRUE(connections->zoneAirInletNodes().empty());
  EXPECT_TRUE(connections->zoneReturnAirNodes().empty());
  EXPECT_TRUE(airLoop.thermalZones().empty());
  EXPECT_EQ(1u, airLoop.demandInletNodes().size());
  expectDemandBranchParity(airLoop);
}

TEST_F(EPModelFixture, AirLoopHVAC_DualDuctPlenumRemovalRefusesBeforeMutation) {
  Model model;
  AirLoopHVAC airLoop(model, true);
  ThermalZone zone(model);
  ThermalZone returnPlenumZone(model);
  AirTerminalDualDuctConstantVolume terminal(model);

  ASSERT_TRUE(airLoop.addBranchForZone(zone, terminal));
  ASSERT_TRUE(zone.setReturnPlenum(returnPlenumZone));
  const auto returnPlenums = model.getConcreteModelObjects<AirLoopHVACReturnPlenum>();
  ASSERT_EQ(1u, returnPlenums.size());
  const auto returnPlenumHandle = returnPlenums.front().handle();
  const auto returnPlenumInlets = objectHandles(returnPlenums.front().inletModelObjects());
  ASSERT_TRUE(returnPlenums.front().outletModelObject());
  const auto returnPlenumOutletHandle = returnPlenums.front().outletModelObject()->handle();

  ASSERT_TRUE(terminal.hotAirInletNode());
  ASSERT_TRUE(terminal.coldAirInletNode());
  ASSERT_TRUE(terminal.outletModelObject());
  const auto terminalHandle = terminal.handle();
  const auto hotInletHandle = terminal.hotAirInletNode()->handle();
  const auto coldInletHandle = terminal.coldAirInletNode()->handle();
  const auto outletHandle = terminal.outletModelObject()->handle();

  const auto intactHandles = workspaceHandles(model);
  const auto intactPrimarySplitter = objectHandles(airLoop.zoneSplitter().outletModelObjects());
  const auto intactMixer = objectHandles(airLoop.zoneMixer().inletModelObjects());
  EXPECT_FALSE(airLoop.removeBranchForZone(zone));
  EXPECT_EQ(intactHandles, workspaceHandles(model));
  EXPECT_EQ(intactPrimarySplitter, objectHandles(airLoop.zoneSplitter().outletModelObjects()));
  EXPECT_EQ(intactMixer, objectHandles(airLoop.zoneMixer().inletModelObjects()));
  EXPECT_TRUE(model.getObject(returnPlenumHandle));
  EXPECT_TRUE(model.getObject(terminalHandle));

  const auto secondaryDemandInlet = airLoop.demandInletNodes()[1];
  boost::optional<AirLoopHVACZoneSplitter> secondarySplitter;
  for (const auto& splitter : model.getConcreteModelObjects<AirLoopHVACZoneSplitter>()) {
    auto inletNode = splitter.getImpl<detail::AirLoopHVACZoneSplitter_Impl>()->inletNode();
    if (inletNode && *inletNode == secondaryDemandInlet) {
      secondarySplitter = splitter;
      break;
    }
  }
  ASSERT_TRUE(secondarySplitter);
  ASSERT_EQ(1u, secondarySplitter->outletModelObjects().size());
  secondarySplitter->removePortForBranch(0u);

  const auto originalHandles = workspaceHandles(model);
  const auto originalPrimarySplitter = objectHandles(airLoop.zoneSplitter().outletModelObjects());
  const auto originalMixer = objectHandles(airLoop.zoneMixer().inletModelObjects());
  EXPECT_FALSE(airLoop.removeBranchForZone(zone));

  EXPECT_EQ(originalHandles, workspaceHandles(model));
  EXPECT_EQ(originalPrimarySplitter, objectHandles(airLoop.zoneSplitter().outletModelObjects()));
  EXPECT_EQ(originalMixer, objectHandles(airLoop.zoneMixer().inletModelObjects()));
  EXPECT_TRUE(model.getObject(returnPlenumHandle));
  EXPECT_EQ(returnPlenumInlets, objectHandles(returnPlenums.front().inletModelObjects()));
  ASSERT_TRUE(returnPlenums.front().outletModelObject());
  EXPECT_EQ(returnPlenumOutletHandle, returnPlenums.front().outletModelObject()->handle());
  EXPECT_TRUE(model.getObject(terminalHandle));
  EXPECT_EQ(hotInletHandle, terminal.hotAirInletNode()->handle());
  EXPECT_EQ(coldInletHandle, terminal.coldAirInletNode()->handle());
  EXPECT_EQ(outletHandle, terminal.outletModelObject()->handle());

  ASSERT_TRUE(secondarySplitter->setOutletModelObject(0u, terminal.coldAirInletNode()->cast<ModelObject>()));
  zone.removeReturnPlenum();
  ASSERT_TRUE(airLoop.removeBranchForZone(zone));
  EXPECT_FALSE(model.getObject(terminalHandle));
}

TEST_F(EPModelFixture, AirLoopHVAC_RemovesAndReaddsDualDuctZoneAcrossSharedPlenumsAfterReload) {
  const auto idfPath = openstudio::tempDir() / openstudio::toPath("epmodel-dual-duct-shared-plenum-removal.idf");
  Model model;
  AirLoopHVAC airLoop(model, true);
  ThermalZone firstZone(model);
  ThermalZone secondZone(model);
  ThermalZone hotPlenumZone(model);
  ThermalZone coldPlenumZone(model);
  ThermalZone returnPlenumZone(model);
  AirTerminalDualDuctConstantVolume firstTerminal(model);
  AirTerminalDualDuctConstantVolume secondTerminal(model);

  ASSERT_TRUE(airLoop.setName("Dual Duct Shared Plenum Loop"));
  ASSERT_TRUE(firstZone.setName("Dual Duct Removal Zone"));
  ASSERT_TRUE(secondZone.setName("Dual Duct Sibling Zone"));
  ASSERT_TRUE(hotPlenumZone.setName("Dual Duct Hot Plenum Zone"));
  ASSERT_TRUE(coldPlenumZone.setName("Dual Duct Cold Plenum Zone"));
  ASSERT_TRUE(returnPlenumZone.setName("Dual Duct Common Return Plenum Zone"));
  ASSERT_TRUE(firstTerminal.setName("Dual Duct Removed Terminal"));
  ASSERT_TRUE(secondTerminal.setName("Dual Duct Sibling Terminal"));
  ASSERT_TRUE(airLoop.addBranchForZone(firstZone, firstTerminal));
  ASSERT_TRUE(airLoop.addBranchForZone(secondZone, secondTerminal));
  ASSERT_TRUE(firstZone.setSupplyPlenum(hotPlenumZone, 0u));
  ASSERT_TRUE(secondZone.setSupplyPlenum(hotPlenumZone, 0u));
  ASSERT_TRUE(firstZone.setSupplyPlenum(coldPlenumZone, 1u));
  ASSERT_TRUE(secondZone.setSupplyPlenum(coldPlenumZone, 1u));
  ASSERT_TRUE(firstZone.setReturnPlenum(returnPlenumZone));
  ASSERT_TRUE(secondZone.setReturnPlenum(returnPlenumZone));
  ASSERT_EQ(0u, model.canonicalize().errorCount);
  ASSERT_TRUE(model.save(idfPath, true));

  auto loadedModel = Model::load(idfPath);
  ASSERT_TRUE(loadedModel);
  auto loadedAirLoop = loadedModel->getConcreteModelObjectByName<AirLoopHVAC>("Dual Duct Shared Plenum Loop");
  auto loadedFirstZone = loadedModel->getConcreteModelObjectByName<ThermalZone>("Dual Duct Removal Zone");
  auto loadedSecondZone = loadedModel->getConcreteModelObjectByName<ThermalZone>("Dual Duct Sibling Zone");
  auto loadedHotPlenumZone = loadedModel->getConcreteModelObjectByName<ThermalZone>("Dual Duct Hot Plenum Zone");
  auto loadedColdPlenumZone = loadedModel->getConcreteModelObjectByName<ThermalZone>("Dual Duct Cold Plenum Zone");
  auto loadedReturnPlenumZone = loadedModel->getConcreteModelObjectByName<ThermalZone>("Dual Duct Common Return Plenum Zone");
  auto loadedFirstTerminal = loadedModel->getConcreteModelObjectByName<AirTerminalDualDuctConstantVolume>("Dual Duct Removed Terminal");
  auto loadedSecondTerminal = loadedModel->getConcreteModelObjectByName<AirTerminalDualDuctConstantVolume>("Dual Duct Sibling Terminal");
  ASSERT_TRUE(loadedAirLoop);
  ASSERT_TRUE(loadedFirstZone);
  ASSERT_TRUE(loadedSecondZone);
  ASSERT_TRUE(loadedHotPlenumZone);
  ASSERT_TRUE(loadedColdPlenumZone);
  ASSERT_TRUE(loadedReturnPlenumZone);
  ASSERT_TRUE(loadedFirstTerminal);
  ASSERT_TRUE(loadedSecondTerminal);
  ASSERT_TRUE(loadedSecondTerminal->hotAirInletNode());
  ASSERT_TRUE(loadedSecondTerminal->coldAirInletNode());
  ASSERT_TRUE(loadedSecondTerminal->outletModelObject());
  const auto siblingHotInletHandle = loadedSecondTerminal->hotAirInletNode()->handle();
  const auto siblingColdInletHandle = loadedSecondTerminal->coldAirInletNode()->handle();
  const auto siblingOutletHandle = loadedSecondTerminal->outletModelObject()->handle();

  auto firstConnections = loadedFirstZone->getImpl<detail::ThermalZone_Impl>()->zoneHVACEquipmentConnections();
  auto secondConnections = loadedSecondZone->getImpl<detail::ThermalZone_Impl>()->zoneHVACEquipmentConnections();
  ASSERT_TRUE(firstConnections);
  ASSERT_TRUE(secondConnections);
  ASSERT_EQ(1u, firstConnections->zoneReturnAirNodes().size());
  ASSERT_EQ(1u, secondConnections->zoneReturnAirNodes().size());
  const auto siblingReturnHandle = secondConnections->zoneReturnAirNodes().front().handle();
  const auto removedTerminalHandle = loadedFirstTerminal->handle();
  const auto removedAirDistributionUnits = loadedFirstTerminal->getSources(openstudio::IddObjectType::ZoneHVAC_AirDistributionUnit);
  ASSERT_EQ(1u, removedAirDistributionUnits.size());
  const auto removedAirDistributionUnitHandle = removedAirDistributionUnits.front().handle();

  auto supplyPlenums = loadedModel->getConcreteModelObjects<AirLoopHVACSupplyPlenum>();
  auto returnPlenums = loadedModel->getConcreteModelObjects<AirLoopHVACReturnPlenum>();
  ASSERT_EQ(2u, supplyPlenums.size());
  ASSERT_EQ(1u, returnPlenums.size());
  std::set<openstudio::Handle> supplyPlenumHandles;
  for (const auto& plenum : supplyPlenums) {
    supplyPlenumHandles.insert(plenum.handle());
    ASSERT_EQ(2u, plenum.outletModelObjects().size());
  }
  const auto returnPlenumHandle = returnPlenums.front().handle();
  ASSERT_EQ(2u, returnPlenums.front().inletModelObjects().size());

  ASSERT_TRUE(loadedAirLoop->removeBranchForZone(*loadedFirstZone));

  EXPECT_FALSE(loadedModel->getObject(removedTerminalHandle));
  EXPECT_FALSE(loadedModel->getObject(removedAirDistributionUnitHandle));
  EXPECT_TRUE(firstConnections->zoneAirInletNodes().empty());
  EXPECT_TRUE(firstConnections->zoneReturnAirNodes().empty());
  ASSERT_EQ(1u, loadedAirLoop->thermalZones().size());
  EXPECT_EQ(*loadedSecondZone, loadedAirLoop->thermalZones().front());
  ASSERT_TRUE(loadedSecondTerminal->hotAirInletNode());
  ASSERT_TRUE(loadedSecondTerminal->coldAirInletNode());
  ASSERT_TRUE(loadedSecondTerminal->outletModelObject());
  EXPECT_EQ(siblingHotInletHandle, loadedSecondTerminal->hotAirInletNode()->handle());
  EXPECT_EQ(siblingColdInletHandle, loadedSecondTerminal->coldAirInletNode()->handle());
  EXPECT_EQ(siblingOutletHandle, loadedSecondTerminal->outletModelObject()->handle());

  supplyPlenums = loadedModel->getConcreteModelObjects<AirLoopHVACSupplyPlenum>();
  returnPlenums = loadedModel->getConcreteModelObjects<AirLoopHVACReturnPlenum>();
  ASSERT_EQ(2u, supplyPlenums.size());
  ASSERT_EQ(1u, returnPlenums.size());
  std::set<openstudio::Handle> remainingSupplyPlenumHandles;
  for (const auto& plenum : supplyPlenums) {
    remainingSupplyPlenumHandles.insert(plenum.handle());
    ASSERT_EQ(1u, plenum.outletModelObjects().size());
  }
  EXPECT_EQ(supplyPlenumHandles, remainingSupplyPlenumHandles);
  EXPECT_EQ(returnPlenumHandle, returnPlenums.front().handle());
  ASSERT_EQ(1u, returnPlenums.front().inletModelObjects().size());
  EXPECT_EQ(siblingReturnHandle, returnPlenums.front().inletModelObjects().front().handle());
  EXPECT_EQ(0u, loadedModel->canonicalize().errorCount);

  AirTerminalDualDuctConstantVolume replacementTerminal(*loadedModel);
  ASSERT_TRUE(replacementTerminal.setName("Dual Duct Replacement Terminal"));
  ASSERT_TRUE(loadedAirLoop->addBranchForZone(*loadedFirstZone, replacementTerminal));
  ASSERT_TRUE(loadedFirstZone->setSupplyPlenum(*loadedHotPlenumZone, 0u));
  ASSERT_TRUE(loadedFirstZone->setSupplyPlenum(*loadedColdPlenumZone, 1u));
  ASSERT_TRUE(loadedFirstZone->setReturnPlenum(*loadedReturnPlenumZone));

  supplyPlenums = loadedModel->getConcreteModelObjects<AirLoopHVACSupplyPlenum>();
  returnPlenums = loadedModel->getConcreteModelObjects<AirLoopHVACReturnPlenum>();
  ASSERT_EQ(2u, supplyPlenums.size());
  ASSERT_EQ(1u, returnPlenums.size());
  EXPECT_TRUE(std::ranges::all_of(supplyPlenums, [](const auto& plenum) { return plenum.outletModelObjects().size() == 2u; }));
  EXPECT_EQ(2u, returnPlenums.front().inletModelObjects().size());
  EXPECT_EQ(2u, loadedAirLoop->thermalZones().size());
  EXPECT_EQ(0u, loadedModel->canonicalize().errorCount);
  ASSERT_TRUE(loadedModel->save(idfPath, true));

  auto reloadedModel = Model::load(idfPath);
  ASSERT_TRUE(reloadedModel);
  auto reloadedAirLoop = reloadedModel->getConcreteModelObjectByName<AirLoopHVAC>("Dual Duct Shared Plenum Loop");
  auto reloadedReplacement = reloadedModel->getConcreteModelObjectByName<AirTerminalDualDuctConstantVolume>("Dual Duct Replacement Terminal");
  ASSERT_TRUE(reloadedAirLoop);
  ASSERT_TRUE(reloadedReplacement);
  ASSERT_TRUE(reloadedReplacement->hotAirInletNode());
  ASSERT_TRUE(reloadedReplacement->coldAirInletNode());
  ASSERT_TRUE(reloadedReplacement->outletModelObject());
  const auto reloadedSupplyPlenums = reloadedModel->getConcreteModelObjects<AirLoopHVACSupplyPlenum>();
  const auto reloadedReturnPlenums = reloadedModel->getConcreteModelObjects<AirLoopHVACReturnPlenum>();
  ASSERT_EQ(2u, reloadedSupplyPlenums.size());
  ASSERT_EQ(1u, reloadedReturnPlenums.size());
  EXPECT_TRUE(std::ranges::all_of(reloadedSupplyPlenums, [](const auto& plenum) { return plenum.outletModelObjects().size() == 2u; }));
  EXPECT_EQ(2u, reloadedReturnPlenums.front().inletModelObjects().size());
  EXPECT_EQ(2u, reloadedAirLoop->thermalZones().size());
  EXPECT_EQ(0u, reloadedModel->canonicalize().errorCount);
  openstudio::filesystem::remove(idfPath);
}

TEST_F(EPModelFixture, AirLoopHVAC_RemovesOnlyDualDuctZoneAndItsPlenumsAfterReload) {
  const auto idfPath = openstudio::tempDir() / openstudio::toPath("epmodel-dual-duct-last-served-plenum-removal.idf");
  Model model;
  AirLoopHVAC airLoop(model, true);
  ThermalZone zone(model);
  ThermalZone hotPlenumZone(model);
  ThermalZone coldPlenumZone(model);
  ThermalZone returnPlenumZone(model);
  AirTerminalDualDuctConstantVolume terminal(model);

  ASSERT_TRUE(airLoop.setName("Dual Duct Last Served Plenum Loop"));
  ASSERT_TRUE(zone.setName("Dual Duct Last Served Zone"));
  ASSERT_TRUE(hotPlenumZone.setName("Last Served Hot Plenum Zone"));
  ASSERT_TRUE(coldPlenumZone.setName("Last Served Cold Plenum Zone"));
  ASSERT_TRUE(returnPlenumZone.setName("Last Served Return Plenum Zone"));
  ASSERT_TRUE(terminal.setName("Dual Duct Last Served Terminal"));
  ASSERT_TRUE(airLoop.addBranchForZone(zone, terminal));
  ASSERT_TRUE(zone.setSupplyPlenum(hotPlenumZone, 0u));
  ASSERT_TRUE(zone.setSupplyPlenum(coldPlenumZone, 1u));
  ASSERT_TRUE(zone.setReturnPlenum(returnPlenumZone));
  ASSERT_EQ(0u, model.canonicalize().errorCount);
  ASSERT_TRUE(model.save(idfPath, true));

  auto loadedModel = Model::load(idfPath);
  ASSERT_TRUE(loadedModel);
  auto loadedAirLoop = loadedModel->getConcreteModelObjectByName<AirLoopHVAC>("Dual Duct Last Served Plenum Loop");
  auto loadedZone = loadedModel->getConcreteModelObjectByName<ThermalZone>("Dual Duct Last Served Zone");
  auto loadedHotPlenumZone = loadedModel->getConcreteModelObjectByName<ThermalZone>("Last Served Hot Plenum Zone");
  auto loadedColdPlenumZone = loadedModel->getConcreteModelObjectByName<ThermalZone>("Last Served Cold Plenum Zone");
  auto loadedReturnPlenumZone = loadedModel->getConcreteModelObjectByName<ThermalZone>("Last Served Return Plenum Zone");
  auto loadedTerminal = loadedModel->getConcreteModelObjectByName<AirTerminalDualDuctConstantVolume>("Dual Duct Last Served Terminal");
  ASSERT_TRUE(loadedAirLoop);
  ASSERT_TRUE(loadedZone);
  ASSERT_TRUE(loadedHotPlenumZone);
  ASSERT_TRUE(loadedColdPlenumZone);
  ASSERT_TRUE(loadedReturnPlenumZone);
  ASSERT_TRUE(loadedTerminal);

  const auto terminalHandle = loadedTerminal->handle();
  const auto airDistributionUnits = loadedTerminal->getSources(openstudio::IddObjectType::ZoneHVAC_AirDistributionUnit);
  ASSERT_EQ(1u, airDistributionUnits.size());
  const auto airDistributionUnitHandle = airDistributionUnits.front().handle();
  const auto plenumZoneHandles =
    std::set<openstudio::Handle>{loadedHotPlenumZone->handle(), loadedColdPlenumZone->handle(), loadedReturnPlenumZone->handle()};

  const auto supplyPlenums = loadedModel->getConcreteModelObjects<AirLoopHVACSupplyPlenum>();
  const auto returnPlenums = loadedModel->getConcreteModelObjects<AirLoopHVACReturnPlenum>();
  ASSERT_EQ(2u, supplyPlenums.size());
  ASSERT_EQ(1u, returnPlenums.size());
  std::set<openstudio::Handle> plenumHandles;
  std::set<openstudio::Handle> plenumConnectorNodeHandles;
  for (const auto& plenum : supplyPlenums) {
    plenumHandles.insert(plenum.handle());
    ASSERT_TRUE(plenum.inletModelObject());
    ASSERT_EQ(1u, plenum.outletModelObjects().size());
    plenumConnectorNodeHandles.insert(plenum.inletModelObject()->handle());
  }
  plenumHandles.insert(returnPlenums.front().handle());
  ASSERT_TRUE(returnPlenums.front().outletModelObject());
  ASSERT_EQ(1u, returnPlenums.front().inletModelObjects().size());
  plenumConnectorNodeHandles.insert(returnPlenums.front().outletModelObject()->handle());

  const auto demandInlets = loadedAirLoop->demandInletNodes();
  ASSERT_EQ(2u, demandInlets.size());
  const auto secondaryDemandInletHandle = demandInlets[1].handle();
  boost::optional<AirLoopHVACZoneSplitter> secondarySplitter;
  boost::optional<AirLoopHVACSupplyPath> primarySupplyPath;
  boost::optional<AirLoopHVACSupplyPath> secondarySupplyPath;
  for (const auto& splitter : loadedModel->getConcreteModelObjects<AirLoopHVACZoneSplitter>()) {
    const auto inlet = splitter.getImpl<detail::AirLoopHVACZoneSplitter_Impl>()->inletNode();
    if (inlet && (*inlet == demandInlets[1])) {
      secondarySplitter = splitter;
    }
  }
  for (const auto& supplyPath : loadedModel->getConcreteModelObjects<AirLoopHVACSupplyPath>()) {
    const auto inlet = supplyPath.getImpl<detail::AirLoopHVACSupplyPath_Impl>()->supplyAirPathInletNode();
    if (inlet && (*inlet == demandInlets[0])) {
      primarySupplyPath = supplyPath;
    } else if (inlet && (*inlet == demandInlets[1])) {
      secondarySupplyPath = supplyPath;
    }
  }
  ASSERT_TRUE(secondarySplitter);
  ASSERT_TRUE(primarySupplyPath);
  ASSERT_TRUE(secondarySupplyPath);
  const auto secondarySplitterHandle = secondarySplitter->handle();
  const auto primarySupplyPathHandle = primarySupplyPath->handle();
  const auto secondarySupplyPathHandle = secondarySupplyPath->handle();
  const auto returnPaths = loadedModel->getConcreteModelObjects<AirLoopHVACReturnPath>();
  ASSERT_EQ(1u, returnPaths.size());
  const auto returnPathHandle = returnPaths.front().handle();

  ASSERT_TRUE(loadedAirLoop->removeBranchForZone(*loadedZone));

  EXPECT_FALSE(loadedModel->getObject(terminalHandle));
  EXPECT_FALSE(loadedModel->getObject(airDistributionUnitHandle));
  for (const auto& handle : plenumHandles) {
    EXPECT_FALSE(loadedModel->getObject(handle));
  }
  for (const auto& handle : plenumConnectorNodeHandles) {
    EXPECT_FALSE(loadedModel->getObject(handle));
  }
  for (const auto& handle : plenumZoneHandles) {
    EXPECT_TRUE(loadedModel->getObject(handle));
  }
  EXPECT_FALSE(loadedModel->getObject(secondaryDemandInletHandle));
  EXPECT_FALSE(loadedModel->getObject(secondarySplitterHandle));
  EXPECT_FALSE(loadedModel->getObject(secondarySupplyPathHandle));
  EXPECT_TRUE(loadedModel->getObject(primarySupplyPathHandle));
  EXPECT_TRUE(loadedModel->getObject(returnPathHandle));
  EXPECT_TRUE(loadedAirLoop->thermalZones().empty());
  ASSERT_EQ(1u, loadedAirLoop->demandInletNodes().size());

  const auto primarySplitterOutlets = loadedAirLoop->zoneSplitter().outletModelObjects();
  const auto mixerInlets = loadedAirLoop->zoneMixer().inletModelObjects();
  ASSERT_EQ(1u, primarySplitterOutlets.size());
  ASSERT_EQ(1u, mixerInlets.size());
  EXPECT_EQ(primarySplitterOutlets.front(), mixerInlets.front());
  EXPECT_TRUE(std::ranges::none_of(primarySupplyPath->components(),
                                   [](const ModelObject& component) { return component.optionalCast<AirLoopHVACSupplyPlenum>().is_initialized(); }));
  EXPECT_TRUE(std::ranges::none_of(returnPaths.front().components(),
                                   [](const ModelObject& component) { return component.optionalCast<AirLoopHVACReturnPlenum>().is_initialized(); }));
  auto connections = loadedZone->getImpl<detail::ThermalZone_Impl>()->zoneHVACEquipmentConnections();
  ASSERT_TRUE(connections);
  EXPECT_TRUE(connections->zoneAirInletNodes().empty());
  EXPECT_TRUE(connections->zoneReturnAirNodes().empty());
  EXPECT_EQ(0u, loadedModel->canonicalize().errorCount);
  ASSERT_TRUE(loadedModel->save(idfPath, true));

  auto reloadedModel = Model::load(idfPath);
  ASSERT_TRUE(reloadedModel);
  auto reloadedAirLoop = reloadedModel->getConcreteModelObjectByName<AirLoopHVAC>("Dual Duct Last Served Plenum Loop");
  ASSERT_TRUE(reloadedAirLoop);
  EXPECT_TRUE(reloadedAirLoop->thermalZones().empty());
  ASSERT_EQ(1u, reloadedAirLoop->demandInletNodes().size());
  ASSERT_EQ(1u, reloadedAirLoop->zoneSplitter().outletModelObjects().size());
  ASSERT_EQ(1u, reloadedAirLoop->zoneMixer().inletModelObjects().size());
  EXPECT_EQ(reloadedAirLoop->zoneSplitter().outletModelObjects().front(), reloadedAirLoop->zoneMixer().inletModelObjects().front());
  EXPECT_TRUE(reloadedModel->getConcreteModelObjectByName<ThermalZone>("Last Served Hot Plenum Zone"));
  EXPECT_TRUE(reloadedModel->getConcreteModelObjectByName<ThermalZone>("Last Served Cold Plenum Zone"));
  EXPECT_TRUE(reloadedModel->getConcreteModelObjectByName<ThermalZone>("Last Served Return Plenum Zone"));
  EXPECT_TRUE(reloadedModel->getConcreteModelObjects<AirLoopHVACSupplyPlenum>().empty());
  EXPECT_TRUE(reloadedModel->getConcreteModelObjects<AirLoopHVACReturnPlenum>().empty());
  EXPECT_EQ(0u, reloadedModel->canonicalize().errorCount);
  openstudio::filesystem::remove(idfPath);
}

TEST_F(EPModelFixture, AirLoopHVAC_DualDuctLastServedPlenumRemovalRejectsMissingSecondaryDemandInletAndRetries) {
  Model model;
  AirLoopHVAC airLoop(model, true);
  ThermalZone zone(model);
  ThermalZone hotPlenumZone(model);
  ThermalZone coldPlenumZone(model);
  ThermalZone returnPlenumZone(model);
  AirTerminalDualDuctConstantVolume terminal(model);

  ASSERT_TRUE(airLoop.addBranchForZone(zone, terminal));
  ASSERT_TRUE(zone.setSupplyPlenum(hotPlenumZone, 0u));
  ASSERT_TRUE(zone.setSupplyPlenum(coldPlenumZone, 1u));
  ASSERT_TRUE(zone.setReturnPlenum(returnPlenumZone));
  const auto terminalHandle = terminal.handle();
  const auto demandInlets = airLoop.demandInletNodes();
  ASSERT_EQ(2u, demandInlets.size());

  auto demandInletNodeList = airLoop.getModelObjectTarget<NodeList>(openstudio::AirLoopHVACFields::DemandSideInletNodeNames);
  ASSERT_TRUE(demandInletNodeList);
  auto demandInletNodeListImpl = demandInletNodeList->getImpl<detail::NodeList_Impl>();
  ASSERT_TRUE(demandInletNodeListImpl);
  ASSERT_TRUE(demandInletNodeListImpl->removeNode(demandInlets[1]));
  ASSERT_EQ(std::vector<Node>{demandInlets[0]}, demandInletNodeList->nodes());

  boost::optional<AirLoopHVACZoneSplitter> secondarySplitter;
  for (const auto& splitter : model.getConcreteModelObjects<AirLoopHVACZoneSplitter>()) {
    const auto inlet = splitter.getImpl<detail::AirLoopHVACZoneSplitter_Impl>()->inletNode();
    if (inlet && (*inlet == demandInlets[1])) {
      secondarySplitter = splitter;
      break;
    }
  }
  ASSERT_TRUE(secondarySplitter);
  const auto handlesBefore = workspaceHandles(model);
  const auto primarySplitterBefore = objectHandles(airLoop.zoneSplitter().outletModelObjects());
  const auto secondarySplitterBefore = objectHandles(secondarySplitter->outletModelObjects());
  const auto mixerBefore = objectHandles(airLoop.zoneMixer().inletModelObjects());
  std::vector<std::vector<openstudio::Handle>> supplyPlenumOutletsBefore;
  for (const auto& plenum : model.getConcreteModelObjects<AirLoopHVACSupplyPlenum>()) {
    supplyPlenumOutletsBefore.push_back(objectHandles(plenum.outletModelObjects()));
  }
  const auto returnPlenumInletsBefore = objectHandles(model.getConcreteModelObjects<AirLoopHVACReturnPlenum>().front().inletModelObjects());

  EXPECT_FALSE(airLoop.removeBranchForZone(zone));

  EXPECT_EQ(handlesBefore, workspaceHandles(model));
  EXPECT_EQ(primarySplitterBefore, objectHandles(airLoop.zoneSplitter().outletModelObjects()));
  EXPECT_EQ(secondarySplitterBefore, objectHandles(secondarySplitter->outletModelObjects()));
  EXPECT_EQ(mixerBefore, objectHandles(airLoop.zoneMixer().inletModelObjects()));
  const auto supplyPlenumsAfter = model.getConcreteModelObjects<AirLoopHVACSupplyPlenum>();
  ASSERT_EQ(supplyPlenumOutletsBefore.size(), supplyPlenumsAfter.size());
  for (unsigned i = 0u; i < supplyPlenumsAfter.size(); ++i) {
    EXPECT_EQ(supplyPlenumOutletsBefore[i], objectHandles(supplyPlenumsAfter[i].outletModelObjects()));
  }
  EXPECT_EQ(returnPlenumInletsBefore, objectHandles(model.getConcreteModelObjects<AirLoopHVACReturnPlenum>().front().inletModelObjects()));
  EXPECT_TRUE(model.getObject(terminalHandle));
  EXPECT_EQ(std::vector<Node>{demandInlets[0]}, demandInletNodeList->nodes());

  ASSERT_TRUE(demandInletNodeListImpl->addNode(demandInlets[1]));
  ASSERT_TRUE(airLoop.removeBranchForZone(zone));
  EXPECT_FALSE(model.getObject(terminalHandle));
  EXPECT_TRUE(model.getConcreteModelObjects<AirLoopHVACSupplyPlenum>().empty());
  EXPECT_TRUE(model.getConcreteModelObjects<AirLoopHVACReturnPlenum>().empty());
  EXPECT_EQ(0u, model.canonicalize().errorCount);
}

namespace {

enum class MixedLastServedPlenums : unsigned
{
  HotSupply = 1u,
  ColdSupply = 2u,
  Return = 4u,
  HotAndColdSupply = 3u,
  HotSupplyAndReturn = 5u,
  ColdSupplyAndReturn = 6u,
};

bool containsLastServedPlenum(MixedLastServedPlenums lastServed, MixedLastServedPlenums plenum) {
  return (static_cast<unsigned>(lastServed) & static_cast<unsigned>(plenum)) != 0u;
}

void expectMixedDualDuctPlenumRemovalAfterReload(MixedLastServedPlenums lastServed) {
  std::string suffix;
  switch (lastServed) {
    case MixedLastServedPlenums::HotSupply:
      suffix = "hot";
      break;
    case MixedLastServedPlenums::ColdSupply:
      suffix = "cold";
      break;
    case MixedLastServedPlenums::Return:
      suffix = "return";
      break;
    case MixedLastServedPlenums::HotAndColdSupply:
      suffix = "hot-cold";
      break;
    case MixedLastServedPlenums::HotSupplyAndReturn:
      suffix = "hot-return";
      break;
    case MixedLastServedPlenums::ColdSupplyAndReturn:
      suffix = "cold-return";
      break;
  }
  const bool hotIsLast = containsLastServedPlenum(lastServed, MixedLastServedPlenums::HotSupply);
  const bool coldIsLast = containsLastServedPlenum(lastServed, MixedLastServedPlenums::ColdSupply);
  const bool returnIsLast = containsLastServedPlenum(lastServed, MixedLastServedPlenums::Return);
  const auto idfPath = openstudio::tempDir() / openstudio::toPath("epmodel-dual-duct-mixed-" + suffix + "-last.idf");

  Model model;
  AirLoopHVAC airLoop(model, true);
  ThermalZone targetZone(model);
  ThermalZone siblingZone(model);
  ThermalZone hotPlenumZone(model);
  ThermalZone coldPlenumZone(model);
  ThermalZone returnPlenumZone(model);
  AirTerminalDualDuctConstantVolume targetTerminal(model);
  AirTerminalDualDuctConstantVolume siblingTerminal(model);

  ASSERT_TRUE(airLoop.setName("Mixed Dual Duct Loop"));
  ASSERT_TRUE(targetZone.setName("Mixed Target Zone"));
  ASSERT_TRUE(siblingZone.setName("Mixed Sibling Zone"));
  ASSERT_TRUE(hotPlenumZone.setName("Mixed Hot Plenum Zone"));
  ASSERT_TRUE(coldPlenumZone.setName("Mixed Cold Plenum Zone"));
  ASSERT_TRUE(returnPlenumZone.setName("Mixed Return Plenum Zone"));
  ASSERT_TRUE(targetTerminal.setName("Mixed Target Terminal"));
  ASSERT_TRUE(siblingTerminal.setName("Mixed Sibling Terminal"));
  ASSERT_TRUE(airLoop.addBranchForZone(targetZone, targetTerminal));
  ASSERT_TRUE(airLoop.addBranchForZone(siblingZone, siblingTerminal));

  ASSERT_TRUE(targetZone.setSupplyPlenum(hotPlenumZone, 0u));
  if (!hotIsLast) {
    ASSERT_TRUE(siblingZone.setSupplyPlenum(hotPlenumZone, 0u));
  }
  ASSERT_TRUE(targetZone.setSupplyPlenum(coldPlenumZone, 1u));
  if (!coldIsLast) {
    ASSERT_TRUE(siblingZone.setSupplyPlenum(coldPlenumZone, 1u));
  }
  ASSERT_TRUE(targetZone.setReturnPlenum(returnPlenumZone));
  if (!returnIsLast) {
    ASSERT_TRUE(siblingZone.setReturnPlenum(returnPlenumZone));
  }

  boost::optional<AirLoopHVACSupplyPlenum> hotPlenum;
  boost::optional<AirLoopHVACSupplyPlenum> coldPlenum;
  for (auto& plenum : model.getConcreteModelObjects<AirLoopHVACSupplyPlenum>()) {
    const auto plenumZone = plenum.thermalZone();
    if (plenumZone && (*plenumZone == hotPlenumZone)) {
      hotPlenum = plenum;
      ASSERT_TRUE(plenum.setName("Mixed Hot Supply Plenum"));
    } else if (plenumZone && (*plenumZone == coldPlenumZone)) {
      coldPlenum = plenum;
      ASSERT_TRUE(plenum.setName("Mixed Cold Supply Plenum"));
    }
  }
  auto returnPlenums = model.getConcreteModelObjects<AirLoopHVACReturnPlenum>();
  ASSERT_TRUE(hotPlenum);
  ASSERT_TRUE(coldPlenum);
  ASSERT_EQ(1u, returnPlenums.size());
  ASSERT_TRUE(returnPlenums.front().setName("Mixed Return Plenum"));
  ASSERT_EQ(hotIsLast ? 1u : 2u, hotPlenum->outletModelObjects().size());
  ASSERT_EQ(coldIsLast ? 1u : 2u, coldPlenum->outletModelObjects().size());
  ASSERT_EQ(returnIsLast ? 1u : 2u, returnPlenums.front().inletModelObjects().size());
  ASSERT_EQ(0u, model.canonicalize().errorCount);
  ASSERT_TRUE(model.save(idfPath, true));

  auto loadedModel = Model::load(idfPath);
  ASSERT_TRUE(loadedModel);
  auto loadedAirLoop = loadedModel->getConcreteModelObjectByName<AirLoopHVAC>("Mixed Dual Duct Loop");
  auto loadedTargetZone = loadedModel->getConcreteModelObjectByName<ThermalZone>("Mixed Target Zone");
  auto loadedSiblingZone = loadedModel->getConcreteModelObjectByName<ThermalZone>("Mixed Sibling Zone");
  auto loadedTargetTerminal = loadedModel->getConcreteModelObjectByName<AirTerminalDualDuctConstantVolume>("Mixed Target Terminal");
  auto loadedSiblingTerminal = loadedModel->getConcreteModelObjectByName<AirTerminalDualDuctConstantVolume>("Mixed Sibling Terminal");
  auto loadedHotPlenum = loadedModel->getConcreteModelObjectByName<AirLoopHVACSupplyPlenum>("Mixed Hot Supply Plenum");
  auto loadedColdPlenum = loadedModel->getConcreteModelObjectByName<AirLoopHVACSupplyPlenum>("Mixed Cold Supply Plenum");
  auto loadedReturnPlenum = loadedModel->getConcreteModelObjectByName<AirLoopHVACReturnPlenum>("Mixed Return Plenum");
  ASSERT_TRUE(loadedAirLoop);
  ASSERT_TRUE(loadedTargetZone);
  ASSERT_TRUE(loadedSiblingZone);
  ASSERT_TRUE(loadedTargetTerminal);
  ASSERT_TRUE(loadedSiblingTerminal);
  ASSERT_TRUE(loadedHotPlenum);
  ASSERT_TRUE(loadedColdPlenum);
  ASSERT_TRUE(loadedReturnPlenum);
  ASSERT_TRUE(loadedHotPlenum->inletModelObject());
  ASSERT_TRUE(loadedColdPlenum->inletModelObject());
  ASSERT_TRUE(loadedReturnPlenum->outletModelObject());
  ASSERT_TRUE(loadedSiblingTerminal->hotAirInletNode());
  ASSERT_TRUE(loadedSiblingTerminal->coldAirInletNode());
  ASSERT_TRUE(loadedSiblingTerminal->outletModelObject());

  const auto targetTerminalHandle = loadedTargetTerminal->handle();
  const auto targetAirDistributionUnits = loadedTargetTerminal->getSources(openstudio::IddObjectType::ZoneHVAC_AirDistributionUnit);
  ASSERT_EQ(1u, targetAirDistributionUnits.size());
  const auto targetAirDistributionUnitHandle = targetAirDistributionUnits.front().handle();
  const auto hotPlenumHandle = loadedHotPlenum->handle();
  const auto coldPlenumHandle = loadedColdPlenum->handle();
  const auto returnPlenumHandle = loadedReturnPlenum->handle();
  const auto hotPlenumInletHandle = loadedHotPlenum->inletModelObject()->handle();
  const auto coldPlenumInletHandle = loadedColdPlenum->inletModelObject()->handle();
  const auto returnPlenumOutletHandle = loadedReturnPlenum->outletModelObject()->handle();
  const auto siblingHotInletHandle = loadedSiblingTerminal->hotAirInletNode()->handle();
  const auto siblingColdInletHandle = loadedSiblingTerminal->coldAirInletNode()->handle();
  const auto siblingOutletHandle = loadedSiblingTerminal->outletModelObject()->handle();
  auto siblingConnections = loadedSiblingZone->getImpl<detail::ThermalZone_Impl>()->zoneHVACEquipmentConnections();
  ASSERT_TRUE(siblingConnections);
  ASSERT_EQ(1u, siblingConnections->zoneReturnAirNodes().size());
  const auto siblingReturnHandle = siblingConnections->zoneReturnAirNodes().front().handle();

  ASSERT_TRUE(loadedAirLoop->removeBranchForZone(*loadedTargetZone));

  EXPECT_FALSE(loadedModel->getObject(targetTerminalHandle));
  EXPECT_FALSE(loadedModel->getObject(targetAirDistributionUnitHandle));
  ASSERT_TRUE(loadedSiblingTerminal->hotAirInletNode());
  ASSERT_TRUE(loadedSiblingTerminal->coldAirInletNode());
  ASSERT_TRUE(loadedSiblingTerminal->outletModelObject());
  EXPECT_EQ(siblingHotInletHandle, loadedSiblingTerminal->hotAirInletNode()->handle());
  EXPECT_EQ(siblingColdInletHandle, loadedSiblingTerminal->coldAirInletNode()->handle());
  EXPECT_EQ(siblingOutletHandle, loadedSiblingTerminal->outletModelObject()->handle());

  if (hotIsLast) {
    EXPECT_FALSE(loadedModel->getObject(hotPlenumHandle));
    EXPECT_FALSE(loadedModel->getObject(hotPlenumInletHandle));
  } else {
    ASSERT_TRUE(loadedModel->getObject(hotPlenumHandle));
    ASSERT_EQ(1u, loadedHotPlenum->outletModelObjects().size());
    EXPECT_EQ(siblingHotInletHandle, loadedHotPlenum->outletModelObjects().front().handle());
  }
  if (coldIsLast) {
    EXPECT_FALSE(loadedModel->getObject(coldPlenumHandle));
    EXPECT_FALSE(loadedModel->getObject(coldPlenumInletHandle));
  } else {
    ASSERT_TRUE(loadedModel->getObject(coldPlenumHandle));
    ASSERT_EQ(1u, loadedColdPlenum->outletModelObjects().size());
    EXPECT_EQ(siblingColdInletHandle, loadedColdPlenum->outletModelObjects().front().handle());
  }
  if (returnIsLast) {
    EXPECT_FALSE(loadedModel->getObject(returnPlenumHandle));
    EXPECT_FALSE(loadedModel->getObject(returnPlenumOutletHandle));
  } else {
    ASSERT_TRUE(loadedModel->getObject(returnPlenumHandle));
    ASSERT_EQ(1u, loadedReturnPlenum->inletModelObjects().size());
    EXPECT_EQ(siblingReturnHandle, loadedReturnPlenum->inletModelObjects().front().handle());
  }

  auto targetConnections = loadedTargetZone->getImpl<detail::ThermalZone_Impl>()->zoneHVACEquipmentConnections();
  ASSERT_TRUE(targetConnections);
  EXPECT_TRUE(targetConnections->zoneAirInletNodes().empty());
  EXPECT_TRUE(targetConnections->zoneReturnAirNodes().empty());
  ASSERT_EQ(1u, loadedAirLoop->thermalZones().size());
  EXPECT_EQ(*loadedSiblingZone, loadedAirLoop->thermalZones().front());
  EXPECT_EQ(2u, loadedAirLoop->demandInletNodes().size());
  EXPECT_EQ(0u, loadedModel->canonicalize().errorCount);
  ASSERT_TRUE(loadedModel->save(idfPath, true));

  auto reloadedModel = Model::load(idfPath);
  ASSERT_TRUE(reloadedModel);
  auto reloadedAirLoop = reloadedModel->getConcreteModelObjectByName<AirLoopHVAC>("Mixed Dual Duct Loop");
  auto reloadedSiblingTerminal = reloadedModel->getConcreteModelObjectByName<AirTerminalDualDuctConstantVolume>("Mixed Sibling Terminal");
  ASSERT_TRUE(reloadedAirLoop);
  ASSERT_TRUE(reloadedSiblingTerminal);
  EXPECT_FALSE(reloadedModel->getConcreteModelObjectByName<AirTerminalDualDuctConstantVolume>("Mixed Target Terminal"));
  EXPECT_EQ(!hotIsLast, reloadedModel->getConcreteModelObjectByName<AirLoopHVACSupplyPlenum>("Mixed Hot Supply Plenum").is_initialized());
  EXPECT_EQ(!coldIsLast, reloadedModel->getConcreteModelObjectByName<AirLoopHVACSupplyPlenum>("Mixed Cold Supply Plenum").is_initialized());
  EXPECT_EQ(!returnIsLast, reloadedModel->getConcreteModelObjectByName<AirLoopHVACReturnPlenum>("Mixed Return Plenum").is_initialized());
  EXPECT_TRUE(reloadedModel->getConcreteModelObjectByName<ThermalZone>("Mixed Hot Plenum Zone"));
  EXPECT_TRUE(reloadedModel->getConcreteModelObjectByName<ThermalZone>("Mixed Cold Plenum Zone"));
  EXPECT_TRUE(reloadedModel->getConcreteModelObjectByName<ThermalZone>("Mixed Return Plenum Zone"));
  ASSERT_EQ(1u, reloadedAirLoop->thermalZones().size());
  EXPECT_EQ(2u, reloadedAirLoop->demandInletNodes().size());
  EXPECT_EQ(0u, reloadedModel->canonicalize().errorCount);
  openstudio::filesystem::remove(idfPath);
}

}  // namespace

TEST_F(EPModelFixture, AirLoopHVAC_RemovesDualDuctZoneWithLastHotPlenumAfterReload) {
  expectMixedDualDuctPlenumRemovalAfterReload(MixedLastServedPlenums::HotSupply);
}

TEST_F(EPModelFixture, AirLoopHVAC_RemovesDualDuctZoneWithLastColdPlenumAfterReload) {
  expectMixedDualDuctPlenumRemovalAfterReload(MixedLastServedPlenums::ColdSupply);
}

TEST_F(EPModelFixture, AirLoopHVAC_RemovesDualDuctZoneWithLastReturnPlenumAfterReload) {
  expectMixedDualDuctPlenumRemovalAfterReload(MixedLastServedPlenums::Return);
}

TEST_F(EPModelFixture, AirLoopHVAC_RemovesDualDuctZoneWithLastHotAndColdPlenumsAfterReload) {
  expectMixedDualDuctPlenumRemovalAfterReload(MixedLastServedPlenums::HotAndColdSupply);
}

TEST_F(EPModelFixture, AirLoopHVAC_RemovesDualDuctZoneWithLastHotAndReturnPlenumsAfterReload) {
  expectMixedDualDuctPlenumRemovalAfterReload(MixedLastServedPlenums::HotSupplyAndReturn);
}

TEST_F(EPModelFixture, AirLoopHVAC_RemovesDualDuctZoneWithLastColdAndReturnPlenumsAfterReload) {
  expectMixedDualDuctPlenumRemovalAfterReload(MixedLastServedPlenums::ColdSupplyAndReturn);
}

TEST_F(EPModelFixture, AirLoopHVAC_DualDuctMixedPlenumRemovalRejectsMissingPathMembershipAndRetries) {
  Model model;
  AirLoopHVAC airLoop(model, true);
  ThermalZone targetZone(model);
  ThermalZone siblingZone(model);
  ThermalZone hotPlenumZone(model);
  ThermalZone coldPlenumZone(model);
  ThermalZone returnPlenumZone(model);
  AirTerminalDualDuctConstantVolume targetTerminal(model);
  AirTerminalDualDuctConstantVolume siblingTerminal(model);

  ASSERT_TRUE(airLoop.addBranchForZone(targetZone, targetTerminal));
  ASSERT_TRUE(airLoop.addBranchForZone(siblingZone, siblingTerminal));
  ASSERT_TRUE(targetZone.setSupplyPlenum(hotPlenumZone, 0u));
  ASSERT_TRUE(targetZone.setSupplyPlenum(coldPlenumZone, 1u));
  ASSERT_TRUE(siblingZone.setSupplyPlenum(coldPlenumZone, 1u));
  ASSERT_TRUE(targetZone.setReturnPlenum(returnPlenumZone));
  ASSERT_TRUE(siblingZone.setReturnPlenum(returnPlenumZone));

  boost::optional<AirLoopHVACSupplyPlenum> hotPlenum;
  for (const auto& candidate : model.getConcreteModelObjects<AirLoopHVACSupplyPlenum>()) {
    const auto plenumZone = candidate.thermalZone();
    if (plenumZone && (*plenumZone == hotPlenumZone)) {
      hotPlenum = candidate;
      break;
    }
  }
  ASSERT_TRUE(hotPlenum);
  boost::optional<AirLoopHVACSupplyPath> hotSupplyPath;
  for (const auto& candidate : model.getConcreteModelObjects<AirLoopHVACSupplyPath>()) {
    const auto components = candidate.components();
    if (std::ranges::find(components, hotPlenum->cast<ModelObject>()) != components.end()) {
      hotSupplyPath = candidate;
      break;
    }
  }
  ASSERT_TRUE(hotSupplyPath);
  ASSERT_TRUE(hotSupplyPath->removeComponent(*hotPlenum));

  const auto handlesBefore = workspaceHandles(model);
  const auto primarySplitterBefore = objectHandles(airLoop.zoneSplitter().outletModelObjects());
  const auto mixerBefore = objectHandles(airLoop.zoneMixer().inletModelObjects());
  const auto pathComponentsBefore = hotSupplyPath->components();
  std::vector<std::vector<openstudio::Handle>> secondarySplitterRowsBefore;
  for (const auto& splitter : model.getConcreteModelObjects<AirLoopHVACZoneSplitter>()) {
    if (splitter != airLoop.zoneSplitter()) {
      secondarySplitterRowsBefore.push_back(objectHandles(splitter.outletModelObjects()));
    }
  }
  std::vector<std::vector<openstudio::Handle>> supplyPlenumRowsBefore;
  for (const auto& plenum : model.getConcreteModelObjects<AirLoopHVACSupplyPlenum>()) {
    supplyPlenumRowsBefore.push_back(objectHandles(plenum.outletModelObjects()));
  }
  const auto returnPlenumRowsBefore = objectHandles(model.getConcreteModelObjects<AirLoopHVACReturnPlenum>().front().inletModelObjects());
  const auto targetTerminalHandle = targetTerminal.handle();

  EXPECT_FALSE(airLoop.removeBranchForZone(targetZone));
  EXPECT_EQ(handlesBefore, workspaceHandles(model));
  EXPECT_EQ(primarySplitterBefore, objectHandles(airLoop.zoneSplitter().outletModelObjects()));
  EXPECT_EQ(mixerBefore, objectHandles(airLoop.zoneMixer().inletModelObjects()));
  EXPECT_EQ(pathComponentsBefore, hotSupplyPath->components());
  std::vector<std::vector<openstudio::Handle>> secondarySplitterRowsAfter;
  for (const auto& splitter : model.getConcreteModelObjects<AirLoopHVACZoneSplitter>()) {
    if (splitter != airLoop.zoneSplitter()) {
      secondarySplitterRowsAfter.push_back(objectHandles(splitter.outletModelObjects()));
    }
  }
  EXPECT_EQ(secondarySplitterRowsBefore, secondarySplitterRowsAfter);
  const auto supplyPlenumsAfter = model.getConcreteModelObjects<AirLoopHVACSupplyPlenum>();
  ASSERT_EQ(supplyPlenumRowsBefore.size(), supplyPlenumsAfter.size());
  for (unsigned i = 0u; i < supplyPlenumsAfter.size(); ++i) {
    EXPECT_EQ(supplyPlenumRowsBefore[i], objectHandles(supplyPlenumsAfter[i].outletModelObjects()));
  }
  EXPECT_EQ(returnPlenumRowsBefore, objectHandles(model.getConcreteModelObjects<AirLoopHVACReturnPlenum>().front().inletModelObjects()));
  EXPECT_TRUE(model.getObject(targetTerminalHandle));

  const auto hotSupplyPathImpl = hotSupplyPath->getImpl<detail::AirLoopHVACSupplyPath_Impl>();
  ASSERT_TRUE(hotSupplyPathImpl);
  ASSERT_TRUE(hotSupplyPathImpl->addComponent(*hotPlenum));
  ASSERT_TRUE(airLoop.removeBranchForZone(targetZone));
  EXPECT_FALSE(model.getObject(targetTerminalHandle));
  EXPECT_FALSE(model.getObject(hotPlenum->handle()));
  EXPECT_EQ(1u, model.getConcreteModelObjects<AirLoopHVACSupplyPlenum>().size());
  EXPECT_EQ(1u, model.getConcreteModelObjects<AirLoopHVACReturnPlenum>().size());
  EXPECT_EQ(0u, model.canonicalize().errorCount);
}

TEST_F(EPModelFixture, AirLoopHVAC_TransfersLastServedDualDuctPlenumBypassesAfterReload) {
  const auto idfPath = openstudio::tempDir() / openstudio::toPath("epmodel-dual-duct-last-return-plenum-bypasses.idf");
  Model model;
  AirLoopHVAC airLoop(model, true);
  ThermalZone zone(model);
  ThermalZone hotPlenumZone(model);
  ThermalZone coldPlenumZone(model);
  ThermalZone returnPlenumZone(model);
  AirTerminalDualDuctConstantVolume terminal(model);
  AirLoopHVACUnitaryHeatCoolVAVChangeoverBypass firstUnitary(model);
  AirLoopHVACUnitaryHeatCoolVAVChangeoverBypass secondUnitary(model);

  ASSERT_TRUE(airLoop.setName("Dual Duct Bypass Transfer Loop"));
  ASSERT_TRUE(zone.setName("Dual Duct Bypass Zone"));
  ASSERT_TRUE(hotPlenumZone.setName("Dual Duct Bypass Hot Plenum Zone"));
  ASSERT_TRUE(coldPlenumZone.setName("Dual Duct Bypass Cold Plenum Zone"));
  ASSERT_TRUE(returnPlenumZone.setName("Dual Duct Bypass Return Plenum Zone"));
  ASSERT_TRUE(terminal.setName("Dual Duct Bypass Terminal"));
  ASSERT_TRUE(firstUnitary.setName("First Dual Duct Bypass Unitary"));
  ASSERT_TRUE(secondUnitary.setName("Second Dual Duct Bypass Unitary"));
  ASSERT_TRUE(airLoop.addBranchForZone(zone, terminal));
  auto supplyOutletNode = airLoop.supplyOutletNode();
  ASSERT_TRUE(firstUnitary.addToNode(supplyOutletNode));
  ASSERT_TRUE(secondUnitary.addToNode(supplyOutletNode));
  ASSERT_TRUE(zone.setSupplyPlenum(hotPlenumZone, 0u));
  ASSERT_TRUE(zone.setSupplyPlenum(coldPlenumZone, 1u));
  ASSERT_TRUE(zone.setReturnPlenum(returnPlenumZone));

  auto returnPlenums = model.getConcreteModelObjects<AirLoopHVACReturnPlenum>();
  ASSERT_EQ(1u, returnPlenums.size());
  ASSERT_TRUE(returnPlenums.front().setName("Dual Duct Bypass Return Plenum"));
  ASSERT_TRUE(firstUnitary.setPlenumorMixer(returnPlenums.front()));
  ASSERT_TRUE(secondUnitary.setPlenumorMixer(returnPlenums.front()));
  ASSERT_EQ(3u, returnPlenums.front().inletModelObjects().size());
  ASSERT_EQ(0u, model.canonicalize().errorCount);
  ASSERT_TRUE(model.save(idfPath, true));

  auto loadedModel = Model::load(idfPath);
  ASSERT_TRUE(loadedModel);
  auto loadedAirLoop = loadedModel->getConcreteModelObjectByName<AirLoopHVAC>("Dual Duct Bypass Transfer Loop");
  auto loadedZone = loadedModel->getConcreteModelObjectByName<ThermalZone>("Dual Duct Bypass Zone");
  auto loadedTerminal = loadedModel->getConcreteModelObjectByName<AirTerminalDualDuctConstantVolume>("Dual Duct Bypass Terminal");
  auto loadedFirstUnitary =
    loadedModel->getConcreteModelObjectByName<AirLoopHVACUnitaryHeatCoolVAVChangeoverBypass>("First Dual Duct Bypass Unitary");
  auto loadedSecondUnitary =
    loadedModel->getConcreteModelObjectByName<AirLoopHVACUnitaryHeatCoolVAVChangeoverBypass>("Second Dual Duct Bypass Unitary");
  auto loadedReturnPlenum = loadedModel->getConcreteModelObjectByName<AirLoopHVACReturnPlenum>("Dual Duct Bypass Return Plenum");
  ASSERT_TRUE(loadedAirLoop);
  ASSERT_TRUE(loadedZone);
  ASSERT_TRUE(loadedTerminal);
  ASSERT_TRUE(loadedFirstUnitary);
  ASSERT_TRUE(loadedSecondUnitary);
  ASSERT_TRUE(loadedReturnPlenum);
  ASSERT_TRUE(loadedReturnPlenum->outletModelObject());
  ASSERT_TRUE(loadedFirstUnitary->plenumorMixer());
  ASSERT_TRUE(loadedSecondUnitary->plenumorMixer());
  EXPECT_EQ(*loadedReturnPlenum, loadedFirstUnitary->plenumorMixer()->cast<AirLoopHVACReturnPlenum>());
  EXPECT_EQ(*loadedReturnPlenum, loadedSecondUnitary->plenumorMixer()->cast<AirLoopHVACReturnPlenum>());

  auto connections = loadedZone->getImpl<detail::ThermalZone_Impl>()->zoneHVACEquipmentConnections();
  ASSERT_TRUE(connections);
  ASSERT_EQ(1u, connections->zoneReturnAirNodes().size());
  const auto zoneReturnHandle = connections->zoneReturnAirNodes().front().handle();
  const auto bypassInletsBefore = loadedReturnPlenum->inletModelObjects();
  ASSERT_EQ(3u, bypassInletsBefore.size());
  std::vector<openstudio::Handle> expectedBypassHandles;
  for (const auto& inlet : bypassInletsBefore) {
    if (inlet.handle() != zoneReturnHandle) {
      expectedBypassHandles.push_back(inlet.handle());
    }
  }
  ASSERT_EQ(2u, expectedBypassHandles.size());
  EXPECT_NE(expectedBypassHandles[0], expectedBypassHandles[1]);
  const auto terminalHandle = loadedTerminal->handle();
  const auto unitaryHandles = std::set<openstudio::Handle>{loadedFirstUnitary->handle(), loadedSecondUnitary->handle()};
  const auto returnPlenumOutletHandle = loadedReturnPlenum->outletModelObject()->handle();
  std::set<openstudio::Handle> plenumHandles;
  std::set<openstudio::Handle> supplyPlenumInletHandles;
  for (const auto& plenum : loadedModel->getConcreteModelObjects<AirLoopHVACSupplyPlenum>()) {
    plenumHandles.insert(plenum.handle());
    ASSERT_TRUE(plenum.inletModelObject());
    supplyPlenumInletHandles.insert(plenum.inletModelObject()->handle());
  }
  ASSERT_EQ(2u, plenumHandles.size());
  plenumHandles.insert(loadedReturnPlenum->handle());

  ASSERT_TRUE(loadedAirLoop->removeBranchForZone(*loadedZone));

  EXPECT_FALSE(loadedModel->getObject(terminalHandle));
  for (const auto& handle : plenumHandles) {
    EXPECT_FALSE(loadedModel->getObject(handle));
  }
  for (const auto& handle : supplyPlenumInletHandles) {
    EXPECT_FALSE(loadedModel->getObject(handle));
  }
  EXPECT_FALSE(loadedModel->getObject(returnPlenumOutletHandle));
  for (const auto& handle : expectedBypassHandles) {
    EXPECT_TRUE(loadedModel->getObject(handle));
  }
  for (const auto& handle : unitaryHandles) {
    EXPECT_TRUE(loadedModel->getObject(handle));
  }
  ASSERT_TRUE(loadedFirstUnitary->plenumorMixer());
  ASSERT_TRUE(loadedSecondUnitary->plenumorMixer());
  EXPECT_EQ(loadedAirLoop->zoneMixer(), loadedFirstUnitary->plenumorMixer()->cast<AirLoopHVACZoneMixer>());
  EXPECT_EQ(loadedAirLoop->zoneMixer(), loadedSecondUnitary->plenumorMixer()->cast<AirLoopHVACZoneMixer>());
  EXPECT_EQ(expectedBypassHandles[0], loadedFirstUnitary->plenumorMixerNode().handle());
  EXPECT_EQ(expectedBypassHandles[1], loadedSecondUnitary->plenumorMixerNode().handle());

  const auto splitterOutlets = objectHandles(loadedAirLoop->zoneSplitter().outletModelObjects());
  const auto mixerInlets = objectHandles(loadedAirLoop->zoneMixer().inletModelObjects());
  ASSERT_EQ(1u, splitterOutlets.size());
  std::vector<openstudio::Handle> expectedMixerInlets = expectedBypassHandles;
  expectedMixerInlets.push_back(splitterOutlets.front());
  EXPECT_EQ(expectedMixerInlets, mixerInlets);
  EXPECT_TRUE(loadedAirLoop->thermalZones().empty());
  EXPECT_EQ(1u, loadedAirLoop->demandInletNodes().size());
  const auto returnPaths = loadedModel->getConcreteModelObjects<AirLoopHVACReturnPath>();
  ASSERT_EQ(1u, returnPaths.size());
  ASSERT_EQ(1u, returnPaths.front().components().size());
  EXPECT_EQ(loadedAirLoop->zoneMixer().cast<ModelObject>(), returnPaths.front().components().front());
  EXPECT_EQ(0u, loadedModel->canonicalize().errorCount);
  ASSERT_TRUE(loadedModel->save(idfPath, true));

  auto reloadedModel = Model::load(idfPath);
  ASSERT_TRUE(reloadedModel);
  auto reloadedAirLoop = reloadedModel->getConcreteModelObjectByName<AirLoopHVAC>("Dual Duct Bypass Transfer Loop");
  auto reloadedFirstUnitary =
    reloadedModel->getConcreteModelObjectByName<AirLoopHVACUnitaryHeatCoolVAVChangeoverBypass>("First Dual Duct Bypass Unitary");
  auto reloadedSecondUnitary =
    reloadedModel->getConcreteModelObjectByName<AirLoopHVACUnitaryHeatCoolVAVChangeoverBypass>("Second Dual Duct Bypass Unitary");
  ASSERT_TRUE(reloadedAirLoop);
  ASSERT_TRUE(reloadedFirstUnitary);
  ASSERT_TRUE(reloadedSecondUnitary);
  EXPECT_FALSE(reloadedModel->getConcreteModelObjectByName<AirTerminalDualDuctConstantVolume>("Dual Duct Bypass Terminal"));
  EXPECT_TRUE(reloadedModel->getConcreteModelObjects<AirLoopHVACSupplyPlenum>().empty());
  EXPECT_TRUE(reloadedModel->getConcreteModelObjects<AirLoopHVACReturnPlenum>().empty());
  ASSERT_TRUE(reloadedFirstUnitary->plenumorMixer());
  ASSERT_TRUE(reloadedSecondUnitary->plenumorMixer());
  EXPECT_EQ(reloadedAirLoop->zoneMixer(), reloadedFirstUnitary->plenumorMixer()->cast<AirLoopHVACZoneMixer>());
  EXPECT_EQ(reloadedAirLoop->zoneMixer(), reloadedSecondUnitary->plenumorMixer()->cast<AirLoopHVACZoneMixer>());
  EXPECT_EQ(3u, reloadedAirLoop->zoneMixer().inletModelObjects().size());
  EXPECT_EQ(0u, reloadedModel->canonicalize().errorCount);
  openstudio::filesystem::remove(idfPath);
}

TEST_F(EPModelFixture, AirLoopHVAC_DualDuctBypassTransferRejectsDuplicateMixerRowAndRetries) {
  Model model;
  AirLoopHVAC airLoop(model, true);
  ThermalZone zone(model);
  ThermalZone hotPlenumZone(model);
  ThermalZone coldPlenumZone(model);
  ThermalZone returnPlenumZone(model);
  AirTerminalDualDuctConstantVolume terminal(model);
  AirLoopHVACUnitaryHeatCoolVAVChangeoverBypass unitary(model);

  ASSERT_TRUE(airLoop.addBranchForZone(zone, terminal));
  auto supplyOutletNode = airLoop.supplyOutletNode();
  ASSERT_TRUE(unitary.addToNode(supplyOutletNode));
  ASSERT_TRUE(zone.setSupplyPlenum(hotPlenumZone, 0u));
  ASSERT_TRUE(zone.setSupplyPlenum(coldPlenumZone, 1u));
  ASSERT_TRUE(zone.setReturnPlenum(returnPlenumZone));
  const auto returnPlenums = model.getConcreteModelObjects<AirLoopHVACReturnPlenum>();
  ASSERT_EQ(1u, returnPlenums.size());
  ASSERT_TRUE(unitary.setPlenumorMixer(returnPlenums.front()));
  const auto bypassNode = unitary.plenumorMixerNode();
  auto zoneMixer = airLoop.zoneMixer();
  const auto duplicateOrdinal = zoneMixer.nextBranchIndex();
  ASSERT_TRUE(zoneMixer.setInletModelObject(duplicateOrdinal, bypassNode));

  const auto handlesBefore = workspaceHandles(model);
  const auto primarySplitterBefore = objectHandles(airLoop.zoneSplitter().outletModelObjects());
  const auto mixerBefore = objectHandles(zoneMixer.inletModelObjects());
  std::vector<std::vector<openstudio::Handle>> secondarySplitterRowsBefore;
  for (const auto& splitter : model.getConcreteModelObjects<AirLoopHVACZoneSplitter>()) {
    if (splitter != airLoop.zoneSplitter()) {
      secondarySplitterRowsBefore.push_back(objectHandles(splitter.outletModelObjects()));
    }
  }
  std::vector<std::vector<openstudio::Handle>> supplyPlenumRowsBefore;
  for (const auto& plenum : model.getConcreteModelObjects<AirLoopHVACSupplyPlenum>()) {
    supplyPlenumRowsBefore.push_back(objectHandles(plenum.outletModelObjects()));
  }
  const auto returnPlenumRowsBefore = objectHandles(returnPlenums.front().inletModelObjects());
  const auto returnPathComponentsBefore = model.getConcreteModelObjects<AirLoopHVACReturnPath>().front().components();
  const auto terminalHandle = terminal.handle();
  const auto unitaryHandle = unitary.handle();

  EXPECT_FALSE(airLoop.removeBranchForZone(zone));
  EXPECT_EQ(handlesBefore, workspaceHandles(model));
  EXPECT_EQ(primarySplitterBefore, objectHandles(airLoop.zoneSplitter().outletModelObjects()));
  EXPECT_EQ(mixerBefore, objectHandles(zoneMixer.inletModelObjects()));
  std::vector<std::vector<openstudio::Handle>> secondarySplitterRowsAfter;
  for (const auto& splitter : model.getConcreteModelObjects<AirLoopHVACZoneSplitter>()) {
    if (splitter != airLoop.zoneSplitter()) {
      secondarySplitterRowsAfter.push_back(objectHandles(splitter.outletModelObjects()));
    }
  }
  EXPECT_EQ(secondarySplitterRowsBefore, secondarySplitterRowsAfter);
  const auto supplyPlenumsAfter = model.getConcreteModelObjects<AirLoopHVACSupplyPlenum>();
  ASSERT_EQ(supplyPlenumRowsBefore.size(), supplyPlenumsAfter.size());
  for (unsigned i = 0u; i < supplyPlenumsAfter.size(); ++i) {
    EXPECT_EQ(supplyPlenumRowsBefore[i], objectHandles(supplyPlenumsAfter[i].outletModelObjects()));
  }
  EXPECT_EQ(returnPlenumRowsBefore, objectHandles(returnPlenums.front().inletModelObjects()));
  EXPECT_EQ(returnPathComponentsBefore, model.getConcreteModelObjects<AirLoopHVACReturnPath>().front().components());
  EXPECT_TRUE(model.getObject(terminalHandle));
  EXPECT_TRUE(model.getObject(unitaryHandle));
  ASSERT_TRUE(unitary.plenumorMixer());
  EXPECT_EQ(returnPlenums.front(), unitary.plenumorMixer()->cast<AirLoopHVACReturnPlenum>());

  zoneMixer.removePortForBranch(duplicateOrdinal);
  ASSERT_TRUE(airLoop.removeBranchForZone(zone));
  EXPECT_FALSE(model.getObject(terminalHandle));
  EXPECT_TRUE(model.getObject(unitaryHandle));
  EXPECT_TRUE(model.getConcreteModelObjects<AirLoopHVACSupplyPlenum>().empty());
  EXPECT_TRUE(model.getConcreteModelObjects<AirLoopHVACReturnPlenum>().empty());
  ASSERT_TRUE(unitary.plenumorMixer());
  EXPECT_EQ(airLoop.zoneMixer(), unitary.plenumorMixer()->cast<AirLoopHVACZoneMixer>());
  EXPECT_EQ(bypassNode, unitary.plenumorMixerNode());
  EXPECT_EQ(0u, model.canonicalize().errorCount);
}

TEST_F(EPModelFixture, AirLoopHVAC_DualDuctSharedPlenumRemovalRejectsMalformedColdLaneAndRetries) {
  Model model;
  AirLoopHVAC airLoop(model, true);
  ThermalZone firstZone(model);
  ThermalZone secondZone(model);
  ThermalZone hotPlenumZone(model);
  ThermalZone coldPlenumZone(model);
  ThermalZone returnPlenumZone(model);
  AirTerminalDualDuctConstantVolume firstTerminal(model);
  AirTerminalDualDuctConstantVolume secondTerminal(model);

  ASSERT_TRUE(airLoop.addBranchForZone(firstZone, firstTerminal));
  ASSERT_TRUE(airLoop.addBranchForZone(secondZone, secondTerminal));
  ASSERT_TRUE(firstZone.setSupplyPlenum(hotPlenumZone, 0u));
  ASSERT_TRUE(secondZone.setSupplyPlenum(hotPlenumZone, 0u));
  ASSERT_TRUE(firstZone.setSupplyPlenum(coldPlenumZone, 1u));
  ASSERT_TRUE(secondZone.setSupplyPlenum(coldPlenumZone, 1u));
  ASSERT_TRUE(firstZone.setReturnPlenum(returnPlenumZone));
  ASSERT_TRUE(secondZone.setReturnPlenum(returnPlenumZone));
  ASSERT_TRUE(firstTerminal.coldAirInletNode());

  auto supplyPlenums = model.getConcreteModelObjects<AirLoopHVACSupplyPlenum>();
  ASSERT_EQ(2u, supplyPlenums.size());
  auto coldPlenum = std::ranges::find_if(supplyPlenums, [&](const auto& plenum) {
    const auto plenumZone = plenum.thermalZone();
    return plenumZone && (*plenumZone == coldPlenumZone);
  });
  ASSERT_NE(coldPlenum, supplyPlenums.end());
  auto coldPlenumObject = *coldPlenum;
  const auto coldOutlets = coldPlenumObject.outletModelObjects();
  const auto targetColdOutlet = std::ranges::find(coldOutlets, firstTerminal.coldAirInletNode()->cast<ModelObject>());
  ASSERT_NE(targetColdOutlet, coldOutlets.end());
  coldPlenumObject.removePortForBranch(static_cast<unsigned>(std::distance(coldOutlets.begin(), targetColdOutlet)));

  const auto demandInlets = airLoop.demandInletNodes();
  ASSERT_EQ(2u, demandInlets.size());
  boost::optional<AirLoopHVACZoneSplitter> secondarySplitter;
  for (const auto& splitter : model.getConcreteModelObjects<AirLoopHVACZoneSplitter>()) {
    const auto inlet = splitter.getImpl<detail::AirLoopHVACZoneSplitter_Impl>()->inletNode();
    if (inlet && (*inlet == demandInlets[1])) {
      secondarySplitter = splitter;
      break;
    }
  }
  ASSERT_TRUE(secondarySplitter);
  const auto handlesBefore = workspaceHandles(model);
  const auto primarySplitterBefore = objectHandles(airLoop.zoneSplitter().outletModelObjects());
  const auto secondarySplitterBefore = objectHandles(secondarySplitter->outletModelObjects());
  const auto mixerBefore = objectHandles(airLoop.zoneMixer().inletModelObjects());
  std::vector<std::vector<openstudio::Handle>> supplyPlenumOutletsBefore;
  for (const auto& plenum : supplyPlenums) {
    supplyPlenumOutletsBefore.push_back(objectHandles(plenum.outletModelObjects()));
  }
  const auto returnPlenumInletsBefore = objectHandles(model.getConcreteModelObjects<AirLoopHVACReturnPlenum>().front().inletModelObjects());

  EXPECT_FALSE(airLoop.removeBranchForZone(firstZone));

  EXPECT_EQ(handlesBefore, workspaceHandles(model));
  EXPECT_EQ(primarySplitterBefore, objectHandles(airLoop.zoneSplitter().outletModelObjects()));
  EXPECT_EQ(secondarySplitterBefore, objectHandles(secondarySplitter->outletModelObjects()));
  EXPECT_EQ(mixerBefore, objectHandles(airLoop.zoneMixer().inletModelObjects()));
  supplyPlenums = model.getConcreteModelObjects<AirLoopHVACSupplyPlenum>();
  ASSERT_EQ(supplyPlenumOutletsBefore.size(), supplyPlenums.size());
  for (unsigned i = 0u; i < supplyPlenums.size(); ++i) {
    EXPECT_EQ(supplyPlenumOutletsBefore[i], objectHandles(supplyPlenums[i].outletModelObjects()));
  }
  EXPECT_EQ(returnPlenumInletsBefore, objectHandles(model.getConcreteModelObjects<AirLoopHVACReturnPlenum>().front().inletModelObjects()));

  ASSERT_TRUE(coldPlenumObject.setOutletModelObject(coldPlenumObject.nextBranchIndex(), firstTerminal.coldAirInletNode()->cast<ModelObject>()));
  ASSERT_TRUE(airLoop.removeBranchForZone(firstZone));
  ASSERT_EQ(1u, airLoop.thermalZones().size());
  EXPECT_EQ(secondZone, airLoop.thermalZones().front());
  EXPECT_EQ(0u, model.canonicalize().errorCount);
}

TEST_F(EPModelFixture, AirLoopHVAC_EnforcesTerminalTypeForDuctTopology) {
  {
    Model model;
    AirLoopHVAC airLoop(model);
    AirTerminalDualDuctConstantVolume terminal(model);

    ASSERT_FALSE(airLoop.isDualDuct());
    EXPECT_FALSE(airLoop.addBranchForHVACComponent(terminal));
    EXPECT_FALSE(terminal.airLoopHVAC());
    EXPECT_EQ(1u, airLoop.demandInletNodes().size());
  }

  {
    Model model;
    AirLoopHVAC airLoop(model, true);
    AirTerminalSingleDuctConstantVolumeNoReheat terminal(model);

    ASSERT_TRUE(airLoop.isDualDuct());
    EXPECT_FALSE(airLoop.addBranchForHVACComponent(terminal));
    EXPECT_FALSE(terminal.airLoopHVAC());
    EXPECT_EQ(1u, airLoop.demandInletNodes().size());
  }
}

TEST_F(EPModelFixture, AirLoopHVAC_ScalarAccessors_RoundTrip) {
  Model model;
  AirLoopHVAC airLoop(model);

  EXPECT_TRUE(airLoop.setDesignSupplyAirFlowRate(1.25));
  ASSERT_TRUE(airLoop.designSupplyAirFlowRate());
  EXPECT_DOUBLE_EQ(1.25, airLoop.designSupplyAirFlowRate().get());
  EXPECT_FALSE(airLoop.isDesignSupplyAirFlowRateAutosized());

  airLoop.resetDesignSupplyAirFlowRate();
  ASSERT_TRUE(airLoop.designSupplyAirFlowRate());
  EXPECT_NE(1.25, airLoop.designSupplyAirFlowRate().get());
  EXPECT_FALSE(airLoop.isDesignSupplyAirFlowRateAutosized());

  airLoop.autosizeDesignSupplyAirFlowRate();
  EXPECT_TRUE(airLoop.isDesignSupplyAirFlowRateAutosized());

  EXPECT_TRUE(airLoop.setDesignReturnAirFlowFractionofSupplyAirFlow(0.5));
  EXPECT_DOUBLE_EQ(0.5, airLoop.designReturnAirFlowFractionofSupplyAirFlow());
}

TEST_F(EPModelFixture, AirLoopHVAC_RemoveRemovesSetpointManagersOnLoopNodes) {
  Model model;
  AirLoopHVAC airLoop(model);
  SetpointManagerSingleZoneReheat setpointManager(model);
  auto supplyOutletNode = airLoop.supplyOutletNode();
  ASSERT_TRUE(setpointManager.addToNode(supplyOutletNode));
  EXPECT_EQ(1u, supplyOutletNode.setpointManagers().size());

  airLoop.remove();

  EXPECT_TRUE(model.getConcreteModelObjects<SetpointManagerSingleZoneReheat>().empty());
}

TEST_F(EPModelFixture, AirLoopHVAC_RemoveRemovesCanonicalTopologyObjects) {
  Model model;
  AirLoopHVAC airLoop(model);
  FanConstantVolume fan(model);
  ThermalZone zone(model);
  auto demandBranchNode = airLoop.zoneSplitter().lastOutletModelObject();
  ASSERT_TRUE(demandBranchNode);
  auto demandBranchNodeAsNode = demandBranchNode->optionalCast<Node>();
  ASSERT_TRUE(demandBranchNodeAsNode);

  auto supplyOutletNode = airLoop.supplyOutletNode();
  ASSERT_TRUE(fan.addToNode(supplyOutletNode));
  ASSERT_TRUE(zone.addToNode(*demandBranchNodeAsNode));
  const auto supplyOutletNodeListName =
    airLoop.getModelObjectTarget<NodeList>(openstudio::AirLoopHVACFields::SupplySideOutletNodeNames)->nameString();
  const auto demandInletNodeListName = airLoop.getModelObjectTarget<NodeList>(openstudio::AirLoopHVACFields::DemandSideInletNodeNames)->nameString();

  airLoop.remove();

  EXPECT_TRUE(model.getObjectsByType(AirLoopHVAC::iddObjectType()).empty());
  EXPECT_TRUE(model.getObjectsByType(AirLoopHVACSupplyPath::iddObjectType()).empty());
  EXPECT_TRUE(model.getObjectsByType(AirLoopHVACReturnPath::iddObjectType()).empty());
  EXPECT_TRUE(model.getObjectsByType(AirLoopHVACZoneSplitter::iddObjectType()).empty());
  EXPECT_TRUE(model.getObjectsByType(AirLoopHVACZoneMixer::iddObjectType()).empty());
  EXPECT_TRUE(model.getObjectsByType(BranchList::iddObjectType()).empty());
  EXPECT_TRUE(model.getObjectsByType(Branch::iddObjectType()).empty());
  EXPECT_FALSE(model.getObjectByTypeAndName(openstudio::IddObjectType::NodeList, supplyOutletNodeListName));
  EXPECT_FALSE(model.getObjectByTypeAndName(openstudio::IddObjectType::NodeList, demandInletNodeListName));
  EXPECT_TRUE(model.getObjectsByType(FanConstantVolume::iddObjectType()).empty());
  EXPECT_EQ(1u, model.getObjectsByType(ThermalZone::iddObjectType()).size());
}

TEST_F(EPModelFixture, AirLoopHVACSupplyPath_DefaultConstructor) {
  Model model;
  AirLoopHVACSupplyPath supplyPath(model);
  EXPECT_EQ(AirLoopHVACSupplyPath::iddObjectType(), supplyPath.iddObject().type());
  EXPECT_FALSE(supplyPath.nameString().empty());
}

TEST_F(EPModelFixture, AirLoopHVACReturnPath_DefaultConstructor) {
  Model model;
  AirLoopHVACReturnPath returnPath(model);
  EXPECT_EQ(AirLoopHVACReturnPath::iddObjectType(), returnPath.iddObject().type());
  EXPECT_FALSE(returnPath.nameString().empty());
}

TEST_F(EPModelFixture, AirLoopHVACZoneSplitter_DefaultConstructor) {
  Model model;
  AirLoopHVACZoneSplitter zoneSplitter(model);
  EXPECT_EQ(AirLoopHVACZoneSplitter::iddObjectType(), zoneSplitter.iddObject().type());
  EXPECT_FALSE(zoneSplitter.nameString().empty());
}

TEST_F(EPModelFixture, AirLoopHVACZoneMixer_DefaultConstructor) {
  Model model;
  AirLoopHVACZoneMixer zoneMixer(model);
  EXPECT_EQ(AirLoopHVACZoneMixer::iddObjectType(), zoneMixer.iddObject().type());
  EXPECT_FALSE(zoneMixer.nameString().empty());
}

TEST_F(EPModelFixture, AirLoopHVAC_SupplyPathCreatedAndLinkedByDemandInlet) {
  Model model;
  AirLoopHVAC airLoop(model);

  auto impl = airLoop.getImpl<detail::AirLoopHVAC_Impl>();
  ASSERT_TRUE(impl);

  auto supplyPath = impl->airLoopHVACSupplyPath();
  EXPECT_EQ(AirLoopHVACSupplyPath::iddObjectType(), supplyPath.iddObject().type());

  auto linkedLoop = supplyPath.airLoopHVAC();
  ASSERT_TRUE(linkedLoop);
  EXPECT_EQ(airLoop, linkedLoop.get());

  // Calling again should resolve the same SupplyPath by inlet-node association.
  auto supplyPath2 = impl->airLoopHVACSupplyPath();
  EXPECT_EQ(supplyPath, supplyPath2);
}

TEST_F(EPModelFixture, AirLoopHVAC_ReturnPathCreatedAndLinkedByDemandOutlet) {
  Model model;
  AirLoopHVAC airLoop(model);

  auto impl = airLoop.getImpl<detail::AirLoopHVAC_Impl>();
  ASSERT_TRUE(impl);

  auto returnPath = impl->airLoopHVACReturnPath();
  EXPECT_EQ(AirLoopHVACReturnPath::iddObjectType(), returnPath.iddObject().type());

  auto linkedLoop = returnPath.airLoopHVAC();
  ASSERT_TRUE(linkedLoop);
  EXPECT_EQ(airLoop, linkedLoop.get());

  // Calling again should resolve the same ReturnPath by outlet-node association.
  auto returnPath2 = impl->airLoopHVACReturnPath();
  EXPECT_EQ(returnPath, returnPath2);
}

TEST_F(EPModelFixture, AirLoopHVAC_ZoneSplitterCreatedAndLinkedByDemandInlet) {
  Model model;
  AirLoopHVAC airLoop(model);

  const auto zoneSplitter = airLoop.zoneSplitter();
  EXPECT_EQ(AirLoopHVACZoneSplitter::iddObjectType(), zoneSplitter.iddObject().type());

  auto linkedLoop = zoneSplitter.airLoopHVAC();
  ASSERT_TRUE(linkedLoop);
  EXPECT_EQ(airLoop, linkedLoop.get());

  const auto zoneSplitter2 = airLoop.zoneSplitter();
  EXPECT_EQ(zoneSplitter, zoneSplitter2);
}

TEST_F(EPModelFixture, AirLoopHVAC_ZoneMixerCreatedAndLinkedByDemandOutlet) {
  Model model;
  AirLoopHVAC airLoop(model);

  const auto zoneMixer = airLoop.zoneMixer();
  EXPECT_EQ(AirLoopHVACZoneMixer::iddObjectType(), zoneMixer.iddObject().type());

  auto linkedLoop = zoneMixer.airLoopHVAC();
  ASSERT_TRUE(linkedLoop);
  EXPECT_EQ(airLoop, linkedLoop.get());

  const auto zoneMixer2 = airLoop.zoneMixer();
  EXPECT_EQ(zoneMixer, zoneMixer2);
}

TEST_F(EPModelFixture, AirLoopHVAC_SupplyPathAssociationSurvivesDemandInletNodeRename) {
  Model model;
  AirLoopHVAC airLoop(model);
  auto impl = airLoop.getImpl<detail::AirLoopHVAC_Impl>();
  ASSERT_TRUE(impl);

  const auto supplyPath = impl->airLoopHVACSupplyPath();
  auto demandInletNode = airLoop.demandInletNode();
  ASSERT_TRUE(demandInletNode.setName("Renamed Demand Inlet Node"));

  // Path should remain associated to the same air loop through pointer-aware rename propagation.
  auto linkedLoop = supplyPath.airLoopHVAC();
  ASSERT_TRUE(linkedLoop);
  EXPECT_EQ(airLoop, linkedLoop.get());

  // Resolver should still find the same path, not create a replacement.
  const auto supplyPath2 = impl->airLoopHVACSupplyPath();
  EXPECT_EQ(supplyPath, supplyPath2);
}

TEST_F(EPModelFixture, AirLoopHVAC_ReturnPathAssociationSurvivesDemandOutletNodeRename) {
  Model model;
  AirLoopHVAC airLoop(model);
  auto impl = airLoop.getImpl<detail::AirLoopHVAC_Impl>();
  ASSERT_TRUE(impl);

  const auto returnPath = impl->airLoopHVACReturnPath();
  auto demandOutletNode = airLoop.demandOutletNode();
  ASSERT_TRUE(demandOutletNode.setName("Renamed Demand Outlet Node"));

  // Path should remain associated to the same air loop through pointer-aware rename propagation.
  auto linkedLoop = returnPath.airLoopHVAC();
  ASSERT_TRUE(linkedLoop);
  EXPECT_EQ(airLoop, linkedLoop.get());

  // Resolver should still find the same path, not create a replacement.
  const auto returnPath2 = impl->airLoopHVACReturnPath();
  EXPECT_EQ(returnPath, returnPath2);
}

TEST_F(EPModelFixture, AirLoopHVAC_ZoneSplitterAssociationSurvivesDemandInletNodeRename) {
  Model model;
  AirLoopHVAC airLoop(model);

  const auto zoneSplitter = airLoop.zoneSplitter();
  auto demandInletNode = airLoop.demandInletNode();
  ASSERT_TRUE(demandInletNode.setName("Renamed Demand Inlet Node For Zone Splitter"));

  auto linkedLoop = zoneSplitter.airLoopHVAC();
  ASSERT_TRUE(linkedLoop);
  EXPECT_EQ(airLoop, linkedLoop.get());

  const auto zoneSplitter2 = airLoop.zoneSplitter();
  EXPECT_EQ(zoneSplitter, zoneSplitter2);
}

TEST_F(EPModelFixture, AirLoopHVAC_ZoneMixerAssociationSurvivesDemandOutletNodeRename) {
  Model model;
  AirLoopHVAC airLoop(model);

  const auto zoneMixer = airLoop.zoneMixer();
  auto demandOutletNode = airLoop.demandOutletNode();
  ASSERT_TRUE(demandOutletNode.setName("Renamed Demand Outlet Node For Zone Mixer"));

  auto linkedLoop = zoneMixer.airLoopHVAC();
  ASSERT_TRUE(linkedLoop);
  EXPECT_EQ(airLoop, linkedLoop.get());

  const auto zoneMixer2 = airLoop.zoneMixer();
  EXPECT_EQ(zoneMixer, zoneMixer2);
}

TEST_F(EPModelFixture, AirLoopHVAC_DemandComponentsIncludesBranchNodeBetweenZoneSplitterAndZoneMixer) {
  Model model;
  AirLoopHVAC airLoop(model);

  auto demandComponents = airLoop.demandComponents();
  ASSERT_GE(demandComponents.size(), 5u);

  EXPECT_EQ(Node::iddObjectType(), demandComponents[0].iddObject().type());
  EXPECT_EQ(AirLoopHVACZoneSplitter::iddObjectType(), demandComponents[1].iddObject().type());
  EXPECT_EQ(Node::iddObjectType(), demandComponents[2].iddObject().type());
  EXPECT_EQ(AirLoopHVACZoneMixer::iddObjectType(), demandComponents[3].iddObject().type());
  EXPECT_EQ(Node::iddObjectType(), demandComponents[4].iddObject().type());

  // Ensure paths are not present in demand topology (OS-style loop topology focus).
  for (const auto& mo : demandComponents) {
    EXPECT_NE(AirLoopHVACSupplyPath::iddObjectType(), mo.iddObject().type());
    EXPECT_NE(AirLoopHVACReturnPath::iddObjectType(), mo.iddObject().type());
  }
}

TEST_F(EPModelFixture, AirLoopHVAC_DemandBranchNodeNameSharedBetweenZoneSplitterAndZoneMixer) {
  Model model;
  AirLoopHVAC airLoop(model);

  // Build demand topology first so the branch link is materialized.
  (void)airLoop.demandComponents();

  const auto zoneSplitter = airLoop.zoneSplitter();
  const auto zoneMixer = airLoop.zoneMixer();

  auto splitterBranchNode = zoneSplitter.lastOutletModelObject();
  ASSERT_TRUE(splitterBranchNode);
  ASSERT_TRUE(splitterBranchNode->optionalCast<Node>());

  auto mixerBranchNode = zoneMixer.lastInletModelObject();
  ASSERT_TRUE(mixerBranchNode);
  ASSERT_TRUE(mixerBranchNode->optionalCast<Node>());

  EXPECT_EQ(splitterBranchNode.get(), mixerBranchNode.get());
}

TEST_F(EPModelFixture, AirLoopHVAC_ThermalZones_UsesDemandTopology) {
  Model model;
  AirLoopHVAC airLoop(model);
  ThermalZone zone(model);

  auto branchObject = airLoop.zoneSplitter().lastOutletModelObject();
  ASSERT_TRUE(branchObject);
  auto branchNode = branchObject->optionalCast<Node>();
  ASSERT_TRUE(branchNode);
  ASSERT_TRUE(zone.addToNode(*branchNode));

  const auto thermalZones = airLoop.thermalZones();
  ASSERT_EQ(1u, thermalZones.size());
  EXPECT_EQ(zone, thermalZones.front());
}

TEST_F(EPModelFixture, AirTerminalSingleDuctConstantVolumeNoReheat_AddToNode_DemandBranchInsertion) {
  Model model;
  AirLoopHVAC airLoop(model);
  AirTerminalSingleDuctConstantVolumeNoReheat terminal(model);
  terminal.setName("ATU 1");

  auto branchObject = airLoop.zoneSplitter().lastOutletModelObject();
  ASSERT_TRUE(branchObject);
  auto branchNode = branchObject->optionalCast<Node>();
  ASSERT_TRUE(branchNode);
  EXPECT_EQ(0u, airLoop.zoneSplitter().branchIndexForOutletModelObject(branchNode->cast<ModelObject>()));
  EXPECT_EQ(0u, airLoop.zoneMixer().branchIndexForInletModelObject(branchNode->cast<ModelObject>()));

  EXPECT_TRUE(terminal.addToNode(*branchNode));

  auto inletObject = terminal.inletModelObject();
  ASSERT_TRUE(inletObject);
  auto inletNode = inletObject->optionalCast<Node>();
  ASSERT_TRUE(inletNode);
  EXPECT_NE(*inletNode, *branchNode);

  auto outletObject = terminal.outletModelObject();
  ASSERT_TRUE(outletObject);
  auto outletNode = outletObject->optionalCast<Node>();
  ASSERT_TRUE(outletNode);
  EXPECT_EQ(*branchNode, *outletNode);

  const auto demandComps = airLoop.demandComponents();
  ASSERT_EQ(7u, demandComps.size());
  EXPECT_EQ(openstudio::IddObjectType(openstudio::IddObjectType::Node), demandComps[0].iddObject().type());
  EXPECT_EQ(openstudio::IddObjectType(openstudio::IddObjectType::AirLoopHVAC_ZoneSplitter), demandComps[1].iddObject().type());
  EXPECT_EQ(openstudio::IddObjectType(openstudio::IddObjectType::Node), demandComps[2].iddObject().type());
  EXPECT_EQ(openstudio::IddObjectType(openstudio::IddObjectType::AirTerminal_SingleDuct_ConstantVolume_NoReheat), demandComps[3].iddObject().type());
  EXPECT_EQ(openstudio::IddObjectType(openstudio::IddObjectType::Node), demandComps[4].iddObject().type());
  EXPECT_EQ(openstudio::IddObjectType(openstudio::IddObjectType::AirLoopHVAC_ZoneMixer), demandComps[5].iddObject().type());
  EXPECT_EQ(openstudio::IddObjectType(openstudio::IddObjectType::Node), demandComps[6].iddObject().type());
}

TEST_F(EPModelFixture, AirTerminalSingleDuctConstantVolumeNoReheat_AddToNode_SynchronizesAirDistributionUnitOutletNode) {
  Model model;
  AirLoopHVAC airLoop(model);
  AirTerminalSingleDuctConstantVolumeNoReheat terminal(model);
  ZoneHVACAirDistributionUnit airDistributionUnit(model);
  auto airDistributionUnitImpl = airDistributionUnit.getImpl<detail::ZoneHVACAirDistributionUnit_Impl>();
  ASSERT_TRUE(airDistributionUnitImpl);
  ASSERT_TRUE(airDistributionUnitImpl->setAirTerminal(terminal.cast<ModelObject>()));

  auto branchObject = airLoop.zoneSplitter().lastOutletModelObject();
  ASSERT_TRUE(branchObject);
  auto branchNode = branchObject->optionalCast<Node>();
  ASSERT_TRUE(branchNode);

  ASSERT_TRUE(terminal.addToNode(*branchNode));

  auto airDistributionUnitOutlet = airDistributionUnit.outletNode();
  ASSERT_TRUE(airDistributionUnitOutlet);
  EXPECT_EQ(*branchNode, *airDistributionUnitOutlet);

  ASSERT_TRUE(branchNode->setName(branchNode->nameString() + " Renamed"));
  auto renamedAirDistributionUnitOutlet = airDistributionUnit.outletNode();
  ASSERT_TRUE(renamedAirDistributionUnitOutlet);
  EXPECT_EQ(*branchNode, *renamedAirDistributionUnitOutlet);
}

TEST_F(EPModelFixture, AirTerminalSingleDuctConstantVolumeNoReheat_AddToNode_BranchWithZoneButNoTerminal) {
  Model model;
  AirLoopHVAC airLoop(model);
  ThermalZone zone(model);
  AirTerminalSingleDuctConstantVolumeNoReheat terminal(model);
  terminal.setName("ATU Zone Branch");

  auto branchObject = airLoop.zoneSplitter().lastOutletModelObject();
  ASSERT_TRUE(branchObject);
  auto branchNode = branchObject->optionalCast<Node>();
  ASSERT_TRUE(branchNode);
  ASSERT_TRUE(zone.addToNode(*branchNode));

  auto zoneBranchObject = airLoop.zoneSplitter().lastOutletModelObject();
  ASSERT_TRUE(zoneBranchObject);
  auto zoneBranchNode = zoneBranchObject->optionalCast<Node>();
  ASSERT_TRUE(zoneBranchNode);

  const auto demandBefore = airLoop.demandComponents();
  const auto terminalCountBefore = std::count_if(demandBefore.begin(), demandBefore.end(), [](const ModelObject& mo) {
    return mo.iddObject().type() == openstudio::IddObjectType::AirTerminal_SingleDuct_ConstantVolume_NoReheat;
  });
  EXPECT_EQ(0, terminalCountBefore);

  ASSERT_TRUE(terminal.addToNode(*zoneBranchNode));

  auto terminalInletObject = terminal.inletModelObject();
  ASSERT_TRUE(terminalInletObject);
  auto terminalInletNode = terminalInletObject->optionalCast<Node>();
  ASSERT_TRUE(terminalInletNode);

  auto terminalOutletObject = terminal.outletModelObject();
  ASSERT_TRUE(terminalOutletObject);
  auto terminalOutletNode = terminalOutletObject->optionalCast<Node>();
  ASSERT_TRUE(terminalOutletNode);
  EXPECT_EQ(*zoneBranchNode, *terminalOutletNode);

  auto splitterOutletObject = airLoop.zoneSplitter().lastOutletModelObject();
  ASSERT_TRUE(splitterOutletObject);
  auto splitterOutletNode = splitterOutletObject->optionalCast<Node>();
  ASSERT_TRUE(splitterOutletNode);
  EXPECT_EQ(*terminalInletNode, *splitterOutletNode);

  auto mixerInletObject = airLoop.zoneMixer().lastInletModelObject();
  ASSERT_TRUE(mixerInletObject);
  auto mixerInletNode = mixerInletObject->optionalCast<Node>();
  ASSERT_TRUE(mixerInletNode);
  EXPECT_NE(*zoneBranchNode, *mixerInletNode);
  EXPECT_NE(*splitterOutletNode, *mixerInletNode);

  const auto demandAfter = airLoop.demandComponents();
  // Inserting the terminal adds both its object and the terminal-owned inlet
  // node ahead of the existing zone inlet.
  EXPECT_EQ(demandBefore.size() + 2u, demandAfter.size());
  const auto terminalCountAfter = std::count_if(demandAfter.begin(), demandAfter.end(), [](const ModelObject& mo) {
    return mo.iddObject().type() == openstudio::IddObjectType::AirTerminal_SingleDuct_ConstantVolume_NoReheat;
  });
  EXPECT_EQ(1, terminalCountAfter);
}
TEST_F(EPModelFixture, AirLoopHVAC_DefaultConstructorTopology) {
  Model model;
  AirLoopHVAC airLoop(model);

  auto inlet = airLoop.supplyInletNode();
  EXPECT_FALSE(inlet.nameString().empty());

  auto outlets = airLoop.supplyOutletNodes();
  ASSERT_EQ(1u, outlets.size());
  EXPECT_FALSE(outlets[0].nameString().empty());
  EXPECT_NE(inlet.nameString(), outlets[0].nameString());
}

TEST_F(EPModelFixture, AirLoopHVAC_AddToNodeUpdatesSupplyComponents) {
  Model model;
  AirLoopHVAC airLoop(model);
  FanConstantVolume fan(model);
  fan.setName("Fan 1");

  auto inletNode = airLoop.supplyInletNode();
  EXPECT_TRUE(fan.addToNode(inletNode));

  auto components = airLoop.supplyComponents(openstudio::IddObjectType::Catchall);
  ASSERT_EQ(3u, components.size());
  EXPECT_EQ(openstudio::IddObjectType(openstudio::IddObjectType::Node), components[0].iddObject().type());
  EXPECT_EQ(fan, components[1]);
  EXPECT_EQ(openstudio::IddObjectType(openstudio::IddObjectType::Node), components[2].iddObject().type());
}

TEST_F(EPModelFixture, AirLoopHVAC_SupplyComponentsTypeFilter) {
  Model model;
  AirLoopHVAC airLoop(model);
  FanConstantVolume fan(model);
  fan.setName("Fan 1");

  auto inletNode = airLoop.supplyInletNode();
  ASSERT_TRUE(fan.addToNode(inletNode));

  auto fans = airLoop.supplyComponents(openstudio::IddObjectType::Fan_ConstantVolume);
  ASSERT_EQ(1u, fans.size());
  EXPECT_EQ(fan, fans[0]);
}

TEST_F(EPModelFixture, Node_AdjacentComponentResolution) {
  Model model;
  AirLoopHVAC airLoop(model);
  FanConstantVolume fan(model);
  fan.setName("Fan 1");

  auto inletNode = airLoop.supplyInletNode();
  ASSERT_TRUE(fan.addToNode(inletNode));

  auto outletNode = airLoop.supplyOutletNodes().front();

  auto inletDownstream = inletNode.outletModelObject();
  ASSERT_TRUE(inletDownstream);
  EXPECT_EQ(fan, *inletDownstream);
  EXPECT_FALSE(inletNode.inletModelObject());

  auto outletUpstream = outletNode.inletModelObject();
  ASSERT_TRUE(outletUpstream);
  EXPECT_EQ(fan, *outletUpstream);
  EXPECT_FALSE(outletNode.outletModelObject());
}
TEST_F(EPModelFixture, API_AirLoopHVAC_DefaultConstructor) {
  Model model;
  AirLoopHVAC airLoop(model);
  EXPECT_EQ(AirLoopHVAC::iddObjectType(), airLoop.iddObject().type());
  EXPECT_FALSE(airLoop.nameString().empty());
}

TEST_F(EPModelFixture, API_AirLoopHVAC_ModelLookupByTypeAndName) {
  Model model;
  AirLoopHVAC airLoop(model);

  auto object = model.getObjectByTypeAndName(AirLoopHVAC::iddObjectType(), airLoop.nameString());
  ASSERT_TRUE(object);
  EXPECT_EQ(airLoop.cast<ModelObject>(), object->cast<ModelObject>());
}

TEST_F(EPModelFixture, AirLoopHVAC_AddBranchForHVACComponent_MutatesDemandTopology) {
  Model model;
  AirLoopHVAC airLoop(model);
  AirTerminalSingleDuctConstantVolumeNoReheat terminal(model);

  const auto before = airLoop.demandComponents();
  ASSERT_EQ(5u, before.size());

  EXPECT_TRUE(airLoop.addBranchForHVACComponent(terminal));

  const auto after = airLoop.demandComponents();
  EXPECT_GT(after.size(), before.size());
  auto terminals = airLoop.demandComponents(openstudio::IddObjectType::AirTerminal_SingleDuct_ConstantVolume_NoReheat);
  ASSERT_EQ(1u, terminals.size());
  EXPECT_EQ(terminal, terminals.front());
}

TEST_F(EPModelFixture, AirLoopHVAC_TerminalOnlySingleDuctBranch_AttachesZoneWithoutReplacingBranch) {
  Model model;
  AirLoopHVAC airLoop(model);
  AirTerminalSingleDuctConstantVolumeNoReheat terminal(model);
  ThermalZone zone(model);

  ASSERT_TRUE(airLoop.addBranchForHVACComponent(terminal));
  const auto originalSplitterOutlet = airLoop.zoneSplitter().outletModelObject(0u);
  const auto originalMixerInlet = airLoop.zoneMixer().inletModelObject(0u);
  ASSERT_TRUE(originalSplitterOutlet);
  ASSERT_TRUE(originalMixerInlet);
  ASSERT_TRUE(terminal.inletModelObject());
  ASSERT_TRUE(terminal.outletModelObject());
  EXPECT_EQ(*originalSplitterOutlet, *terminal.inletModelObject());
  EXPECT_EQ(*originalMixerInlet, *terminal.outletModelObject());

  ASSERT_TRUE(airLoop.addBranchForZone(zone));

  EXPECT_EQ(1u, airLoop.zoneSplitter().outletModelObjects().size());
  EXPECT_EQ(*originalSplitterOutlet, *airLoop.zoneSplitter().outletModelObject(0u));
  ASSERT_TRUE(terminal.outletModelObject());
  EXPECT_EQ(*originalMixerInlet, *terminal.outletModelObject());
  ASSERT_EQ(1u, zone.equipment().size());
  EXPECT_EQ(terminal.cast<ModelObject>(), zone.equipment().front());
  auto connections = zone.getImpl<detail::ThermalZone_Impl>()->zoneHVACEquipmentConnections();
  ASSERT_TRUE(connections);
  ASSERT_EQ(1u, connections->zoneAirInletNodes().size());
  EXPECT_EQ(originalMixerInlet->handle(), connections->zoneAirInletNodes().front().handle());
  ASSERT_EQ(1u, airLoop.thermalZones().size());
  EXPECT_EQ(zone, airLoop.thermalZones().front());
  expectDemandBranchParity(airLoop);
}

TEST_F(EPModelFixture, AirLoopHVAC_TerminalFirstZoneAttachment_AddsPIUAndInductionSecondaryAirTopology) {
  {
    Model model;
    AirLoopHVAC airLoop(model);
    ThermalZone zone(model);
    auto availability = airLoop.availabilitySchedule();
    FanConstantVolume fan(model);
    CoilHeatingElectric reheatCoil(model);
    AirTerminalSingleDuctParallelPIUReheat terminal(model, availability, fan, reheatCoil);

    ASSERT_TRUE(airLoop.addBranchForHVACComponent(terminal));
    EXPECT_FALSE(terminal.secondaryAirInletNode());
    ASSERT_TRUE(airLoop.addBranchForZone(zone));

    auto secondaryNode = terminal.secondaryAirInletNode();
    ASSERT_TRUE(secondaryNode);
    auto connections = zone.getImpl<detail::ThermalZone_Impl>()->zoneHVACEquipmentConnections();
    ASSERT_TRUE(connections);
    const auto exhaustNodes = connections->zoneAirExhaustNodes();
    EXPECT_NE(exhaustNodes.end(), std::ranges::find(exhaustNodes, *secondaryNode));
    ASSERT_EQ(1u, zone.equipment().size());
    EXPECT_EQ(terminal.cast<ModelObject>(), zone.equipment().front());
  }

  {
    Model model;
    AirLoopHVAC airLoop(model);
    ThermalZone zone(model);
    FanConstantVolume fan(model);
    CoilHeatingElectric reheatCoil(model);
    AirTerminalSingleDuctSeriesPIUReheat terminal(model, fan, reheatCoil);

    ASSERT_TRUE(airLoop.addBranchForHVACComponent(terminal));
    EXPECT_FALSE(terminal.secondaryAirInletNode());
    ASSERT_TRUE(airLoop.addBranchForZone(zone));

    auto secondaryNode = terminal.secondaryAirInletNode();
    ASSERT_TRUE(secondaryNode);
    auto connections = zone.getImpl<detail::ThermalZone_Impl>()->zoneHVACEquipmentConnections();
    ASSERT_TRUE(connections);
    const auto exhaustNodes = connections->zoneAirExhaustNodes();
    EXPECT_NE(exhaustNodes.end(), std::ranges::find(exhaustNodes, *secondaryNode));
    ASSERT_EQ(1u, zone.equipment().size());
    EXPECT_EQ(terminal.cast<ModelObject>(), zone.equipment().front());
  }

  {
    Model model;
    AirLoopHVAC airLoop(model);
    ThermalZone zone(model);
    CoilHeatingWater heatingCoil(model);
    AirTerminalSingleDuctConstantVolumeFourPipeInduction terminal(model, heatingCoil);

    ASSERT_TRUE(airLoop.addBranchForHVACComponent(terminal));
    EXPECT_FALSE(terminal.inducedAirInletNode());
    ASSERT_TRUE(airLoop.addBranchForZone(zone));

    auto inducedNode = terminal.inducedAirInletNode();
    ASSERT_TRUE(inducedNode);
    auto connections = zone.getImpl<detail::ThermalZone_Impl>()->zoneHVACEquipmentConnections();
    ASSERT_TRUE(connections);
    const auto exhaustNodes = connections->zoneAirExhaustNodes();
    EXPECT_NE(exhaustNodes.end(), std::ranges::find(exhaustNodes, *inducedNode));
    ASSERT_EQ(1u, zone.equipment().size());
    EXPECT_EQ(terminal.cast<ModelObject>(), zone.equipment().front());
  }
}

TEST_F(EPModelFixture, AirLoopHVAC_TerminalFirstZoneAttachmentFailure_RestoresExactPIUExhaustEquipmentAndStaleADUThenRetries) {
  Model model;
  AirLoopHVAC airLoop(model);
  ThermalZone zone(model);
  auto availability = airLoop.availabilitySchedule();
  FanConstantVolume fan(model);
  CoilHeatingElectric reheatCoil(model);
  AirTerminalSingleDuctParallelPIUReheat terminal(model, availability, fan, reheatCoil);
  ASSERT_TRUE(airLoop.addBranchForHVACComponent(terminal));
  ASSERT_TRUE(terminal.outletModelObject());
  auto terminalOutlet = terminal.outletModelObject()->cast<Node>();

  auto connections = zone.getImpl<detail::ThermalZone_Impl>()->getZoneHVACEquipmentConnections();
  auto connectionsImpl = connections.getImpl<detail::ZoneHVACEquipmentConnections_Impl>();
  ASSERT_TRUE(connectionsImpl);
  Node existingExhaustNode(model);
  ASSERT_TRUE(connectionsImpl->addZoneAirExhaustNode(existingExhaustNode));

  ZoneHVACAirDistributionUnit adu(model);
  auto aduImpl = adu.getImpl<detail::ZoneHVACAirDistributionUnit_Impl>();
  ASSERT_TRUE(aduImpl);
  ASSERT_TRUE(aduImpl->setAirTerminal(terminal.cast<ModelObject>()));
  Node staleADUOutlet(model);
  ASSERT_TRUE(aduImpl->setOutletNode(staleADUOutlet));

  const auto originalSplitterOutlet = airLoop.zoneSplitter().outletModelObject(0u);
  const auto originalMixerInlet = airLoop.zoneMixer().inletModelObject(0u);
  const auto originalNodeHandles = nodeHandles(model);
  const auto originalExhaustNodes = connections.zoneAirExhaustNodes();
  const auto originalExhaustTarget = connections.getTarget(openstudio::ZoneHVAC_EquipmentConnectionsFields::ZoneAirExhaustNodeorNodeListName);
  ASSERT_TRUE(originalSplitterOutlet);
  ASSERT_TRUE(originalMixerInlet);
  ASSERT_TRUE(originalExhaustTarget);

  {
    test::ScopedTestFailure failure(model, detail::TestFailurePoint::AirLoopAfterTerminalFirstZoneAttachmentPrepared);
    EXPECT_FALSE(airLoop.addBranchForZone(zone));
  }

  EXPECT_EQ(*originalSplitterOutlet, *airLoop.zoneSplitter().outletModelObject(0u));
  EXPECT_EQ(*originalMixerInlet, *airLoop.zoneMixer().inletModelObject(0u));
  EXPECT_EQ(originalNodeHandles, nodeHandles(model));
  EXPECT_FALSE(terminal.secondaryAirInletNode());
  EXPECT_TRUE(zone.equipment().empty());
  EXPECT_EQ(originalExhaustNodes, connections.zoneAirExhaustNodes());
  ASSERT_TRUE(connections.getTarget(openstudio::ZoneHVAC_EquipmentConnectionsFields::ZoneAirExhaustNodeorNodeListName));
  EXPECT_EQ(originalExhaustTarget->handle(),
            connections.getTarget(openstudio::ZoneHVAC_EquipmentConnectionsFields::ZoneAirExhaustNodeorNodeListName)->handle());
  ASSERT_TRUE(adu.outletNode());
  EXPECT_EQ(staleADUOutlet, *adu.outletNode());
  EXPECT_TRUE(airLoop.thermalZones().empty());

  ASSERT_TRUE(airLoop.addBranchForZone(zone));
  auto secondaryNode = terminal.secondaryAirInletNode();
  ASSERT_TRUE(secondaryNode);
  const auto exhaustNodes = connections.zoneAirExhaustNodes();
  EXPECT_NE(exhaustNodes.end(), std::ranges::find(exhaustNodes, *secondaryNode));
  ASSERT_EQ(1u, zone.equipment().size());
  EXPECT_EQ(terminal.cast<ModelObject>(), zone.equipment().front());
  ASSERT_TRUE(adu.outletNode());
  EXPECT_EQ(terminalOutlet, *adu.outletNode());
}

TEST_F(EPModelFixture, AirLoopHVAC_TerminalFirstZoneAttachmentFailure_RestoresUnresolvedExhaustAndADUBackingTextThenRetries) {
  Model model;
  AirLoopHVAC airLoop(model);
  ThermalZone zone(model);
  auto availability = airLoop.availabilitySchedule();
  FanConstantVolume fan(model);
  CoilHeatingElectric reheatCoil(model);
  AirTerminalSingleDuctParallelPIUReheat terminal(model, availability, fan, reheatCoil);
  ASSERT_TRUE(airLoop.addBranchForHVACComponent(terminal));
  ASSERT_TRUE(terminal.outletModelObject());
  const auto terminalOutlet = terminal.outletModelObject()->cast<Node>();

  auto connections = zone.getImpl<detail::ThermalZone_Impl>()->getZoneHVACEquipmentConnections();
  auto connectionsImpl = connections.getImpl<detail::ZoneHVACEquipmentConnections_Impl>();
  ASSERT_TRUE(connectionsImpl);
  constexpr unsigned exhaustField = openstudio::ZoneHVAC_EquipmentConnectionsFields::ZoneAirExhaustNodeorNodeListName;
  const std::string unresolvedExhaust = "Unresolved Existing Zone Exhaust";
  ASSERT_TRUE(connectionsImpl->openstudio::detail::IdfObject_Impl::setString(exhaustField, unresolvedExhaust, false));
  EXPECT_FALSE(connections.getField(exhaustField, false));
  EXPECT_FALSE(model.getConcreteModelObjectByName<Node>(unresolvedExhaust));

  ZoneHVACAirDistributionUnit adu(model);
  auto aduImpl = adu.getImpl<detail::ZoneHVACAirDistributionUnit_Impl>();
  ASSERT_TRUE(aduImpl);
  ASSERT_TRUE(aduImpl->setAirTerminal(terminal.cast<ModelObject>()));
  constexpr unsigned aduOutletField = openstudio::ZoneHVAC_AirDistributionUnitFields::AirDistributionUnitOutletNodeName;
  const std::string unresolvedADUOutlet = "Unresolved Existing ADU Outlet";
  ASSERT_TRUE(aduImpl->openstudio::detail::IdfObject_Impl::setString(aduOutletField, unresolvedADUOutlet, false));
  EXPECT_FALSE(adu.getField(aduOutletField, false));
  EXPECT_FALSE(model.getConcreteModelObjectByName<Node>(unresolvedADUOutlet));
  const auto baselineHandles = workspaceHandles(model);

  {
    test::ScopedTestFailure failure(model, detail::TestFailurePoint::AirLoopAfterTerminalFirstZoneAttachmentPrepared);
    EXPECT_FALSE(airLoop.addBranchForZone(zone));
  }

  EXPECT_EQ(baselineHandles, workspaceHandles(model));
  EXPECT_FALSE(connections.getField(exhaustField, false));
  const auto restoredExhaust = connectionsImpl->openstudio::detail::IdfObject_Impl::getString(exhaustField, false, true);
  ASSERT_TRUE(restoredExhaust);
  EXPECT_EQ(unresolvedExhaust, *restoredExhaust);
  EXPECT_FALSE(adu.getField(aduOutletField, false));
  const auto restoredADUOutlet = aduImpl->openstudio::detail::IdfObject_Impl::getString(aduOutletField, false, true);
  ASSERT_TRUE(restoredADUOutlet);
  EXPECT_EQ(unresolvedADUOutlet, *restoredADUOutlet);
  EXPECT_FALSE(model.getConcreteModelObjectByName<Node>(unresolvedExhaust));
  EXPECT_FALSE(model.getConcreteModelObjectByName<Node>(unresolvedADUOutlet));
  EXPECT_FALSE(terminal.secondaryAirInletNode());
  EXPECT_TRUE(zone.equipment().empty());
  EXPECT_TRUE(airLoop.thermalZones().empty());

  ASSERT_TRUE(airLoop.addBranchForZone(zone));
  ASSERT_TRUE(terminal.secondaryAirInletNode());
  ASSERT_TRUE(connections.getField(exhaustField, false));
  ASSERT_TRUE(adu.outletNode());
  EXPECT_EQ(terminalOutlet, *adu.outletNode());
}

TEST_F(EPModelFixture, AirLoopHVAC_RemoveClaimedCompoundTerminalBranch_DeletesOwnedChildrenAndPlantTopology) {
  Model model;
  AirLoopHVAC airLoop(model);
  PlantLoop plantLoop(model);
  ThermalZone zone(model);
  FanSystemModel fan(model);
  CoilHeatingWater heatingCoil(model);
  AirTerminalSingleDuctVAVReheatVariableSpeedFan terminal(model);
  ASSERT_TRUE(terminal.setFan(fan));
  ASSERT_TRUE(terminal.setHeatingCoil(heatingCoil));

  const auto terminalHandle = terminal.handle();
  const auto fanHandle = fan.handle();
  const auto heatingCoilHandle = heatingCoil.handle();
  ASSERT_TRUE(airLoop.addBranchForHVACComponent(terminal));
  ASSERT_TRUE(plantLoop.addDemandBranchForComponent(heatingCoil));
  ASSERT_TRUE(airLoop.addBranchForZone(zone));

  ASSERT_TRUE(airLoop.removeBranchForZone(zone));
  EXPECT_FALSE(model.getObject(terminalHandle));
  EXPECT_FALSE(model.getObject(fanHandle));
  EXPECT_FALSE(model.getObject(heatingCoilHandle));
  EXPECT_TRUE(zone.equipment().empty());
  EXPECT_TRUE(plantLoop.demandComponents(CoilHeatingWater::iddObjectType()).empty());
  EXPECT_TRUE(airLoop.thermalZones().empty());
  expectDemandBranchParity(airLoop);
}

TEST_F(EPModelFixture, AirLoopHVAC_TerminalOnlySingleDuctZoneAttachmentFailure_RestoresExactBranch) {
  Model model;
  AirLoopHVAC airLoop(model);
  AirTerminalSingleDuctConstantVolumeNoReheat terminal(model);
  ThermalZone zone(model);

  ASSERT_TRUE(airLoop.addBranchForHVACComponent(terminal));
  const auto originalSplitterOutlet = airLoop.zoneSplitter().outletModelObject(0u);
  const auto originalMixerInlet = airLoop.zoneMixer().inletModelObject(0u);
  ASSERT_TRUE(originalSplitterOutlet);
  ASSERT_TRUE(originalMixerInlet);
  const auto originalTerminalInlet = terminal.inletModelObject();
  const auto originalTerminalOutlet = terminal.outletModelObject();
  ASSERT_TRUE(originalTerminalInlet);
  ASSERT_TRUE(originalTerminalOutlet);

  {
    test::ScopedTestFailure failure(model, detail::TestFailurePoint::AirLoopAfterZonePrepared);
    EXPECT_FALSE(airLoop.addBranchForZone(zone));
  }

  EXPECT_EQ(*originalSplitterOutlet, *airLoop.zoneSplitter().outletModelObject(0u));
  EXPECT_EQ(*originalMixerInlet, *airLoop.zoneMixer().inletModelObject(0u));
  ASSERT_TRUE(terminal.inletModelObject());
  ASSERT_TRUE(terminal.outletModelObject());
  EXPECT_EQ(originalTerminalInlet->handle(), terminal.inletModelObject()->handle());
  EXPECT_EQ(originalTerminalOutlet->handle(), terminal.outletModelObject()->handle());
  EXPECT_FALSE(zone.getImpl<detail::ThermalZone_Impl>()->zoneHVACEquipmentConnections());
  EXPECT_TRUE(zone.equipment().empty());
  EXPECT_TRUE(airLoop.thermalZones().empty());
  expectDemandBranchParity(airLoop);
}

TEST_F(EPModelFixture, AirLoopHVAC_TerminalOnlyBranchAfterOccupiedZone_AttachesSecondZoneInPlace) {
  Model model;
  AirLoopHVAC airLoop(model);
  ThermalZone zone1(model);
  ThermalZone zone2(model);
  AirTerminalSingleDuctConstantVolumeNoReheat terminal1(model);
  AirTerminalSingleDuctConstantVolumeNoReheat terminal2(model);

  ASSERT_TRUE(airLoop.addBranchForZone(zone1, terminal1));
  ASSERT_TRUE(airLoop.addBranchForHVACComponent(terminal2));
  ASSERT_EQ(2u, airLoop.zoneSplitter().outletModelObjects().size());
  const auto secondSplitterOutlet = airLoop.zoneSplitter().outletModelObject(1u);
  const auto secondMixerInlet = airLoop.zoneMixer().inletModelObject(1u);
  ASSERT_TRUE(secondSplitterOutlet);
  ASSERT_TRUE(secondMixerInlet);

  ASSERT_TRUE(airLoop.addBranchForZone(zone2));

  EXPECT_EQ(2u, airLoop.zoneSplitter().outletModelObjects().size());
  EXPECT_EQ(*secondSplitterOutlet, *airLoop.zoneSplitter().outletModelObject(1u));
  ASSERT_EQ(1u, zone2.equipment().size());
  EXPECT_EQ(terminal2.cast<ModelObject>(), zone2.equipment().front());
  ASSERT_TRUE(terminal2.outletModelObject());
  EXPECT_EQ(secondMixerInlet->handle(), terminal2.outletModelObject()->handle());
  EXPECT_EQ(2u, airLoop.thermalZones().size());
  expectDemandBranchParity(airLoop);
}

TEST_F(EPModelFixture, AirLoopHVAC_AddZoneWithoutTerminal_ClonesLastChildlessSingleDuctTerminal) {
  Model model;
  AirLoopHVAC airLoop(model);
  ThermalZone zone1(model);
  ThermalZone zone2(model);
  AirTerminalSingleDuctConstantVolumeNoReheat terminal(model);
  ASSERT_TRUE(terminal.setMaximumAirFlowRate(1.234));

  ASSERT_TRUE(airLoop.addBranchForZone(zone1, terminal));
  ASSERT_TRUE(airLoop.addBranchForZone(zone2));

  const auto terminals = model.getConcreteModelObjects<AirTerminalSingleDuctConstantVolumeNoReheat>();
  ASSERT_EQ(2u, terminals.size());
  const auto clonedTerminalIt = std::ranges::find_if(terminals, [&terminal](const auto& candidate) { return candidate != terminal; });
  ASSERT_NE(terminals.end(), clonedTerminalIt);
  const auto& clonedTerminal = *clonedTerminalIt;
  EXPECT_NE(terminal.handle(), clonedTerminal.handle());
  ASSERT_TRUE(clonedTerminal.maximumAirFlowRate());
  EXPECT_DOUBLE_EQ(1.234, *clonedTerminal.maximumAirFlowRate());
  EXPECT_EQ(terminal.availabilitySchedule(), clonedTerminal.availabilitySchedule());
  ASSERT_EQ(1u, zone1.equipment().size());
  ASSERT_EQ(1u, zone2.equipment().size());
  EXPECT_EQ(terminal.cast<ModelObject>(), zone1.equipment().front());
  EXPECT_EQ(clonedTerminal.cast<ModelObject>(), zone2.equipment().front());
  EXPECT_EQ(2u, airLoop.zoneSplitter().outletModelObjects().size());
  expectDemandBranchParity(airLoop);
}

TEST_F(EPModelFixture, AirLoopHVAC_CompoundCloneLast_WaterReheatOwnsDistinctCoilAndPlantBranch) {
  Model model;
  AirLoopHVAC airLoop(model);
  PlantLoop plantLoop(model);
  ThermalZone zone1(model);
  ThermalZone zone2(model);
  auto availability = model.alwaysOnDiscreteSchedule();
  CoilHeatingWater sourceCoil(model);
  AirTerminalSingleDuctConstantVolumeReheat sourceTerminal(model, availability, sourceCoil);
  ASSERT_TRUE(sourceTerminal.setMaximumAirFlowRate(1.234));

  ASSERT_TRUE(airLoop.addBranchForZone(zone1, sourceTerminal));
  ASSERT_TRUE(plantLoop.addDemandBranchForComponent(sourceCoil));
  ASSERT_TRUE(airLoop.addBranchForZone(zone2));

  ASSERT_EQ(1u, zone2.equipment().size());
  auto clone = zone2.equipment().front().optionalCast<AirTerminalSingleDuctConstantVolumeReheat>();
  ASSERT_TRUE(clone);
  auto cloneCoil = clone->reheatCoil().optionalCast<CoilHeatingWater>();
  ASSERT_TRUE(cloneCoil);
  EXPECT_NE(sourceTerminal.handle(), clone->handle());
  EXPECT_NE(sourceCoil.handle(), cloneCoil->handle());
  EXPECT_EQ(sourceTerminal.availabilitySchedule().handle(), clone->availabilitySchedule().handle());
  ASSERT_TRUE(clone->maximumAirFlowRate());
  EXPECT_DOUBLE_EQ(1.234, *clone->maximumAirFlowRate());
  ASSERT_TRUE(sourceCoil.plantLoop());
  ASSERT_TRUE(cloneCoil->plantLoop());
  EXPECT_EQ(plantLoop.handle(), sourceCoil.plantLoop()->handle());
  EXPECT_EQ(plantLoop.handle(), cloneCoil->plantLoop()->handle());
  EXPECT_EQ(2u, plantLoop.demandComponents(CoilHeatingWater::iddObjectType()).size());

  const auto cloneHandle = clone->handle();
  const auto cloneCoilHandle = cloneCoil->handle();
  ASSERT_TRUE(airLoop.removeBranchForZone(zone2));
  EXPECT_FALSE(model.getObject(cloneHandle));
  EXPECT_FALSE(model.getObject(cloneCoilHandle));
  EXPECT_TRUE(model.getObject(sourceTerminal.handle()));
  EXPECT_TRUE(model.getObject(sourceCoil.handle()));
  EXPECT_EQ(1u, plantLoop.demandComponents(CoilHeatingWater::iddObjectType()).size());
  ASSERT_EQ(1u, zone1.equipment().size());
  EXPECT_EQ(sourceTerminal.handle(), zone1.equipment().front().handle());

  ASSERT_TRUE(airLoop.removeBranchForZone(zone1));
  EXPECT_TRUE(plantLoop.demandComponents(CoilHeatingWater::iddObjectType()).empty());
}

TEST_F(EPModelFixture, AirLoopHVAC_CompoundCloneLast_PIUProjectsDistinctSecondaryTopologyAndRemovesIndependently) {
  Model model;
  AirLoopHVAC airLoop(model);
  PlantLoop plantLoop(model);
  ThermalZone zone1(model);
  ThermalZone zone2(model);
  auto availability = model.alwaysOnDiscreteSchedule();
  FanConstantVolume sourceFan(model, availability);
  CoilHeatingWater sourceCoil(model);
  AirTerminalSingleDuctParallelPIUReheat sourceTerminal(model, availability, sourceFan, sourceCoil);

  ASSERT_TRUE(airLoop.addBranchForZone(zone1, sourceTerminal));
  ASSERT_TRUE(plantLoop.addDemandBranchForComponent(sourceCoil));
  const auto originalHandles = workspaceHandles(model);
  const auto originalSplitter = objectHandles(airLoop.zoneSplitter().outletModelObjects());
  const auto originalMixer = objectHandles(airLoop.zoneMixer().inletModelObjects());
  const auto originalPlant = objectHandles(plantLoop.demandComponents());
  {
    test::ScopedTestFailure failure(model, detail::TestFailurePoint::AirLoopAfterTerminalFirstZoneAttachmentPrepared);
    EXPECT_FALSE(airLoop.addBranchForZone(zone2));
  }
  EXPECT_EQ(originalHandles, workspaceHandles(model));
  EXPECT_EQ(originalSplitter, objectHandles(airLoop.zoneSplitter().outletModelObjects()));
  EXPECT_EQ(originalMixer, objectHandles(airLoop.zoneMixer().inletModelObjects()));
  EXPECT_EQ(originalPlant, objectHandles(plantLoop.demandComponents()));
  EXPECT_FALSE(zone2.getImpl<detail::ThermalZone_Impl>()->zoneHVACEquipmentConnections());
  EXPECT_TRUE(zone2.equipment().empty());
  ASSERT_TRUE(airLoop.addBranchForZone(zone2));
  ASSERT_EQ(1u, zone2.equipment().size());
  auto clone = zone2.equipment().front().optionalCast<AirTerminalSingleDuctParallelPIUReheat>();
  ASSERT_TRUE(clone);
  auto cloneCoil = clone->reheatCoil().optionalCast<CoilHeatingWater>();
  ASSERT_TRUE(cloneCoil);
  EXPECT_NE(sourceTerminal.handle(), clone->handle());
  EXPECT_NE(sourceFan.handle(), clone->fan().handle());
  EXPECT_NE(sourceCoil.handle(), cloneCoil->handle());
  auto sourceContainedMixer =
    sourceTerminal.getModelObjectTarget<AirLoopHVACZoneMixer>(openstudio::AirTerminal_SingleDuct_ParallelPIU_ReheatFields::ZoneMixerName);
  auto cloneContainedMixer =
    clone->getModelObjectTarget<AirLoopHVACZoneMixer>(openstudio::AirTerminal_SingleDuct_ParallelPIU_ReheatFields::ZoneMixerName);
  ASSERT_TRUE(sourceContainedMixer);
  ASSERT_TRUE(cloneContainedMixer);
  EXPECT_NE(sourceContainedMixer->handle(), cloneContainedMixer->handle());
  ASSERT_TRUE(sourceTerminal.secondaryAirInletNode());
  ASSERT_TRUE(clone->secondaryAirInletNode());
  EXPECT_NE(sourceTerminal.secondaryAirInletNode()->handle(), clone->secondaryAirInletNode()->handle());
  auto zone1Connections = zone1.getImpl<detail::ThermalZone_Impl>()->zoneHVACEquipmentConnections();
  auto zone2Connections = zone2.getImpl<detail::ThermalZone_Impl>()->zoneHVACEquipmentConnections();
  ASSERT_TRUE(zone1Connections);
  ASSERT_TRUE(zone2Connections);
  const auto zone1Exhaust = zone1Connections->zoneAirExhaustNodes();
  const auto zone2Exhaust = zone2Connections->zoneAirExhaustNodes();
  EXPECT_NE(zone1Exhaust.end(), std::ranges::find(zone1Exhaust, *sourceTerminal.secondaryAirInletNode()));
  EXPECT_NE(zone2Exhaust.end(), std::ranges::find(zone2Exhaust, *clone->secondaryAirInletNode()));
  EXPECT_EQ(2u, plantLoop.demandComponents(CoilHeatingWater::iddObjectType()).size());

  const auto cloneHandle = clone->handle();
  const auto cloneFanHandle = clone->fan().handle();
  const auto cloneCoilHandle = cloneCoil->handle();
  const auto cloneSecondaryHandle = clone->secondaryAirInletNode()->handle();
  const auto neighborSplitterOutlet = airLoop.zoneSplitter().outletModelObject(1u);
  const auto neighborMixerInlet = airLoop.zoneMixer().inletModelObject(1u);
  ASSERT_TRUE(neighborSplitterOutlet);
  ASSERT_TRUE(neighborMixerInlet);
  ASSERT_TRUE(airLoop.removeBranchForZone(zone1));
  EXPECT_TRUE(model.getObject(cloneHandle));
  EXPECT_TRUE(model.getObject(cloneFanHandle));
  EXPECT_TRUE(model.getObject(cloneCoilHandle));
  EXPECT_TRUE(model.getObject(cloneSecondaryHandle));
  EXPECT_EQ(neighborSplitterOutlet->handle(), airLoop.zoneSplitter().outletModelObject(0u)->handle());
  EXPECT_EQ(neighborMixerInlet->handle(), airLoop.zoneMixer().inletModelObject(0u)->handle());
  EXPECT_EQ(1u, plantLoop.demandComponents(CoilHeatingWater::iddObjectType()).size());
  ASSERT_EQ(1u, zone2.equipment().size());
  EXPECT_EQ(cloneHandle, zone2.equipment().front().handle());
  ASSERT_TRUE(airLoop.removeBranchForZone(zone2));
  EXPECT_TRUE(plantLoop.demandComponents(CoilHeatingWater::iddObjectType()).empty());

  Model seriesModel;
  AirLoopHVAC seriesAirLoop(seriesModel);
  ThermalZone seriesZone1(seriesModel);
  ThermalZone seriesZone2(seriesModel);
  auto seriesAvailability = seriesModel.alwaysOnDiscreteSchedule();
  FanConstantVolume seriesFan(seriesModel, seriesAvailability);
  CoilHeatingElectric seriesCoil(seriesModel);
  AirTerminalSingleDuctSeriesPIUReheat seriesSource(seriesModel, seriesFan, seriesCoil);
  ASSERT_TRUE(seriesSource.setAvailabilitySchedule(seriesAvailability));
  ASSERT_TRUE(seriesAirLoop.addBranchForZone(seriesZone1, seriesSource));
  ASSERT_TRUE(seriesAirLoop.addBranchForZone(seriesZone2));
  ASSERT_EQ(1u, seriesZone2.equipment().size());
  auto seriesClone = seriesZone2.equipment().front().optionalCast<AirTerminalSingleDuctSeriesPIUReheat>();
  ASSERT_TRUE(seriesClone);
  EXPECT_NE(seriesSource.handle(), seriesClone->handle());
  EXPECT_NE(seriesSource.fan().handle(), seriesClone->fan().handle());
  EXPECT_NE(seriesSource.reheatCoil().handle(), seriesClone->reheatCoil().handle());
  auto seriesSourceContainedMixer =
    seriesSource.getModelObjectTarget<AirLoopHVACZoneMixer>(openstudio::AirTerminal_SingleDuct_SeriesPIU_ReheatFields::ZoneMixerName);
  auto seriesCloneContainedMixer =
    seriesClone->getModelObjectTarget<AirLoopHVACZoneMixer>(openstudio::AirTerminal_SingleDuct_SeriesPIU_ReheatFields::ZoneMixerName);
  ASSERT_TRUE(seriesSourceContainedMixer);
  ASSERT_TRUE(seriesCloneContainedMixer);
  EXPECT_NE(seriesSourceContainedMixer->handle(), seriesCloneContainedMixer->handle());
  ASSERT_TRUE(seriesSource.secondaryAirInletNode());
  ASSERT_TRUE(seriesClone->secondaryAirInletNode());
  EXPECT_NE(seriesSource.secondaryAirInletNode()->handle(), seriesClone->secondaryAirInletNode()->handle());
}

TEST_F(EPModelFixture, AirLoopHVAC_CompoundCloneLast_FourPipeInductionOwnsDistinctAirAndPlantPaths) {
  Model model;
  AirLoopHVAC airLoop(model);
  PlantLoop hotWaterLoop(model);
  PlantLoop chilledWaterLoop(model);
  ThermalZone firstZone(model);
  ThermalZone secondZone(model);
  CoilHeatingWater sourceHeatingCoil(model);
  CoilCoolingWater sourceCoolingCoil(model);
  AirTerminalSingleDuctConstantVolumeFourPipeInduction sourceTerminal(model, sourceHeatingCoil);
  ASSERT_TRUE(sourceTerminal.setCoolingCoil(sourceCoolingCoil));
  ASSERT_TRUE(airLoop.addBranchForZone(firstZone, sourceTerminal));
  ASSERT_TRUE(hotWaterLoop.addDemandBranchForComponent(sourceHeatingCoil));
  ASSERT_TRUE(chilledWaterLoop.addDemandBranchForComponent(sourceCoolingCoil));

  ASSERT_TRUE(airLoop.addBranchForZone(secondZone));
  ASSERT_EQ(1u, secondZone.equipment().size());
  auto clone = secondZone.equipment().front().optionalCast<AirTerminalSingleDuctConstantVolumeFourPipeInduction>();
  ASSERT_TRUE(clone);
  auto cloneHeatingCoil = clone->heatingCoil().optionalCast<CoilHeatingWater>();
  auto cloneCoolingComponent = clone->coolingCoil();
  ASSERT_TRUE(cloneHeatingCoil);
  ASSERT_TRUE(cloneCoolingComponent);
  auto cloneCoolingCoil = cloneCoolingComponent->optionalCast<CoilCoolingWater>();
  ASSERT_TRUE(cloneCoolingCoil);
  EXPECT_NE(sourceTerminal.handle(), clone->handle());
  EXPECT_NE(sourceHeatingCoil.handle(), cloneHeatingCoil->handle());
  EXPECT_NE(sourceCoolingCoil.handle(), cloneCoolingCoil->handle());

  auto sourceMixer = sourceTerminal.getModelObjectTarget<AirLoopHVACZoneMixer>(
    openstudio::AirTerminal_SingleDuct_ConstantVolume_FourPipeInductionFields::ZoneMixerName);
  auto cloneMixer =
    clone->getModelObjectTarget<AirLoopHVACZoneMixer>(openstudio::AirTerminal_SingleDuct_ConstantVolume_FourPipeInductionFields::ZoneMixerName);
  ASSERT_TRUE(sourceMixer);
  ASSERT_TRUE(cloneMixer);
  EXPECT_NE(sourceMixer->handle(), cloneMixer->handle());
  ASSERT_TRUE(sourceTerminal.inducedAirInletNode());
  ASSERT_TRUE(clone->inducedAirInletNode());
  EXPECT_NE(sourceTerminal.inducedAirInletNode()->handle(), clone->inducedAirInletNode()->handle());
  ASSERT_TRUE(cloneHeatingCoil->plantLoop());
  ASSERT_TRUE(cloneCoolingCoil->plantLoop());
  EXPECT_EQ(hotWaterLoop.handle(), cloneHeatingCoil->plantLoop()->handle());
  EXPECT_EQ(chilledWaterLoop.handle(), cloneCoolingCoil->plantLoop()->handle());
  EXPECT_EQ(2u, hotWaterLoop.demandComponents(CoilHeatingWater::iddObjectType()).size());
  EXPECT_EQ(2u, chilledWaterLoop.demandComponents(CoilCoolingWater::iddObjectType()).size());

  const auto cloneHandle = clone->handle();
  const auto cloneHeatingHandle = cloneHeatingCoil->handle();
  const auto cloneCoolingHandle = cloneCoolingCoil->handle();
  const auto cloneMixerHandle = cloneMixer->handle();
  ASSERT_TRUE(airLoop.removeBranchForZone(secondZone));
  EXPECT_FALSE(model.getObject(cloneHandle));
  EXPECT_FALSE(model.getObject(cloneHeatingHandle));
  EXPECT_FALSE(model.getObject(cloneCoolingHandle));
  EXPECT_FALSE(model.getObject(cloneMixerHandle));
  EXPECT_TRUE(model.getObject(sourceTerminal.handle()));
  EXPECT_EQ(1u, hotWaterLoop.demandComponents(CoilHeatingWater::iddObjectType()).size());
  EXPECT_EQ(1u, chilledWaterLoop.demandComponents(CoilCoolingWater::iddObjectType()).size());
}

TEST_F(EPModelFixture, AirLoopHVAC_CompoundCloneLast_BeamsReconnectOneAndTwoPlantLoops) {
  Model model;
  AirLoopHVAC airLoop(model);
  PlantLoop chilledLoop(model);
  PlantLoop hotLoop(model);
  ThermalZone zone1(model);
  ThermalZone zone2(model);
  CoilCoolingFourPipeBeam sourceCoolingCoil(model);
  CoilHeatingFourPipeBeam sourceHeatingCoil(model);
  AirTerminalSingleDuctConstantVolumeFourPipeBeam sourceTerminal(model, sourceCoolingCoil, sourceHeatingCoil);
  ASSERT_TRUE(chilledLoop.addDemandBranchForComponent(sourceCoolingCoil));
  ASSERT_TRUE(hotLoop.addDemandBranchForComponent(sourceHeatingCoil));
  ASSERT_TRUE(airLoop.addBranchForZone(zone1, sourceTerminal));
  ASSERT_TRUE(airLoop.addBranchForZone(zone2));

  ASSERT_EQ(1u, zone2.equipment().size());
  auto clone = zone2.equipment().front().optionalCast<AirTerminalSingleDuctConstantVolumeFourPipeBeam>();
  ASSERT_TRUE(clone);
  ASSERT_TRUE(clone->coolingCoil());
  ASSERT_TRUE(clone->heatingCoil());
  EXPECT_NE(sourceTerminal.handle(), clone->handle());
  EXPECT_NE(sourceCoolingCoil.handle(), clone->coolingCoil()->handle());
  EXPECT_NE(sourceHeatingCoil.handle(), clone->heatingCoil()->handle());
  ASSERT_TRUE(sourceCoolingCoil.plantLoop());
  ASSERT_TRUE(sourceHeatingCoil.plantLoop());
  ASSERT_TRUE(clone->coolingCoil()->plantLoop());
  ASSERT_TRUE(clone->heatingCoil()->plantLoop());
  EXPECT_EQ(chilledLoop.handle(), clone->coolingCoil()->plantLoop()->handle());
  EXPECT_EQ(hotLoop.handle(), clone->heatingCoil()->plantLoop()->handle());
  EXPECT_EQ(2u, chilledLoop.getImpl<detail::PlantLoop_Impl>()->demandEquipmentBranches().size());
  EXPECT_EQ(2u, hotLoop.getImpl<detail::PlantLoop_Impl>()->demandEquipmentBranches().size());
  const auto cloneHandle = clone->handle();
  const auto cloneCoolingHandle = clone->coolingCoil()->handle();
  const auto cloneHeatingHandle = clone->heatingCoil()->handle();
  const auto neighborSplitterOutlet = airLoop.zoneSplitter().outletModelObject(1u);
  const auto neighborMixerInlet = airLoop.zoneMixer().inletModelObject(1u);
  ASSERT_TRUE(neighborSplitterOutlet);
  ASSERT_TRUE(neighborMixerInlet);
  ASSERT_TRUE(airLoop.removeBranchForZone(zone1));
  EXPECT_TRUE(model.getObject(cloneHandle));
  EXPECT_TRUE(model.getObject(cloneCoolingHandle));
  EXPECT_TRUE(model.getObject(cloneHeatingHandle));
  EXPECT_EQ(neighborSplitterOutlet->handle(), airLoop.zoneSplitter().outletModelObject(0u)->handle());
  EXPECT_EQ(neighborMixerInlet->handle(), airLoop.zoneMixer().inletModelObject(0u)->handle());
  EXPECT_EQ(1u, chilledLoop.getImpl<detail::PlantLoop_Impl>()->demandEquipmentBranches().size());
  EXPECT_EQ(1u, hotLoop.getImpl<detail::PlantLoop_Impl>()->demandEquipmentBranches().size());

  Model cooledModel;
  AirLoopHVAC cooledAirLoop(cooledModel);
  PlantLoop cooledPlantLoop(cooledModel);
  ThermalZone cooledZone1(cooledModel);
  ThermalZone cooledZone2(cooledModel);
  auto cooledAvailability = cooledModel.alwaysOnDiscreteSchedule();
  CoilCoolingCooledBeam sourceCooledCoil(cooledModel);
  AirTerminalSingleDuctConstantVolumeCooledBeam sourceCooledTerminal(cooledModel, cooledAvailability, sourceCooledCoil);
  ASSERT_TRUE(cooledPlantLoop.addDemandBranchForComponent(sourceCooledCoil));
  ASSERT_TRUE(cooledAirLoop.addBranchForZone(cooledZone1, sourceCooledTerminal));
  ASSERT_TRUE(cooledAirLoop.addBranchForZone(cooledZone2));
  ASSERT_EQ(1u, cooledZone2.equipment().size());
  auto cooledClone = cooledZone2.equipment().front().optionalCast<AirTerminalSingleDuctConstantVolumeCooledBeam>();
  ASSERT_TRUE(cooledClone);
  EXPECT_NE(sourceCooledTerminal.handle(), cooledClone->handle());
  EXPECT_NE(sourceCooledCoil.handle(), cooledClone->coilCoolingCooledBeam().handle());
  ASSERT_TRUE(cooledClone->coilCoolingCooledBeam().plantLoop());
  EXPECT_EQ(cooledPlantLoop.handle(), cooledClone->coilCoolingCooledBeam().plantLoop()->handle());
  EXPECT_EQ(2u, cooledPlantLoop.getImpl<detail::PlantLoop_Impl>()->demandEquipmentBranches().size());
}

TEST_F(EPModelFixture, AirLoopHVAC_PlenumRemovalSupportsPlantConnectedFourPipeBeam) {
  Model model;
  AirLoopHVAC airLoop(model);
  PlantLoop chilledLoop(model);
  PlantLoop hotLoop(model);
  ThermalZone zone(model);
  ThermalZone plenumZone(model);
  CoilCoolingFourPipeBeam coolingCoil(model);
  CoilHeatingFourPipeBeam heatingCoil(model);
  AirTerminalSingleDuctConstantVolumeFourPipeBeam terminal(model, coolingCoil, heatingCoil);

  ASSERT_TRUE(chilledLoop.addDemandBranchForComponent(coolingCoil));
  ASSERT_TRUE(hotLoop.addDemandBranchForComponent(heatingCoil));
  ASSERT_TRUE(airLoop.addBranchForZone(zone, terminal));
  ASSERT_TRUE(zone.setSupplyPlenum(plenumZone));
  ASSERT_EQ(1u, model.getObjectsByType(openstudio::IddObjectType::AirLoopHVAC_SupplyPlenum).size());

  ASSERT_TRUE(airLoop.removeBranchForZone(zone));
  EXPECT_FALSE(model.getObject(terminal.handle()));
  EXPECT_FALSE(model.getObject(coolingCoil.handle()));
  EXPECT_FALSE(model.getObject(heatingCoil.handle()));
  EXPECT_TRUE(chilledLoop.demandComponents(CoilCoolingFourPipeBeam::iddObjectType()).empty());
  EXPECT_TRUE(hotLoop.demandComponents(CoilHeatingFourPipeBeam::iddObjectType()).empty());
  EXPECT_TRUE(zone.equipment().empty());
  EXPECT_TRUE(model.getObjectsByType(openstudio::IddObjectType::AirLoopHVAC_SupplyPlenum).empty());
}

TEST_F(EPModelFixture, AirLoopHVAC_CompoundCloneLast_VariableSpeedFanOwnsFanCoilAndPlantBranch) {
  Model model;
  AirLoopHVAC airLoop(model);
  PlantLoop plantLoop(model);
  ThermalZone zone1(model);
  ThermalZone zone2(model);
  FanSystemModel sourceFan(model);
  CoilHeatingWater sourceCoil(model);
  AirTerminalSingleDuctVAVReheatVariableSpeedFan sourceTerminal(model);
  ASSERT_TRUE(sourceTerminal.setFan(sourceFan));
  ASSERT_TRUE(sourceTerminal.setHeatingCoil(sourceCoil));
  ASSERT_TRUE(sourceTerminal.setZoneMinimumAirFlowFraction(0.22));
  ASSERT_TRUE(airLoop.addBranchForZone(zone1, sourceTerminal));
  ASSERT_TRUE(plantLoop.addDemandBranchForComponent(sourceCoil));
  ASSERT_TRUE(airLoop.addBranchForZone(zone2));

  ASSERT_EQ(1u, zone2.equipment().size());
  auto clone = zone2.equipment().front().optionalCast<AirTerminalSingleDuctVAVReheatVariableSpeedFan>();
  ASSERT_TRUE(clone);
  auto cloneCoil = clone->heatingCoil().optionalCast<CoilHeatingWater>();
  ASSERT_TRUE(cloneCoil);
  EXPECT_NE(sourceTerminal.handle(), clone->handle());
  EXPECT_NE(sourceFan.handle(), clone->fan().handle());
  EXPECT_NE(sourceCoil.handle(), cloneCoil->handle());
  EXPECT_DOUBLE_EQ(0.22, clone->zoneMinimumAirFlowFraction());
  ASSERT_TRUE(cloneCoil->plantLoop());
  EXPECT_EQ(plantLoop.handle(), cloneCoil->plantLoop()->handle());
  EXPECT_EQ(2u, plantLoop.demandComponents(CoilHeatingWater::iddObjectType()).size());
  const auto cloneHandle = clone->handle();
  const auto cloneFanHandle = clone->fan().handle();
  const auto cloneCoilHandle = cloneCoil->handle();
  ASSERT_TRUE(airLoop.removeBranchForZone(zone2));
  EXPECT_FALSE(model.getObject(cloneHandle));
  EXPECT_FALSE(model.getObject(cloneFanHandle));
  EXPECT_FALSE(model.getObject(cloneCoilHandle));
  EXPECT_TRUE(model.getObject(sourceTerminal.handle()));
  EXPECT_EQ(1u, plantLoop.demandComponents(CoilHeatingWater::iddObjectType()).size());
}

TEST_F(EPModelFixture, AirLoopHVAC_CompoundCloneLast_InjectedFailuresRestoreExactTopologyAndRetry) {
  Model model;
  AirLoopHVAC airLoop(model);
  PlantLoop plantLoop(model);
  ThermalZone zone1(model);
  ThermalZone zone2(model);
  auto availability = model.alwaysOnDiscreteSchedule();
  CoilHeatingWater sourceCoil(model);
  AirTerminalSingleDuctConstantVolumeReheat sourceTerminal(model, availability, sourceCoil);
  ASSERT_TRUE(airLoop.addBranchForZone(zone1, sourceTerminal));
  ASSERT_TRUE(plantLoop.addDemandBranchForComponent(sourceCoil));
  const auto originalHandles = workspaceHandles(model);
  const auto originalSplitter = objectHandles(airLoop.zoneSplitter().outletModelObjects());
  const auto originalMixer = objectHandles(airLoop.zoneMixer().inletModelObjects());
  const auto originalPlant = objectHandles(plantLoop.demandComponents());
  const std::vector<detail::TestFailurePoint> failurePoints = {
    detail::TestFailurePoint::AirLoopAfterTerminalClonePrepared,     detail::TestFailurePoint::AirLoopAfterPlantReconnectionPrepared,
    detail::TestFailurePoint::AirLoopAfterBranchReservationPrepared, detail::TestFailurePoint::AirLoopAfterZonePrepared,
    detail::TestFailurePoint::AirLoopBeforeTerminalAttachment,       detail::TestFailurePoint::AirLoopAfterTerminalFirstZoneAttachmentPrepared};
  for (const auto failurePoint : failurePoints) {
    {
      test::ScopedTestFailure failure(model, failurePoint);
      EXPECT_FALSE(airLoop.addBranchForZone(zone2));
    }
    EXPECT_EQ(originalHandles, workspaceHandles(model));
    EXPECT_EQ(originalSplitter, objectHandles(airLoop.zoneSplitter().outletModelObjects()));
    EXPECT_EQ(originalMixer, objectHandles(airLoop.zoneMixer().inletModelObjects()));
    EXPECT_EQ(originalPlant, objectHandles(plantLoop.demandComponents()));
    EXPECT_FALSE(zone2.getImpl<detail::ThermalZone_Impl>()->zoneHVACEquipmentConnections());
    EXPECT_TRUE(zone2.equipment().empty());
    ASSERT_EQ(1u, zone1.equipment().size());
    EXPECT_EQ(sourceTerminal.handle(), zone1.equipment().front().handle());
  }
  ASSERT_TRUE(airLoop.addBranchForZone(zone2));
  EXPECT_EQ(2u, plantLoop.demandComponents(CoilHeatingWater::iddObjectType()).size());
}

TEST_F(EPModelFixture, AirLoopHVAC_CompoundCloneLast_TwoLoopPartialPlantFailureUnwindsExactly) {
  Model model;
  AirLoopHVAC airLoop(model);
  PlantLoop chilledLoop(model);
  PlantLoop hotLoop(model);
  ThermalZone zone1(model);
  ThermalZone zone2(model);
  CoilCoolingFourPipeBeam sourceCoolingCoil(model);
  CoilHeatingFourPipeBeam sourceHeatingCoil(model);
  AirTerminalSingleDuctConstantVolumeFourPipeBeam sourceTerminal(model, sourceCoolingCoil, sourceHeatingCoil);
  ASSERT_TRUE(chilledLoop.addDemandBranchForComponent(sourceCoolingCoil));
  ASSERT_TRUE(hotLoop.addDemandBranchForComponent(sourceHeatingCoil));
  ASSERT_TRUE(airLoop.addBranchForZone(zone1, sourceTerminal));
  const auto originalHandles = workspaceHandles(model);
  const auto originalChilled = objectHandles(chilledLoop.demandComponents());
  const auto originalHot = objectHandles(hotLoop.demandComponents());
  {
    test::ScopedTestFailure failure(model, detail::TestFailurePoint::AirLoopAfterFirstPlantReconnectionPrepared);
    EXPECT_FALSE(airLoop.addBranchForZone(zone2));
  }
  EXPECT_EQ(originalHandles, workspaceHandles(model));
  EXPECT_EQ(originalChilled, objectHandles(chilledLoop.demandComponents()));
  EXPECT_EQ(originalHot, objectHandles(hotLoop.demandComponents()));
  EXPECT_FALSE(zone2.getImpl<detail::ThermalZone_Impl>()->zoneHVACEquipmentConnections());
  ASSERT_TRUE(airLoop.addBranchForZone(zone2));
  EXPECT_EQ(2u, chilledLoop.getImpl<detail::PlantLoop_Impl>()->demandEquipmentBranches().size());
  EXPECT_EQ(2u, hotLoop.getImpl<detail::PlantLoop_Impl>()->demandEquipmentBranches().size());
}

TEST_F(EPModelFixture, AirLoopHVAC_CompoundCloneLast_RejectsMalformedPlantAndUnsupportedFamiliesBeforeMutation) {
  Model model;
  AirLoopHVAC airLoop(model);
  PlantLoop plantLoop(model);
  ThermalZone zone1(model);
  ThermalZone zone2(model);
  auto availability = model.alwaysOnDiscreteSchedule();
  CoilHeatingWater sourceCoil(model);
  CoilHeatingWater neighboringCoil(model);
  AirTerminalSingleDuctConstantVolumeReheat sourceTerminal(model, availability, sourceCoil);
  ASSERT_TRUE(airLoop.addBranchForZone(zone1, sourceTerminal));
  ASSERT_TRUE(plantLoop.addDemandBranchForComponent(sourceCoil));
  ASSERT_TRUE(plantLoop.addDemandBranchForComponent(neighboringCoil));
  ASSERT_TRUE(sourceCoil.waterOutletModelObject());
  ASSERT_TRUE(neighboringCoil.waterInletModelObject());
  const auto sourceOutlet = sourceCoil.waterOutletModelObject()->handle();
  auto sourceCoilImpl = sourceCoil.getImpl<detail::CoilHeatingWater_Impl>();
  ASSERT_TRUE(sourceCoilImpl);
  ASSERT_TRUE(sourceCoilImpl->setPointer(sourceCoil.waterOutletPort(), neighboringCoil.waterInletModelObject()->handle(), false));
  const auto malformedHandles = workspaceHandles(model);
  const auto malformedPlant = objectHandles(plantLoop.demandComponents());
  const auto splitterBefore = objectHandles(airLoop.zoneSplitter().outletModelObjects());
  EXPECT_FALSE(airLoop.addBranchForZone(zone2));
  EXPECT_EQ(malformedHandles, workspaceHandles(model));
  EXPECT_EQ(malformedPlant, objectHandles(plantLoop.demandComponents()));
  EXPECT_EQ(splitterBefore, objectHandles(airLoop.zoneSplitter().outletModelObjects()));
  EXPECT_TRUE(zone2.equipment().empty());
  ASSERT_TRUE(sourceCoilImpl->setPointer(sourceCoil.waterOutletPort(), sourceOutlet, false));
  ASSERT_TRUE(airLoop.addBranchForZone(zone2));

  Model mixerModel;
  AirLoopHVAC mixerAirLoop(mixerModel);
  ThermalZone mixerZone1(mixerModel);
  ThermalZone mixerZone2(mixerModel);
  AirTerminalSingleDuctInletSideMixer mixerTerminal(mixerModel);
  ASSERT_TRUE(mixerAirLoop.addBranchForZone(mixerZone1, mixerTerminal));
  const auto mixerHandles = workspaceHandles(mixerModel);
  const auto mixerSplitter = objectHandles(mixerAirLoop.zoneSplitter().outletModelObjects());
  EXPECT_FALSE(mixerAirLoop.addBranchForZone(mixerZone2));
  EXPECT_EQ(mixerHandles, workspaceHandles(mixerModel));
  EXPECT_EQ(mixerSplitter, objectHandles(mixerAirLoop.zoneSplitter().outletModelObjects()));
  EXPECT_TRUE(mixerZone2.equipment().empty());

  Model userDefinedModel;
  AirLoopHVAC userDefinedAirLoop(userDefinedModel);
  ThermalZone userDefinedZone1(userDefinedModel);
  ThermalZone userDefinedZone2(userDefinedModel);
  AirTerminalSingleDuctUserDefined userDefinedTerminal(userDefinedModel);
  ASSERT_TRUE(userDefinedAirLoop.addBranchForZone(userDefinedZone1, userDefinedTerminal));
  const auto userDefinedHandles = workspaceHandles(userDefinedModel);
  const auto userDefinedSplitter = objectHandles(userDefinedAirLoop.zoneSplitter().outletModelObjects());
  EXPECT_FALSE(userDefinedAirLoop.addBranchForZone(userDefinedZone2));
  EXPECT_EQ(userDefinedHandles, workspaceHandles(userDefinedModel));
  EXPECT_EQ(userDefinedSplitter, objectHandles(userDefinedAirLoop.zoneSplitter().outletModelObjects()));
  EXPECT_TRUE(userDefinedZone2.equipment().empty());
}

TEST_F(EPModelFixture, AirLoopHVAC_CompoundCloneLast_ConnectedWaterReheatSurvivesSaveLoadAndSelectiveRemoval) {
  const auto idfPath = openstudio::tempDir() / openstudio::toPath("epmodel-compound-clone-last-roundtrip.idf");
  Model model;
  AirLoopHVAC airLoop(model);
  PlantLoop plantLoop(model);
  ThermalZone zone1(model);
  ThermalZone zone2(model);
  auto availability = model.alwaysOnDiscreteSchedule();
  CoilHeatingWater sourceCoil(model);
  AirTerminalSingleDuctConstantVolumeReheat sourceTerminal(model, availability, sourceCoil);
  ASSERT_TRUE(airLoop.setName("Compound Clone Air Loop"));
  ASSERT_TRUE(plantLoop.setName("Compound Clone Plant Loop"));
  ASSERT_TRUE(zone1.setName("Compound Clone Source Zone"));
  ASSERT_TRUE(zone2.setName("Compound Clone Target Zone"));
  ASSERT_TRUE(sourceTerminal.setName("Compound Clone Source Terminal"));
  ASSERT_TRUE(sourceCoil.setName("Compound Clone Source Coil"));
  ASSERT_TRUE(airLoop.addBranchForZone(zone1, sourceTerminal));
  ASSERT_TRUE(plantLoop.addDemandBranchForComponent(sourceCoil));
  ASSERT_TRUE(airLoop.addBranchForZone(zone2));
  ASSERT_TRUE(model.save(idfPath, true));

  auto loadedModel = Model::load(idfPath);
  ASSERT_TRUE(loadedModel);
  auto loadedAirLoop = loadedModel->getConcreteModelObjectByName<AirLoopHVAC>("Compound Clone Air Loop");
  auto loadedPlantLoop = loadedModel->getConcreteModelObjectByName<PlantLoop>("Compound Clone Plant Loop");
  auto loadedSourceZone = loadedModel->getConcreteModelObjectByName<ThermalZone>("Compound Clone Source Zone");
  auto loadedTargetZone = loadedModel->getConcreteModelObjectByName<ThermalZone>("Compound Clone Target Zone");
  auto loadedSourceTerminal = loadedModel->getConcreteModelObjectByName<AirTerminalSingleDuctConstantVolumeReheat>("Compound Clone Source Terminal");
  auto loadedSourceCoil = loadedModel->getConcreteModelObjectByName<CoilHeatingWater>("Compound Clone Source Coil");
  ASSERT_TRUE(loadedAirLoop);
  ASSERT_TRUE(loadedPlantLoop);
  ASSERT_TRUE(loadedSourceZone);
  ASSERT_TRUE(loadedTargetZone);
  ASSERT_TRUE(loadedSourceTerminal);
  ASSERT_TRUE(loadedSourceCoil);
  ASSERT_EQ(1u, loadedTargetZone->equipment().size());
  auto loadedClone = loadedTargetZone->equipment().front().optionalCast<AirTerminalSingleDuctConstantVolumeReheat>();
  ASSERT_TRUE(loadedClone);
  auto loadedCloneCoil = loadedClone->reheatCoil().optionalCast<CoilHeatingWater>();
  ASSERT_TRUE(loadedCloneCoil);
  EXPECT_EQ(2u, loadedPlantLoop->demandComponents(CoilHeatingWater::iddObjectType()).size());
  auto loadedSourceSplitterOutlet = loadedAirLoop->zoneSplitter().outletModelObject(0u);
  auto loadedSourceMixerInlet = loadedAirLoop->zoneMixer().inletModelObject(0u);
  ASSERT_TRUE(loadedSourceSplitterOutlet);
  ASSERT_TRUE(loadedSourceMixerInlet);
  const auto loadedCloneHandle = loadedClone->handle();
  const auto loadedCloneCoilHandle = loadedCloneCoil->handle();
  ASSERT_TRUE(loadedAirLoop->removeBranchForZone(*loadedTargetZone));
  EXPECT_FALSE(loadedModel->getObject(loadedCloneHandle));
  EXPECT_FALSE(loadedModel->getObject(loadedCloneCoilHandle));
  EXPECT_TRUE(loadedModel->getObject(loadedSourceTerminal->handle()));
  EXPECT_TRUE(loadedModel->getObject(loadedSourceCoil->handle()));
  EXPECT_EQ(1u, loadedPlantLoop->demandComponents(CoilHeatingWater::iddObjectType()).size());
  ASSERT_TRUE(loadedAirLoop->zoneSplitter().outletModelObject(0u));
  ASSERT_TRUE(loadedAirLoop->zoneMixer().inletModelObject(0u));
  EXPECT_EQ(loadedSourceSplitterOutlet->handle(), loadedAirLoop->zoneSplitter().outletModelObject(0u)->handle());
  EXPECT_EQ(loadedSourceMixerInlet->handle(), loadedAirLoop->zoneMixer().inletModelObject(0u)->handle());
  ASSERT_EQ(1u, loadedSourceZone->equipment().size());
  EXPECT_EQ(loadedSourceTerminal->handle(), loadedSourceZone->equipment().front().handle());
  openstudio::filesystem::remove(idfPath);
}

TEST_F(EPModelFixture, AirLoopHVAC_AddAndRemoveBranchForZone_MutatesDemandTopology) {
  Model model;
  AirLoopHVAC airLoop(model);
  ThermalZone zone(model);
  AirTerminalSingleDuctConstantVolumeNoReheat terminal(model);

  ASSERT_TRUE(airLoop.addBranchForZone(zone, terminal));
  const auto added = airLoop.demandComponents();
  // Canonical path: inlet, splitter, terminal inlet, terminal, zone inlet,
  // zone, zone return, mixer, outlet.
  EXPECT_EQ(9u, added.size());

  auto zones = airLoop.thermalZones();
  ASSERT_EQ(1u, zones.size());
  EXPECT_EQ(zone, zones.front());

  EXPECT_TRUE(airLoop.removeBranchForZone(zone));
  const auto removed = airLoop.demandComponents();
  EXPECT_EQ(5u, removed.size());
  EXPECT_TRUE(airLoop.thermalZones().empty());
}

TEST_F(EPModelFixture, AirLoopHVAC_SecondLoopDoesNotReuseRenamedLoopTopology) {
  Model model;
  AirLoopHVAC firstLoop(model);
  ASSERT_TRUE(firstLoop.setName("First Air Loop"));
  ThermalZone movedZone(model);
  ThermalZone retainedZone(model);
  AirTerminalSingleDuctConstantVolumeNoReheat movedTerminal(model);
  AirTerminalSingleDuctConstantVolumeNoReheat retainedTerminal(model);

  ASSERT_TRUE(firstLoop.addBranchForZone(movedZone, movedTerminal));
  ASSERT_TRUE(firstLoop.addBranchForZone(retainedZone, retainedTerminal));
  ASSERT_TRUE(firstLoop.removeBranchForZone(movedZone));
  ASSERT_EQ(1u, firstLoop.thermalZones().size());
  EXPECT_EQ(retainedZone, firstLoop.thermalZones().front());
  EXPECT_EQ(1u, firstLoop.zoneSplitter().numExtensibleGroups());
  EXPECT_EQ(1u, firstLoop.zoneMixer().numExtensibleGroups());

  const auto firstSupplyInlet = firstLoop.supplyInletNode();
  const auto firstDemandInlet = firstLoop.demandInletNode();
  const auto firstDemandOutlet = firstLoop.demandOutletNode();
  const auto firstSplitter = firstLoop.zoneSplitter();
  const auto firstMixer = firstLoop.zoneMixer();

  AirLoopHVAC secondLoop(model);
  EXPECT_NE(firstSupplyInlet, secondLoop.supplyInletNode());
  EXPECT_NE(firstDemandInlet, secondLoop.demandInletNode());
  EXPECT_NE(firstDemandOutlet, secondLoop.demandOutletNode());
  EXPECT_NE(firstSplitter, secondLoop.zoneSplitter());
  EXPECT_NE(firstMixer, secondLoop.zoneMixer());
  ASSERT_EQ(1u, firstLoop.thermalZones().size());
  EXPECT_EQ(retainedZone, firstLoop.thermalZones().front());
  EXPECT_TRUE(secondLoop.thermalZones().empty());

  AirTerminalSingleDuctConstantVolumeNoReheat replacementTerminal(model);
  ASSERT_TRUE(secondLoop.addBranchForZone(movedZone, replacementTerminal));
  ASSERT_EQ(1u, firstLoop.thermalZones().size());
  EXPECT_EQ(retainedZone, firstLoop.thermalZones().front());
  ASSERT_EQ(1u, secondLoop.thermalZones().size());
  EXPECT_EQ(movedZone, secondLoop.thermalZones().front());
}

TEST_F(EPModelFixture, AirLoopHVAC_AddBranchForZone_MultiZoneExplicitTerminal) {
  Model model;
  AirLoopHVAC airLoop(model);
  ThermalZone zone1(model);
  ThermalZone zone2(model);
  ThermalZone zone3(model);
  AirTerminalSingleDuctConstantVolumeNoReheat terminal1(model);
  AirTerminalSingleDuctConstantVolumeNoReheat terminal2(model);
  AirTerminalSingleDuctConstantVolumeNoReheat terminal3(model);

  EXPECT_TRUE(airLoop.addBranchForZone(zone1, terminal1));
  EXPECT_FALSE(terminal2.airLoopHVAC());
  EXPECT_FALSE(terminal3.airLoopHVAC());
  EXPECT_TRUE(airLoop.addBranchForZone(zone2, terminal2));
  EXPECT_TRUE(airLoop.addBranchForZone(zone3, terminal3));

  EXPECT_EQ(3u, airLoop.thermalZones().size());
  expectDemandBranchParity(airLoop);
  EXPECT_EQ(3u, airLoop.zoneSplitter().outletModelObjects().size());
  EXPECT_EQ(3u, demandCount(airLoop, openstudio::IddObjectType::Zone));
  EXPECT_EQ(3u, demandCount(airLoop, openstudio::IddObjectType::AirTerminal_SingleDuct_ConstantVolume_NoReheat));

  const auto handles = zoneHandles(airLoop);
  EXPECT_TRUE(handles.find(zone1.handle()) != handles.end());
  EXPECT_TRUE(handles.find(zone2.handle()) != handles.end());
  EXPECT_TRUE(handles.find(zone3.handle()) != handles.end());
}

TEST_F(EPModelFixture, AirLoopHVAC_RemoveBranchForZone_MultiZoneRemovalOrderMaintainsTopology) {
  Model model;
  AirLoopHVAC airLoop(model);
  ThermalZone zone1(model);
  ThermalZone zone2(model);
  ThermalZone zone3(model);
  AirTerminalSingleDuctConstantVolumeNoReheat terminal1(model);
  AirTerminalSingleDuctConstantVolumeNoReheat terminal2(model);
  AirTerminalSingleDuctConstantVolumeNoReheat terminal3(model);

  ASSERT_TRUE(airLoop.addBranchForZone(zone1, terminal1));
  EXPECT_FALSE(terminal2.airLoopHVAC());
  EXPECT_FALSE(terminal3.airLoopHVAC());
  ASSERT_TRUE(airLoop.addBranchForZone(zone2, terminal2));
  ASSERT_TRUE(airLoop.addBranchForZone(zone3, terminal3));
  ASSERT_EQ(3u, airLoop.thermalZones().size());
  expectDemandBranchParity(airLoop);

  EXPECT_TRUE(airLoop.removeBranchForZone(zone3));
  expectDemandBranchParity(airLoop);
  EXPECT_EQ(2u, airLoop.thermalZones().size());

  EXPECT_TRUE(airLoop.removeBranchForZone(zone2));
  expectDemandBranchParity(airLoop);
  EXPECT_EQ(1u, airLoop.thermalZones().size());

  EXPECT_TRUE(airLoop.removeBranchForZone(zone1));
  expectDemandBranchParity(airLoop);
  EXPECT_TRUE(airLoop.thermalZones().empty());
  EXPECT_EQ(5u, airLoop.demandComponents().size());

  const auto outlets = airLoop.zoneSplitter().outletModelObjects();
  const auto inlets = airLoop.zoneMixer().inletModelObjects();
  ASSERT_EQ(1u, outlets.size());
  ASSERT_EQ(1u, inlets.size());
  EXPECT_EQ(outlets.front(), inlets.front());
}

TEST_F(EPModelFixture, AirLoopHVAC_RemoveMiddleSingleDuctBranch_PreservesNeighborIdentity) {
  Model model;
  AirLoopHVAC airLoop(model);
  ThermalZone zone1(model);
  ThermalZone zone2(model);
  ThermalZone zone3(model);
  AirTerminalSingleDuctConstantVolumeNoReheat terminal1(model);
  AirTerminalSingleDuctConstantVolumeNoReheat terminal2(model);
  AirTerminalSingleDuctConstantVolumeNoReheat terminal3(model);

  ASSERT_TRUE(airLoop.addBranchForZone(zone1, terminal1));
  ASSERT_TRUE(airLoop.addBranchForZone(zone2, terminal2));
  ASSERT_TRUE(airLoop.addBranchForZone(zone3, terminal3));
  ASSERT_TRUE(terminal1.inletModelObject());
  ASSERT_TRUE(terminal1.outletModelObject());
  ASSERT_TRUE(terminal3.inletModelObject());
  ASSERT_TRUE(terminal3.outletModelObject());
  const auto terminal1InletHandle = terminal1.inletModelObject()->handle();
  const auto terminal1OutletHandle = terminal1.outletModelObject()->handle();
  const auto terminal3InletHandle = terminal3.inletModelObject()->handle();
  const auto terminal3OutletHandle = terminal3.outletModelObject()->handle();
  const auto terminal2Handle = terminal2.handle();

  ASSERT_TRUE(airLoop.removeBranchForZone(zone2));

  EXPECT_FALSE(model.getObject(terminal2Handle));
  EXPECT_TRUE(model.getObject(terminal1.handle()));
  EXPECT_TRUE(model.getObject(terminal3.handle()));
  ASSERT_TRUE(terminal1.inletModelObject());
  ASSERT_TRUE(terminal1.outletModelObject());
  ASSERT_TRUE(terminal3.inletModelObject());
  ASSERT_TRUE(terminal3.outletModelObject());
  EXPECT_EQ(terminal1InletHandle, terminal1.inletModelObject()->handle());
  EXPECT_EQ(terminal1OutletHandle, terminal1.outletModelObject()->handle());
  EXPECT_EQ(terminal3InletHandle, terminal3.inletModelObject()->handle());
  EXPECT_EQ(terminal3OutletHandle, terminal3.outletModelObject()->handle());
  EXPECT_EQ(2u, airLoop.zoneSplitter().outletModelObjects().size());
  const auto zones = zoneHandles(airLoop);
  EXPECT_TRUE(zones.contains(zone1.handle()));
  EXPECT_FALSE(zones.contains(zone2.handle()));
  EXPECT_TRUE(zones.contains(zone3.handle()));
  expectDemandBranchParity(airLoop);
}

TEST_F(EPModelFixture, AirLoopHVAC_RemoveBranchWithVAVReheatTerminal_PreservesOtherBranch) {
  Model model;
  AirLoopHVAC airLoop(model);
  ThermalZone complexZone(model);
  ThermalZone survivingZone(model);
  CoilHeatingWater reheatCoil(model);
  AirTerminalSingleDuctVAVReheat complexTerminal(model);
  AirTerminalSingleDuctConstantVolumeNoReheat survivingTerminal(model);
  ASSERT_TRUE(complexTerminal.setReheatCoil(reheatCoil));

  ASSERT_TRUE(airLoop.addBranchForZone(complexZone, complexTerminal));
  ASSERT_TRUE(airLoop.addBranchForZone(survivingZone, survivingTerminal));
  ASSERT_TRUE(survivingTerminal.inletModelObject());
  ASSERT_TRUE(survivingTerminal.outletModelObject());
  const auto survivingInletHandle = survivingTerminal.inletModelObject()->handle();
  const auto survivingOutletHandle = survivingTerminal.outletModelObject()->handle();
  const auto complexTerminalHandle = complexTerminal.handle();
  const auto reheatCoilHandle = reheatCoil.handle();

  ASSERT_TRUE(airLoop.removeBranchForZone(complexZone));

  EXPECT_FALSE(model.getObject(complexTerminalHandle));
  EXPECT_FALSE(model.getObject(reheatCoilHandle));
  EXPECT_TRUE(model.getObject(survivingTerminal.handle()));
  ASSERT_TRUE(survivingTerminal.inletModelObject());
  ASSERT_TRUE(survivingTerminal.outletModelObject());
  EXPECT_EQ(survivingInletHandle, survivingTerminal.inletModelObject()->handle());
  EXPECT_EQ(survivingOutletHandle, survivingTerminal.outletModelObject()->handle());
  ASSERT_EQ(1u, airLoop.thermalZones().size());
  EXPECT_EQ(survivingZone, airLoop.thermalZones().front());
  EXPECT_EQ(1u, airLoop.zoneSplitter().outletModelObjects().size());
  expectDemandBranchParity(airLoop);
}

TEST_F(EPModelFixture, AirLoopHVAC_AddBranchForZone_FailurePaths_NoTopologyMutation) {
  Model model;
  AirLoopHVAC airLoop(model);
  ThermalZone zone1(model);
  ThermalZone zone2(model);
  ThermalZone zone3(model);
  AirTerminalSingleDuctConstantVolumeNoReheat terminal1(model);
  AirTerminalSingleDuctConstantVolumeNoReheat terminal2(model);
  EXPECT_TRUE(airLoop.addBranchForZone(zone1, terminal1));

  const auto baselineDemandSize = airLoop.demandComponents().size();
  const auto baselineBranchCount = airLoop.zoneSplitter().outletModelObjects().size();
  const auto baselineZones = zoneHandles(airLoop);

  auto expectUnchanged = [&]() {
    EXPECT_EQ(baselineDemandSize, airLoop.demandComponents().size());
    EXPECT_EQ(baselineBranchCount, airLoop.zoneSplitter().outletModelObjects().size());
    EXPECT_EQ(baselineBranchCount, airLoop.zoneMixer().inletModelObjects().size());
    EXPECT_EQ(baselineZones, zoneHandles(airLoop));
  };

  EXPECT_FALSE(airLoop.addBranchForZone(zone1, terminal2));
  expectUnchanged();

  EXPECT_FALSE(airLoop.addBranchForZone(zone2, terminal1));
  expectUnchanged();

  Model otherModel;
  ThermalZone foreignZone(otherModel);
  AirTerminalSingleDuctConstantVolumeNoReheat foreignTerminal(otherModel);
  EXPECT_FALSE(airLoop.addBranchForZone(foreignZone, terminal2));
  expectUnchanged();

  EXPECT_FALSE(airLoop.addBranchForZone(zone3, foreignTerminal));
  expectUnchanged();
}

TEST_F(EPModelFixture, AirLoopHVAC_AddBranchForZone_InvalidAirTerminal_RollsBackPartialZoneAttachment) {
  Model model;
  AirLoopHVAC airLoop(model);
  ThermalZone zone(model);
  FanConstantVolume invalidAirTerminal(model);

  const auto baselineDemand = airLoop.demandComponents();
  const auto baselineZones = zoneHandles(airLoop);
  const auto baselineSplitterOutlets = airLoop.zoneSplitter().outletModelObjects();
  const auto baselineMixerInlets = airLoop.zoneMixer().inletModelObjects();
  const auto baselineNodeHandles = nodeHandles(model);
  const auto baselineConnectionCount = model.getConcreteModelObjects<ZoneHVACEquipmentConnections>().size();
  const auto baselineEquipmentListCount = model.getConcreteModelObjects<ZoneHVACEquipmentList>().size();

  EXPECT_FALSE(airLoop.addBranchForZone(zone, invalidAirTerminal));

  EXPECT_EQ(baselineDemand, airLoop.demandComponents());
  EXPECT_EQ(baselineZones, zoneHandles(airLoop));
  EXPECT_EQ(baselineSplitterOutlets, airLoop.zoneSplitter().outletModelObjects());
  EXPECT_EQ(baselineMixerInlets, airLoop.zoneMixer().inletModelObjects());
  EXPECT_EQ(baselineNodeHandles, nodeHandles(model));
  EXPECT_EQ(baselineConnectionCount, model.getConcreteModelObjects<ZoneHVACEquipmentConnections>().size());
  EXPECT_EQ(baselineEquipmentListCount, model.getConcreteModelObjects<ZoneHVACEquipmentList>().size());
  EXPECT_FALSE(zone.getImpl<detail::ThermalZone_Impl>()->zoneHVACEquipmentConnections());
  EXPECT_TRUE(airLoop.thermalZones().empty());
}

TEST_F(EPModelFixture, AirLoopHVAC_DemandBranchAttachmentPlanFailurePreservesReusedDefaultBranchIdentity) {
  Model model;
  AirLoopHVAC airLoop(model);
  AirTerminalSingleDuctConstantVolumeNoReheat terminal(model);

  const auto baselineSplitterOutlets = airLoop.zoneSplitter().outletModelObjects();
  const auto baselineMixerInlets = airLoop.zoneMixer().inletModelObjects();
  const auto baselineNodeHandles = nodeHandles(model);
  ASSERT_EQ(1u, baselineSplitterOutlets.size());
  ASSERT_EQ(baselineSplitterOutlets, baselineMixerInlets);
  const auto defaultBranchHandle = baselineSplitterOutlets.front().handle();

  {
    test::ScopedTestFailure failure(model, detail::TestFailurePoint::AirLoopAfterBranchReservationPrepared);
    EXPECT_FALSE(airLoop.addBranchForHVACComponent(terminal));
  }

  EXPECT_EQ(baselineSplitterOutlets, airLoop.zoneSplitter().outletModelObjects());
  EXPECT_EQ(baselineMixerInlets, airLoop.zoneMixer().inletModelObjects());
  EXPECT_EQ(baselineNodeHandles, nodeHandles(model));
  EXPECT_TRUE(model.getObject(defaultBranchHandle));
  EXPECT_FALSE(terminal.airLoopHVAC());
}

TEST_F(EPModelFixture, AirLoopHVAC_DemandBranchAttachmentPlanFailureRemovesCreatedRowsAndNode) {
  Model model;
  AirLoopHVAC airLoop(model);
  AirTerminalSingleDuctConstantVolumeNoReheat terminal1(model);
  AirTerminalSingleDuctConstantVolumeNoReheat terminal2(model);
  ASSERT_TRUE(airLoop.addBranchForHVACComponent(terminal1));

  const auto baselineSplitterOutlets = airLoop.zoneSplitter().outletModelObjects();
  const auto baselineMixerInlets = airLoop.zoneMixer().inletModelObjects();
  const auto baselineNodeHandles = nodeHandles(model);
  const auto reservedNodeName = airLoop.nameString() + " Demand Branch Node 2";
  ASSERT_FALSE(model.getConcreteModelObjectByName<Node>(reservedNodeName));

  {
    test::ScopedTestFailure failure(model, detail::TestFailurePoint::AirLoopAfterBranchReservationPrepared);
    EXPECT_FALSE(airLoop.addBranchForHVACComponent(terminal2));
  }

  EXPECT_EQ(baselineSplitterOutlets, airLoop.zoneSplitter().outletModelObjects());
  EXPECT_EQ(baselineMixerInlets, airLoop.zoneMixer().inletModelObjects());
  EXPECT_EQ(baselineNodeHandles, nodeHandles(model));
  EXPECT_FALSE(model.getConcreteModelObjectByName<Node>(reservedNodeName));
  EXPECT_FALSE(terminal2.airLoopHVAC());
}

TEST_F(EPModelFixture, AirLoopHVAC_AddBranchForZoneUsesIndependentRowsAfterSharedSupplyPlenum) {
  Model model;
  AirLoopHVAC airLoop(model);
  ThermalZone firstZone(model);
  ThermalZone secondZone(model);
  ThermalZone thirdZone(model);
  ThermalZone plenumZone(model);
  AirTerminalSingleDuctConstantVolumeNoReheat firstTerminal(model);
  AirTerminalSingleDuctConstantVolumeNoReheat secondTerminal(model);
  AirTerminalSingleDuctConstantVolumeNoReheat thirdTerminal(model);

  ASSERT_TRUE(airLoop.addBranchForZone(firstZone, firstTerminal));
  ASSERT_TRUE(airLoop.addBranchForZone(secondZone, secondTerminal));
  ASSERT_TRUE(firstZone.setSupplyPlenum(plenumZone));
  ASSERT_TRUE(secondZone.setSupplyPlenum(plenumZone));

  const auto supplyPlenums = model.getConcreteModelObjects<AirLoopHVACSupplyPlenum>();
  ASSERT_EQ(1u, supplyPlenums.size());
  const auto splitterBefore = objectHandles(airLoop.zoneSplitter().outletModelObjects());
  const auto mixerBefore = objectHandles(airLoop.zoneMixer().inletModelObjects());
  const auto plenumOutletsBefore = objectHandles(supplyPlenums.front().outletModelObjects());
  ASSERT_EQ(1u, splitterBefore.size());
  ASSERT_EQ(2u, mixerBefore.size());
  ASSERT_EQ(2u, plenumOutletsBefore.size());
  const auto handlesBefore = workspaceHandles(model);

  {
    test::ScopedTestFailure failure(model, detail::TestFailurePoint::AirLoopAfterBranchReservationPrepared);
    EXPECT_FALSE(airLoop.addBranchForZone(thirdZone, thirdTerminal));
  }
  EXPECT_EQ(handlesBefore, workspaceHandles(model));
  EXPECT_EQ(splitterBefore, objectHandles(airLoop.zoneSplitter().outletModelObjects()));
  EXPECT_EQ(mixerBefore, objectHandles(airLoop.zoneMixer().inletModelObjects()));
  EXPECT_EQ(plenumOutletsBefore, objectHandles(supplyPlenums.front().outletModelObjects()));
  EXPECT_FALSE(thirdTerminal.airLoopHVAC());
  EXPECT_EQ(2u, airLoop.thermalZones().size());

  ASSERT_TRUE(airLoop.addBranchForZone(thirdZone, thirdTerminal));
  ASSERT_EQ(2u, airLoop.zoneSplitter().outletModelObjects().size());
  ASSERT_EQ(3u, airLoop.zoneMixer().inletModelObjects().size());
  EXPECT_EQ(plenumOutletsBefore, objectHandles(supplyPlenums.front().outletModelObjects()));
  ASSERT_TRUE(thirdTerminal.inletModelObject());
  EXPECT_EQ(thirdTerminal.inletModelObject()->handle(), airLoop.zoneSplitter().outletModelObjects().back().handle());
  auto thirdConnections = thirdZone.getImpl<detail::ThermalZone_Impl>()->zoneHVACEquipmentConnections();
  ASSERT_TRUE(thirdConnections);
  ASSERT_EQ(1u, thirdConnections->zoneReturnAirNodes().size());
  EXPECT_EQ(thirdConnections->zoneReturnAirNodes().front().handle(), airLoop.zoneMixer().inletModelObjects().back().handle());
  EXPECT_EQ(3u, airLoop.thermalZones().size());

  const auto report = model.canonicalize();
  EXPECT_EQ(0u, report.errorCount);
}

TEST_F(EPModelFixture, AirLoopHVAC_AddBranchForZoneUsesIndependentRowsAfterSharedReturnPlenum) {
  Model model;
  AirLoopHVAC airLoop(model);
  ThermalZone firstZone(model);
  ThermalZone secondZone(model);
  ThermalZone thirdZone(model);
  ThermalZone plenumZone(model);
  AirTerminalSingleDuctConstantVolumeNoReheat firstTerminal(model);
  AirTerminalSingleDuctConstantVolumeNoReheat secondTerminal(model);
  AirTerminalSingleDuctConstantVolumeNoReheat thirdTerminal(model);

  ASSERT_TRUE(airLoop.addBranchForZone(firstZone, firstTerminal));
  ASSERT_TRUE(airLoop.addBranchForZone(secondZone, secondTerminal));
  ASSERT_TRUE(firstZone.setReturnPlenum(plenumZone));
  ASSERT_TRUE(secondZone.setReturnPlenum(plenumZone));

  const auto returnPlenums = model.getConcreteModelObjects<AirLoopHVACReturnPlenum>();
  ASSERT_EQ(1u, returnPlenums.size());
  const auto plenumInletsBefore = objectHandles(returnPlenums.front().inletModelObjects());
  ASSERT_EQ(2u, airLoop.zoneSplitter().outletModelObjects().size());
  ASSERT_EQ(1u, airLoop.zoneMixer().inletModelObjects().size());
  ASSERT_EQ(2u, plenumInletsBefore.size());

  ASSERT_TRUE(airLoop.addBranchForZone(thirdZone, thirdTerminal));
  ASSERT_EQ(3u, airLoop.zoneSplitter().outletModelObjects().size());
  ASSERT_EQ(2u, airLoop.zoneMixer().inletModelObjects().size());
  EXPECT_EQ(plenumInletsBefore, objectHandles(returnPlenums.front().inletModelObjects()));
  ASSERT_TRUE(thirdTerminal.inletModelObject());
  EXPECT_EQ(thirdTerminal.inletModelObject()->handle(), airLoop.zoneSplitter().outletModelObjects().back().handle());
  auto thirdConnections = thirdZone.getImpl<detail::ThermalZone_Impl>()->zoneHVACEquipmentConnections();
  ASSERT_TRUE(thirdConnections);
  ASSERT_EQ(1u, thirdConnections->zoneReturnAirNodes().size());
  EXPECT_EQ(thirdConnections->zoneReturnAirNodes().front().handle(), airLoop.zoneMixer().inletModelObjects().back().handle());
  EXPECT_EQ(3u, airLoop.thermalZones().size());

  const auto report = model.canonicalize();
  EXPECT_EQ(0u, report.errorCount);
}

TEST_F(EPModelFixture, AirLoopHVAC_RemoveTerminalPreservesSharedPlenumsAndBypass) {
  Model model;
  AirLoopHVAC airLoop(model);
  ThermalZone firstZone(model);
  ThermalZone secondZone(model);
  ThermalZone supplyPlenumZone(model);
  ThermalZone returnPlenumZone(model);
  AirTerminalSingleDuctConstantVolumeNoReheat firstTerminal(model);
  AirTerminalSingleDuctConstantVolumeNoReheat secondTerminal(model);
  AirLoopHVACUnitaryHeatCoolVAVChangeoverBypass unitary(model);

  ASSERT_TRUE(airLoop.addBranchForZone(firstZone, firstTerminal));
  ASSERT_TRUE(airLoop.addBranchForZone(secondZone, secondTerminal));
  ASSERT_TRUE(firstZone.setSupplyPlenum(supplyPlenumZone));
  ASSERT_TRUE(secondZone.setSupplyPlenum(supplyPlenumZone));
  ASSERT_TRUE(firstZone.setReturnPlenum(returnPlenumZone));
  ASSERT_TRUE(secondZone.setReturnPlenum(returnPlenumZone));

  auto supplyOutletNode = airLoop.supplyOutletNode();
  ASSERT_TRUE(unitary.addToNode(supplyOutletNode));
  auto zoneMixer = airLoop.zoneMixer();
  ASSERT_TRUE(unitary.setPlenumorMixer(zoneMixer));
  const auto bypassNode = unitary.plenumorMixerNode();

  const auto supplyPlenums = model.getConcreteModelObjects<AirLoopHVACSupplyPlenum>();
  const auto returnPlenums = model.getConcreteModelObjects<AirLoopHVACReturnPlenum>();
  ASSERT_EQ(1u, supplyPlenums.size());
  ASSERT_EQ(1u, returnPlenums.size());
  const auto supplyPlenumHandle = supplyPlenums.front().handle();
  const auto returnPlenumHandle = returnPlenums.front().handle();

  ASSERT_TRUE(firstTerminal.inletModelObject());
  ASSERT_TRUE(firstTerminal.outletModelObject());
  ASSERT_TRUE(secondTerminal.inletModelObject());
  ASSERT_TRUE(secondTerminal.outletModelObject());
  const auto firstInletHandle = firstTerminal.inletModelObject()->handle();
  const auto firstOutletHandle = firstTerminal.outletModelObject()->handle();
  const auto secondInletHandle = secondTerminal.inletModelObject()->handle();
  const auto secondOutletHandle = secondTerminal.outletModelObject()->handle();

  const auto supplyPlenumOutletsBefore = objectHandles(supplyPlenums.front().outletModelObjects());
  const auto firstOutletIt = std::ranges::find(supplyPlenumOutletsBefore, firstInletHandle);
  ASSERT_NE(supplyPlenumOutletsBefore.end(), firstOutletIt);
  const auto firstPlenumOrdinal = static_cast<std::size_t>(std::distance(supplyPlenumOutletsBefore.begin(), firstOutletIt));
  auto expectedSupplyPlenumOutlets = supplyPlenumOutletsBefore;
  expectedSupplyPlenumOutlets[firstPlenumOrdinal] = firstOutletHandle;

  const auto splitterBefore = objectHandles(airLoop.zoneSplitter().outletModelObjects());
  const auto returnPlenumInletsBefore = objectHandles(returnPlenums.front().inletModelObjects());
  const auto mixerBefore = objectHandles(zoneMixer.inletModelObjects());
  const auto secondEquipmentBefore = objectHandles(secondZone.equipment());
  const auto zonesBefore = zoneHandles(airLoop);
  ASSERT_EQ(1u, splitterBefore.size());
  ASSERT_EQ(2u, supplyPlenumOutletsBefore.size());
  ASSERT_EQ(2u, returnPlenumInletsBefore.size());
  ASSERT_EQ(2u, mixerBefore.size());
  ASSERT_EQ(1u, std::ranges::count(mixerBefore, bypassNode.handle()));

  auto firstAirDistributionUnit = firstTerminal.getImpl<detail::AirTerminalSingleDuctConstantVolumeNoReheat_Impl>()->zoneHVACAirDistributionUnit();
  ASSERT_TRUE(firstAirDistributionUnit);
  const auto firstAirDistributionUnitHandle = firstAirDistributionUnit->handle();

  ASSERT_TRUE(firstTerminal.removeFromLoop());

  EXPECT_TRUE(model.getObject(firstTerminal.handle()));
  EXPECT_FALSE(firstTerminal.inletModelObject());
  EXPECT_FALSE(firstTerminal.outletModelObject());
  EXPECT_FALSE(model.getModelObject<Node>(firstInletHandle));
  EXPECT_TRUE(firstZone.equipment().empty());
  EXPECT_TRUE(model.getObject(firstAirDistributionUnitHandle));
  EXPECT_FALSE(firstAirDistributionUnit->airTerminal());
  EXPECT_FALSE(firstAirDistributionUnit->outletNode());

  const auto remainingSupplyPlenums = model.getConcreteModelObjects<AirLoopHVACSupplyPlenum>();
  const auto remainingReturnPlenums = model.getConcreteModelObjects<AirLoopHVACReturnPlenum>();
  ASSERT_EQ(1u, remainingSupplyPlenums.size());
  ASSERT_EQ(1u, remainingReturnPlenums.size());
  EXPECT_EQ(supplyPlenumHandle, remainingSupplyPlenums.front().handle());
  EXPECT_EQ(returnPlenumHandle, remainingReturnPlenums.front().handle());
  EXPECT_EQ(expectedSupplyPlenumOutlets, objectHandles(remainingSupplyPlenums.front().outletModelObjects()));
  EXPECT_EQ(returnPlenumInletsBefore, objectHandles(remainingReturnPlenums.front().inletModelObjects()));
  EXPECT_EQ(splitterBefore, objectHandles(airLoop.zoneSplitter().outletModelObjects()));
  EXPECT_EQ(mixerBefore, objectHandles(zoneMixer.inletModelObjects()));

  ASSERT_TRUE(secondTerminal.inletModelObject());
  ASSERT_TRUE(secondTerminal.outletModelObject());
  EXPECT_EQ(secondInletHandle, secondTerminal.inletModelObject()->handle());
  EXPECT_EQ(secondOutletHandle, secondTerminal.outletModelObject()->handle());
  EXPECT_EQ(secondEquipmentBefore, objectHandles(secondZone.equipment()));
  EXPECT_EQ(zonesBefore, zoneHandles(airLoop));
  ASSERT_TRUE(unitary.plenumorMixer());
  EXPECT_EQ(zoneMixer, unitary.plenumorMixer()->cast<AirLoopHVACZoneMixer>());
  EXPECT_EQ(bypassNode, unitary.plenumorMixerNode());
  EXPECT_EQ(1u, std::ranges::count(zoneMixer.inletModelObjects(), bypassNode.cast<ModelObject>()));

  const auto report = model.canonicalize();
  EXPECT_EQ(0u, report.errorCount);
}

TEST_F(EPModelFixture, AirLoopHVAC_RemoveReheatTerminalPreservesSharedReturnPlenum) {
  Model model;
  AirLoopHVAC airLoop(model);
  ThermalZone firstZone(model);
  ThermalZone secondZone(model);
  ThermalZone returnPlenumZone(model);
  auto availabilitySchedule = model.alwaysOnDiscreteSchedule();
  CoilHeatingElectric firstCoil(model);
  CoilHeatingElectric secondCoil(model);
  AirTerminalSingleDuctConstantVolumeReheat firstTerminal(model, availabilitySchedule, firstCoil);
  AirTerminalSingleDuctConstantVolumeReheat secondTerminal(model, availabilitySchedule, secondCoil);

  ASSERT_TRUE(airLoop.addBranchForZone(firstZone, firstTerminal));
  ASSERT_TRUE(airLoop.addBranchForZone(secondZone, secondTerminal));
  ASSERT_TRUE(firstZone.setReturnPlenum(returnPlenumZone));
  ASSERT_TRUE(secondZone.setReturnPlenum(returnPlenumZone));

  const auto returnPlenums = model.getConcreteModelObjects<AirLoopHVACReturnPlenum>();
  ASSERT_EQ(1u, returnPlenums.size());
  const auto returnPlenumHandle = returnPlenums.front().handle();
  const auto returnPlenumInletsBefore = objectHandles(returnPlenums.front().inletModelObjects());
  const auto mixerBefore = objectHandles(airLoop.zoneMixer().inletModelObjects());

  ASSERT_TRUE(firstTerminal.inletModelObject());
  ASSERT_TRUE(firstTerminal.outletModelObject());
  ASSERT_TRUE(secondTerminal.inletModelObject());
  ASSERT_TRUE(secondTerminal.outletModelObject());
  const auto firstInletHandle = firstTerminal.inletModelObject()->handle();
  const auto firstOutletHandle = firstTerminal.outletModelObject()->handle();
  const auto secondInletHandle = secondTerminal.inletModelObject()->handle();
  const auto secondOutletHandle = secondTerminal.outletModelObject()->handle();

  const auto splitterBefore = objectHandles(airLoop.zoneSplitter().outletModelObjects());
  const auto firstOutletIt = std::ranges::find(splitterBefore, firstInletHandle);
  ASSERT_NE(splitterBefore.end(), firstOutletIt);
  const auto firstSplitterOrdinal = static_cast<std::size_t>(std::distance(splitterBefore.begin(), firstOutletIt));
  auto expectedSplitter = splitterBefore;
  expectedSplitter[firstSplitterOrdinal] = firstOutletHandle;
  const auto secondEquipmentBefore = objectHandles(secondZone.equipment());
  const auto zonesBefore = zoneHandles(airLoop);

  ASSERT_TRUE(firstTerminal.removeFromLoop());

  EXPECT_TRUE(model.getObject(firstTerminal.handle()));
  EXPECT_TRUE(model.getObject(firstCoil.handle()));
  EXPECT_EQ(firstCoil, firstTerminal.reheatCoil());
  EXPECT_FALSE(firstTerminal.inletModelObject());
  EXPECT_FALSE(firstTerminal.outletModelObject());
  EXPECT_FALSE(model.getModelObject<Node>(firstInletHandle));
  EXPECT_TRUE(firstZone.equipment().empty());
  EXPECT_EQ(expectedSplitter, objectHandles(airLoop.zoneSplitter().outletModelObjects()));

  const auto remainingReturnPlenums = model.getConcreteModelObjects<AirLoopHVACReturnPlenum>();
  ASSERT_EQ(1u, remainingReturnPlenums.size());
  EXPECT_EQ(returnPlenumHandle, remainingReturnPlenums.front().handle());
  EXPECT_EQ(returnPlenumInletsBefore, objectHandles(remainingReturnPlenums.front().inletModelObjects()));
  EXPECT_EQ(mixerBefore, objectHandles(airLoop.zoneMixer().inletModelObjects()));

  ASSERT_TRUE(secondTerminal.inletModelObject());
  ASSERT_TRUE(secondTerminal.outletModelObject());
  EXPECT_EQ(secondInletHandle, secondTerminal.inletModelObject()->handle());
  EXPECT_EQ(secondOutletHandle, secondTerminal.outletModelObject()->handle());
  EXPECT_EQ(secondEquipmentBefore, objectHandles(secondZone.equipment()));
  EXPECT_EQ(zonesBefore, zoneHandles(airLoop));

  const auto report = model.canonicalize();
  EXPECT_EQ(0u, report.errorCount);
}

TEST_F(EPModelFixture, AirLoopHVAC_ReplacesRemovesAndReaddsConstantVolumeReheatTerminalAtSharedSupplyPlenumOutlet) {
  Model model;
  AirLoopHVAC airLoop(model);
  ThermalZone firstZone(model);
  ThermalZone targetZone(model);
  ThermalZone supplyPlenumZone(model);
  ThermalZone returnPlenumZone(model);
  AirTerminalSingleDuctConstantVolumeNoReheat firstTerminal(model);
  AirTerminalSingleDuctConstantVolumeNoReheat originalTerminal(model);
  AirLoopHVACUnitaryHeatCoolVAVChangeoverBypass unitary(model);

  ASSERT_TRUE(airLoop.addBranchForZone(firstZone, firstTerminal));
  ASSERT_TRUE(airLoop.addBranchForZone(targetZone, originalTerminal));
  ASSERT_TRUE(firstZone.setSupplyPlenum(supplyPlenumZone));
  ASSERT_TRUE(targetZone.setSupplyPlenum(supplyPlenumZone));
  ASSERT_TRUE(firstZone.setReturnPlenum(returnPlenumZone));
  ASSERT_TRUE(targetZone.setReturnPlenum(returnPlenumZone));
  auto supplyOutletNode = airLoop.supplyOutletNode();
  ASSERT_TRUE(unitary.addToNode(supplyOutletNode));
  auto zoneMixer = airLoop.zoneMixer();
  ASSERT_TRUE(unitary.setPlenumorMixer(zoneMixer));

  const auto supplyPlenums = model.getConcreteModelObjects<AirLoopHVACSupplyPlenum>();
  const auto returnPlenums = model.getConcreteModelObjects<AirLoopHVACReturnPlenum>();
  ASSERT_EQ(1u, supplyPlenums.size());
  ASSERT_EQ(1u, returnPlenums.size());
  const auto supplyPlenumHandle = supplyPlenums.front().handle();
  const auto returnPlenumHandle = returnPlenums.front().handle();

  ASSERT_TRUE(firstTerminal.inletModelObject());
  ASSERT_TRUE(firstTerminal.outletModelObject());
  ASSERT_TRUE(originalTerminal.outletModelObject());
  const auto firstInletHandle = firstTerminal.inletModelObject()->handle();
  const auto firstOutletHandle = firstTerminal.outletModelObject()->handle();
  auto targetZoneInlet = originalTerminal.outletModelObject()->cast<Node>();
  ASSERT_TRUE(originalTerminal.removeFromLoop());
  ASSERT_TRUE(targetZone.equipment().empty());

  const auto splitterBefore = objectHandles(airLoop.zoneSplitter().outletModelObjects());
  const auto supplyPlenumOutletsBefore = objectHandles(supplyPlenums.front().outletModelObjects());
  const auto returnPlenumInletsBefore = objectHandles(returnPlenums.front().inletModelObjects());
  const auto mixerBefore = objectHandles(zoneMixer.inletModelObjects());
  const auto firstEquipmentBefore = objectHandles(firstZone.equipment());
  const auto targetOutletIt = std::ranges::find(supplyPlenumOutletsBefore, targetZoneInlet.handle());
  ASSERT_NE(supplyPlenumOutletsBefore.end(), targetOutletIt);
  const auto targetPlenumOrdinal = static_cast<std::size_t>(std::distance(supplyPlenumOutletsBefore.begin(), targetOutletIt));
  ASSERT_EQ(1u, targetPlenumOrdinal);
  ASSERT_EQ(1u, splitterBefore.size());
  ASSERT_EQ(2u, supplyPlenumOutletsBefore.size());

  auto availabilitySchedule = model.alwaysOnDiscreteSchedule();
  CoilHeatingElectric replacementCoil(model);
  AirTerminalSingleDuctConstantVolumeReheat replacement(model, availabilitySchedule, replacementCoil);
  ASSERT_TRUE(airLoop.addBranchForZone(targetZone, replacement));
  ASSERT_TRUE(replacement.inletModelObject());
  ASSERT_TRUE(replacement.outletModelObject());
  const auto replacementInletHandle = replacement.inletModelObject()->handle();
  ASSERT_TRUE(replacementCoil.getModelObjectTarget<Node>(openstudio::Coil_Heating_ElectricFields::AirInletNodeName));
  ASSERT_TRUE(replacementCoil.getModelObjectTarget<Node>(openstudio::Coil_Heating_ElectricFields::AirOutletNodeName));
  EXPECT_EQ(replacementInletHandle, replacementCoil.getModelObjectTarget<Node>(openstudio::Coil_Heating_ElectricFields::AirInletNodeName)->handle());
  EXPECT_EQ(targetZoneInlet.handle(),
            replacementCoil.getModelObjectTarget<Node>(openstudio::Coil_Heating_ElectricFields::AirOutletNodeName)->handle());

  auto expectedSupplyPlenumOutlets = supplyPlenumOutletsBefore;
  expectedSupplyPlenumOutlets[targetPlenumOrdinal] = replacement.inletModelObject()->handle();
  const auto remainingSupplyPlenums = model.getConcreteModelObjects<AirLoopHVACSupplyPlenum>();
  const auto remainingReturnPlenums = model.getConcreteModelObjects<AirLoopHVACReturnPlenum>();
  ASSERT_EQ(1u, remainingSupplyPlenums.size());
  ASSERT_EQ(1u, remainingReturnPlenums.size());
  EXPECT_EQ(supplyPlenumHandle, remainingSupplyPlenums.front().handle());
  EXPECT_EQ(returnPlenumHandle, remainingReturnPlenums.front().handle());
  EXPECT_EQ(expectedSupplyPlenumOutlets, objectHandles(remainingSupplyPlenums.front().outletModelObjects()));
  EXPECT_EQ(returnPlenumInletsBefore, objectHandles(remainingReturnPlenums.front().inletModelObjects()));
  EXPECT_EQ(splitterBefore, objectHandles(airLoop.zoneSplitter().outletModelObjects()));
  EXPECT_EQ(mixerBefore, objectHandles(zoneMixer.inletModelObjects()));

  ASSERT_TRUE(firstTerminal.inletModelObject());
  ASSERT_TRUE(firstTerminal.outletModelObject());
  EXPECT_EQ(firstInletHandle, firstTerminal.inletModelObject()->handle());
  EXPECT_EQ(firstOutletHandle, firstTerminal.outletModelObject()->handle());
  EXPECT_EQ(firstEquipmentBefore, objectHandles(firstZone.equipment()));
  ASSERT_EQ(1u, targetZone.equipment().size());
  EXPECT_EQ(replacement.cast<ModelObject>(), targetZone.equipment().front());
  EXPECT_EQ(targetZoneInlet.handle(), replacement.outletModelObject()->handle());

  ASSERT_TRUE(replacement.removeFromLoop());

  EXPECT_EQ(supplyPlenumOutletsBefore, objectHandles(supplyPlenums.front().outletModelObjects()));
  EXPECT_EQ(returnPlenumInletsBefore, objectHandles(returnPlenums.front().inletModelObjects()));
  EXPECT_EQ(splitterBefore, objectHandles(airLoop.zoneSplitter().outletModelObjects()));
  EXPECT_EQ(mixerBefore, objectHandles(zoneMixer.inletModelObjects()));
  EXPECT_FALSE(model.getObject(replacementInletHandle));
  EXPECT_FALSE(replacement.inletModelObject());
  EXPECT_FALSE(replacement.outletModelObject());
  EXPECT_FALSE(replacementCoil.getModelObjectTarget<Node>(openstudio::Coil_Heating_ElectricFields::AirInletNodeName));
  EXPECT_FALSE(replacementCoil.getModelObjectTarget<Node>(openstudio::Coil_Heating_ElectricFields::AirOutletNodeName));
  EXPECT_TRUE(targetZone.equipment().empty());
  ASSERT_TRUE(firstTerminal.inletModelObject());
  ASSERT_TRUE(firstTerminal.outletModelObject());
  EXPECT_EQ(firstInletHandle, firstTerminal.inletModelObject()->handle());
  EXPECT_EQ(firstOutletHandle, firstTerminal.outletModelObject()->handle());

  ASSERT_TRUE(airLoop.addBranchForZone(targetZone, replacement));

  ASSERT_TRUE(replacement.inletModelObject());
  ASSERT_TRUE(replacement.outletModelObject());
  auto expectedReattachedSupplyPlenumOutlets = supplyPlenumOutletsBefore;
  expectedReattachedSupplyPlenumOutlets[targetPlenumOrdinal] = replacement.inletModelObject()->handle();
  EXPECT_EQ(expectedReattachedSupplyPlenumOutlets, objectHandles(supplyPlenums.front().outletModelObjects()));
  EXPECT_EQ(returnPlenumInletsBefore, objectHandles(returnPlenums.front().inletModelObjects()));
  EXPECT_EQ(splitterBefore, objectHandles(airLoop.zoneSplitter().outletModelObjects()));
  EXPECT_EQ(mixerBefore, objectHandles(zoneMixer.inletModelObjects()));
  ASSERT_EQ(1u, targetZone.equipment().size());
  EXPECT_EQ(replacement.cast<ModelObject>(), targetZone.equipment().front());
  EXPECT_EQ(targetZoneInlet.handle(), replacement.outletModelObject()->handle());
  ASSERT_TRUE(replacementCoil.getModelObjectTarget<Node>(openstudio::Coil_Heating_ElectricFields::AirInletNodeName));
  ASSERT_TRUE(replacementCoil.getModelObjectTarget<Node>(openstudio::Coil_Heating_ElectricFields::AirOutletNodeName));
  EXPECT_EQ(replacement.inletModelObject()->handle(),
            replacementCoil.getModelObjectTarget<Node>(openstudio::Coil_Heating_ElectricFields::AirInletNodeName)->handle());
  EXPECT_EQ(targetZoneInlet.handle(),
            replacementCoil.getModelObjectTarget<Node>(openstudio::Coil_Heating_ElectricFields::AirOutletNodeName)->handle());

  const auto report = model.canonicalize();
  EXPECT_EQ(0u, report.errorCount);
}

TEST_F(EPModelFixture, AirLoopHVAC_RefusesMalformedConstantVolumeReheatRemovalBeforeDetachingSharedPlenums) {
  Model model;
  AirLoopHVAC airLoop(model);
  PlantLoop plantLoop(model);
  ThermalZone firstZone(model);
  ThermalZone targetZone(model);
  ThermalZone supplyPlenumZone(model);
  ThermalZone returnPlenumZone(model);
  AirTerminalSingleDuctConstantVolumeNoReheat firstTerminal(model);
  auto availabilitySchedule = model.alwaysOnDiscreteSchedule();
  CoilHeatingWater targetCoil(model);
  AirTerminalSingleDuctConstantVolumeReheat targetTerminal(model, availabilitySchedule, targetCoil);
  ZoneHVACAirDistributionUnit targetADU(model);
  auto targetADUImpl = targetADU.getImpl<detail::ZoneHVACAirDistributionUnit_Impl>();
  ASSERT_TRUE(targetADUImpl);
  ASSERT_TRUE(targetADUImpl->setAirTerminal(targetTerminal.cast<ModelObject>()));

  ASSERT_TRUE(airLoop.addBranchForZone(firstZone, firstTerminal));
  ASSERT_TRUE(airLoop.addBranchForZone(targetZone, targetTerminal));
  ASSERT_TRUE(plantLoop.addDemandBranchForComponent(targetCoil));
  ASSERT_TRUE(firstZone.setSupplyPlenum(supplyPlenumZone));
  ASSERT_TRUE(targetZone.setSupplyPlenum(supplyPlenumZone));
  ASSERT_TRUE(firstZone.setReturnPlenum(returnPlenumZone));
  ASSERT_TRUE(targetZone.setReturnPlenum(returnPlenumZone));
  const auto supplyPlenums = model.getConcreteModelObjects<AirLoopHVACSupplyPlenum>();
  const auto returnPlenums = model.getConcreteModelObjects<AirLoopHVACReturnPlenum>();
  ASSERT_EQ(1u, supplyPlenums.size());
  ASSERT_EQ(1u, returnPlenums.size());
  ASSERT_TRUE(targetTerminal.inletModelObject());
  ASSERT_TRUE(targetTerminal.outletModelObject());
  ASSERT_TRUE(targetCoil.waterInletModelObject());
  ASSERT_TRUE(targetCoil.waterOutletModelObject());

  Node foreignCoilInlet(model);
  ASSERT_TRUE(targetCoil.setPointer(openstudio::Coil_Heating_WaterFields::AirInletNodeName, foreignCoilInlet.handle()));

  const auto handlesBefore = workspaceHandles(model);
  const auto splitterBefore = objectHandles(airLoop.zoneSplitter().outletModelObjects());
  const auto mixerBefore = objectHandles(airLoop.zoneMixer().inletModelObjects());
  const auto supplyPlenumOutletsBefore = objectHandles(supplyPlenums.front().outletModelObjects());
  const auto returnPlenumInletsBefore = objectHandles(returnPlenums.front().inletModelObjects());
  const auto firstEquipmentBefore = objectHandles(firstZone.equipment());
  const auto targetEquipmentBefore = objectHandles(targetZone.equipment());
  const auto plantComponentsBefore = plantLoop.demandComponents();
  const auto targetTerminalHandle = targetTerminal.handle();
  const auto targetCoilHandle = targetCoil.handle();
  const auto supplyPlenumHandle = supplyPlenums.front().handle();
  const auto returnPlenumHandle = returnPlenums.front().handle();
  const auto terminalInletHandle = targetTerminal.inletModelObject()->handle();
  const auto terminalOutletHandle = targetTerminal.outletModelObject()->handle();
  ASSERT_TRUE(targetADU.airTerminal());
  ASSERT_TRUE(targetADU.outletNode());
  const auto targetADUOutletHandle = targetADU.outletNode()->handle();

  EXPECT_FALSE(targetTerminal.isRemovable());
  EXPECT_FALSE(airLoop.removeBranchForZone(targetZone));

  EXPECT_EQ(handlesBefore, workspaceHandles(model));
  EXPECT_EQ(splitterBefore, objectHandles(airLoop.zoneSplitter().outletModelObjects()));
  EXPECT_EQ(mixerBefore, objectHandles(airLoop.zoneMixer().inletModelObjects()));
  ASSERT_EQ(1u, model.getConcreteModelObjects<AirLoopHVACSupplyPlenum>().size());
  ASSERT_EQ(1u, model.getConcreteModelObjects<AirLoopHVACReturnPlenum>().size());
  EXPECT_EQ(supplyPlenumHandle, model.getConcreteModelObjects<AirLoopHVACSupplyPlenum>().front().handle());
  EXPECT_EQ(returnPlenumHandle, model.getConcreteModelObjects<AirLoopHVACReturnPlenum>().front().handle());
  EXPECT_EQ(supplyPlenumOutletsBefore, objectHandles(supplyPlenums.front().outletModelObjects()));
  EXPECT_EQ(returnPlenumInletsBefore, objectHandles(returnPlenums.front().inletModelObjects()));
  EXPECT_EQ(firstEquipmentBefore, objectHandles(firstZone.equipment()));
  EXPECT_EQ(targetEquipmentBefore, objectHandles(targetZone.equipment()));
  EXPECT_EQ(plantComponentsBefore, plantLoop.demandComponents());
  EXPECT_TRUE(model.getObject(targetTerminalHandle));
  EXPECT_TRUE(model.getObject(targetCoilHandle));
  ASSERT_TRUE(targetTerminal.inletModelObject());
  ASSERT_TRUE(targetTerminal.outletModelObject());
  EXPECT_EQ(terminalInletHandle, targetTerminal.inletModelObject()->handle());
  EXPECT_EQ(terminalOutletHandle, targetTerminal.outletModelObject()->handle());
  ASSERT_TRUE(targetCoil.plantLoop());
  EXPECT_EQ(plantLoop.handle(), targetCoil.plantLoop()->handle());
  ASSERT_TRUE(targetADU.airTerminal());
  ASSERT_TRUE(targetADU.outletNode());
  EXPECT_EQ(targetTerminalHandle, targetADU.airTerminal()->handle());
  EXPECT_EQ(targetADUOutletHandle, targetADU.outletNode()->handle());
}

TEST_F(EPModelFixture, AirLoopHVAC_ReplacesVAVHeatAndCoolTerminalAtSharedSupplyPlenumOutlet) {
  Model model;
  AirLoopHVAC airLoop(model);
  ThermalZone firstZone(model);
  ThermalZone targetZone(model);
  ThermalZone supplyPlenumZone(model);
  AirTerminalSingleDuctConstantVolumeNoReheat firstTerminal(model);
  AirTerminalSingleDuctConstantVolumeNoReheat originalTerminal(model);

  ASSERT_TRUE(airLoop.addBranchForZone(firstZone, firstTerminal));
  ASSERT_TRUE(airLoop.addBranchForZone(targetZone, originalTerminal));
  ASSERT_TRUE(firstZone.setSupplyPlenum(supplyPlenumZone));
  ASSERT_TRUE(targetZone.setSupplyPlenum(supplyPlenumZone));
  const auto supplyPlenums = model.getConcreteModelObjects<AirLoopHVACSupplyPlenum>();
  ASSERT_EQ(1u, supplyPlenums.size());

  ASSERT_TRUE(firstTerminal.inletModelObject());
  ASSERT_TRUE(firstTerminal.outletModelObject());
  ASSERT_TRUE(originalTerminal.outletModelObject());
  const auto firstInletHandle = firstTerminal.inletModelObject()->handle();
  const auto firstOutletHandle = firstTerminal.outletModelObject()->handle();
  const auto targetZoneInlet = originalTerminal.outletModelObject()->cast<Node>();
  ASSERT_TRUE(originalTerminal.removeFromLoop());

  const auto splitterBefore = objectHandles(airLoop.zoneSplitter().outletModelObjects());
  const auto mixerBefore = objectHandles(airLoop.zoneMixer().inletModelObjects());
  const auto supplyPlenumOutletsBefore = objectHandles(supplyPlenums.front().outletModelObjects());
  const auto targetOutletIt = std::ranges::find(supplyPlenumOutletsBefore, targetZoneInlet.handle());
  ASSERT_NE(supplyPlenumOutletsBefore.end(), targetOutletIt);
  const auto targetPlenumOrdinal = static_cast<std::size_t>(std::distance(supplyPlenumOutletsBefore.begin(), targetOutletIt));
  ASSERT_EQ(1u, targetPlenumOrdinal);
  ASSERT_EQ(1u, splitterBefore.size());

  CoilHeatingElectric replacementCoil(model);
  AirTerminalSingleDuctVAVHeatAndCoolReheat replacement(model, replacementCoil);
  ASSERT_TRUE(airLoop.addBranchForZone(targetZone, replacement));
  ASSERT_TRUE(replacement.inletModelObject());
  ASSERT_TRUE(replacement.outletModelObject());

  auto expectedSupplyPlenumOutlets = supplyPlenumOutletsBefore;
  expectedSupplyPlenumOutlets[targetPlenumOrdinal] = replacement.inletModelObject()->handle();
  EXPECT_EQ(expectedSupplyPlenumOutlets, objectHandles(supplyPlenums.front().outletModelObjects()));
  EXPECT_EQ(splitterBefore, objectHandles(airLoop.zoneSplitter().outletModelObjects()));
  EXPECT_EQ(mixerBefore, objectHandles(airLoop.zoneMixer().inletModelObjects()));
  ASSERT_TRUE(firstTerminal.inletModelObject());
  ASSERT_TRUE(firstTerminal.outletModelObject());
  EXPECT_EQ(firstInletHandle, firstTerminal.inletModelObject()->handle());
  EXPECT_EQ(firstOutletHandle, firstTerminal.outletModelObject()->handle());
  ASSERT_EQ(1u, targetZone.equipment().size());
  EXPECT_EQ(replacement.cast<ModelObject>(), targetZone.equipment().front());
  EXPECT_EQ(targetZoneInlet.handle(), replacement.outletModelObject()->handle());

  const auto report = model.canonicalize();
  EXPECT_EQ(0u, report.errorCount);
}

TEST_F(EPModelFixture, AirLoopHVAC_ReplacesVAVReheatTerminalAtSharedSupplyPlenumOutlet) {
  Model model;
  AirLoopHVAC airLoop(model);
  ThermalZone firstZone(model);
  ThermalZone targetZone(model);
  ThermalZone supplyPlenumZone(model);
  AirTerminalSingleDuctConstantVolumeNoReheat firstTerminal(model);
  AirTerminalSingleDuctConstantVolumeNoReheat originalTerminal(model);

  ASSERT_TRUE(airLoop.addBranchForZone(firstZone, firstTerminal));
  ASSERT_TRUE(airLoop.addBranchForZone(targetZone, originalTerminal));
  ASSERT_TRUE(firstZone.setSupplyPlenum(supplyPlenumZone));
  ASSERT_TRUE(targetZone.setSupplyPlenum(supplyPlenumZone));
  const auto supplyPlenums = model.getConcreteModelObjects<AirLoopHVACSupplyPlenum>();
  ASSERT_EQ(1u, supplyPlenums.size());

  ASSERT_TRUE(firstTerminal.inletModelObject());
  ASSERT_TRUE(firstTerminal.outletModelObject());
  ASSERT_TRUE(originalTerminal.outletModelObject());
  const auto firstInletHandle = firstTerminal.inletModelObject()->handle();
  const auto firstOutletHandle = firstTerminal.outletModelObject()->handle();
  auto targetZoneInlet = originalTerminal.outletModelObject()->cast<Node>();
  ASSERT_TRUE(originalTerminal.removeFromLoop());
  ASSERT_TRUE(targetZone.equipment().empty());

  const auto splitterBefore = objectHandles(airLoop.zoneSplitter().outletModelObjects());
  const auto mixerBefore = objectHandles(airLoop.zoneMixer().inletModelObjects());
  const auto supplyPlenumOutletsBefore = objectHandles(supplyPlenums.front().outletModelObjects());
  const auto firstEquipmentBefore = objectHandles(firstZone.equipment());
  const auto targetOutletIt = std::ranges::find(supplyPlenumOutletsBefore, targetZoneInlet.handle());
  ASSERT_NE(supplyPlenumOutletsBefore.end(), targetOutletIt);
  const auto targetPlenumOrdinal = static_cast<std::size_t>(std::distance(supplyPlenumOutletsBefore.begin(), targetOutletIt));
  ASSERT_EQ(1u, targetPlenumOrdinal);
  ASSERT_EQ(1u, splitterBefore.size());
  ASSERT_EQ(2u, supplyPlenumOutletsBefore.size());

  auto availabilitySchedule = model.alwaysOnDiscreteSchedule();
  CoilHeatingElectric replacementCoil(model);
  AirTerminalSingleDuctVAVReheat replacement(model, availabilitySchedule, replacementCoil);
  ASSERT_TRUE(airLoop.addBranchForZone(targetZone, replacement));
  ASSERT_TRUE(replacement.inletModelObject());
  ASSERT_TRUE(replacement.outletModelObject());

  auto expectedSupplyPlenumOutlets = supplyPlenumOutletsBefore;
  expectedSupplyPlenumOutlets[targetPlenumOrdinal] = replacement.inletModelObject()->handle();
  EXPECT_EQ(expectedSupplyPlenumOutlets, objectHandles(supplyPlenums.front().outletModelObjects()));
  EXPECT_EQ(splitterBefore, objectHandles(airLoop.zoneSplitter().outletModelObjects()));
  EXPECT_EQ(mixerBefore, objectHandles(airLoop.zoneMixer().inletModelObjects()));
  ASSERT_TRUE(firstTerminal.inletModelObject());
  ASSERT_TRUE(firstTerminal.outletModelObject());
  EXPECT_EQ(firstInletHandle, firstTerminal.inletModelObject()->handle());
  EXPECT_EQ(firstOutletHandle, firstTerminal.outletModelObject()->handle());
  EXPECT_EQ(firstEquipmentBefore, objectHandles(firstZone.equipment()));
  ASSERT_EQ(1u, targetZone.equipment().size());
  EXPECT_EQ(replacement.cast<ModelObject>(), targetZone.equipment().front());
  EXPECT_EQ(targetZoneInlet.handle(), replacement.outletModelObject()->handle());

  const auto damperOutlet = replacement.getModelObjectTarget<Node>(openstudio::AirTerminal_SingleDuct_VAV_ReheatFields::DamperAirOutletNodeName);
  const auto coilInlet = replacementCoil.getModelObjectTarget<Node>(openstudio::Coil_Heating_ElectricFields::AirInletNodeName);
  const auto coilOutlet = replacementCoil.getModelObjectTarget<Node>(openstudio::Coil_Heating_ElectricFields::AirOutletNodeName);
  ASSERT_TRUE(damperOutlet);
  ASSERT_TRUE(coilInlet);
  ASSERT_TRUE(coilOutlet);
  EXPECT_EQ(damperOutlet->handle(), coilInlet->handle());
  EXPECT_EQ(targetZoneInlet.handle(), coilOutlet->handle());
  EXPECT_EQ(replacementCoil.iddObject().name(),
            replacement.getString(openstudio::AirTerminal_SingleDuct_VAV_ReheatFields::ReheatCoilObjectType, true).value_or(""));

  const auto report = model.canonicalize();
  EXPECT_EQ(0u, report.errorCount);
}

TEST_F(EPModelFixture, AirLoopHVAC_RemovesAndReaddsVAVReheatTerminalAtSharedSupplyPlenumOutlet) {
  Model model;
  AirLoopHVAC airLoop(model);
  PlantLoop plantLoop(model);
  ThermalZone firstZone(model);
  ThermalZone targetZone(model);
  ThermalZone supplyPlenumZone(model);
  AirTerminalSingleDuctConstantVolumeNoReheat firstTerminal(model);
  AirTerminalSingleDuctConstantVolumeNoReheat originalTerminal(model);

  ASSERT_TRUE(airLoop.addBranchForZone(firstZone, firstTerminal));
  ASSERT_TRUE(airLoop.addBranchForZone(targetZone, originalTerminal));
  ASSERT_TRUE(firstZone.setSupplyPlenum(supplyPlenumZone));
  ASSERT_TRUE(targetZone.setSupplyPlenum(supplyPlenumZone));
  const auto supplyPlenums = model.getConcreteModelObjects<AirLoopHVACSupplyPlenum>();
  ASSERT_EQ(1u, supplyPlenums.size());
  ASSERT_TRUE(firstTerminal.inletModelObject());
  ASSERT_TRUE(firstTerminal.outletModelObject());
  ASSERT_TRUE(originalTerminal.outletModelObject());

  const auto firstInletHandle = firstTerminal.inletModelObject()->handle();
  const auto firstOutletHandle = firstTerminal.outletModelObject()->handle();
  auto targetZoneInlet = originalTerminal.outletModelObject()->cast<Node>();
  ASSERT_TRUE(originalTerminal.removeFromLoop());

  const auto splitterBaseline = objectHandles(airLoop.zoneSplitter().outletModelObjects());
  const auto mixerBaseline = objectHandles(airLoop.zoneMixer().inletModelObjects());
  const auto plenumBaseline = objectHandles(supplyPlenums.front().outletModelObjects());
  const auto targetOutletIt = std::ranges::find(plenumBaseline, targetZoneInlet.handle());
  ASSERT_NE(plenumBaseline.end(), targetOutletIt);
  const auto targetPlenumOrdinal = static_cast<std::size_t>(std::distance(plenumBaseline.begin(), targetOutletIt));
  ASSERT_EQ(1u, targetPlenumOrdinal);

  auto availabilitySchedule = model.alwaysOnDiscreteSchedule();
  CoilHeatingWater reheatCoil(model);
  AirTerminalSingleDuctVAVReheat terminal(model, availabilitySchedule, reheatCoil);
  ZoneHVACAirDistributionUnit adu(model);
  auto aduImpl = adu.getImpl<detail::ZoneHVACAirDistributionUnit_Impl>();
  ASSERT_TRUE(aduImpl);
  ASSERT_TRUE(aduImpl->setAirTerminal(terminal.cast<ModelObject>()));
  ASSERT_TRUE(airLoop.addBranchForZone(targetZone, terminal));
  ASSERT_TRUE(plantLoop.addDemandBranchForComponent(reheatCoil));

  ASSERT_TRUE(terminal.inletModelObject());
  ASSERT_TRUE(terminal.outletModelObject());
  const auto terminalInletHandle = terminal.inletModelObject()->handle();
  const auto damperOutlet = terminal.getModelObjectTarget<Node>(openstudio::AirTerminal_SingleDuct_VAV_ReheatFields::DamperAirOutletNodeName);
  const auto coilInlet = reheatCoil.getModelObjectTarget<Node>(openstudio::Coil_Heating_WaterFields::AirInletNodeName);
  const auto coilOutlet = reheatCoil.getModelObjectTarget<Node>(openstudio::Coil_Heating_WaterFields::AirOutletNodeName);
  ASSERT_TRUE(damperOutlet);
  ASSERT_TRUE(coilInlet);
  ASSERT_TRUE(coilOutlet);
  EXPECT_FALSE(reheatCoil.controllerWaterCoil());
  EXPECT_EQ(damperOutlet->handle(), coilInlet->handle());
  EXPECT_EQ(targetZoneInlet.handle(), coilOutlet->handle());
  EXPECT_EQ(2u, damperOutlet->sources().size());

  auto expectedAttachedPlenum = plenumBaseline;
  expectedAttachedPlenum[targetPlenumOrdinal] = terminalInletHandle;
  EXPECT_EQ(expectedAttachedPlenum, objectHandles(supplyPlenums.front().outletModelObjects()));

  ASSERT_TRUE(terminal.removeFromLoop());

  EXPECT_EQ(plenumBaseline, objectHandles(supplyPlenums.front().outletModelObjects()));
  EXPECT_EQ(splitterBaseline, objectHandles(airLoop.zoneSplitter().outletModelObjects()));
  EXPECT_EQ(mixerBaseline, objectHandles(airLoop.zoneMixer().inletModelObjects()));
  ASSERT_TRUE(firstTerminal.inletModelObject());
  ASSERT_TRUE(firstTerminal.outletModelObject());
  EXPECT_EQ(firstInletHandle, firstTerminal.inletModelObject()->handle());
  EXPECT_EQ(firstOutletHandle, firstTerminal.outletModelObject()->handle());
  EXPECT_FALSE(model.getObject(terminalInletHandle));
  EXPECT_TRUE(targetZone.equipment().empty());
  EXPECT_FALSE(adu.airTerminal());
  EXPECT_FALSE(adu.outletNode());
  EXPECT_FALSE(terminal.inletModelObject());
  EXPECT_FALSE(terminal.outletModelObject());
  EXPECT_TRUE(model.getObject(terminal.handle()));
  EXPECT_TRUE(model.getObject(reheatCoil.handle()));
  EXPECT_FALSE(reheatCoil.plantLoop());
  EXPECT_FALSE(reheatCoil.controllerWaterCoil());
  EXPECT_EQ(reheatCoil.handle(), terminal.reheatCoil().handle());
  const auto retainedDamperOutlet = terminal.getModelObjectTarget<Node>(openstudio::AirTerminal_SingleDuct_VAV_ReheatFields::DamperAirOutletNodeName);
  const auto retainedCoilInlet = reheatCoil.getModelObjectTarget<Node>(openstudio::Coil_Heating_WaterFields::AirInletNodeName);
  ASSERT_TRUE(retainedDamperOutlet);
  ASSERT_TRUE(retainedCoilInlet);
  EXPECT_EQ(damperOutlet->handle(), retainedDamperOutlet->handle());
  EXPECT_EQ(damperOutlet->handle(), retainedCoilInlet->handle());
  EXPECT_FALSE(reheatCoil.getModelObjectTarget<Node>(openstudio::Coil_Heating_WaterFields::AirOutletNodeName));

  ASSERT_TRUE(aduImpl->setAirTerminal(terminal.cast<ModelObject>()));
  ASSERT_TRUE(airLoop.addBranchForZone(targetZone, terminal));

  ASSERT_TRUE(terminal.inletModelObject());
  ASSERT_TRUE(terminal.outletModelObject());
  auto expectedReattachedPlenum = plenumBaseline;
  expectedReattachedPlenum[targetPlenumOrdinal] = terminal.inletModelObject()->handle();
  EXPECT_EQ(expectedReattachedPlenum, objectHandles(supplyPlenums.front().outletModelObjects()));
  EXPECT_EQ(splitterBaseline, objectHandles(airLoop.zoneSplitter().outletModelObjects()));
  EXPECT_EQ(mixerBaseline, objectHandles(airLoop.zoneMixer().inletModelObjects()));
  EXPECT_EQ(targetZoneInlet.handle(), terminal.outletModelObject()->handle());
  ASSERT_TRUE(adu.airTerminal());
  ASSERT_TRUE(adu.outletNode());
  EXPECT_EQ(terminal.handle(), adu.airTerminal()->handle());
  EXPECT_EQ(targetZoneInlet.handle(), adu.outletNode()->handle());
  ASSERT_EQ(1u, targetZone.equipment().size());
  EXPECT_EQ(terminal.cast<ModelObject>(), targetZone.equipment().front());

  const auto reattachedDamperOutlet =
    terminal.getModelObjectTarget<Node>(openstudio::AirTerminal_SingleDuct_VAV_ReheatFields::DamperAirOutletNodeName);
  const auto reattachedCoilInlet = reheatCoil.getModelObjectTarget<Node>(openstudio::Coil_Heating_WaterFields::AirInletNodeName);
  const auto reattachedCoilOutlet = reheatCoil.getModelObjectTarget<Node>(openstudio::Coil_Heating_WaterFields::AirOutletNodeName);
  ASSERT_TRUE(reattachedDamperOutlet);
  ASSERT_TRUE(reattachedCoilInlet);
  ASSERT_TRUE(reattachedCoilOutlet);
  EXPECT_EQ(damperOutlet->handle(), reattachedDamperOutlet->handle());
  EXPECT_EQ(damperOutlet->handle(), reattachedCoilInlet->handle());
  EXPECT_EQ(targetZoneInlet.handle(), reattachedCoilOutlet->handle());
  EXPECT_FALSE(reheatCoil.plantLoop());

  const auto report = model.canonicalize();
  EXPECT_EQ(0u, report.errorCount);
}

TEST_F(EPModelFixture, AirLoopHVAC_ReplacesVAVNoReheatTerminalAtSharedSupplyPlenumOutlet) {
  expectTerminalReplacementAtSecondSupplyPlenumOutlet<AirTerminalSingleDuctVAVNoReheat>();
}

TEST_F(EPModelFixture, AirLoopHVAC_ReplacesVAVHeatAndCoolNoReheatTerminalAtSharedSupplyPlenumOutlet) {
  expectTerminalReplacementAtSecondSupplyPlenumOutlet<AirTerminalSingleDuctVAVHeatAndCoolNoReheat>();
}

TEST_F(EPModelFixture, AirLoopHVAC_SupplyPlenumTerminalReplacementRollsBackAndRetries) {
  Model model;
  AirLoopHVAC airLoop(model);
  ThermalZone firstZone(model);
  ThermalZone targetZone(model);
  ThermalZone supplyPlenumZone(model);
  AirTerminalSingleDuctConstantVolumeNoReheat firstTerminal(model);
  AirTerminalSingleDuctConstantVolumeNoReheat originalTerminal(model);

  ASSERT_TRUE(airLoop.addBranchForZone(firstZone, firstTerminal));
  ASSERT_TRUE(airLoop.addBranchForZone(targetZone, originalTerminal));
  ASSERT_TRUE(firstZone.setSupplyPlenum(supplyPlenumZone));
  ASSERT_TRUE(targetZone.setSupplyPlenum(supplyPlenumZone));
  const auto supplyPlenums = model.getConcreteModelObjects<AirLoopHVACSupplyPlenum>();
  ASSERT_EQ(1u, supplyPlenums.size());
  ASSERT_TRUE(originalTerminal.outletModelObject());
  auto targetZoneInlet = originalTerminal.outletModelObject()->cast<Node>();
  ASSERT_TRUE(originalTerminal.removeFromLoop());

  auto availabilitySchedule = model.alwaysOnDiscreteSchedule();
  CoilHeatingElectric replacementCoil(model);
  AirTerminalSingleDuctConstantVolumeReheat replacement(model, availabilitySchedule, replacementCoil);
  ZoneHVACAirDistributionUnit adu(model);
  auto aduImpl = adu.getImpl<detail::ZoneHVACAirDistributionUnit_Impl>();
  ASSERT_TRUE(aduImpl);
  ASSERT_TRUE(aduImpl->setAirTerminal(replacement.cast<ModelObject>()));

  const auto handlesBefore = workspaceHandles(model);
  const auto splitterBefore = objectHandles(airLoop.zoneSplitter().outletModelObjects());
  const auto mixerBefore = objectHandles(airLoop.zoneMixer().inletModelObjects());
  const auto supplyPlenumOutletsBefore = objectHandles(supplyPlenums.front().outletModelObjects());
  const auto firstEquipmentBefore = objectHandles(firstZone.equipment());
  const auto targetOutletIt = std::ranges::find(supplyPlenumOutletsBefore, targetZoneInlet.handle());
  ASSERT_NE(supplyPlenumOutletsBefore.end(), targetOutletIt);
  const auto targetPlenumOrdinal = static_cast<std::size_t>(std::distance(supplyPlenumOutletsBefore.begin(), targetOutletIt));
  ASSERT_EQ(1u, targetPlenumOrdinal);

  {
    test::ScopedTestFailure failure(model, detail::TestFailurePoint::SingleDuctTerminalAfterAirDistributionUnitUpdate);
    EXPECT_FALSE(replacement.addToNode(targetZoneInlet));
  }

  EXPECT_EQ(handlesBefore, workspaceHandles(model));
  EXPECT_EQ(splitterBefore, objectHandles(airLoop.zoneSplitter().outletModelObjects()));
  EXPECT_EQ(mixerBefore, objectHandles(airLoop.zoneMixer().inletModelObjects()));
  EXPECT_EQ(supplyPlenumOutletsBefore, objectHandles(supplyPlenums.front().outletModelObjects()));
  EXPECT_EQ(firstEquipmentBefore, objectHandles(firstZone.equipment()));
  EXPECT_TRUE(targetZone.equipment().empty());
  EXPECT_FALSE(replacement.inletModelObject());
  EXPECT_FALSE(replacement.outletModelObject());
  EXPECT_FALSE(replacement.airLoopHVAC());
  EXPECT_FALSE(adu.outletNode());

  ASSERT_TRUE(airLoop.addBranchForZone(targetZone, replacement));
  ASSERT_TRUE(replacement.inletModelObject());
  ASSERT_TRUE(replacement.outletModelObject());
  auto expectedSupplyPlenumOutlets = supplyPlenumOutletsBefore;
  expectedSupplyPlenumOutlets[targetPlenumOrdinal] = replacement.inletModelObject()->handle();
  EXPECT_EQ(expectedSupplyPlenumOutlets, objectHandles(supplyPlenums.front().outletModelObjects()));
  EXPECT_EQ(targetZoneInlet.handle(), replacement.outletModelObject()->handle());
  ASSERT_TRUE(adu.outletNode());
  EXPECT_EQ(targetZoneInlet.handle(), adu.outletNode()->handle());
  ASSERT_EQ(1u, targetZone.equipment().size());
  EXPECT_EQ(replacement.cast<ModelObject>(), targetZone.equipment().front());

  const auto report = model.canonicalize();
  EXPECT_EQ(0u, report.errorCount);
}

TEST_F(EPModelFixture, AirLoopHVAC_VAVSupplyPlenumTerminalReplacementRollsBackAndRetries) {
  Model model;
  AirLoopHVAC airLoop(model);
  ThermalZone firstZone(model);
  ThermalZone targetZone(model);
  ThermalZone supplyPlenumZone(model);
  AirTerminalSingleDuctConstantVolumeNoReheat firstTerminal(model);
  AirTerminalSingleDuctConstantVolumeNoReheat originalTerminal(model);

  ASSERT_TRUE(airLoop.addBranchForZone(firstZone, firstTerminal));
  ASSERT_TRUE(airLoop.addBranchForZone(targetZone, originalTerminal));
  ASSERT_TRUE(firstZone.setSupplyPlenum(supplyPlenumZone));
  ASSERT_TRUE(targetZone.setSupplyPlenum(supplyPlenumZone));
  const auto supplyPlenums = model.getConcreteModelObjects<AirLoopHVACSupplyPlenum>();
  ASSERT_EQ(1u, supplyPlenums.size());
  ASSERT_TRUE(originalTerminal.outletModelObject());
  auto targetZoneInlet = originalTerminal.outletModelObject()->cast<Node>();
  ASSERT_TRUE(originalTerminal.removeFromLoop());

  CoilHeatingElectric replacementCoil(model);
  AirTerminalSingleDuctVAVHeatAndCoolReheat replacement(model, replacementCoil);
  ZoneHVACAirDistributionUnit adu(model);
  auto aduImpl = adu.getImpl<detail::ZoneHVACAirDistributionUnit_Impl>();
  ASSERT_TRUE(aduImpl);
  ASSERT_TRUE(aduImpl->setAirTerminal(replacement.cast<ModelObject>()));

  const auto handlesBefore = workspaceHandles(model);
  const auto splitterBefore = objectHandles(airLoop.zoneSplitter().outletModelObjects());
  const auto mixerBefore = objectHandles(airLoop.zoneMixer().inletModelObjects());
  const auto supplyPlenumOutletsBefore = objectHandles(supplyPlenums.front().outletModelObjects());
  const auto firstEquipmentBefore = objectHandles(firstZone.equipment());
  const auto targetOutletIt = std::ranges::find(supplyPlenumOutletsBefore, targetZoneInlet.handle());
  ASSERT_NE(supplyPlenumOutletsBefore.end(), targetOutletIt);
  const auto targetPlenumOrdinal = static_cast<std::size_t>(std::distance(supplyPlenumOutletsBefore.begin(), targetOutletIt));
  ASSERT_EQ(1u, targetPlenumOrdinal);

  {
    test::ScopedTestFailure failure(model, detail::TestFailurePoint::SingleDuctTerminalAfterAirDistributionUnitUpdate);
    EXPECT_FALSE(replacement.addToNode(targetZoneInlet));
  }

  EXPECT_EQ(handlesBefore, workspaceHandles(model));
  EXPECT_EQ(splitterBefore, objectHandles(airLoop.zoneSplitter().outletModelObjects()));
  EXPECT_EQ(mixerBefore, objectHandles(airLoop.zoneMixer().inletModelObjects()));
  EXPECT_EQ(supplyPlenumOutletsBefore, objectHandles(supplyPlenums.front().outletModelObjects()));
  EXPECT_EQ(firstEquipmentBefore, objectHandles(firstZone.equipment()));
  EXPECT_TRUE(targetZone.equipment().empty());
  EXPECT_FALSE(replacement.inletModelObject());
  EXPECT_FALSE(replacement.outletModelObject());
  EXPECT_FALSE(replacement.airLoopHVAC());
  EXPECT_FALSE(adu.outletNode());

  ASSERT_TRUE(airLoop.addBranchForZone(targetZone, replacement));
  ASSERT_TRUE(replacement.inletModelObject());
  ASSERT_TRUE(replacement.outletModelObject());
  auto expectedSupplyPlenumOutlets = supplyPlenumOutletsBefore;
  expectedSupplyPlenumOutlets[targetPlenumOrdinal] = replacement.inletModelObject()->handle();
  EXPECT_EQ(expectedSupplyPlenumOutlets, objectHandles(supplyPlenums.front().outletModelObjects()));
  EXPECT_EQ(targetZoneInlet.handle(), replacement.outletModelObject()->handle());
  ASSERT_TRUE(adu.outletNode());
  EXPECT_EQ(targetZoneInlet.handle(), adu.outletNode()->handle());
  ASSERT_EQ(1u, targetZone.equipment().size());
  EXPECT_EQ(replacement.cast<ModelObject>(), targetZone.equipment().front());

  const auto report = model.canonicalize();
  EXPECT_EQ(0u, report.errorCount);
}

TEST_F(EPModelFixture, AirLoopHVAC_VAVReheatSupplyPlenumTerminalReplacementRollsBackContainedPathAndRetries) {
  Model model;
  AirLoopHVAC airLoop(model);
  ThermalZone firstZone(model);
  ThermalZone targetZone(model);
  ThermalZone supplyPlenumZone(model);
  AirTerminalSingleDuctConstantVolumeNoReheat firstTerminal(model);
  AirTerminalSingleDuctConstantVolumeNoReheat originalTerminal(model);

  ASSERT_TRUE(airLoop.addBranchForZone(firstZone, firstTerminal));
  ASSERT_TRUE(airLoop.addBranchForZone(targetZone, originalTerminal));
  ASSERT_TRUE(firstZone.setSupplyPlenum(supplyPlenumZone));
  ASSERT_TRUE(targetZone.setSupplyPlenum(supplyPlenumZone));
  const auto supplyPlenums = model.getConcreteModelObjects<AirLoopHVACSupplyPlenum>();
  ASSERT_EQ(1u, supplyPlenums.size());
  ASSERT_TRUE(originalTerminal.outletModelObject());
  auto targetZoneInlet = originalTerminal.outletModelObject()->cast<Node>();
  ASSERT_TRUE(originalTerminal.removeFromLoop());

  auto availabilitySchedule = model.alwaysOnDiscreteSchedule();
  CoilHeatingElectric replacementCoil(model);
  AirTerminalSingleDuctVAVReheat replacement(model, availabilitySchedule, replacementCoil);
  ZoneHVACAirDistributionUnit adu(model);
  auto aduImpl = adu.getImpl<detail::ZoneHVACAirDistributionUnit_Impl>();
  ASSERT_TRUE(aduImpl);
  ASSERT_TRUE(aduImpl->setAirTerminal(replacement.cast<ModelObject>()));

  // Exercise rollback of a damper node created during insertion rather than
  // relying on the path established by the canonical constructor.
  auto initialDamperOutlet = replacement.getModelObjectTarget<Node>(openstudio::AirTerminal_SingleDuct_VAV_ReheatFields::DamperAirOutletNodeName);
  ASSERT_TRUE(initialDamperOutlet);
  ASSERT_TRUE(replacement.setPointer(openstudio::AirTerminal_SingleDuct_VAV_ReheatFields::DamperAirOutletNodeName, openstudio::Handle()));
  ASSERT_TRUE(replacement.setString(openstudio::AirTerminal_SingleDuct_VAV_ReheatFields::ReheatCoilObjectType, ""));
  ASSERT_TRUE(replacementCoil.setPointer(openstudio::Coil_Heating_ElectricFields::AirInletNodeName, openstudio::Handle()));
  ASSERT_TRUE(replacementCoil.setPointer(openstudio::Coil_Heating_ElectricFields::AirOutletNodeName, openstudio::Handle()));
  ASSERT_TRUE(initialDamperOutlet->sources().empty());
  initialDamperOutlet->remove();

  const auto handlesBefore = workspaceHandles(model);
  const auto splitterBefore = objectHandles(airLoop.zoneSplitter().outletModelObjects());
  const auto mixerBefore = objectHandles(airLoop.zoneMixer().inletModelObjects());
  const auto supplyPlenumOutletsBefore = objectHandles(supplyPlenums.front().outletModelObjects());
  const auto firstEquipmentBefore = objectHandles(firstZone.equipment());
  const auto reheatCoilTypeBefore =
    replacement.getString(openstudio::AirTerminal_SingleDuct_VAV_ReheatFields::ReheatCoilObjectType, false, true).value_or("");
  const auto targetOutletIt = std::ranges::find(supplyPlenumOutletsBefore, targetZoneInlet.handle());
  ASSERT_NE(supplyPlenumOutletsBefore.end(), targetOutletIt);
  const auto targetPlenumOrdinal = static_cast<std::size_t>(std::distance(supplyPlenumOutletsBefore.begin(), targetOutletIt));
  ASSERT_EQ(1u, targetPlenumOrdinal);
  ASSERT_EQ(1u, splitterBefore.size());
  ASSERT_EQ(2u, supplyPlenumOutletsBefore.size());

  {
    test::ScopedTestFailure failure(model, detail::TestFailurePoint::VAVReheatAfterCoilAirPathPrepared);
    EXPECT_FALSE(replacement.addToNode(targetZoneInlet));
  }

  EXPECT_EQ(handlesBefore, workspaceHandles(model));
  EXPECT_EQ(splitterBefore, objectHandles(airLoop.zoneSplitter().outletModelObjects()));
  EXPECT_EQ(mixerBefore, objectHandles(airLoop.zoneMixer().inletModelObjects()));
  EXPECT_EQ(supplyPlenumOutletsBefore, objectHandles(supplyPlenums.front().outletModelObjects()));
  EXPECT_EQ(firstEquipmentBefore, objectHandles(firstZone.equipment()));
  EXPECT_TRUE(targetZone.equipment().empty());
  EXPECT_FALSE(replacement.inletModelObject());
  EXPECT_FALSE(replacement.outletModelObject());
  EXPECT_FALSE(replacement.airLoopHVAC());
  EXPECT_FALSE(adu.outletNode());
  EXPECT_EQ(reheatCoilTypeBefore,
            replacement.getString(openstudio::AirTerminal_SingleDuct_VAV_ReheatFields::ReheatCoilObjectType, false, true).value_or(""));
  EXPECT_FALSE(replacement.getModelObjectTarget<Node>(openstudio::AirTerminal_SingleDuct_VAV_ReheatFields::DamperAirOutletNodeName));
  EXPECT_FALSE(replacementCoil.getModelObjectTarget<Node>(openstudio::Coil_Heating_ElectricFields::AirInletNodeName));
  EXPECT_FALSE(replacementCoil.getModelObjectTarget<Node>(openstudio::Coil_Heating_ElectricFields::AirOutletNodeName));

  ASSERT_TRUE(airLoop.addBranchForZone(targetZone, replacement));
  ASSERT_TRUE(replacement.inletModelObject());
  ASSERT_TRUE(replacement.outletModelObject());
  auto expectedSupplyPlenumOutlets = supplyPlenumOutletsBefore;
  expectedSupplyPlenumOutlets[targetPlenumOrdinal] = replacement.inletModelObject()->handle();
  EXPECT_EQ(expectedSupplyPlenumOutlets, objectHandles(supplyPlenums.front().outletModelObjects()));
  EXPECT_EQ(splitterBefore, objectHandles(airLoop.zoneSplitter().outletModelObjects()));
  EXPECT_EQ(mixerBefore, objectHandles(airLoop.zoneMixer().inletModelObjects()));
  EXPECT_EQ(targetZoneInlet.handle(), replacement.outletModelObject()->handle());
  ASSERT_TRUE(adu.outletNode());
  EXPECT_EQ(targetZoneInlet.handle(), adu.outletNode()->handle());
  ASSERT_EQ(1u, targetZone.equipment().size());
  EXPECT_EQ(replacement.cast<ModelObject>(), targetZone.equipment().front());

  const auto damperOutlet = replacement.getModelObjectTarget<Node>(openstudio::AirTerminal_SingleDuct_VAV_ReheatFields::DamperAirOutletNodeName);
  const auto coilInlet = replacementCoil.getModelObjectTarget<Node>(openstudio::Coil_Heating_ElectricFields::AirInletNodeName);
  const auto coilOutlet = replacementCoil.getModelObjectTarget<Node>(openstudio::Coil_Heating_ElectricFields::AirOutletNodeName);
  ASSERT_TRUE(damperOutlet);
  ASSERT_TRUE(coilInlet);
  ASSERT_TRUE(coilOutlet);
  EXPECT_EQ(damperOutlet->handle(), coilInlet->handle());
  EXPECT_EQ(targetZoneInlet.handle(), coilOutlet->handle());

  const auto report = model.canonicalize();
  EXPECT_EQ(0u, report.errorCount);
}

TEST_F(EPModelFixture, AirLoopHVAC_NoReheatSupplyPlenumTerminalReplacementRollsBackAndRetries) {
  Model model;
  AirLoopHVAC airLoop(model);
  ThermalZone firstZone(model);
  ThermalZone targetZone(model);
  ThermalZone supplyPlenumZone(model);
  AirTerminalSingleDuctConstantVolumeNoReheat firstTerminal(model);
  AirTerminalSingleDuctConstantVolumeNoReheat originalTerminal(model);

  ASSERT_TRUE(airLoop.addBranchForZone(firstZone, firstTerminal));
  ASSERT_TRUE(airLoop.addBranchForZone(targetZone, originalTerminal));
  ASSERT_TRUE(firstZone.setSupplyPlenum(supplyPlenumZone));
  ASSERT_TRUE(targetZone.setSupplyPlenum(supplyPlenumZone));
  const auto supplyPlenums = model.getConcreteModelObjects<AirLoopHVACSupplyPlenum>();
  ASSERT_EQ(1u, supplyPlenums.size());
  ASSERT_TRUE(originalTerminal.outletModelObject());
  auto targetZoneInlet = originalTerminal.outletModelObject()->cast<Node>();
  ASSERT_TRUE(originalTerminal.removeFromLoop());

  AirTerminalSingleDuctConstantVolumeNoReheat replacement(model);
  ZoneHVACAirDistributionUnit adu(model);
  auto aduImpl = adu.getImpl<detail::ZoneHVACAirDistributionUnit_Impl>();
  ASSERT_TRUE(aduImpl);
  ASSERT_TRUE(aduImpl->setAirTerminal(replacement.cast<ModelObject>()));

  const auto handlesBefore = workspaceHandles(model);
  const auto splitterBefore = objectHandles(airLoop.zoneSplitter().outletModelObjects());
  const auto mixerBefore = objectHandles(airLoop.zoneMixer().inletModelObjects());
  const auto supplyPlenumOutletsBefore = objectHandles(supplyPlenums.front().outletModelObjects());
  const auto firstEquipmentBefore = objectHandles(firstZone.equipment());
  const auto targetOutletIt = std::ranges::find(supplyPlenumOutletsBefore, targetZoneInlet.handle());
  ASSERT_NE(supplyPlenumOutletsBefore.end(), targetOutletIt);
  const auto targetPlenumOrdinal = static_cast<std::size_t>(std::distance(supplyPlenumOutletsBefore.begin(), targetOutletIt));
  ASSERT_EQ(1u, targetPlenumOrdinal);
  ASSERT_EQ(1u, splitterBefore.size());
  ASSERT_EQ(2u, supplyPlenumOutletsBefore.size());

  {
    test::ScopedTestFailure failure(model, detail::TestFailurePoint::SingleDuctTerminalAfterAirDistributionUnitUpdate);
    EXPECT_FALSE(replacement.addToNode(targetZoneInlet));
  }

  EXPECT_EQ(handlesBefore, workspaceHandles(model));
  EXPECT_EQ(splitterBefore, objectHandles(airLoop.zoneSplitter().outletModelObjects()));
  EXPECT_EQ(mixerBefore, objectHandles(airLoop.zoneMixer().inletModelObjects()));
  EXPECT_EQ(supplyPlenumOutletsBefore, objectHandles(supplyPlenums.front().outletModelObjects()));
  EXPECT_EQ(firstEquipmentBefore, objectHandles(firstZone.equipment()));
  EXPECT_TRUE(targetZone.equipment().empty());
  EXPECT_FALSE(replacement.inletModelObject());
  EXPECT_FALSE(replacement.outletModelObject());
  EXPECT_FALSE(replacement.airLoopHVAC());
  EXPECT_FALSE(adu.outletNode());

  ASSERT_TRUE(airLoop.addBranchForZone(targetZone, replacement));
  ASSERT_TRUE(replacement.inletModelObject());
  ASSERT_TRUE(replacement.outletModelObject());
  auto expectedSupplyPlenumOutlets = supplyPlenumOutletsBefore;
  expectedSupplyPlenumOutlets[targetPlenumOrdinal] = replacement.inletModelObject()->handle();
  EXPECT_EQ(expectedSupplyPlenumOutlets, objectHandles(supplyPlenums.front().outletModelObjects()));
  EXPECT_EQ(splitterBefore, objectHandles(airLoop.zoneSplitter().outletModelObjects()));
  EXPECT_EQ(mixerBefore, objectHandles(airLoop.zoneMixer().inletModelObjects()));
  EXPECT_EQ(targetZoneInlet.handle(), replacement.outletModelObject()->handle());
  ASSERT_TRUE(adu.outletNode());
  EXPECT_EQ(targetZoneInlet.handle(), adu.outletNode()->handle());
  ASSERT_EQ(1u, targetZone.equipment().size());
  EXPECT_EQ(replacement.cast<ModelObject>(), targetZone.equipment().front());

  const auto report = model.canonicalize();
  EXPECT_EQ(0u, report.errorCount);
}

TEST_F(EPModelFixture, AirLoopHVAC_VAVNoReheatSupplyPlenumTerminalReplacementRollsBackAndRetries) {
  Model model;
  AirLoopHVAC airLoop(model);
  ThermalZone firstZone(model);
  ThermalZone targetZone(model);
  ThermalZone supplyPlenumZone(model);
  AirTerminalSingleDuctConstantVolumeNoReheat firstTerminal(model);
  AirTerminalSingleDuctConstantVolumeNoReheat originalTerminal(model);

  ASSERT_TRUE(airLoop.addBranchForZone(firstZone, firstTerminal));
  ASSERT_TRUE(airLoop.addBranchForZone(targetZone, originalTerminal));
  ASSERT_TRUE(firstZone.setSupplyPlenum(supplyPlenumZone));
  ASSERT_TRUE(targetZone.setSupplyPlenum(supplyPlenumZone));
  const auto supplyPlenums = model.getConcreteModelObjects<AirLoopHVACSupplyPlenum>();
  ASSERT_EQ(1u, supplyPlenums.size());
  ASSERT_TRUE(originalTerminal.outletModelObject());
  auto targetZoneInlet = originalTerminal.outletModelObject()->cast<Node>();
  ASSERT_TRUE(originalTerminal.removeFromLoop());

  AirTerminalSingleDuctVAVNoReheat replacement(model);
  ZoneHVACAirDistributionUnit adu(model);
  auto aduImpl = adu.getImpl<detail::ZoneHVACAirDistributionUnit_Impl>();
  ASSERT_TRUE(aduImpl);
  ASSERT_TRUE(aduImpl->setAirTerminal(replacement.cast<ModelObject>()));

  const auto handlesBefore = workspaceHandles(model);
  const auto splitterBefore = objectHandles(airLoop.zoneSplitter().outletModelObjects());
  const auto mixerBefore = objectHandles(airLoop.zoneMixer().inletModelObjects());
  const auto supplyPlenumOutletsBefore = objectHandles(supplyPlenums.front().outletModelObjects());
  const auto firstEquipmentBefore = objectHandles(firstZone.equipment());
  const auto targetOutletIt = std::ranges::find(supplyPlenumOutletsBefore, targetZoneInlet.handle());
  ASSERT_NE(supplyPlenumOutletsBefore.end(), targetOutletIt);
  const auto targetPlenumOrdinal = static_cast<std::size_t>(std::distance(supplyPlenumOutletsBefore.begin(), targetOutletIt));
  ASSERT_EQ(1u, targetPlenumOrdinal);
  ASSERT_EQ(1u, splitterBefore.size());
  ASSERT_EQ(2u, supplyPlenumOutletsBefore.size());

  {
    test::ScopedTestFailure failure(model, detail::TestFailurePoint::SingleDuctTerminalAfterAirDistributionUnitUpdate);
    EXPECT_FALSE(replacement.addToNode(targetZoneInlet));
  }

  EXPECT_EQ(handlesBefore, workspaceHandles(model));
  EXPECT_EQ(splitterBefore, objectHandles(airLoop.zoneSplitter().outletModelObjects()));
  EXPECT_EQ(mixerBefore, objectHandles(airLoop.zoneMixer().inletModelObjects()));
  EXPECT_EQ(supplyPlenumOutletsBefore, objectHandles(supplyPlenums.front().outletModelObjects()));
  EXPECT_EQ(firstEquipmentBefore, objectHandles(firstZone.equipment()));
  EXPECT_TRUE(targetZone.equipment().empty());
  EXPECT_FALSE(replacement.inletModelObject());
  EXPECT_FALSE(replacement.outletModelObject());
  EXPECT_FALSE(replacement.airLoopHVAC());
  EXPECT_FALSE(adu.outletNode());

  ASSERT_TRUE(airLoop.addBranchForZone(targetZone, replacement));
  ASSERT_TRUE(replacement.inletModelObject());
  ASSERT_TRUE(replacement.outletModelObject());
  auto expectedSupplyPlenumOutlets = supplyPlenumOutletsBefore;
  expectedSupplyPlenumOutlets[targetPlenumOrdinal] = replacement.inletModelObject()->handle();
  EXPECT_EQ(expectedSupplyPlenumOutlets, objectHandles(supplyPlenums.front().outletModelObjects()));
  EXPECT_EQ(splitterBefore, objectHandles(airLoop.zoneSplitter().outletModelObjects()));
  EXPECT_EQ(mixerBefore, objectHandles(airLoop.zoneMixer().inletModelObjects()));
  EXPECT_EQ(targetZoneInlet.handle(), replacement.outletModelObject()->handle());
  ASSERT_TRUE(adu.outletNode());
  EXPECT_EQ(targetZoneInlet.handle(), adu.outletNode()->handle());
  ASSERT_EQ(1u, targetZone.equipment().size());
  EXPECT_EQ(replacement.cast<ModelObject>(), targetZone.equipment().front());

  const auto report = model.canonicalize();
  EXPECT_EQ(0u, report.errorCount);
}

TEST_F(EPModelFixture, AirLoopHVAC_TerminalInsertionRejectsPersistedPortTextWithoutResolvingIt) {
  Model model;
  AirLoopHVAC airLoop(model);
  AirTerminalSingleDuctConstantVolumeNoReheat terminal(model);
  const std::string inletText = "Unresolved Persisted Terminal Inlet";
  const std::string outletText = "Unresolved Persisted Terminal Outlet";
  auto workspaceImpl = terminal.getImpl<openstudio::detail::WorkspaceObject_Impl>();
  ASSERT_TRUE(workspaceImpl);
  ASSERT_TRUE(workspaceImpl->openstudio::detail::IdfObject_Impl::setString(terminal.inletPort(), inletText, false));
  ASSERT_TRUE(workspaceImpl->openstudio::detail::IdfObject_Impl::setString(terminal.outletPort(), outletText, false));
  ASSERT_FALSE(model.getConcreteModelObjectByName<Node>(inletText));
  ASSERT_FALSE(model.getConcreteModelObjectByName<Node>(outletText));

  const auto handlesBefore = workspaceHandles(model);
  const auto splitterBefore = objectHandles(airLoop.zoneSplitter().outletModelObjects());
  const auto mixerBefore = objectHandles(airLoop.zoneMixer().inletModelObjects());
  auto branchNode = airLoop.zoneSplitter().outletModelObjects().front().cast<Node>();

  EXPECT_FALSE(terminal.addToNode(branchNode));

  EXPECT_EQ(handlesBefore, workspaceHandles(model));
  EXPECT_EQ(splitterBefore, objectHandles(airLoop.zoneSplitter().outletModelObjects()));
  EXPECT_EQ(mixerBefore, objectHandles(airLoop.zoneMixer().inletModelObjects()));
  EXPECT_EQ(inletText, workspaceImpl->openstudio::detail::IdfObject_Impl::getString(terminal.inletPort(), false, true).value_or(""));
  EXPECT_EQ(outletText, workspaceImpl->openstudio::detail::IdfObject_Impl::getString(terminal.outletPort(), false, true).value_or(""));
  EXPECT_FALSE(model.getConcreteModelObjectByName<Node>(inletText));
  EXPECT_FALSE(model.getConcreteModelObjectByName<Node>(outletText));
}

TEST_F(EPModelFixture, AirLoopHVAC_TerminalInsertionRejectsExistingPortPointersWithoutChangingThem) {
  Model model;
  AirLoopHVAC airLoop(model);
  AirTerminalSingleDuctConstantVolumeNoReheat terminal(model);
  Node existingInlet(model);
  Node existingOutlet(model);
  ASSERT_TRUE(terminal.setPointer(terminal.inletPort(), existingInlet.handle()));
  ASSERT_TRUE(terminal.setPointer(terminal.outletPort(), existingOutlet.handle()));

  const auto handlesBefore = workspaceHandles(model);
  const auto splitterBefore = objectHandles(airLoop.zoneSplitter().outletModelObjects());
  const auto mixerBefore = objectHandles(airLoop.zoneMixer().inletModelObjects());
  auto branchNode = airLoop.zoneSplitter().outletModelObjects().front().cast<Node>();

  EXPECT_FALSE(terminal.addToNode(branchNode));

  EXPECT_EQ(handlesBefore, workspaceHandles(model));
  EXPECT_EQ(splitterBefore, objectHandles(airLoop.zoneSplitter().outletModelObjects()));
  EXPECT_EQ(mixerBefore, objectHandles(airLoop.zoneMixer().inletModelObjects()));
  ASSERT_TRUE(terminal.inletModelObject());
  ASSERT_TRUE(terminal.outletModelObject());
  EXPECT_EQ(existingInlet.handle(), terminal.inletModelObject()->handle());
  EXPECT_EQ(existingOutlet.handle(), terminal.outletModelObject()->handle());
}

TEST_F(EPModelFixture, AirLoopHVAC_RejectsReplacementOnOccupiedSupplyPlenumBranch) {
  Model model;
  AirLoopHVAC airLoop(model);
  ThermalZone firstZone(model);
  ThermalZone targetZone(model);
  ThermalZone supplyPlenumZone(model);
  AirTerminalSingleDuctConstantVolumeNoReheat firstTerminal(model);
  AirTerminalSingleDuctConstantVolumeNoReheat originalTerminal(model);

  ASSERT_TRUE(airLoop.addBranchForZone(firstZone, firstTerminal));
  ASSERT_TRUE(airLoop.addBranchForZone(targetZone, originalTerminal));
  ASSERT_TRUE(firstZone.setSupplyPlenum(supplyPlenumZone));
  ASSERT_TRUE(targetZone.setSupplyPlenum(supplyPlenumZone));
  const auto supplyPlenums = model.getConcreteModelObjects<AirLoopHVACSupplyPlenum>();
  ASSERT_EQ(1u, supplyPlenums.size());
  ASSERT_TRUE(originalTerminal.removeFromLoop());

  auto availabilitySchedule = model.alwaysOnDiscreteSchedule();
  CoilHeatingElectric blockerCoil(model);
  AirTerminalSingleDuctConstantVolumeReheat blocker(model, availabilitySchedule, blockerCoil);
  ASSERT_TRUE(airLoop.addBranchForZone(targetZone, blocker));
  ASSERT_TRUE(blocker.inletModelObject());
  ASSERT_TRUE(blocker.outletModelObject());
  const auto blockerInletHandle = blocker.inletModelObject()->handle();
  const auto blockerOutletHandle = blocker.outletModelObject()->handle();

  CoilHeatingElectric replacementCoil(model);
  AirTerminalSingleDuctConstantVolumeReheat replacement(model, availabilitySchedule, replacementCoil);
  const auto handlesBefore = workspaceHandles(model);
  const auto splitterBefore = objectHandles(airLoop.zoneSplitter().outletModelObjects());
  const auto mixerBefore = objectHandles(airLoop.zoneMixer().inletModelObjects());
  const auto supplyPlenumOutletsBefore = objectHandles(supplyPlenums.front().outletModelObjects());
  const auto firstEquipmentBefore = objectHandles(firstZone.equipment());
  const auto targetEquipmentBefore = objectHandles(targetZone.equipment());
  const auto blockerOutletIt = std::ranges::find(supplyPlenumOutletsBefore, blockerInletHandle);
  ASSERT_NE(supplyPlenumOutletsBefore.end(), blockerOutletIt);
  EXPECT_EQ(1, std::distance(supplyPlenumOutletsBefore.begin(), blockerOutletIt));
  ASSERT_EQ(1u, splitterBefore.size());

  EXPECT_FALSE(airLoop.addBranchForZone(targetZone, replacement));

  EXPECT_EQ(handlesBefore, workspaceHandles(model));
  EXPECT_EQ(splitterBefore, objectHandles(airLoop.zoneSplitter().outletModelObjects()));
  EXPECT_EQ(mixerBefore, objectHandles(airLoop.zoneMixer().inletModelObjects()));
  EXPECT_EQ(supplyPlenumOutletsBefore, objectHandles(supplyPlenums.front().outletModelObjects()));
  EXPECT_EQ(firstEquipmentBefore, objectHandles(firstZone.equipment()));
  EXPECT_EQ(targetEquipmentBefore, objectHandles(targetZone.equipment()));
  ASSERT_TRUE(blocker.inletModelObject());
  ASSERT_TRUE(blocker.outletModelObject());
  EXPECT_EQ(blockerInletHandle, blocker.inletModelObject()->handle());
  EXPECT_EQ(blockerOutletHandle, blocker.outletModelObject()->handle());
  EXPECT_FALSE(replacement.inletModelObject());
  EXPECT_FALSE(replacement.outletModelObject());
  EXPECT_FALSE(replacement.airLoopHVAC());

  const auto report = model.canonicalize();
  EXPECT_EQ(0u, report.errorCount);
}

TEST_F(EPModelFixture, AirLoopHVAC_ReplacesTerminalDespiteUnrelatedDanglingDemandRows) {
  Model model;
  AirLoopHVAC airLoop(model);
  ThermalZone zone(model);
  AirTerminalSingleDuctConstantVolumeNoReheat originalTerminal(model);
  ASSERT_TRUE(airLoop.addBranchForZone(zone, originalTerminal));
  ASSERT_TRUE(originalTerminal.outletModelObject());
  const auto zoneInlet = originalTerminal.outletModelObject()->cast<Node>();
  ASSERT_TRUE(originalTerminal.removeFromLoop());

  auto splitter = airLoop.zoneSplitter();
  Node unmatchedSupplyNode(model);
  ASSERT_TRUE(splitter.setOutletModelObject(splitter.nextBranchIndex(), unmatchedSupplyNode));
  auto mixer = airLoop.zoneMixer();
  Node unmatchedReturnNode(model);
  ASSERT_TRUE(mixer.setInletModelObject(mixer.nextBranchIndex(), unmatchedReturnNode));
  const auto splitterBefore = objectHandles(splitter.outletModelObjects());
  const auto mixerBefore = objectHandles(mixer.inletModelObjects());
  const auto targetOutletIt = std::ranges::find(splitterBefore, zoneInlet.handle());
  ASSERT_NE(splitterBefore.end(), targetOutletIt);
  const auto targetSplitterOrdinal = static_cast<std::size_t>(std::distance(splitterBefore.begin(), targetOutletIt));

  auto availabilitySchedule = model.alwaysOnDiscreteSchedule();
  CoilHeatingElectric replacementCoil(model);
  AirTerminalSingleDuctConstantVolumeReheat replacement(model, availabilitySchedule, replacementCoil);
  ASSERT_TRUE(airLoop.addBranchForZone(zone, replacement));
  ASSERT_TRUE(replacement.inletModelObject());

  auto expectedSplitter = splitterBefore;
  expectedSplitter[targetSplitterOrdinal] = replacement.inletModelObject()->handle();
  EXPECT_EQ(expectedSplitter, objectHandles(splitter.outletModelObjects()));
  EXPECT_EQ(mixerBefore, objectHandles(mixer.inletModelObjects()));
  EXPECT_TRUE(model.getObject(unmatchedSupplyNode.handle()));
  EXPECT_TRUE(model.getObject(unmatchedReturnNode.handle()));
  ASSERT_EQ(1u, zone.equipment().size());
  EXPECT_EQ(replacement.cast<ModelObject>(), zone.equipment().front());
}

TEST_F(EPModelFixture, AirLoopHVAC_RemoveTerminalIgnoresUnrelatedDanglingDemandRow) {
  Model model;
  AirLoopHVAC airLoop(model);
  ThermalZone zone(model);
  AirTerminalSingleDuctConstantVolumeNoReheat terminal(model);
  ASSERT_TRUE(airLoop.addBranchForZone(zone, terminal));

  ASSERT_TRUE(terminal.inletModelObject());
  ASSERT_TRUE(terminal.outletModelObject());
  const auto terminalInletHandle = terminal.inletModelObject()->handle();
  const auto terminalOutletHandle = terminal.outletModelObject()->handle();
  auto splitter = airLoop.zoneSplitter();
  Node unmatchedSupplyNode(model);
  ASSERT_TRUE(splitter.setOutletModelObject(splitter.nextBranchIndex(), unmatchedSupplyNode));
  auto zoneMixer = airLoop.zoneMixer();
  Node unmatchedReturnNode(model);
  ASSERT_TRUE(zoneMixer.setInletModelObject(zoneMixer.nextBranchIndex(), unmatchedReturnNode));

  const auto splitterBefore = objectHandles(splitter.outletModelObjects());
  const auto terminalOutletIt = std::ranges::find(splitterBefore, terminalInletHandle);
  ASSERT_NE(splitterBefore.end(), terminalOutletIt);
  const auto terminalSplitterOrdinal = static_cast<std::size_t>(std::distance(splitterBefore.begin(), terminalOutletIt));
  auto expectedSplitter = splitterBefore;
  expectedSplitter[terminalSplitterOrdinal] = terminalOutletHandle;
  const auto mixerBefore = objectHandles(airLoop.zoneMixer().inletModelObjects());

  ASSERT_TRUE(terminal.removeFromLoop());

  EXPECT_EQ(expectedSplitter, objectHandles(splitter.outletModelObjects()));
  EXPECT_EQ(mixerBefore, objectHandles(zoneMixer.inletModelObjects()));
  EXPECT_TRUE(model.getObject(unmatchedSupplyNode.handle()));
  EXPECT_TRUE(model.getObject(unmatchedReturnNode.handle()));
  EXPECT_FALSE(model.getModelObject<Node>(terminalInletHandle));
  EXPECT_TRUE(model.getObject(terminal.handle()));
  EXPECT_FALSE(terminal.inletModelObject());
  EXPECT_FALSE(terminal.outletModelObject());
  ASSERT_EQ(1u, airLoop.thermalZones().size());
  EXPECT_EQ(zone, airLoop.thermalZones().front());
}

TEST_F(EPModelFixture, AirLoopHVAC_RemoveTerminalRejectsCompetingTerminalAtBranchStart) {
  Model model;
  AirLoopHVAC airLoop(model);
  ThermalZone zone(model);
  AirTerminalSingleDuctConstantVolumeNoReheat terminal(model);
  AirTerminalSingleDuctConstantVolumeNoReheat competingTerminal(model);
  ASSERT_TRUE(airLoop.addBranchForZone(zone, terminal));

  ASSERT_TRUE(terminal.inletModelObject());
  ASSERT_TRUE(terminal.outletModelObject());
  const auto terminalInletHandle = terminal.inletModelObject()->handle();
  const auto terminalOutletHandle = terminal.outletModelObject()->handle();
  ASSERT_TRUE(competingTerminal.setPointer(competingTerminal.inletPort(), terminalInletHandle));
  ASSERT_TRUE(competingTerminal.setPointer(competingTerminal.outletPort(), terminalOutletHandle));

  const auto handlesBefore = workspaceHandles(model);
  const auto splitterBefore = objectHandles(airLoop.zoneSplitter().outletModelObjects());
  const auto mixerBefore = objectHandles(airLoop.zoneMixer().inletModelObjects());
  const auto equipmentBefore = objectHandles(zone.equipment());

  EXPECT_FALSE(terminal.removeFromLoop());

  EXPECT_EQ(handlesBefore, workspaceHandles(model));
  EXPECT_EQ(splitterBefore, objectHandles(airLoop.zoneSplitter().outletModelObjects()));
  EXPECT_EQ(mixerBefore, objectHandles(airLoop.zoneMixer().inletModelObjects()));
  EXPECT_EQ(equipmentBefore, objectHandles(zone.equipment()));
  ASSERT_TRUE(terminal.inletModelObject());
  ASSERT_TRUE(terminal.outletModelObject());
  ASSERT_TRUE(competingTerminal.inletModelObject());
  ASSERT_TRUE(competingTerminal.outletModelObject());
  EXPECT_EQ(terminalInletHandle, terminal.inletModelObject()->handle());
  EXPECT_EQ(terminalOutletHandle, terminal.outletModelObject()->handle());
  EXPECT_EQ(terminalInletHandle, competingTerminal.inletModelObject()->handle());
  EXPECT_EQ(terminalOutletHandle, competingTerminal.outletModelObject()->handle());
}

TEST_F(EPModelFixture, AirLoopHVAC_RemoveTerminalRejectsCompetingNonterminalAtBranchStart) {
  Model model;
  AirLoopHVAC airLoop(model);
  ThermalZone zone(model);
  AirTerminalSingleDuctConstantVolumeNoReheat terminal(model);
  FanConstantVolume competingFan(model);
  ASSERT_TRUE(airLoop.addBranchForZone(zone, terminal));

  ASSERT_TRUE(terminal.inletModelObject());
  ASSERT_TRUE(terminal.outletModelObject());
  const auto terminalInletHandle = terminal.inletModelObject()->handle();
  const auto terminalOutletHandle = terminal.outletModelObject()->handle();
  Node competingFanOutlet(model);
  ASSERT_TRUE(competingFan.setPointer(competingFan.inletPort(), terminalInletHandle));
  ASSERT_TRUE(competingFan.setPointer(competingFan.outletPort(), competingFanOutlet.handle()));

  const auto handlesBefore = workspaceHandles(model);
  const auto splitterBefore = objectHandles(airLoop.zoneSplitter().outletModelObjects());
  const auto mixerBefore = objectHandles(airLoop.zoneMixer().inletModelObjects());
  const auto equipmentBefore = objectHandles(zone.equipment());

  EXPECT_FALSE(terminal.removeFromLoop());

  EXPECT_EQ(handlesBefore, workspaceHandles(model));
  EXPECT_EQ(splitterBefore, objectHandles(airLoop.zoneSplitter().outletModelObjects()));
  EXPECT_EQ(mixerBefore, objectHandles(airLoop.zoneMixer().inletModelObjects()));
  EXPECT_EQ(equipmentBefore, objectHandles(zone.equipment()));
  ASSERT_TRUE(terminal.inletModelObject());
  ASSERT_TRUE(terminal.outletModelObject());
  ASSERT_TRUE(competingFan.inletModelObject());
  ASSERT_TRUE(competingFan.outletModelObject());
  EXPECT_EQ(terminalInletHandle, terminal.inletModelObject()->handle());
  EXPECT_EQ(terminalOutletHandle, terminal.outletModelObject()->handle());
  EXPECT_EQ(terminalInletHandle, competingFan.inletModelObject()->handle());
  EXPECT_EQ(competingFanOutlet.handle(), competingFan.outletModelObject()->handle());
}

TEST_F(EPModelFixture, AirLoopHVAC_RemoveTerminalRejectsMultipleAirDistributionUnitsBeforeMutation) {
  Model model;
  AirLoopHVAC airLoop(model);
  ThermalZone zone(model);
  AirTerminalSingleDuctConstantVolumeNoReheat terminal(model);
  ASSERT_TRUE(airLoop.addBranchForZone(zone, terminal));

  ASSERT_TRUE(terminal.inletModelObject());
  ASSERT_TRUE(terminal.outletModelObject());
  const auto terminalInletHandle = terminal.inletModelObject()->handle();
  const auto terminalOutletNode = terminal.outletModelObject()->cast<Node>();
  ASSERT_EQ(1u, terminal.getSources(openstudio::IddObjectType::ZoneHVAC_AirDistributionUnit).size());

  ZoneHVACAirDistributionUnit competingADU(model);
  auto competingADUImpl = competingADU.getImpl<detail::ZoneHVACAirDistributionUnit_Impl>();
  ASSERT_TRUE(competingADUImpl);
  ASSERT_TRUE(competingADUImpl->setAirTerminal(terminal.cast<ModelObject>()));
  ASSERT_TRUE(competingADUImpl->setOutletNode(terminalOutletNode));
  ASSERT_EQ(2u, terminal.getSources(openstudio::IddObjectType::ZoneHVAC_AirDistributionUnit).size());

  const auto handlesBefore = workspaceHandles(model);
  const auto splitterBefore = objectHandles(airLoop.zoneSplitter().outletModelObjects());
  const auto mixerBefore = objectHandles(airLoop.zoneMixer().inletModelObjects());
  const auto equipmentBefore = objectHandles(zone.equipment());

  EXPECT_FALSE(terminal.removeFromLoop());

  EXPECT_EQ(handlesBefore, workspaceHandles(model));
  EXPECT_EQ(splitterBefore, objectHandles(airLoop.zoneSplitter().outletModelObjects()));
  EXPECT_EQ(mixerBefore, objectHandles(airLoop.zoneMixer().inletModelObjects()));
  EXPECT_EQ(equipmentBefore, objectHandles(zone.equipment()));
  ASSERT_TRUE(terminal.inletModelObject());
  ASSERT_TRUE(terminal.outletModelObject());
  EXPECT_EQ(terminalInletHandle, terminal.inletModelObject()->handle());
  EXPECT_EQ(terminalOutletNode.handle(), terminal.outletModelObject()->handle());
  ASSERT_TRUE(competingADU.airTerminal());
  ASSERT_TRUE(competingADU.outletNode());
  EXPECT_EQ(terminal.handle(), competingADU.airTerminal()->handle());
  EXPECT_EQ(terminalOutletNode.handle(), competingADU.outletNode()->handle());
}

TEST_F(EPModelFixture, AirLoopHVAC_RemoveTerminalRejectsForeignInletNodeReferenceBeforeMutation) {
  Model model;
  AirLoopHVAC airLoop(model);
  ThermalZone zone(model);
  AirTerminalSingleDuctConstantVolumeNoReheat terminal(model);
  ASSERT_TRUE(airLoop.addBranchForZone(zone, terminal));

  ASSERT_TRUE(terminal.inletModelObject());
  ASSERT_TRUE(terminal.outletModelObject());
  const auto terminalInletNode = terminal.inletModelObject()->cast<Node>();
  const auto terminalOutletHandle = terminal.outletModelObject()->handle();
  NodeList foreignNodeList(model);
  auto foreignNodeListImpl = foreignNodeList.getImpl<detail::NodeList_Impl>();
  ASSERT_TRUE(foreignNodeListImpl);
  ASSERT_TRUE(foreignNodeListImpl->addNode(terminalInletNode));
  ASSERT_EQ(1u, foreignNodeList.nodes().size());
  EXPECT_EQ(terminalInletNode.handle(), foreignNodeList.nodes().front().handle());

  const auto handlesBefore = workspaceHandles(model);
  const auto splitterBefore = objectHandles(airLoop.zoneSplitter().outletModelObjects());
  const auto mixerBefore = objectHandles(airLoop.zoneMixer().inletModelObjects());
  const auto equipmentBefore = objectHandles(zone.equipment());

  EXPECT_FALSE(terminal.removeFromLoop());

  EXPECT_EQ(handlesBefore, workspaceHandles(model));
  EXPECT_EQ(splitterBefore, objectHandles(airLoop.zoneSplitter().outletModelObjects()));
  EXPECT_EQ(mixerBefore, objectHandles(airLoop.zoneMixer().inletModelObjects()));
  EXPECT_EQ(equipmentBefore, objectHandles(zone.equipment()));
  ASSERT_TRUE(terminal.inletModelObject());
  ASSERT_TRUE(terminal.outletModelObject());
  EXPECT_EQ(terminalInletNode.handle(), terminal.inletModelObject()->handle());
  EXPECT_EQ(terminalOutletHandle, terminal.outletModelObject()->handle());
  ASSERT_EQ(1u, foreignNodeList.nodes().size());
  EXPECT_EQ(terminalInletNode.handle(), foreignNodeList.nodes().front().handle());
}

TEST_F(EPModelFixture, AirLoopHVAC_AddBranchForZonePreservesChangeoverBypassMixerRow) {
  Model model;
  AirLoopHVAC airLoop(model);
  AirLoopHVACUnitaryHeatCoolVAVChangeoverBypass unitary(model);
  ThermalZone zone(model);
  AirTerminalSingleDuctConstantVolumeNoReheat terminal(model);

  auto supplyOutletNode = airLoop.supplyOutletNode();
  ASSERT_TRUE(unitary.addToNode(supplyOutletNode));
  auto zoneMixer = airLoop.zoneMixer();
  ASSERT_TRUE(unitary.setPlenumorMixer(zoneMixer));
  const auto bypassNode = unitary.plenumorMixerNode();
  const auto mixerBefore = zoneMixer.inletModelObjects();
  ASSERT_EQ(1u, airLoop.zoneSplitter().outletModelObjects().size());
  ASSERT_EQ(2u, mixerBefore.size());
  EXPECT_EQ(bypassNode, mixerBefore.back().cast<Node>());

  ASSERT_TRUE(airLoop.addBranchForZone(zone, terminal));
  ASSERT_EQ(2u, airLoop.zoneSplitter().outletModelObjects().size());
  ASSERT_EQ(3u, zoneMixer.inletModelObjects().size());
  EXPECT_EQ(bypassNode, zoneMixer.inletModelObjects()[1].cast<Node>());
  EXPECT_EQ(1u, std::ranges::count(zoneMixer.inletModelObjects(), bypassNode.cast<ModelObject>()));
  ASSERT_TRUE(unitary.plenumorMixer());
  EXPECT_EQ(zoneMixer, unitary.plenumorMixer()->cast<AirLoopHVACZoneMixer>());
  auto zoneConnections = zone.getImpl<detail::ThermalZone_Impl>()->zoneHVACEquipmentConnections();
  ASSERT_TRUE(zoneConnections);
  ASSERT_EQ(1u, zoneConnections->zoneReturnAirNodes().size());
  EXPECT_EQ(zoneConnections->zoneReturnAirNodes().front().handle(), zoneMixer.inletModelObjects().back().handle());
  ASSERT_EQ(1u, airLoop.thermalZones().size());
  EXPECT_EQ(zone, airLoop.thermalZones().front());

  const auto report = model.canonicalize();
  EXPECT_EQ(0u, report.errorCount);
}

TEST_F(EPModelFixture, AirLoopHVAC_AddBranchForHVACComponentPreservesChangeoverBypassMixerRow) {
  Model model;
  AirLoopHVAC airLoop(model);
  AirLoopHVACUnitaryHeatCoolVAVChangeoverBypass unitary(model);
  AirTerminalSingleDuctConstantVolumeNoReheat terminal(model);

  auto supplyOutletNode = airLoop.supplyOutletNode();
  ASSERT_TRUE(unitary.addToNode(supplyOutletNode));
  auto zoneMixer = airLoop.zoneMixer();
  ASSERT_TRUE(unitary.setPlenumorMixer(zoneMixer));
  const auto bypassNode = unitary.plenumorMixerNode();
  ASSERT_EQ(1u, airLoop.zoneSplitter().outletModelObjects().size());
  ASSERT_EQ(2u, zoneMixer.inletModelObjects().size());

  ASSERT_TRUE(airLoop.addBranchForHVACComponent(terminal));
  ASSERT_EQ(2u, airLoop.zoneSplitter().outletModelObjects().size());
  ASSERT_EQ(3u, zoneMixer.inletModelObjects().size());
  EXPECT_EQ(bypassNode, zoneMixer.inletModelObjects()[1].cast<Node>());
  EXPECT_EQ(1u, std::ranges::count(zoneMixer.inletModelObjects(), bypassNode.cast<ModelObject>()));
  ASSERT_TRUE(terminal.airLoopHVAC());
  EXPECT_EQ(airLoop, *terminal.airLoopHVAC());
  EXPECT_TRUE(airLoop.thermalZones().empty());

  const auto report = model.canonicalize();
  EXPECT_EQ(0u, report.errorCount);
}

TEST_F(EPModelFixture, AirLoopHVAC_TerminalOnlyBranchClaimsZoneAcrossChangeoverBypassRow) {
  Model model;
  AirLoopHVAC airLoop(model);
  AirLoopHVACUnitaryHeatCoolVAVChangeoverBypass unitary(model);
  AirTerminalSingleDuctConstantVolumeNoReheat terminal(model);
  ThermalZone zone(model);

  auto supplyOutletNode = airLoop.supplyOutletNode();
  ASSERT_TRUE(unitary.addToNode(supplyOutletNode));
  auto zoneMixer = airLoop.zoneMixer();
  ASSERT_TRUE(unitary.setPlenumorMixer(zoneMixer));
  const auto bypassNode = unitary.plenumorMixerNode();
  ASSERT_TRUE(airLoop.addBranchForHVACComponent(terminal));
  const auto splitterBefore = objectHandles(airLoop.zoneSplitter().outletModelObjects());
  const auto mixerBefore = objectHandles(zoneMixer.inletModelObjects());
  const auto handlesBefore = workspaceHandles(model);
  ASSERT_EQ(2u, splitterBefore.size());
  ASSERT_EQ(3u, mixerBefore.size());
  ASSERT_TRUE(terminal.outletModelObject());
  const auto terminalOutlet = *terminal.outletModelObject();

  {
    test::ScopedTestFailure failure(model, detail::TestFailurePoint::AirLoopAfterZonePrepared);
    EXPECT_FALSE(airLoop.addBranchForZone(zone));
  }
  EXPECT_EQ(handlesBefore, workspaceHandles(model));
  EXPECT_EQ(splitterBefore, objectHandles(airLoop.zoneSplitter().outletModelObjects()));
  EXPECT_EQ(mixerBefore, objectHandles(zoneMixer.inletModelObjects()));
  EXPECT_TRUE(zone.equipment().empty());

  ASSERT_TRUE(airLoop.addBranchForZone(zone));
  EXPECT_EQ(splitterBefore, objectHandles(airLoop.zoneSplitter().outletModelObjects()));
  ASSERT_EQ(3u, zoneMixer.inletModelObjects().size());
  EXPECT_EQ(bypassNode, zoneMixer.inletModelObjects()[1].cast<Node>());
  ASSERT_EQ(1u, zone.equipment().size());
  EXPECT_EQ(terminal.cast<ModelObject>(), zone.equipment().front());
  ASSERT_TRUE(terminal.outletModelObject());
  EXPECT_EQ(terminalOutlet.handle(), terminal.outletModelObject()->handle());
  auto connections = zone.getImpl<detail::ThermalZone_Impl>()->zoneHVACEquipmentConnections();
  ASSERT_TRUE(connections);
  ASSERT_EQ(1u, connections->zoneAirInletNodes().size());
  EXPECT_EQ(terminalOutlet.handle(), connections->zoneAirInletNodes().front().handle());
  ASSERT_EQ(1u, airLoop.thermalZones().size());
  EXPECT_EQ(zone, airLoop.thermalZones().front());

  const auto report = model.canonicalize();
  EXPECT_EQ(0u, report.errorCount);
}

TEST_F(EPModelFixture, AirLoopHVAC_CloneLastTerminalUsesEffectiveBranchBeforeChangeoverBypassRow) {
  Model model;
  AirLoopHVAC airLoop(model);
  ThermalZone firstZone(model);
  ThermalZone secondZone(model);
  AirTerminalSingleDuctConstantVolumeNoReheat sourceTerminal(model);
  AirLoopHVACUnitaryHeatCoolVAVChangeoverBypass unitary(model);
  ASSERT_TRUE(sourceTerminal.setMaximumAirFlowRate(1.234));

  ASSERT_TRUE(airLoop.addBranchForZone(firstZone, sourceTerminal));
  auto supplyOutletNode = airLoop.supplyOutletNode();
  ASSERT_TRUE(unitary.addToNode(supplyOutletNode));
  auto zoneMixer = airLoop.zoneMixer();
  ASSERT_TRUE(unitary.setPlenumorMixer(zoneMixer));
  const auto bypassNode = unitary.plenumorMixerNode();
  ASSERT_EQ(1u, airLoop.zoneSplitter().outletModelObjects().size());
  ASSERT_EQ(2u, zoneMixer.inletModelObjects().size());

  ASSERT_TRUE(airLoop.addBranchForZone(secondZone));
  ASSERT_EQ(2u, airLoop.zoneSplitter().outletModelObjects().size());
  ASSERT_EQ(3u, zoneMixer.inletModelObjects().size());
  EXPECT_EQ(bypassNode, zoneMixer.inletModelObjects()[1].cast<Node>());
  const auto terminals = model.getConcreteModelObjects<AirTerminalSingleDuctConstantVolumeNoReheat>();
  ASSERT_EQ(2u, terminals.size());
  const auto clonedTerminalIt = std::ranges::find_if(terminals, [&sourceTerminal](const auto& candidate) { return candidate != sourceTerminal; });
  ASSERT_NE(terminals.end(), clonedTerminalIt);
  ASSERT_TRUE(clonedTerminalIt->maximumAirFlowRate());
  EXPECT_DOUBLE_EQ(1.234, *clonedTerminalIt->maximumAirFlowRate());
  ASSERT_EQ(1u, secondZone.equipment().size());
  EXPECT_EQ(clonedTerminalIt->cast<ModelObject>(), secondZone.equipment().front());
  EXPECT_EQ(2u, airLoop.thermalZones().size());

  const auto report = model.canonicalize();
  EXPECT_EQ(0u, report.errorCount);
}

TEST_F(EPModelFixture, AirLoopHVAC_DemandBranchZonePreparationFailureRemovesNewZoneScaffold) {
  Model model;
  AirLoopHVAC airLoop(model);
  ThermalZone zone(model);

  const auto baselineSplitterOutlets = airLoop.zoneSplitter().outletModelObjects();
  const auto baselineMixerInlets = airLoop.zoneMixer().inletModelObjects();
  const auto baselineNodeHandles = nodeHandles(model);
  const auto baselineConnectionCount = model.getConcreteModelObjects<ZoneHVACEquipmentConnections>().size();
  const auto baselineEquipmentListCount = model.getConcreteModelObjects<ZoneHVACEquipmentList>().size();

  {
    test::ScopedTestFailure failure(model, detail::TestFailurePoint::AirLoopAfterZonePrepared);
    EXPECT_FALSE(airLoop.addBranchForZone(zone));
  }

  EXPECT_EQ(baselineSplitterOutlets, airLoop.zoneSplitter().outletModelObjects());
  EXPECT_EQ(baselineMixerInlets, airLoop.zoneMixer().inletModelObjects());
  EXPECT_EQ(baselineNodeHandles, nodeHandles(model));
  EXPECT_EQ(baselineConnectionCount, model.getConcreteModelObjects<ZoneHVACEquipmentConnections>().size());
  EXPECT_EQ(baselineEquipmentListCount, model.getConcreteModelObjects<ZoneHVACEquipmentList>().size());
  EXPECT_FALSE(zone.getImpl<detail::ThermalZone_Impl>()->zoneHVACEquipmentConnections());
  EXPECT_TRUE(airLoop.thermalZones().empty());
}

TEST_F(EPModelFixture, AirLoopHVAC_CompositeDemandBranchPreparationFailurePreservesExistingZoneAndIdealLoadsIdentity) {
  Model model;
  AirLoopHVAC airLoop(model);
  ThermalZone zone(model);
  AirTerminalSingleDuctConstantVolumeNoReheat terminal(model);
  ASSERT_TRUE(zone.setUseIdealAirLoads(true));

  auto connections = zone.getImpl<detail::ThermalZone_Impl>()->zoneHVACEquipmentConnections();
  ASSERT_TRUE(connections);
  const auto connectionHandle = connections->handle();
  auto equipmentList = connections->zoneHVACEquipmentList();
  const auto equipmentListHandle = equipmentList.handle();
  const auto baselineEquipment = equipmentList.equipment();
  ASSERT_EQ(1u, baselineEquipment.size());
  const auto idealLoadsHandle = baselineEquipment.front().handle();
  const auto baselineInletNodes = connections->zoneAirInletNodes();
  const auto baselineReturnNodes = connections->zoneReturnAirNodes();
  const auto baselineSplitterOutlets = airLoop.zoneSplitter().outletModelObjects();
  const auto baselineMixerInlets = airLoop.zoneMixer().inletModelObjects();
  const auto baselineNodeHandles = nodeHandles(model);

  {
    test::ScopedTestFailure failure(model, detail::TestFailurePoint::AirLoopAfterZonePrepared);
    EXPECT_FALSE(airLoop.addBranchForZone(zone, terminal));
  }

  EXPECT_TRUE(model.getObject(connectionHandle));
  EXPECT_TRUE(model.getObject(equipmentListHandle));
  EXPECT_TRUE(model.getObject(idealLoadsHandle));
  EXPECT_EQ(baselineEquipment, equipmentList.equipment());
  EXPECT_EQ(baselineInletNodes, connections->zoneAirInletNodes());
  EXPECT_EQ(baselineReturnNodes, connections->zoneReturnAirNodes());
  EXPECT_EQ(baselineSplitterOutlets, airLoop.zoneSplitter().outletModelObjects());
  EXPECT_EQ(baselineMixerInlets, airLoop.zoneMixer().inletModelObjects());
  EXPECT_EQ(baselineNodeHandles, nodeHandles(model));
  EXPECT_TRUE(zone.useIdealAirLoads());
  EXPECT_TRUE(airLoop.thermalZones().empty());
  EXPECT_FALSE(terminal.airLoopHVAC());

  ASSERT_TRUE(airLoop.addBranchForZone(zone, terminal));
  EXPECT_FALSE(model.getObject(idealLoadsHandle));
  EXPECT_FALSE(zone.useIdealAirLoads());
  ASSERT_EQ(1u, zone.equipment().size());
  EXPECT_EQ(terminal.cast<ModelObject>(), zone.equipment().front());
  ASSERT_EQ(1u, airLoop.thermalZones().size());
  EXPECT_EQ(zone, airLoop.thermalZones().front());
}

TEST_F(EPModelFixture, AirLoopHVAC_DemandBranchZonePreparationFailurePreservesExistingNodeListsExactly) {
  Model model;
  AirLoopHVAC airLoop(model);
  ThermalZone zone(model);
  auto connections = zone.getImpl<detail::ThermalZone_Impl>()->getZoneHVACEquipmentConnections();
  auto connectionsImpl = connections.getImpl<detail::ZoneHVACEquipmentConnections_Impl>();
  ASSERT_TRUE(connectionsImpl);

  Node existingInlet1(model);
  Node existingInlet2(model);
  Node existingReturn1(model);
  ASSERT_TRUE(connectionsImpl->addZoneAirInletNode(existingInlet1));
  ASSERT_TRUE(connectionsImpl->addZoneAirInletNode(existingInlet2));
  ASSERT_TRUE(connectionsImpl->addZoneReturnAirNode(existingReturn1));
  const auto baselineInletNodes = connections.zoneAirInletNodes();
  const auto baselineReturnNodes = connections.zoneReturnAirNodes();
  const auto inletTarget = connections.getTarget(openstudio::ZoneHVAC_EquipmentConnectionsFields::ZoneAirInletNodeorNodeListName);
  const auto returnTarget = connections.getTarget(openstudio::ZoneHVAC_EquipmentConnectionsFields::ZoneReturnAirNodeorNodeListName);
  ASSERT_TRUE(inletTarget);
  ASSERT_TRUE(returnTarget);
  const auto inletTargetHandle = inletTarget->handle();
  const auto returnTargetHandle = returnTarget->handle();
  const auto baselineNodeHandles = nodeHandles(model);

  {
    test::ScopedTestFailure failure(model, detail::TestFailurePoint::AirLoopAfterZonePrepared);
    EXPECT_FALSE(airLoop.addBranchForZone(zone));
  }

  EXPECT_EQ(baselineInletNodes, connections.zoneAirInletNodes());
  EXPECT_EQ(baselineReturnNodes, connections.zoneReturnAirNodes());
  ASSERT_TRUE(connections.getTarget(openstudio::ZoneHVAC_EquipmentConnectionsFields::ZoneAirInletNodeorNodeListName));
  ASSERT_TRUE(connections.getTarget(openstudio::ZoneHVAC_EquipmentConnectionsFields::ZoneReturnAirNodeorNodeListName));
  EXPECT_EQ(inletTargetHandle, connections.getTarget(openstudio::ZoneHVAC_EquipmentConnectionsFields::ZoneAirInletNodeorNodeListName)->handle());
  EXPECT_EQ(returnTargetHandle, connections.getTarget(openstudio::ZoneHVAC_EquipmentConnectionsFields::ZoneReturnAirNodeorNodeListName)->handle());
  EXPECT_EQ(baselineNodeHandles, nodeHandles(model));
  EXPECT_TRUE(airLoop.thermalZones().empty());
}

TEST_F(EPModelFixture, AirLoopHVAC_DemandBranchZonePreparationFailurePreservesUnresolvedInletAndReturnBackingTextThenRetries) {
  Model model;
  AirLoopHVAC airLoop(model);
  ThermalZone zone(model);
  auto connections = zone.getImpl<detail::ThermalZone_Impl>()->getZoneHVACEquipmentConnections();
  auto connectionsImpl = connections.getImpl<detail::ZoneHVACEquipmentConnections_Impl>();
  ASSERT_TRUE(connectionsImpl);

  constexpr unsigned inletField = openstudio::ZoneHVAC_EquipmentConnectionsFields::ZoneAirInletNodeorNodeListName;
  constexpr unsigned returnField = openstudio::ZoneHVAC_EquipmentConnectionsFields::ZoneReturnAirNodeorNodeListName;
  const std::string unresolvedInlet = "Unresolved Existing Zone Inlet";
  const std::string unresolvedReturn = "Unresolved Existing Zone Return";
  ASSERT_TRUE(connectionsImpl->setPointer(inletField, openstudio::Handle(), false));
  ASSERT_TRUE(connectionsImpl->setPointer(returnField, openstudio::Handle(), false));
  ASSERT_TRUE(connectionsImpl->openstudio::detail::IdfObject_Impl::setString(inletField, unresolvedInlet, false));
  ASSERT_TRUE(connectionsImpl->openstudio::detail::IdfObject_Impl::setString(returnField, unresolvedReturn, false));
  ASSERT_FALSE(connections.getField(inletField, false));
  ASSERT_FALSE(connections.getField(returnField, false));
  ASSERT_FALSE(model.getConcreteModelObjectByName<Node>(unresolvedInlet));
  ASSERT_FALSE(model.getConcreteModelObjectByName<Node>(unresolvedReturn));
  const auto baselineHandles = workspaceHandles(model);

  {
    test::ScopedTestFailure failure(model, detail::TestFailurePoint::AirLoopAfterZonePrepared);
    EXPECT_FALSE(airLoop.addBranchForZone(zone));
  }

  EXPECT_EQ(baselineHandles, workspaceHandles(model));
  EXPECT_FALSE(connections.getField(inletField, false));
  EXPECT_FALSE(connections.getField(returnField, false));
  const auto restoredInlet = connectionsImpl->openstudio::detail::IdfObject_Impl::getString(inletField, false, true);
  const auto restoredReturn = connectionsImpl->openstudio::detail::IdfObject_Impl::getString(returnField, false, true);
  ASSERT_TRUE(restoredInlet);
  ASSERT_TRUE(restoredReturn);
  EXPECT_EQ(unresolvedInlet, *restoredInlet);
  EXPECT_EQ(unresolvedReturn, *restoredReturn);
  EXPECT_FALSE(model.getConcreteModelObjectByName<Node>(unresolvedInlet));
  EXPECT_FALSE(model.getConcreteModelObjectByName<Node>(unresolvedReturn));
  EXPECT_TRUE(airLoop.thermalZones().empty());

  ASSERT_TRUE(airLoop.addBranchForZone(zone));
  EXPECT_TRUE(connections.getField(inletField, false));
  EXPECT_TRUE(connections.getField(returnField, false));
  EXPECT_EQ(std::vector<ThermalZone>{zone}, airLoop.thermalZones());
}

TEST_F(EPModelFixture, AirLoopHVAC_CompositeDemandBranchBeforeStraightTerminalInsertionRestoresOwnedBranchAndZoneState) {
  Model model;
  AirLoopHVAC airLoop(model);
  ThermalZone zone(model);
  AirTerminalSingleDuctConstantVolumeNoReheat terminal(model);

  const auto baselineSplitterOutlets = airLoop.zoneSplitter().outletModelObjects();
  const auto baselineMixerInlets = airLoop.zoneMixer().inletModelObjects();
  const auto baselineNodeHandles = nodeHandles(model);
  const auto baselineConnectionCount = model.getConcreteModelObjects<ZoneHVACEquipmentConnections>().size();
  const auto baselineEquipmentListCount = model.getConcreteModelObjects<ZoneHVACEquipmentList>().size();
  const auto baselineAirDistributionUnitCount = model.getConcreteModelObjects<ZoneHVACAirDistributionUnit>().size();

  {
    test::ScopedTestFailure failure(model, detail::TestFailurePoint::AirLoopBeforeTerminalAttachment);
    EXPECT_FALSE(airLoop.addBranchForZone(zone, terminal));
  }

  EXPECT_EQ(baselineSplitterOutlets, airLoop.zoneSplitter().outletModelObjects());
  EXPECT_EQ(baselineMixerInlets, airLoop.zoneMixer().inletModelObjects());
  EXPECT_EQ(baselineNodeHandles, nodeHandles(model));
  EXPECT_EQ(baselineConnectionCount, model.getConcreteModelObjects<ZoneHVACEquipmentConnections>().size());
  EXPECT_EQ(baselineEquipmentListCount, model.getConcreteModelObjects<ZoneHVACEquipmentList>().size());
  EXPECT_EQ(baselineAirDistributionUnitCount, model.getConcreteModelObjects<ZoneHVACAirDistributionUnit>().size());
  EXPECT_FALSE(zone.getImpl<detail::ThermalZone_Impl>()->zoneHVACEquipmentConnections());
  EXPECT_FALSE(terminal.inletModelObject());
  EXPECT_FALSE(terminal.outletModelObject());
  EXPECT_FALSE(terminal.airLoopHVAC());
  EXPECT_TRUE(airLoop.thermalZones().empty());
}

TEST_F(EPModelFixture, AirLoopHVAC_CompositeDualDuctTerminalPreparationFailureRestoresAllOwnedState) {
  Model model;
  AirLoopHVAC airLoop(model, true);
  ThermalZone zone(model);
  AirTerminalDualDuctConstantVolume terminal(model);

  const auto baselineDemandInletNodes = airLoop.demandInletNodes();
  const auto baselineSplitterOutlets = airLoop.zoneSplitter().outletModelObjects();
  const auto baselineMixerInlets = airLoop.zoneMixer().inletModelObjects();
  const auto baselineNodeHandles = nodeHandles(model);
  const auto baselineSupplyPathCount = model.getConcreteModelObjects<AirLoopHVACSupplyPath>().size();
  const auto baselineZoneSplitterCount = model.getConcreteModelObjects<AirLoopHVACZoneSplitter>().size();
  const auto baselineConnectionCount = model.getConcreteModelObjects<ZoneHVACEquipmentConnections>().size();
  const auto baselineEquipmentListCount = model.getConcreteModelObjects<ZoneHVACEquipmentList>().size();
  const auto baselineAirDistributionUnitCount = model.getConcreteModelObjects<ZoneHVACAirDistributionUnit>().size();

  {
    test::ScopedTestFailure failure(model, detail::TestFailurePoint::AirLoopAfterDualDuctTerminalPrepared);
    EXPECT_FALSE(airLoop.addBranchForZone(zone, terminal));
  }

  EXPECT_EQ(baselineDemandInletNodes, airLoop.demandInletNodes());
  EXPECT_EQ(baselineSplitterOutlets, airLoop.zoneSplitter().outletModelObjects());
  EXPECT_EQ(baselineMixerInlets, airLoop.zoneMixer().inletModelObjects());
  EXPECT_EQ(baselineNodeHandles, nodeHandles(model));
  EXPECT_EQ(baselineSupplyPathCount, model.getConcreteModelObjects<AirLoopHVACSupplyPath>().size());
  EXPECT_EQ(baselineZoneSplitterCount, model.getConcreteModelObjects<AirLoopHVACZoneSplitter>().size());
  EXPECT_EQ(baselineConnectionCount, model.getConcreteModelObjects<ZoneHVACEquipmentConnections>().size());
  EXPECT_EQ(baselineEquipmentListCount, model.getConcreteModelObjects<ZoneHVACEquipmentList>().size());
  EXPECT_EQ(baselineAirDistributionUnitCount, model.getConcreteModelObjects<ZoneHVACAirDistributionUnit>().size());
  EXPECT_FALSE(zone.getImpl<detail::ThermalZone_Impl>()->zoneHVACEquipmentConnections());
  EXPECT_FALSE(terminal.hotAirInletNode());
  EXPECT_FALSE(terminal.coldAirInletNode());
  EXPECT_FALSE(terminal.outletModelObject());
  EXPECT_FALSE(terminal.airLoopHVAC());
  EXPECT_TRUE(terminal.getSources(openstudio::IddObjectType::ZoneHVAC_AirDistributionUnit).empty());
  EXPECT_TRUE(airLoop.thermalZones().empty());
}

TEST_F(EPModelFixture, AirLoopHVAC_CommittedSecondZoneDoesNotRetainProvisionalReservationNode) {
  Model model;
  AirLoopHVAC airLoop(model);
  ThermalZone zone1(model);
  ThermalZone zone2(model);

  ASSERT_TRUE(airLoop.addBranchForZone(zone1));
  const auto provisionalNodeName = airLoop.nameString() + " Demand Branch Node 2";
  ASSERT_FALSE(model.getConcreteModelObjectByName<Node>(provisionalNodeName));

  ASSERT_TRUE(airLoop.addBranchForZone(zone2));

  EXPECT_FALSE(model.getConcreteModelObjectByName<Node>(provisionalNodeName));
  EXPECT_EQ(2u, airLoop.thermalZones().size());
  EXPECT_EQ(2u, airLoop.zoneSplitter().outletModelObjects().size());
  expectDemandBranchParity(airLoop);
}

TEST_F(EPModelFixture, AirLoopHVAC_RemoveBranchForZone_FailurePaths_NoTopologyMutation) {
  Model model;
  AirLoopHVAC airLoop(model);
  ThermalZone zone1(model);
  ThermalZone zone2(model);
  ThermalZone zone3(model);
  AirTerminalSingleDuctConstantVolumeNoReheat terminal1(model);
  AirTerminalSingleDuctConstantVolumeNoReheat terminal2(model);

  ASSERT_TRUE(airLoop.addBranchForZone(zone1, terminal1));
  ASSERT_TRUE(airLoop.addBranchForZone(zone2, terminal2));

  const auto baseDemandSize = airLoop.demandComponents().size();
  const auto baseBranchCount = airLoop.zoneSplitter().outletModelObjects().size();
  const auto baseZones = zoneHandles(airLoop);

  EXPECT_FALSE(airLoop.removeBranchForZone(zone3));
  EXPECT_EQ(baseDemandSize, airLoop.demandComponents().size());
  EXPECT_EQ(baseBranchCount, airLoop.zoneSplitter().outletModelObjects().size());
  EXPECT_EQ(baseZones, zoneHandles(airLoop));

  Model otherModel;
  ThermalZone foreignZone(otherModel);
  EXPECT_FALSE(airLoop.removeBranchForZone(foreignZone));
  EXPECT_EQ(baseDemandSize, airLoop.demandComponents().size());
  EXPECT_EQ(baseBranchCount, airLoop.zoneSplitter().outletModelObjects().size());
  EXPECT_EQ(baseZones, zoneHandles(airLoop));

  ASSERT_TRUE(airLoop.removeBranchForZone(zone2));
  const auto afterFirstRemoveDemandSize = airLoop.demandComponents().size();
  const auto afterFirstRemoveBranchCount = airLoop.zoneSplitter().outletModelObjects().size();
  const auto afterFirstRemoveZones = zoneHandles(airLoop);

  EXPECT_FALSE(airLoop.removeBranchForZone(zone2));
  EXPECT_EQ(afterFirstRemoveDemandSize, airLoop.demandComponents().size());
  EXPECT_EQ(afterFirstRemoveBranchCount, airLoop.zoneSplitter().outletModelObjects().size());
  EXPECT_EQ(afterFirstRemoveZones, zoneHandles(airLoop));
}

TEST_F(EPModelFixture, AirLoopHVAC_RemoveBranchForZoneRejectsUnmatchedConnectorLeafWithoutMutation) {
  Model model;
  AirLoopHVAC airLoop(model);
  ThermalZone zone(model);
  AirTerminalSingleDuctConstantVolumeNoReheat terminal(model);
  ASSERT_TRUE(airLoop.addBranchForZone(zone, terminal));

  Node unmatchedSupplyNode(model);
  auto splitter = airLoop.zoneSplitter();
  ASSERT_TRUE(splitter.setOutletModelObject(splitter.nextBranchIndex(), unmatchedSupplyNode));
  const auto originalHandles = workspaceHandles(model);
  const auto originalSplitter = objectHandles(splitter.outletModelObjects());
  const auto originalMixer = objectHandles(airLoop.zoneMixer().inletModelObjects());
  const auto terminalHandle = terminal.handle();

  EXPECT_FALSE(airLoop.removeBranchForZone(zone));
  EXPECT_EQ(originalHandles, workspaceHandles(model));
  EXPECT_EQ(originalSplitter, objectHandles(splitter.outletModelObjects()));
  EXPECT_EQ(originalMixer, objectHandles(airLoop.zoneMixer().inletModelObjects()));
  EXPECT_TRUE(model.getObject(terminalHandle));
  ASSERT_EQ(1u, airLoop.thermalZones().size());
  EXPECT_EQ(zone, airLoop.thermalZones().front());
}

TEST_F(EPModelFixture, AirLoopHVAC_AddBranchForHVACComponent_MultiBranchAndFailurePaths) {
  Model model;
  AirLoopHVAC airLoop(model);
  AirTerminalSingleDuctConstantVolumeNoReheat terminal1(model);
  AirTerminalSingleDuctConstantVolumeNoReheat terminal2(model);

  ASSERT_TRUE(airLoop.addBranchForHVACComponent(terminal1));
  EXPECT_FALSE(terminal2.airLoopHVAC());
  ASSERT_TRUE(airLoop.addBranchForHVACComponent(terminal2));
  expectDemandBranchParity(airLoop);
  EXPECT_EQ(2u, airLoop.zoneSplitter().outletModelObjects().size());
  EXPECT_EQ(2u, demandCount(airLoop, openstudio::IddObjectType::AirTerminal_SingleDuct_ConstantVolume_NoReheat));

  const auto baselineDemandSize = airLoop.demandComponents().size();

  Model otherModel;
  AirTerminalSingleDuctConstantVolumeNoReheat foreignTerminal(otherModel);
  EXPECT_FALSE(airLoop.addBranchForHVACComponent(foreignTerminal));
  EXPECT_EQ(baselineDemandSize, airLoop.demandComponents().size());
  expectDemandBranchParity(airLoop);
}

TEST_F(EPModelFixture, AirLoopHVAC_DemandSide_HVACComponentRemove_UpdatesTopology) {
  {
    Model model;
    AirLoopHVAC airLoop(model);
    AirTerminalSingleDuctConstantVolumeNoReheat terminal(model);

    ASSERT_TRUE(airLoop.addBranchForHVACComponent(terminal));
    ASSERT_EQ(1u, demandCount(airLoop, openstudio::IddObjectType::AirTerminal_SingleDuct_ConstantVolume_NoReheat));
    terminal.remove();
    EXPECT_EQ(0u, demandCount(airLoop, openstudio::IddObjectType::AirTerminal_SingleDuct_ConstantVolume_NoReheat));
    expectDemandBranchParity(airLoop);
  }

  {
    Model model;
    AirLoopHVAC airLoop(model);
    ThermalZone zone(model);
    AirTerminalSingleDuctConstantVolumeNoReheat terminal(model);

    ASSERT_TRUE(airLoop.addBranchForZone(zone, terminal));
    ASSERT_EQ(1u, airLoop.thermalZones().size());
    terminal.remove();
    EXPECT_EQ(0u, demandCount(airLoop, openstudio::IddObjectType::AirTerminal_SingleDuct_ConstantVolume_NoReheat));
    expectDemandBranchParity(airLoop);

    EXPECT_TRUE(airLoop.removeBranchForZone(zone));
    EXPECT_TRUE(airLoop.thermalZones().empty());
    EXPECT_EQ(5u, airLoop.demandComponents().size());
  }
}

TEST_F(EPModelFixture, AirLoopHVAC_OutdoorAirConvenienceApis_WithoutOASystem) {
  Model model;
  AirLoopHVAC airLoop(model);

  EXPECT_TRUE(airLoop.oaComponents().empty());
  EXPECT_FALSE(airLoop.outdoorAirNode());
  EXPECT_FALSE(airLoop.reliefAirNode());
  EXPECT_FALSE(airLoop.mixedAirNode());
  EXPECT_FALSE(airLoop.returnAirNode());
  EXPECT_FALSE(airLoop.returnFan());
  EXPECT_FALSE(airLoop.reliefFan());
}

TEST_F(EPModelFixture, AirLoopHVAC_OutdoorAirConvenienceApis_WithOASystem) {
  Model model;
  AirLoopHVAC airLoop(model);
  AirLoopHVACOutdoorAirSystem oaSystem(model);

  auto supplyInletNode = airLoop.supplyInletNode();
  ASSERT_TRUE(oaSystem.addToNode(supplyInletNode));

  auto outdoorAirNode = airLoop.outdoorAirNode();
  ASSERT_TRUE(outdoorAirNode);
  EXPECT_EQ(*outdoorAirNode, *oaSystem.outboardOANode());

  auto reliefAirNode = airLoop.reliefAirNode();
  ASSERT_TRUE(reliefAirNode);
  EXPECT_EQ(*reliefAirNode, *oaSystem.outboardReliefNode());

  auto mixedAirNode = airLoop.mixedAirNode();
  ASSERT_TRUE(mixedAirNode);
  ASSERT_TRUE(oaSystem.mixedAirModelObject());
  EXPECT_EQ(*mixedAirNode, oaSystem.mixedAirModelObject()->cast<Node>());

  auto returnAirNode = airLoop.returnAirNode();
  ASSERT_TRUE(returnAirNode);
  ASSERT_TRUE(oaSystem.returnAirModelObject());
  EXPECT_EQ(*returnAirNode, oaSystem.returnAirModelObject()->cast<Node>());

  EXPECT_EQ(oaSystem.components(), airLoop.oaComponents());
}

TEST_F(EPModelFixture, AirLoopHVAC_FanHelpers_SelectExpectedFans) {
  {
    Model model;
    AirLoopHVAC airLoop(model);
    AirLoopHVACOutdoorAirSystem oaSystem(model);
    FanConstantVolume returnFan(model);
    FanComponentModel reliefFan(model);

    auto supplyInletNode = airLoop.supplyInletNode();
    ASSERT_TRUE(returnFan.addToNode(supplyInletNode));

    auto returnFanOutletObject = returnFan.outletModelObject();
    ASSERT_TRUE(returnFanOutletObject);
    auto returnFanOutletNode = returnFanOutletObject->optionalCast<Node>();
    ASSERT_TRUE(returnFanOutletNode);
    ASSERT_TRUE(oaSystem.addToNode(*returnFanOutletNode));

    auto reliefNode = oaSystem.outboardReliefNode();
    ASSERT_TRUE(reliefNode);
    ASSERT_TRUE(reliefFan.addToNode(*reliefNode));

    auto selectedReturnFan = airLoop.returnFan();
    ASSERT_TRUE(selectedReturnFan);
    EXPECT_EQ(returnFan.cast<HVACComponent>(), *selectedReturnFan);

    auto selectedReliefFan = airLoop.reliefFan();
    ASSERT_TRUE(selectedReliefFan);
    EXPECT_EQ(reliefFan.cast<HVACComponent>(), *selectedReliefFan);
  }

  {
    Model model;
    AirLoopHVAC airLoop(model);
    FanVariableVolume supplyFan1(model);
    FanSystemModel supplyFan2(model);

    auto supplyInletNode = airLoop.supplyInletNode();
    ASSERT_TRUE(supplyFan1.addToNode(supplyInletNode));

    auto supplyFan1Outlet = supplyFan1.outletModelObject();
    ASSERT_TRUE(supplyFan1Outlet);
    auto supplyFan1OutletNode = supplyFan1Outlet->optionalCast<Node>();
    ASSERT_TRUE(supplyFan1OutletNode);
    ASSERT_TRUE(supplyFan2.addToNode(*supplyFan1OutletNode));

    auto selectedSupplyFan = airLoop.supplyFan();
    ASSERT_TRUE(selectedSupplyFan);
    EXPECT_EQ(supplyFan2.cast<HVACComponent>(), *selectedSupplyFan);
  }
}

TEST_F(EPModelFixture, AirLoopHVAC_SizingSystem_IsLoopOwnedCompanionObject) {
  Model model;
  AirLoopHVAC airLoop(model);

  auto sizingSystem = airLoop.sizingSystem();
  EXPECT_EQ(SizingSystem::iddObjectType(), sizingSystem.iddObject().type());

  const auto sizingSystems = model.getConcreteModelObjects<SizingSystem>();
  ASSERT_EQ(1u, sizingSystems.size());
  EXPECT_EQ(sizingSystem, sizingSystems.front());
}

TEST_F(EPModelFixture, AirLoopHVAC_AvailabilitySchedule_IsBackedByCanonicalScheduledManager) {
  Model model;
  AirLoopHVAC airLoop(model);

  auto schedule = airLoop.availabilitySchedule();
  auto defaultConstant = schedule.optionalCast<ScheduleConstant>();
  ASSERT_TRUE(defaultConstant);
  EXPECT_DOUBLE_EQ(1.0, defaultConstant->value());

  auto managers = airLoop.availabilityManagers();
  ASSERT_EQ(1u, managers.size());
  auto scheduled = managers.front().optionalCast<AvailabilityManagerScheduled>();
  ASSERT_TRUE(scheduled);
  EXPECT_EQ(schedule.cast<ModelObject>(), scheduled->schedule().cast<ModelObject>());
  // Like Model's ForwardTranslator: named after the loop, using the always-on schedule
  EXPECT_EQ(airLoop.nameString() + " Availability Manager", scheduled->nameString());
  EXPECT_EQ(model.alwaysOnDiscreteSchedule(), schedule);
}

TEST_F(EPModelFixture, AirLoopHVAC_SetAvailabilitySchedule_UsesScheduledManager) {
  Model model;
  AirLoopHVAC airLoop(model);
  ScheduleCompact compactSchedule(model);
  ASSERT_TRUE(compactSchedule.setToConstantValue(0.4));

  EXPECT_TRUE(airLoop.setAvailabilitySchedule(compactSchedule));
  EXPECT_EQ(compactSchedule.cast<ModelObject>(), airLoop.availabilitySchedule().cast<ModelObject>());
  ASSERT_TRUE(compactSchedule.scheduleTypeLimits());
  EXPECT_EQ("Availability", compactSchedule.scheduleTypeLimits()->unitType());

  auto managers = airLoop.availabilityManagers();
  ASSERT_EQ(1u, managers.size());
  auto scheduled = managers.front().optionalCast<AvailabilityManagerScheduled>();
  ASSERT_TRUE(scheduled);
  EXPECT_EQ(compactSchedule.cast<ModelObject>(), scheduled->schedule().cast<ModelObject>());

  ScheduleYear yearSchedule(model);
  EXPECT_TRUE(airLoop.setAvailabilitySchedule(yearSchedule));
  EXPECT_EQ(yearSchedule.cast<ModelObject>(), airLoop.availabilitySchedule().cast<ModelObject>());
  ASSERT_TRUE(yearSchedule.scheduleTypeLimits());
  EXPECT_EQ("Availability", yearSchedule.scheduleTypeLimits()->unitType());
}

TEST_F(EPModelFixture, AirLoopHVAC_SetAvailabilitySchedule_RejectsIncompatibleScheduleTypeLimits) {
  Model model;
  AirLoopHVAC airLoop(model);
  ScheduleConstant wrongSchedule(model);
  ASSERT_TRUE(wrongSchedule.setValue(18.0));
  ScheduleTypeLimits temperatureLimits(model);
  ASSERT_TRUE(temperatureLimits.setUnitType("Temperature"));
  ASSERT_TRUE(wrongSchedule.setScheduleTypeLimits(temperatureLimits));

  EXPECT_FALSE(airLoop.setAvailabilitySchedule(wrongSchedule));
}

TEST_F(EPModelFixture, AirLoopHVAC_AvailabilityManagerMutators_PreserveCanonicalScheduledManager) {
  Model model;
  AirLoopHVAC airLoop(model);
  AvailabilityManagerNightCycle nightCycle(model);

  EXPECT_TRUE(airLoop.addAvailabilityManager(nightCycle));
  EXPECT_EQ(2u, airLoop.availabilityManagers().size());

  airLoop.resetAvailabilityManagers();
  auto managersAfterReset = airLoop.availabilityManagers();
  ASSERT_EQ(1u, managersAfterReset.size());
  EXPECT_TRUE(managersAfterReset.front().optionalCast<AvailabilityManagerScheduled>());

  auto scheduled = managersAfterReset.front().cast<AvailabilityManagerScheduled>();
  EXPECT_TRUE(airLoop.removeAvailabilityManager(scheduled));

  auto managersAfterRemove = airLoop.availabilityManagers();
  ASSERT_EQ(1u, managersAfterRemove.size());
  EXPECT_TRUE(managersAfterRemove.front().optionalCast<AvailabilityManagerScheduled>());
}

TEST_F(EPModelFixture, AirLoopHVAC_Canonicalize_DeduplicatesKeyedCompanions) {
  Model model;
  AirLoopHVAC airLoop(model);

  AirLoopHVACSupplyPath duplicateSupplyPath(model);
  duplicateSupplyPath.setName("Duplicate Supply Path");
  ASSERT_TRUE(duplicateSupplyPath.getImpl<detail::AirLoopHVACSupplyPath_Impl>()->setSupplyAirPathInletNode(airLoop.demandInletNode()));

  AirLoopHVACReturnPath duplicateReturnPath(model);
  duplicateReturnPath.setName("Duplicate Return Path");
  ASSERT_TRUE(duplicateReturnPath.getImpl<detail::AirLoopHVACReturnPath_Impl>()->setReturnAirPathOutletNode(airLoop.demandOutletNode()));

  AirLoopHVACZoneSplitter duplicateZoneSplitter(model);
  duplicateZoneSplitter.setName("Duplicate Zone Splitter");
  ASSERT_TRUE(duplicateZoneSplitter.getImpl<detail::AirLoopHVACZoneSplitter_Impl>()->setInletNode(airLoop.demandInletNode()));

  AirLoopHVACZoneMixer duplicateZoneMixer(model);
  duplicateZoneMixer.setName("Duplicate Zone Mixer");
  ASSERT_TRUE(duplicateZoneMixer.getImpl<detail::AirLoopHVACZoneMixer_Impl>()->setOutletNode(airLoop.demandOutletNode()));

  SizingSystem duplicateSizingSystem(model, airLoop);
  duplicateSizingSystem.setName("Duplicate Sizing System");

  EXPECT_EQ(2u, matchingSupplyPathCount(model, airLoop));
  EXPECT_EQ(2u, matchingReturnPathCount(model, airLoop));
  EXPECT_EQ(2u, matchingZoneSplitterCount(model, airLoop));
  EXPECT_EQ(2u, matchingZoneMixerCount(model, airLoop));
  EXPECT_EQ(2u, matchingSizingSystemCount(model, airLoop));

  auto report = model.canonicalize(SanitizationPolicy::Repair);

  EXPECT_EQ(1u, matchingSupplyPathCount(model, airLoop));
  EXPECT_EQ(1u, matchingReturnPathCount(model, airLoop));
  EXPECT_EQ(1u, matchingZoneSplitterCount(model, airLoop));
  EXPECT_EQ(1u, matchingZoneMixerCount(model, airLoop));
  EXPECT_EQ(1u, matchingSizingSystemCount(model, airLoop));
  EXPECT_FALSE(duplicateSupplyPath.initialized());
  EXPECT_FALSE(duplicateReturnPath.initialized());
  EXPECT_FALSE(duplicateZoneSplitter.initialized());
  EXPECT_FALSE(duplicateZoneMixer.initialized());
  EXPECT_GT(report.warningCount, 0u);
}

TEST_F(EPModelFixture, AirLoopHVAC_Canonicalize_OwnsPathConnectorRelationshipsAfterPathsVisited) {
  Model model;
  AirLoopHVAC airLoop(model);
  auto airLoopImpl = airLoop.getImpl<detail::AirLoopHVAC_Impl>();
  ASSERT_TRUE(airLoopImpl);

  auto supplyPath = airLoopImpl->airLoopHVACSupplyPath();
  auto returnPath = airLoopImpl->airLoopHVACReturnPath();
  auto zoneSplitter = airLoop.zoneSplitter();
  auto zoneMixer = airLoop.zoneMixer();

  ASSERT_FALSE(zoneSplitter.remove().empty());
  ASSERT_FALSE(zoneMixer.remove().empty());

  // Force the arbitrary discovery order that exposed the Windows failure: the
  // paths are visited before AirLoopHVAC recreates their connector objects.
  detail::LoadContext context{model, SanitizationPolicy::Repair, SanitizationReport{}, {}};
  supplyPath.getImpl<detail::AirLoopHVACSupplyPath_Impl>()->canonicalize(context);
  returnPath.getImpl<detail::AirLoopHVACReturnPath_Impl>()->canonicalize(context);
  ASSERT_TRUE(context.visited.contains(supplyPath.handle()));
  ASSERT_TRUE(context.visited.contains(returnPath.handle()));

  EXPECT_NO_THROW(airLoopImpl->canonicalize(context));
  EXPECT_EQ(0u, context.report.errorCount);
  ASSERT_EQ(1u, supplyPath.components().size());
  ASSERT_EQ(1u, returnPath.components().size());
  EXPECT_EQ(airLoop.zoneSplitter().cast<ModelObject>(), supplyPath.components().front());
  EXPECT_EQ(airLoop.zoneMixer().cast<ModelObject>(), returnPath.components().front());
}

TEST_F(EPModelFixture, AirLoopHVAC_Canonicalize_ReplacesDuplicateConnectorsAfterPathsVisited) {
  Model model;
  AirLoopHVAC airLoop(model);
  auto airLoopImpl = airLoop.getImpl<detail::AirLoopHVAC_Impl>();
  ASSERT_TRUE(airLoopImpl);

  auto supplyPath = airLoopImpl->airLoopHVACSupplyPath();
  auto returnPath = airLoopImpl->airLoopHVACReturnPath();
  const auto originalZoneSplitter = airLoop.zoneSplitter();
  const auto originalZoneMixer = airLoop.zoneMixer();

  AirLoopHVACZoneSplitter replacementZoneSplitter(model);
  ASSERT_TRUE(replacementZoneSplitter.setName("A Replacement Zone Splitter"));
  ASSERT_TRUE(replacementZoneSplitter.getImpl<detail::AirLoopHVACZoneSplitter_Impl>()->setInletNode(airLoop.demandInletNode()));
  AirLoopHVACZoneMixer replacementZoneMixer(model);
  ASSERT_TRUE(replacementZoneMixer.setName("A Replacement Zone Mixer"));
  ASSERT_TRUE(replacementZoneMixer.getImpl<detail::AirLoopHVACZoneMixer_Impl>()->setOutletNode(airLoop.demandOutletNode()));

  // The paths have already accepted the original connector rows when the
  // AirLoop chooses its deterministic connector from the duplicate candidates.
  detail::LoadContext context{model, SanitizationPolicy::Repair, SanitizationReport{}, {}};
  supplyPath.getImpl<detail::AirLoopHVACSupplyPath_Impl>()->canonicalize(context);
  returnPath.getImpl<detail::AirLoopHVACReturnPath_Impl>()->canonicalize(context);

  EXPECT_NO_THROW(airLoopImpl->canonicalize(context));
  EXPECT_EQ(0u, context.report.errorCount);
  EXPECT_FALSE(model.getObject(originalZoneSplitter.handle()));
  EXPECT_FALSE(model.getObject(originalZoneMixer.handle()));
  ASSERT_EQ(1u, supplyPath.components().size());
  ASSERT_EQ(1u, returnPath.components().size());
  EXPECT_EQ(replacementZoneSplitter.cast<ModelObject>(), supplyPath.components().front());
  EXPECT_EQ(replacementZoneMixer.cast<ModelObject>(), returnPath.components().front());
}

TEST_F(EPModelFixture, AirLoopHVAC_Canonicalize_SelectsRootSupplyConnectorAndReplacesWrongReturnConnectorAfterPathsVisited) {
  Model model;
  AirLoopHVAC airLoop(model);
  auto airLoopImpl = airLoop.getImpl<detail::AirLoopHVAC_Impl>();
  ASSERT_TRUE(airLoopImpl);

  auto supplyPath = airLoopImpl->airLoopHVACSupplyPath();
  auto returnPath = airLoopImpl->airLoopHVACReturnPath();
  const auto canonicalZoneSplitter = airLoop.zoneSplitter();
  const auto canonicalZoneMixer = airLoop.zoneMixer();

  AirLoopHVACZoneSplitter wrongZoneSplitter(model);
  AirLoopHVACZoneMixer wrongZoneMixer(model);
  Node downstreamSplitterInlet(model);
  ASSERT_TRUE(wrongZoneSplitter.getImpl<detail::AirLoopHVACZoneSplitter_Impl>()->setInletNode(downstreamSplitterInlet));
  auto supplyPathImpl = supplyPath.getImpl<detail::AirLoopHVACSupplyPath_Impl>();
  auto returnPathImpl = returnPath.getImpl<detail::AirLoopHVACReturnPath_Impl>();
  ASSERT_TRUE(supplyPathImpl->removeComponent(canonicalZoneSplitter.cast<ModelObject>()));
  ASSERT_TRUE(returnPathImpl->removeComponent(canonicalZoneMixer.cast<ModelObject>()));
  ASSERT_TRUE(supplyPathImpl->addComponent(wrongZoneSplitter.cast<ModelObject>()));
  ASSERT_TRUE(returnPathImpl->addComponent(wrongZoneMixer.cast<ModelObject>()));
  ASSERT_TRUE(returnPathImpl->addComponent(canonicalZoneMixer.cast<ModelObject>()));

  detail::LoadContext context{model, SanitizationPolicy::Repair, SanitizationReport{}, {}};
  supplyPathImpl->canonicalize(context);
  returnPathImpl->canonicalize(context);

  EXPECT_NO_THROW(airLoopImpl->canonicalize(context));
  EXPECT_EQ(0u, context.report.errorCount);
  ASSERT_EQ(2u, supplyPath.components().size());
  ASSERT_EQ(1u, returnPath.components().size());
  EXPECT_EQ(canonicalZoneSplitter.cast<ModelObject>(), supplyPath.components()[0]);
  EXPECT_EQ(wrongZoneSplitter.cast<ModelObject>(), supplyPath.components()[1]);
  EXPECT_EQ(canonicalZoneSplitter, airLoop.zoneSplitter());
  EXPECT_EQ(canonicalZoneMixer.cast<ModelObject>(), returnPath.components().front());
}

TEST_F(EPModelFixture, AirLoopHVAC_Canonicalize_PlacesReturnMixerLastAfterPathVisited) {
  Model model;
  AirLoopHVAC airLoop(model);
  auto airLoopImpl = airLoop.getImpl<detail::AirLoopHVAC_Impl>();
  ASSERT_TRUE(airLoopImpl);

  auto returnPath = airLoopImpl->airLoopHVACReturnPath();
  const auto zoneMixer = airLoop.zoneMixer();
  AirLoopHVACReturnPlenum returnPlenum(model);
  auto returnPathImpl = returnPath.getImpl<detail::AirLoopHVACReturnPath_Impl>();

  auto group = returnPath.pushExtensibleGroup().optionalCast<openstudio::WorkspaceExtensibleGroup>();
  ASSERT_TRUE(group);
  ASSERT_TRUE(group->setString(openstudio::AirLoopHVAC_ReturnPathExtensibleFields::ComponentObjectType, returnPlenum.iddObject().name()));
  ASSERT_TRUE(group->setPointer(openstudio::AirLoopHVAC_ReturnPathExtensibleFields::ComponentName, returnPlenum.handle()));
  ASSERT_EQ(2u, returnPath.components().size());
  EXPECT_EQ(zoneMixer.cast<ModelObject>(), returnPath.components().front());
  EXPECT_EQ(returnPlenum.cast<ModelObject>(), returnPath.components().back());

  detail::LoadContext context{model, SanitizationPolicy::Repair, SanitizationReport{}, {}};
  returnPathImpl->canonicalize(context);

  EXPECT_NO_THROW(airLoopImpl->canonicalize(context));
  EXPECT_EQ(0u, context.report.errorCount);
  ASSERT_EQ(2u, returnPath.components().size());
  EXPECT_EQ(returnPlenum.cast<ModelObject>(), returnPath.components().front());
  EXPECT_EQ(zoneMixer.cast<ModelObject>(), returnPath.components().back());
}

TEST_F(EPModelFixture, AirLoopHVAC_Canonicalize_RepairsDemandBranchCountMismatch) {
  Model model;
  AirLoopHVAC airLoop(model);

  Node extraBranchNode(model);
  extraBranchNode.setName("Mismatched Demand Branch Node");
  ASSERT_TRUE(airLoop.zoneSplitter().setOutletModelObject(1u, extraBranchNode));

  EXPECT_EQ(2u, airLoop.zoneSplitter().outletModelObjects().size());
  EXPECT_EQ(1u, airLoop.zoneMixer().inletModelObjects().size());

  auto report = model.canonicalize(SanitizationPolicy::Repair);

  EXPECT_EQ(1u, airLoop.zoneSplitter().outletModelObjects().size());
  EXPECT_EQ(1u, airLoop.zoneMixer().inletModelObjects().size());
  EXPECT_EQ(airLoop.zoneSplitter().outletModelObjects().front(), airLoop.zoneMixer().inletModelObjects().front());
  EXPECT_GT(report.warningCount, 0u);
}

TEST_F(EPModelFixture, AirLoopHVAC_Canonicalize_AddsSupplyWaterCoilControllersToControllerList) {
  Model model;
  AirLoopHVAC airLoop(model);
  PlantLoop plantLoop(model);
  CoilCoolingWater coolingCoil(model);
  CoilHeatingWater heatingCoil(model);

  ASSERT_TRUE(plantLoop.addDemandBranchForComponent(coolingCoil));
  ASSERT_TRUE(plantLoop.addDemandBranchForComponent(heatingCoil));

  auto supplyOutletNode = airLoop.supplyOutletNode();
  ASSERT_TRUE(coolingCoil.addToNode(supplyOutletNode));
  ASSERT_TRUE(heatingCoil.addToNode(supplyOutletNode));
  ASSERT_TRUE(coolingCoil.controllerWaterCoil());
  ASSERT_TRUE(heatingCoil.controllerWaterCoil());

  auto controllerList = airLoop.getModelObjectTarget<AirLoopHVACControllerList>(openstudio::AirLoopHVACFields::ControllerListName);
  ASSERT_TRUE(controllerList);

  auto report = model.canonicalize(SanitizationPolicy::Repair);
  EXPECT_EQ(0u, report.errorCount);

  controllerList = airLoop.getModelObjectTarget<AirLoopHVACControllerList>(openstudio::AirLoopHVACFields::ControllerListName);
  ASSERT_TRUE(controllerList);

  const auto controllers = subsetCastVector<ControllerWaterCoil>(controllerList->controllers());
  ASSERT_EQ(2u, controllers.size());
  EXPECT_TRUE(
    std::ranges::any_of(controllers, [&](const auto& controller) { return controller.handle() == coolingCoil.controllerWaterCoil()->handle(); }));
  EXPECT_TRUE(
    std::ranges::any_of(controllers, [&](const auto& controller) { return controller.handle() == heatingCoil.controllerWaterCoil()->handle(); }));
}

TEST_F(EPModelFixture, AirLoopHVAC_Canonicalize_PreservesControllerForUnsupportedWaterCoilFamily) {
  Model model;
  AirLoopHVAC airLoop(model);
  ControllerWaterCoil importedController(model);
  Node importedSensorNode(model);
  Node importedActuatorNode(model);

  ASSERT_TRUE(importedController.setSensorNode(importedSensorNode));
  ASSERT_TRUE(importedController.setActuatorNode(importedActuatorNode));
  EXPECT_FALSE(importedController.waterCoil());

  // Controller-list mutation is intentionally internal: this fixture represents an
  // imported controller relationship for a water-coil family without a typed EPModel
  // HVACComponent wrapper.
  AirLoopHVACControllerList seededControllerList(model);
  ASSERT_TRUE(seededControllerList.getImpl<detail::AirLoopHVACControllerList_Impl>()->addController(importedController));
  ASSERT_TRUE(airLoop.setPointer(openstudio::AirLoopHVACFields::ControllerListName, seededControllerList.handle()));

  auto report = model.canonicalize(SanitizationPolicy::Repair);
  EXPECT_EQ(0u, report.errorCount);

  auto controllerList = airLoop.getModelObjectTarget<AirLoopHVACControllerList>(openstudio::AirLoopHVACFields::ControllerListName);
  ASSERT_TRUE(controllerList);
  const auto controllers = subsetCastVector<ControllerWaterCoil>(controllerList->controllers());
  ASSERT_EQ(1u, controllers.size());
  EXPECT_EQ(importedController.handle(), controllers.front().handle());
}

TEST_F(EPModelFixture, AirLoopHVAC_NightCycleControlType_UsesAvailabilityManagerNightCycle) {
  Model model;
  AirLoopHVAC airLoop(model);

  EXPECT_EQ("StayOff", airLoop.nightCycleControlType());
  EXPECT_TRUE(airLoop.setNightCycleControlType("CycleOnAny"));
  EXPECT_EQ("CycleOnAny", airLoop.nightCycleControlType());

  bool foundNightCycle = false;
  for (const auto& availabilityManager : airLoop.availabilityManagers()) {
    if (auto nightCycle = availabilityManager.optionalCast<AvailabilityManagerNightCycle>()) {
      foundNightCycle = true;
      EXPECT_EQ("CycleOnAny", nightCycle->controlType());
    }
  }
  EXPECT_TRUE(foundNightCycle);

  EXPECT_FALSE(airLoop.setNightCycleControlType("NotAValidControlType"));
  EXPECT_EQ("CycleOnAny", airLoop.nightCycleControlType());
}

TEST_F(EPModelFixture, AirLoopHVAC_SyncSetpointManagerMixedAirFanNodes_RecognizesVariableVolumeFan) {
  Model model;
  AirLoopHVAC airLoop(model);
  FanVariableVolume fan(model);
  SetpointManagerMixedAir setpointManager(model);

  auto supplyInletNode = airLoop.supplyInletNode();
  ASSERT_TRUE(fan.addToNode(supplyInletNode));

  auto supplyOutletNode = airLoop.supplyOutletNode();
  ASSERT_TRUE(setpointManager.addToNode(supplyOutletNode));

  auto fanInletObject = fan.inletModelObject();
  ASSERT_TRUE(fanInletObject);
  auto fanOutletObject = fan.outletModelObject();
  ASSERT_TRUE(fanOutletObject);

  ASSERT_TRUE(setpointManager.fanInletNode());
  ASSERT_TRUE(setpointManager.fanOutletNode());
  EXPECT_EQ(fanInletObject->cast<Node>(), *setpointManager.fanInletNode());
  EXPECT_EQ(fanOutletObject->cast<Node>(), *setpointManager.fanOutletNode());
}

TEST_F(EPModelFixture, AirLoopHVAC_SyncSetpointManagerMixedAirFanNodes_OutdoorAirStreamNode) {
  Model model;
  AirLoopHVAC airLoop(model);
  FanVariableVolume fan(model);
  AirLoopHVACOutdoorAirSystem outdoorAirSystem(model);

  auto supplyInletNode = airLoop.supplyInletNode();
  ASSERT_TRUE(fan.addToNode(supplyInletNode));
  ASSERT_TRUE(outdoorAirSystem.addToNode(supplyInletNode));

  // An evaporative cooler on the outdoor air stream: its outlet is not on the supply path, but belongs to the loop
  auto oaNode = outdoorAirSystem.outdoorAirModelObject()->cast<Node>();
  EvaporativeCoolerDirectResearchSpecial evaporativeCooler(model);
  ASSERT_TRUE(evaporativeCooler.addToNode(oaNode));
  auto evaporativeCoolerOutletNode = evaporativeCooler.outletModelObject()->cast<Node>();

  SetpointManagerMixedAir setpointManager(model);
  ASSERT_TRUE(setpointManager.addToNode(evaporativeCoolerOutletNode));

  // Like Model: the supply fan's nodes are set too
  ASSERT_TRUE(setpointManager.fanInletNode());
  ASSERT_TRUE(setpointManager.fanOutletNode());
  EXPECT_EQ(fan.inletModelObject()->cast<Node>(), *setpointManager.fanInletNode());
  EXPECT_EQ(fan.outletModelObject()->cast<Node>(), *setpointManager.fanOutletNode());
}

TEST_F(EPModelFixture, AirLoopHVAC_AddToNode) {
  Model model;
  AirLoopHVAC a(model);

  // Supply: o ----- o
  // Demand: o --- Splitter --- o --- Mixer --- o
  EXPECT_EQ(5u, model.getModelObjects<Node>().size());
  EXPECT_EQ(2u, a.supplyComponents().size()) << getObjectNames(a.supplyComponents());  // o ----- o
  EXPECT_EQ(2u, a.supplyComponents(openstudio::IddObjectType("Node")).size());
  EXPECT_EQ(5u, a.demandComponents().size()) << getObjectNames(a.demandComponents());  // o --- Splitter --- o --- Mixer --- o
  EXPECT_EQ(3u, a.demandComponents(openstudio::IddObjectType("Node")).size());
  EXPECT_EQ(1u, a.demandComponents(openstudio::IddObjectType("AirLoopHVAC:ZoneSplitter")).size());
  EXPECT_EQ(1u, a.demandComponents(openstudio::IddObjectType("AirLoopHVAC:ZoneMixer")).size());

  // Add a fan to the supply outlet node
  // Supply: o --- Fan --- o
  FanVariableVolume fan(model);
  auto supplyOutletNode = a.supplyOutletNode();
  ASSERT_TRUE(fan.addToNode(supplyOutletNode));
  EXPECT_EQ(5u, model.getModelObjects<Node>().size());
  EXPECT_EQ(3u, a.supplyComponents().size()) << getObjectNames(a.supplyComponents());  // o --- Fan --- o
  EXPECT_EQ(2u, a.supplyComponents(openstudio::IddObjectType("Node")).size());
  {
    auto comps = a.supplyComponents();
    ASSERT_EQ(3u, comps.size());
    EXPECT_EQ("Node", comps[0].iddObject().type().valueDescription());
    EXPECT_EQ("Fan:VariableVolume", comps[1].iddObject().type().valueDescription());
    EXPECT_EQ("Node", comps[2].iddObject().type().valueDescription());
    EXPECT_EQ("Air Loop HVAC 1 Supply Inlet Node", comps[0].nameString());
    EXPECT_EQ("Fan Variable Volume 1", comps[1].nameString());
    EXPECT_EQ("Air Loop HVAC 1 Supply Outlet Node", comps[2].nameString());
  }
  // Demand side unchanged: o --- Splitter --- o --- Mixer --- o
  EXPECT_EQ(5u, a.demandComponents().size()) << getObjectNames(a.demandComponents());  // o --- Splitter --- o --- Mixer --- o
  EXPECT_EQ(3u, a.demandComponents(openstudio::IddObjectType("Node")).size());

  // Add a coil to the supply inlet node
  // Supply: o --- Coil --- o --- Fan --- o
  // This is where the bug manifests: an intermediate node is be inserted between coil and fan
  CoilHeatingElectric coil(model);
  auto supplyInletNode = a.supplyInletNode();
  ASSERT_TRUE(coil.addToNode(supplyInletNode));

  // Demand side must remain unchanged: o --- Splitter --- o --- Mixer --- o
  EXPECT_EQ(5u, a.demandComponents().size()) << getObjectNames(a.demandComponents());  // o --- Splitter --- o --- Mixer --- o
  EXPECT_EQ(3u, a.demandComponents(openstudio::IddObjectType("Node")).size());
  EXPECT_EQ(1u, a.demandComponents(openstudio::IddObjectType("AirLoopHVAC:ZoneSplitter")).size());
  EXPECT_EQ(1u, a.demandComponents(openstudio::IddObjectType("AirLoopHVAC:ZoneMixer")).size());

  // Supply: o --- Coil --- o --- Fan --- o  (3 nodes, 5 components total)
  EXPECT_EQ(6u, model.getModelObjects<Node>().size());
  EXPECT_EQ(5u, a.supplyComponents().size()) << getObjectNames(a.supplyComponents());  // o --- Coil --- o --- Fan --- o
  EXPECT_EQ(3u, a.supplyComponents(openstudio::IddObjectType("Node")).size());
  {
    auto comps = a.supplyComponents();
    ASSERT_EQ(5u, comps.size());
    EXPECT_EQ("Node", comps[0].iddObject().type().valueDescription());
    EXPECT_EQ("Coil:Heating:Electric", comps[1].iddObject().type().valueDescription());
    EXPECT_EQ("Node", comps[2].iddObject().type().valueDescription());
    EXPECT_EQ("Fan:VariableVolume", comps[3].iddObject().type().valueDescription());
    EXPECT_EQ("Node", comps[4].iddObject().type().valueDescription());
    EXPECT_EQ("Air Loop HVAC 1 Supply Inlet Node", comps[0].nameString());
    EXPECT_EQ("Coil Heating Electric 1", comps[1].nameString());
    EXPECT_EQ("Coil Heating Electric 1 Outlet - Fan Variable Volume 1 Inlet", comps[2].nameString());
    EXPECT_EQ("Fan Variable Volume 1", comps[3].nameString());
    EXPECT_EQ("Air Loop HVAC 1 Supply Outlet Node", comps[4].nameString());
  }
}
