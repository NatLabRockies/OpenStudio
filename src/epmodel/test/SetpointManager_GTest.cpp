/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include <gtest/gtest.h>

#include "EPModelFixture.hpp"

#include "../Loop/AirLoopHVAC.hpp"
#include "../Loop/AirLoopHVAC_Impl.hpp"
#include "../Loop/PlantLoop.hpp"
#include "../Loop/PlantLoop_Impl.hpp"
#include "../HVACComponent/AirLoopHVACOutdoorAirSystem.hpp"
#include "../ModelObject/ZoneHVACEquipmentConnections.hpp"
#include "../ModelObject/ZoneHVACEquipmentConnections_Impl.hpp"
#include "../Splitter/AirLoopHVACZoneSplitter.hpp"
#include "../StraightComponent/FanConstantVolume.hpp"
#include "../StraightComponent/Node.hpp"
#include "../SetpointManager/SetpointManagerMixedAir.hpp"
#include "../SetpointManager/SetpointManagerColdest.hpp"
#include "../SetpointManager/SetpointManagerFollowGroundTemperature.hpp"
#include "../SetpointManager/SetpointManagerFollowOutdoorAirTemperature.hpp"
#include "../SetpointManager/SetpointManagerFollowOutdoorAirTemperature_Impl.hpp"
#include "../SetpointManager/SetpointManagerFollowSystemNodeTemperature.hpp"
#include "../SetpointManager/SetpointManagerFollowSystemNodeTemperature_Impl.hpp"
#include "../SetpointManager/SetpointManagerScheduled.hpp"
#include "../SetpointManager/SetpointManagerScheduled_Impl.hpp"
#include "../SetpointManager/SetpointManagerScheduledDualSetpoint.hpp"
#include "../SetpointManager/SetpointManagerScheduledDualSetpoint_Impl.hpp"
#include "../SetpointManager/SetpointManagerSingleZoneCooling.hpp"
#include "../SetpointManager/SetpointManagerSingleZoneOneStageCooling.hpp"
#include "../SetpointManager/SetpointManagerSingleZoneOneStageHeating.hpp"
#include "../SetpointManager/SetpointManagerSingleZoneHeating.hpp"
#include "../SetpointManager/SetpointManagerSingleZoneReheat.hpp"
#include "../SetpointManager/SetpointManagerSingleZoneReheat_Impl.hpp"
#include "../SetpointManager/SetpointManagerWarmest.hpp"
#include "../SetpointManager/SetpointManagerWarmestTemperatureFlow.hpp"
#include "../HVACComponent/ThermalZone.hpp"
#include "../Schedule/ScheduleConstant.hpp"
#include "../Schedule/ScheduleConstant_Impl.hpp"
#include "../Schedule/ScheduleCompact.hpp"
#include "../ResourceObject/ScheduleTypeLimits.hpp"

#include <utilities/core/Filesystem.hpp>
#include <utilities/core/UUID.hpp>
#include <utilities/idd/SetpointManager_FollowOutdoorAirTemperature_FieldEnums.hxx>
#include <utilities/idd/SetpointManager_FollowSystemNodeTemperature_FieldEnums.hxx>
#include <utilities/idd/SetpointManager_Scheduled_DualSetpoint_FieldEnums.hxx>
#include <utilities/idd/SetpointManager_Scheduled_FieldEnums.hxx>
#include <utilities/idd/SetpointManager_SingleZone_Reheat_FieldEnums.hxx>
#include <utilities/idd/ZoneHVAC_EquipmentConnections_FieldEnums.hxx>
#include <utilities/idf/IdfObject_Impl.hpp>
#include <utilities/idf/WorkspaceObject_Impl.hpp>

#include <utility>

using namespace openstudio::epmodel;

namespace {

class ScopedSetpointManagerFileRemoval
{
 public:
  explicit ScopedSetpointManagerFileRemoval(openstudio::path path) : m_path(std::move(path)) {}

  ~ScopedSetpointManagerFileRemoval() {
    boost::system::error_code error;
    boost::filesystem::remove(m_path, error);
  }

 private:
  openstudio::path m_path;
};

openstudio::path uniqueSetpointManagerIdfPath(const std::string& stem) {
  return openstudio::tempDir() / openstudio::toPath(stem + "-" + openstudio::removeBraces(openstudio::createUUID()) + ".idf");
}

}  // namespace

TEST_F(EPModelFixture, SetpointManagerFollowOutdoorAirTemperature_ConstructorUsesModelDefaultsButLoadKeepsEnergyPlusDefaults) {
  const auto idfPath = uniqueSetpointManagerIdfPath("epmodel-follow-outdoor-air-temperature-blank-offset");
  const ScopedSetpointManagerFileRemoval removeIdf(idfPath);

  Model model;
  SetpointManagerFollowOutdoorAirTemperature manager(model);
  // Same default as Model's constructor
  EXPECT_DOUBLE_EQ(1.5, manager.offsetTemperatureDifference());

  // A blank offset is 0 for EnergyPlus, loading must not turn it into Model's 1.5
  ASSERT_TRUE(manager.setName("Blank Offset Follow OA Temperature"));
  auto impl = manager.getImpl<openstudio::detail::WorkspaceObject_Impl>();
  ASSERT_TRUE(impl);
  ASSERT_TRUE(impl->openstudio::detail::IdfObject_Impl::setString(
    openstudio::SetpointManager_FollowOutdoorAirTemperatureFields::OffsetTemperatureDifference, "", false));
  ASSERT_TRUE(model.save(idfPath, true));

  auto loadedModel = Model::load(idfPath);
  ASSERT_TRUE(loadedModel);
  auto loaded = loadedModel->getConcreteModelObjectByName<SetpointManagerFollowOutdoorAirTemperature>("Blank Offset Follow OA Temperature");
  ASSERT_TRUE(loaded);
  EXPECT_DOUBLE_EQ(0.0, loaded->offsetTemperatureDifference());
  EXPECT_DOUBLE_EQ(80.0, loaded->maximumSetpointTemperature());
}

TEST_F(EPModelFixture, SetpointManagerScheduled_DefaultConstructor) {
  Model model;
  SetpointManagerScheduled spm(model);
  EXPECT_EQ(openstudio::IddObjectType(openstudio::IddObjectType::SetpointManager_Scheduled), spm.iddObject().type());
  EXPECT_FALSE(spm.nameString().empty());
}

TEST_F(EPModelFixture, SetpointManagerScheduled_ScalarAccessors_RoundTrip) {
  Model model;
  SetpointManagerScheduled spm(model);

  EXPECT_EQ("Temperature", spm.controlVariable());
  EXPECT_FALSE(spm.isControlVariableDefaulted());
  EXPECT_FALSE(spm.hasSchedule());

  const auto controlVariableValues = SetpointManagerScheduled::controlVariableValues();
  ASSERT_FALSE(controlVariableValues.empty());
  const auto controlVariable = controlVariableValues.back();
  ASSERT_TRUE(spm.setControlVariable(controlVariable));

  EXPECT_EQ(controlVariable, spm.controlVariable());
  EXPECT_FALSE(spm.isControlVariableDefaulted());

  spm.resetControlVariable();
  EXPECT_TRUE(spm.isControlVariableDefaulted());
  EXPECT_EQ("", spm.controlVariable());
}

TEST_F(EPModelFixture, SetpointManagerScheduled_ScheduleAccessors_RoundTrip) {
  Model model;
  ScheduleCompact compactSchedule(model);
  ASSERT_TRUE(compactSchedule.setName("SPM Schedule"));
  ASSERT_TRUE(compactSchedule.setToConstantValue(12.5));

  SetpointManagerScheduled spm(model);
  ASSERT_TRUE(spm.setSchedule(compactSchedule));

  EXPECT_TRUE(spm.hasSchedule());
  EXPECT_EQ(compactSchedule, spm.schedule());

  auto scheduleObject = spm.scheduleAsModelObject();
  ASSERT_TRUE(scheduleObject);
  EXPECT_EQ(compactSchedule.cast<ModelObject>(), *scheduleObject);

  EXPECT_TRUE(spm.setControlVariableAndSchedule("MaximumTemperature", compactSchedule));
  EXPECT_EQ("MaximumTemperature", spm.controlVariable());
  EXPECT_EQ(compactSchedule, spm.schedule());

  EXPECT_FALSE(spm.setControlVariable("DefinitelyInvalid"));
  EXPECT_EQ("MaximumTemperature", spm.controlVariable());
}

TEST_F(EPModelFixture, SetpointManagerScheduled_ScheduleConstructors) {
  Model model;
  ScheduleCompact compactSchedule(model);
  ASSERT_TRUE(compactSchedule.setToConstantValue(12.5));

  SetpointManagerScheduled spm(model, compactSchedule);
  EXPECT_EQ("Temperature", spm.controlVariable());
  EXPECT_EQ(compactSchedule, spm.schedule());

  SetpointManagerScheduled spmMax(model, "MaximumTemperature", compactSchedule);
  EXPECT_EQ("MaximumTemperature", spmMax.controlVariable());
  EXPECT_EQ(compactSchedule, spmMax.schedule());

  const auto spmCount = model.getConcreteModelObjects<SetpointManagerScheduled>().size();

  EXPECT_ANY_THROW({ SetpointManagerScheduled rejected(model, "DefinitelyInvalid", compactSchedule); });
  EXPECT_EQ(spmCount, model.getConcreteModelObjects<SetpointManagerScheduled>().size());

  Model foreignModel;
  ScheduleCompact foreignSchedule(foreignModel);
  EXPECT_ANY_THROW({ SetpointManagerScheduled rejected(model, foreignSchedule); });
  EXPECT_ANY_THROW({ SetpointManagerScheduled rejected(model, "Temperature", foreignSchedule); });
  EXPECT_EQ(spmCount, model.getConcreteModelObjects<SetpointManagerScheduled>().size());
}

TEST_F(EPModelFixture, SetpointManagerScheduled_CanonicalizeReattachesNamedSchedule) {
  Model model;
  ScheduleCompact compactSchedule(model);
  ASSERT_TRUE(compactSchedule.setName("SPM Schedule"));
  ASSERT_TRUE(compactSchedule.setToConstantValue(0.75));

  SetpointManagerScheduled spm(model);
  ASSERT_TRUE(spm.setString(openstudio::SetpointManager_ScheduledFields::ScheduleName, compactSchedule.nameString()));

  auto report = model.canonicalize(SanitizationPolicy::Repair);
  EXPECT_EQ(0u, report.errorCount);
  EXPECT_TRUE(spm.hasSchedule());

  auto scheduleObject = spm.scheduleAsModelObject();
  ASSERT_TRUE(scheduleObject);
  EXPECT_EQ(compactSchedule.cast<ModelObject>(), *scheduleObject);
}

TEST_F(EPModelFixture, SetpointManagerScheduled_AddToPlantSupplyNode) {
  Model model;
  PlantLoop plantLoop(model);

  ScheduleCompact compactSchedule(model);
  ASSERT_TRUE(compactSchedule.setToConstantValue(12.5));

  SetpointManagerScheduled spm(model);
  ASSERT_TRUE(spm.setSchedule(compactSchedule));

  auto node = plantLoop.supplyOutletNode();
  ASSERT_TRUE(spm.addToNode(node));

  auto setpointNode = spm.setpointNode();
  ASSERT_TRUE(setpointNode);
  EXPECT_EQ(node, *setpointNode);
}

TEST_F(EPModelFixture, SetpointManagerScheduled_ControlRelationshipLifecycle) {
  const auto idfPath = openstudio::tempDir() / openstudio::toPath("epmodel-scheduled-setpoint-manager-lifecycle.idf");

  Model model;
  AirLoopHVAC airLoop(model);
  PlantLoop plantLoop(model);
  ASSERT_TRUE(airLoop.setName("Scheduled Control Air Loop"));
  ASSERT_TRUE(plantLoop.setName("Scheduled Control Plant Loop"));

  ScheduleConstant initialAirSchedule(model);
  ScheduleConstant replacementAirSchedule(model);
  ScheduleConstant plantSchedule(model);
  ASSERT_TRUE(initialAirSchedule.setName("Initial Air Setpoint Schedule"));
  ASSERT_TRUE(replacementAirSchedule.setName("Replacement Air Setpoint Schedule"));
  ASSERT_TRUE(plantSchedule.setName("Plant Setpoint Schedule"));
  ASSERT_TRUE(initialAirSchedule.setValue(12.0));
  ASSERT_TRUE(replacementAirSchedule.setValue(13.0));
  ASSERT_TRUE(plantSchedule.setValue(60.0));

  SetpointManagerScheduled airManager(model);
  SetpointManagerScheduled plantManager(model);
  ASSERT_TRUE(airManager.setName("Air Scheduled Setpoint Manager"));
  ASSERT_TRUE(plantManager.setName("Plant Scheduled Setpoint Manager"));
  ASSERT_TRUE(airManager.setSchedule(initialAirSchedule));
  ASSERT_TRUE(plantManager.setSchedule(plantSchedule));

  auto airNode = airLoop.supplyOutletNode();
  auto plantNode = plantLoop.supplyOutletNode();
  ASSERT_TRUE(airManager.addToNode(airNode));
  ASSERT_TRUE(plantManager.addToNode(plantNode));
  ASSERT_TRUE(plantLoop.setLoopTemperatureSetpointNode(plantNode));
  ASSERT_TRUE(airManager.setSchedule(replacementAirSchedule));

  ASSERT_TRUE(airManager.setpointNode());
  ASSERT_TRUE(plantManager.setpointNode());
  EXPECT_EQ(airNode, *airManager.setpointNode());
  EXPECT_EQ(plantNode, *plantManager.setpointNode());
  ASSERT_EQ(1u, airNode.setpointManagers().size());
  ASSERT_EQ(1u, plantNode.setpointManagers().size());
  EXPECT_EQ(airManager, airNode.setpointManagers().front());
  EXPECT_EQ(plantManager, plantNode.setpointManagers().front());
  EXPECT_EQ(replacementAirSchedule, airManager.schedule());
  EXPECT_EQ(plantNode, plantLoop.loopTemperatureSetpointNode());
  ASSERT_TRUE(airManager.loop());
  ASSERT_TRUE(airManager.airLoopHVAC());
  ASSERT_TRUE(plantManager.loop());
  ASSERT_TRUE(plantManager.plantLoop());
  EXPECT_EQ(airLoop.handle(), airManager.loop()->handle());
  EXPECT_EQ(airLoop, *airManager.airLoopHVAC());
  EXPECT_EQ(plantLoop.handle(), plantManager.loop()->handle());
  EXPECT_EQ(plantLoop, *plantManager.plantLoop());
  ASSERT_TRUE(model.save(idfPath, true));

  auto loadedModel = Model::load(idfPath);
  ASSERT_TRUE(loadedModel);
  auto loadedAirLoop = loadedModel->getConcreteModelObjectByName<AirLoopHVAC>("Scheduled Control Air Loop");
  auto loadedPlantLoop = loadedModel->getConcreteModelObjectByName<PlantLoop>("Scheduled Control Plant Loop");
  auto loadedAirManager = loadedModel->getConcreteModelObjectByName<SetpointManagerScheduled>("Air Scheduled Setpoint Manager");
  auto loadedPlantManager = loadedModel->getConcreteModelObjectByName<SetpointManagerScheduled>("Plant Scheduled Setpoint Manager");
  auto loadedAirSchedule = loadedModel->getConcreteModelObjectByName<ScheduleConstant>("Replacement Air Setpoint Schedule");
  ASSERT_TRUE(loadedAirLoop);
  ASSERT_TRUE(loadedPlantLoop);
  ASSERT_TRUE(loadedAirManager);
  ASSERT_TRUE(loadedPlantManager);
  ASSERT_TRUE(loadedAirSchedule);

  auto loadedAirNode = loadedAirLoop->supplyOutletNode();
  auto loadedPlantNode = loadedPlantLoop->supplyOutletNode();
  ASSERT_TRUE(loadedAirManager->setpointNode());
  ASSERT_TRUE(loadedPlantManager->setpointNode());
  EXPECT_EQ(loadedAirNode, *loadedAirManager->setpointNode());
  EXPECT_EQ(loadedPlantNode, *loadedPlantManager->setpointNode());
  ASSERT_EQ(1u, loadedAirNode.setpointManagers().size());
  ASSERT_EQ(1u, loadedPlantNode.setpointManagers().size());
  EXPECT_EQ(*loadedAirManager, loadedAirNode.setpointManagers().front());
  EXPECT_EQ(*loadedPlantManager, loadedPlantNode.setpointManagers().front());
  EXPECT_EQ(*loadedAirSchedule, loadedAirManager->schedule());
  EXPECT_EQ(loadedPlantNode, loadedPlantLoop->loopTemperatureSetpointNode());
  EXPECT_EQ(2u, loadedAirLoop->supplyComponents().size());
  EXPECT_TRUE(loadedAirLoop->supplyComponent(loadedAirNode.handle()));
  EXPECT_TRUE(loadedAirNode.airLoopHVAC());
  ASSERT_TRUE(loadedAirManager->airLoopHVAC());
  ASSERT_TRUE(loadedPlantManager->plantLoop());
  ASSERT_TRUE(loadedAirManager->loop());
  ASSERT_TRUE(loadedPlantManager->loop());
  EXPECT_EQ(*loadedAirLoop, *loadedAirManager->airLoopHVAC());
  EXPECT_EQ(*loadedPlantLoop, *loadedPlantManager->plantLoop());
  EXPECT_EQ(loadedAirLoop->handle(), loadedAirManager->loop()->handle());
  EXPECT_EQ(loadedPlantLoop->handle(), loadedPlantManager->loop()->handle());

  ScheduleConstant postLoadPlantSchedule(*loadedModel);
  ASSERT_TRUE(postLoadPlantSchedule.setName("Post-load Plant Setpoint Schedule"));
  ASSERT_TRUE(postLoadPlantSchedule.setValue(55.0));
  ASSERT_TRUE(loadedPlantManager->setSchedule(postLoadPlantSchedule));
  EXPECT_EQ(postLoadPlantSchedule, loadedPlantManager->schedule());

  ScheduleConstant replacementManagerSchedule(*loadedModel);
  ASSERT_TRUE(replacementManagerSchedule.setName("Replacement Manager Schedule"));
  ASSERT_TRUE(replacementManagerSchedule.setValue(14.0));
  SetpointManagerScheduled replacementAirManager(*loadedModel);
  ASSERT_TRUE(replacementAirManager.setName("Replacement Air Scheduled Setpoint Manager"));
  ASSERT_TRUE(replacementAirManager.setSchedule(replacementManagerSchedule));
  const auto oldAirManagerHandle = loadedAirManager->handle();
  ASSERT_TRUE(replacementAirManager.addToNode(loadedAirNode));
  EXPECT_FALSE(loadedModel->getObject(oldAirManagerHandle));
  ASSERT_EQ(1u, loadedAirNode.setpointManagers().size());
  EXPECT_EQ(replacementAirManager, loadedAirNode.setpointManagers().front());

  const auto airLoopHandle = loadedAirLoop->handle();
  const auto plantLoopHandle = loadedPlantLoop->handle();
  EXPECT_FALSE(replacementAirManager.remove().empty());
  EXPECT_FALSE(loadedPlantManager->remove().empty());
  EXPECT_TRUE(loadedAirNode.setpointManagers().empty());
  EXPECT_TRUE(loadedPlantNode.setpointManagers().empty());
  EXPECT_TRUE(loadedModel->getObject(airLoopHandle));
  EXPECT_TRUE(loadedModel->getObject(plantLoopHandle));

  openstudio::filesystem::remove(idfPath);
}

TEST_F(EPModelFixture, SetpointManagerScheduledDualSetpoint_DefaultConstructor) {
  Model model;
  SetpointManagerScheduledDualSetpoint spm(model);
  EXPECT_EQ(openstudio::IddObjectType(openstudio::IddObjectType::SetpointManager_Scheduled_DualSetpoint), spm.iddObject().type());
  EXPECT_FALSE(spm.nameString().empty());
}

TEST_F(EPModelFixture, SetpointManagerScheduledDualSetpoint_ScalarAccessors_RoundTrip) {
  Model model;
  SetpointManagerScheduledDualSetpoint spm(model);

  EXPECT_EQ("Temperature", spm.controlVariable());
  EXPECT_TRUE(spm.isAllowedOnPlantLoop());

  const auto controlVariableValues = SetpointManagerScheduledDualSetpoint::controlVariableValues();
  ASSERT_FALSE(controlVariableValues.empty());
  const auto controlVariable = controlVariableValues.front();
  ASSERT_TRUE(spm.setControlVariable(controlVariable));

  EXPECT_EQ(controlVariable, spm.controlVariable());
}

TEST_F(EPModelFixture, SetpointManagerScheduledDualSetpoint_ScheduleRelationshipsValidateAndReset) {
  Model model;
  SetpointManagerScheduledDualSetpoint spm(model);
  ScheduleConstant high(model);
  ScheduleConstant low(model);
  ASSERT_TRUE(high.setValue(18.0));
  ASSERT_TRUE(low.setValue(7.0));

  EXPECT_FALSE(spm.highSetpointSchedule());
  EXPECT_FALSE(spm.lowSetpointSchedule());
  ASSERT_TRUE(spm.setHighSetpointSchedule(high));
  ASSERT_TRUE(spm.setLowSetpointSchedule(low));
  ASSERT_TRUE(spm.highSetpointSchedule());
  ASSERT_TRUE(spm.lowSetpointSchedule());
  EXPECT_EQ(high.handle(), spm.highSetpointSchedule()->handle());
  EXPECT_EQ(low.handle(), spm.lowSetpointSchedule()->handle());

  ASSERT_TRUE(high.scheduleTypeLimits());
  ASSERT_TRUE(high.scheduleTypeLimits()->numericType());
  EXPECT_EQ("Continuous", *high.scheduleTypeLimits()->numericType());
  EXPECT_EQ("Temperature", high.scheduleTypeLimits()->unitType());

  ScheduleTypeLimits discreteTemperature(model);
  ASSERT_TRUE(discreteTemperature.setNumericType("Discrete"));
  ASSERT_TRUE(discreteTemperature.setUnitType("Temperature"));
  ScheduleConstant incompatible(model);
  ASSERT_TRUE(incompatible.setScheduleTypeLimits(discreteTemperature));
  EXPECT_FALSE(spm.setHighSetpointSchedule(incompatible));
  EXPECT_EQ(high.handle(), spm.highSetpointSchedule()->handle());

  Model foreignModel;
  ScheduleConstant foreign(foreignModel);
  EXPECT_FALSE(spm.setLowSetpointSchedule(foreign));
  EXPECT_EQ(low.handle(), spm.lowSetpointSchedule()->handle());

  spm.resetHighSetpointSchedule();
  spm.resetLowSetpointSchedule();
  EXPECT_FALSE(spm.highSetpointSchedule());
  EXPECT_FALSE(spm.lowSetpointSchedule());
}

TEST_F(EPModelFixture, SetpointManagerScheduledDualSetpoint_CanonicalizesOnlyUniquePersistedSchedules) {
  Model model;
  ScheduleConstant recoverable(model);
  ScheduleConstant duplicateFirst(model);
  ScheduleConstant duplicateSecond(model);
  ASSERT_TRUE(recoverable.setName("Recoverable Dual Setpoint Schedule"));
  ASSERT_TRUE(duplicateFirst.setName("Ambiguous Dual Setpoint Schedule"));
  auto duplicateSecondImpl = duplicateSecond.getImpl<openstudio::detail::WorkspaceObject_Impl>();
  ASSERT_TRUE(duplicateSecondImpl);
  // Imported IDFs can contain duplicate eligible names, while the public name setter deliberately disambiguates them.
  ASSERT_TRUE(duplicateSecondImpl->openstudio::detail::IdfObject_Impl::setString(0u, "Ambiguous Dual Setpoint Schedule", false));
  ASSERT_EQ(duplicateFirst.nameString(), duplicateSecond.nameString());
  SetpointManagerScheduledDualSetpoint spm(model);
  SetpointManagerScheduledDualSetpoint ambiguous(model);
  auto workspaceImpl = spm.getImpl<openstudio::detail::WorkspaceObject_Impl>();
  auto ambiguousImpl = ambiguous.getImpl<openstudio::detail::WorkspaceObject_Impl>();
  ASSERT_TRUE(workspaceImpl);
  ASSERT_TRUE(ambiguousImpl);
  constexpr auto highField = openstudio::SetpointManager_Scheduled_DualSetpointFields::HighSetpointScheduleName;
  constexpr auto lowField = openstudio::SetpointManager_Scheduled_DualSetpointFields::LowSetpointScheduleName;

  // These unresolved/raw field states represent imported IDF evidence that validated public setters cannot create.
  ASSERT_TRUE(workspaceImpl->setPointer(highField, openstudio::Handle(), false));
  ASSERT_TRUE(workspaceImpl->openstudio::detail::IdfObject_Impl::setString(highField, "Missing Dual Setpoint Schedule", false));
  ASSERT_TRUE(workspaceImpl->setPointer(lowField, openstudio::Handle(), false));
  ASSERT_TRUE(workspaceImpl->openstudio::detail::IdfObject_Impl::setString(lowField, recoverable.nameString(), false));
  ASSERT_TRUE(ambiguousImpl->setPointer(highField, openstudio::Handle(), false));
  ASSERT_TRUE(ambiguousImpl->openstudio::detail::IdfObject_Impl::setString(highField, "Ambiguous Dual Setpoint Schedule", false));

  auto report = model.canonicalize(SanitizationPolicy::Repair);
  EXPECT_EQ(0u, report.errorCount);
  EXPECT_FALSE(spm.highSetpointSchedule());
  ASSERT_TRUE(spm.lowSetpointSchedule());
  EXPECT_EQ(recoverable.handle(), spm.lowSetpointSchedule()->handle());
  EXPECT_EQ("Missing Dual Setpoint Schedule", workspaceImpl->openstudio::detail::IdfObject_Impl::getString(highField, false, true).value_or(""));
  EXPECT_FALSE(ambiguous.getField(highField, false));
  EXPECT_EQ("Ambiguous Dual Setpoint Schedule", ambiguousImpl->openstudio::detail::IdfObject_Impl::getString(highField, false, true).value_or(""));

  Model foreignModel;
  ScheduleConstant foreign(foreignModel);
  EXPECT_FALSE(spm.setHighSetpointSchedule(foreign));
  EXPECT_EQ("Missing Dual Setpoint Schedule", workspaceImpl->openstudio::detail::IdfObject_Impl::getString(highField, false, true).value_or(""));
  spm.resetHighSetpointSchedule();
  EXPECT_EQ("", workspaceImpl->openstudio::detail::IdfObject_Impl::getString(highField, false, true).value_or(""));
}

TEST_F(EPModelFixture, SetpointManagerScheduledDualSetpoint_ReloadMutationAndRemoval) {
  const auto firstIdfPath = uniqueSetpointManagerIdfPath("epmodel-dual-setpoint-first");
  const auto secondIdfPath = uniqueSetpointManagerIdfPath("epmodel-dual-setpoint-second");
  const ScopedSetpointManagerFileRemoval removeFirstIdf(firstIdfPath);
  const ScopedSetpointManagerFileRemoval removeSecondIdf(secondIdfPath);

  Model model;
  PlantLoop plantLoop(model);
  SetpointManagerScheduledDualSetpoint spm(model);
  ScheduleConstant high(model);
  ScheduleConstant low(model);
  ASSERT_TRUE(plantLoop.setName("Dual Setpoint Plant Loop"));
  ASSERT_TRUE(spm.setName("Dual Scheduled Setpoint Manager"));
  ASSERT_TRUE(high.setName("Initial High Setpoint Schedule"));
  ASSERT_TRUE(low.setName("Initial Low Setpoint Schedule"));
  ASSERT_TRUE(high.setValue(18.0));
  ASSERT_TRUE(low.setValue(7.0));
  ASSERT_TRUE(spm.setHighSetpointSchedule(high));
  ASSERT_TRUE(spm.setLowSetpointSchedule(low));
  auto node = plantLoop.supplyOutletNode();
  ASSERT_TRUE(spm.addToNode(node));
  ASSERT_TRUE(model.save(firstIdfPath, true));

  auto loadedModel = Model::load(firstIdfPath);
  ASSERT_TRUE(loadedModel);
  auto loadedLoop = loadedModel->getConcreteModelObjectByName<PlantLoop>("Dual Setpoint Plant Loop");
  auto loadedManager = loadedModel->getConcreteModelObjectByName<SetpointManagerScheduledDualSetpoint>("Dual Scheduled Setpoint Manager");
  auto loadedHigh = loadedModel->getConcreteModelObjectByName<ScheduleConstant>("Initial High Setpoint Schedule");
  auto loadedLow = loadedModel->getConcreteModelObjectByName<ScheduleConstant>("Initial Low Setpoint Schedule");
  ASSERT_TRUE(loadedLoop);
  ASSERT_TRUE(loadedManager);
  ASSERT_TRUE(loadedHigh);
  ASSERT_TRUE(loadedLow);
  ASSERT_TRUE(loadedManager->highSetpointSchedule());
  ASSERT_TRUE(loadedManager->lowSetpointSchedule());
  EXPECT_EQ(loadedHigh->handle(), loadedManager->highSetpointSchedule()->handle());
  EXPECT_EQ(loadedLow->handle(), loadedManager->lowSetpointSchedule()->handle());
  const auto loadedNode = loadedLoop->supplyOutletNode();
  ASSERT_TRUE(loadedManager->setpointNode());
  EXPECT_EQ(loadedNode.handle(), loadedManager->setpointNode()->handle());

  ScheduleConstant replacementHigh(*loadedModel);
  ASSERT_TRUE(replacementHigh.setName("Replacement High Setpoint Schedule"));
  ASSERT_TRUE(replacementHigh.setValue(19.0));
  ASSERT_TRUE(loadedManager->setHighSetpointSchedule(replacementHigh));
  loadedManager->resetLowSetpointSchedule();
  ASSERT_TRUE(loadedModel->save(secondIdfPath, true));

  auto reloadedModel = Model::load(secondIdfPath);
  ASSERT_TRUE(reloadedModel);
  auto reloadedLoop = reloadedModel->getConcreteModelObjectByName<PlantLoop>("Dual Setpoint Plant Loop");
  auto reloadedManager = reloadedModel->getConcreteModelObjectByName<SetpointManagerScheduledDualSetpoint>("Dual Scheduled Setpoint Manager");
  auto reloadedReplacement = reloadedModel->getConcreteModelObjectByName<ScheduleConstant>("Replacement High Setpoint Schedule");
  auto reloadedLow = reloadedModel->getConcreteModelObjectByName<ScheduleConstant>("Initial Low Setpoint Schedule");
  ASSERT_TRUE(reloadedLoop);
  ASSERT_TRUE(reloadedManager);
  ASSERT_TRUE(reloadedReplacement);
  ASSERT_TRUE(reloadedLow);
  ASSERT_TRUE(reloadedManager->highSetpointSchedule());
  EXPECT_EQ(reloadedReplacement->handle(), reloadedManager->highSetpointSchedule()->handle());
  EXPECT_FALSE(reloadedManager->lowSetpointSchedule());
  ASSERT_TRUE(reloadedManager->setLowSetpointSchedule(*reloadedLow));
  const auto reloadedNode = reloadedLoop->supplyOutletNode();
  EXPECT_FALSE(reloadedManager->remove().empty());
  EXPECT_TRUE(reloadedNode.setpointManagers().empty());
  EXPECT_TRUE(reloadedModel->getObject(reloadedLoop->handle()));
  EXPECT_TRUE(reloadedModel->getObject(reloadedReplacement->handle()));
  EXPECT_TRUE(reloadedModel->getObject(reloadedLow->handle()));
}

TEST_F(EPModelFixture, SetpointManagerSingleZoneCooling_DefaultConstructor) {
  Model model;
  SetpointManagerSingleZoneCooling spm(model);
  EXPECT_EQ(openstudio::IddObjectType(openstudio::IddObjectType::SetpointManager_SingleZone_Cooling), spm.iddObject().type());
  EXPECT_FALSE(spm.nameString().empty());
}

TEST_F(EPModelFixture, SetpointManagerSingleZoneCooling_ScalarAccessors_RoundTrip) {
  Model model;
  SetpointManagerSingleZoneCooling spm(model);

  EXPECT_EQ("Temperature", spm.controlVariable());
  EXPECT_DOUBLE_EQ(-99.0, spm.minimumSupplyAirTemperature());
  EXPECT_DOUBLE_EQ(99.0, spm.maximumSupplyAirTemperature());

  ASSERT_TRUE(spm.setMinimumSupplyAirTemperature(11.5));
  ASSERT_TRUE(spm.setMaximumSupplyAirTemperature(18.75));

  EXPECT_DOUBLE_EQ(11.5, spm.minimumSupplyAirTemperature());
  EXPECT_DOUBLE_EQ(18.75, spm.maximumSupplyAirTemperature());
}

TEST_F(EPModelFixture, SetpointManagerSingleZoneOneStageCooling_DefaultConstructor) {
  Model model;
  SetpointManagerSingleZoneOneStageCooling spm(model);
  EXPECT_EQ(openstudio::IddObjectType(openstudio::IddObjectType::SetpointManager_SingleZone_OneStageCooling), spm.iddObject().type());
  EXPECT_FALSE(spm.nameString().empty());
}

TEST_F(EPModelFixture, SetpointManagerSingleZoneOneStageCooling_ScalarAccessors_RoundTrip) {
  Model model;
  SetpointManagerSingleZoneOneStageCooling spm(model);

  EXPECT_EQ("Temperature", spm.controlVariable());
  EXPECT_DOUBLE_EQ(-99.0, spm.coolingStageOnSupplyAirSetpointTemperature());
  EXPECT_DOUBLE_EQ(99.0, spm.coolingStageOffSupplyAirSetpointTemperature());

  const auto controlVariableValues = SetpointManagerSingleZoneOneStageCooling::controlVariableValues();
  ASSERT_FALSE(controlVariableValues.empty());
  ASSERT_TRUE(spm.setControlVariable(controlVariableValues.front()));

  ASSERT_TRUE(spm.setCoolingStageOnSupplyAirSetpointTemperature(11.5));
  ASSERT_TRUE(spm.setCoolingStageOffSupplyAirSetpointTemperature(18.75));

  EXPECT_DOUBLE_EQ(11.5, spm.coolingStageOnSupplyAirSetpointTemperature());
  EXPECT_DOUBLE_EQ(18.75, spm.coolingStageOffSupplyAirSetpointTemperature());
}

TEST_F(EPModelFixture, SetpointManagerSingleZoneOneStageHeating_DefaultConstructor) {
  Model model;
  SetpointManagerSingleZoneOneStageHeating spm(model);
  EXPECT_EQ(openstudio::IddObjectType(openstudio::IddObjectType::SetpointManager_SingleZone_OneStageHeating), spm.iddObject().type());
  EXPECT_FALSE(spm.nameString().empty());
}

TEST_F(EPModelFixture, SetpointManagerSingleZoneOneStageHeating_ScalarAccessors_RoundTrip) {
  Model model;
  SetpointManagerSingleZoneOneStageHeating spm(model);

  EXPECT_EQ("Temperature", spm.controlVariable());
  EXPECT_DOUBLE_EQ(99.0, spm.heatingStageOnSupplyAirSetpointTemperature());
  EXPECT_DOUBLE_EQ(-99.0, spm.heatingStageOffSupplyAirSetpointTemperature());

  const auto controlVariableValues = SetpointManagerSingleZoneOneStageHeating::controlVariableValues();
  ASSERT_FALSE(controlVariableValues.empty());
  ASSERT_TRUE(spm.setControlVariable(controlVariableValues.front()));

  ASSERT_TRUE(spm.setHeatingStageOnSupplyAirSetpointTemperature(41.25));
  ASSERT_TRUE(spm.setHeatingStageOffSupplyAirSetpointTemperature(17.5));

  EXPECT_DOUBLE_EQ(41.25, spm.heatingStageOnSupplyAirSetpointTemperature());
  EXPECT_DOUBLE_EQ(17.5, spm.heatingStageOffSupplyAirSetpointTemperature());
}

TEST_F(EPModelFixture, SetpointManagerSingleZoneHeating_DefaultConstructor) {
  Model model;
  SetpointManagerSingleZoneHeating spm(model);
  EXPECT_EQ(openstudio::IddObjectType(openstudio::IddObjectType::SetpointManager_SingleZone_Heating), spm.iddObject().type());
  EXPECT_FALSE(spm.nameString().empty());
}

TEST_F(EPModelFixture, SetpointManagerSingleZoneHeating_ScalarAccessors_RoundTrip) {
  Model model;
  SetpointManagerSingleZoneHeating spm(model);

  EXPECT_EQ("Temperature", spm.controlVariable());
  EXPECT_DOUBLE_EQ(-99.0, spm.minimumSupplyAirTemperature());
  EXPECT_DOUBLE_EQ(99.0, spm.maximumSupplyAirTemperature());

  ASSERT_TRUE(spm.setMinimumSupplyAirTemperature(12.5));
  ASSERT_TRUE(spm.setMaximumSupplyAirTemperature(21.25));

  EXPECT_DOUBLE_EQ(12.5, spm.minimumSupplyAirTemperature());
  EXPECT_DOUBLE_EQ(21.25, spm.maximumSupplyAirTemperature());
}

TEST_F(EPModelFixture, SetpointManagerSingleZoneReheat_DefaultConstructor) {
  Model model;
  SetpointManagerSingleZoneReheat spm(model);
  EXPECT_EQ(openstudio::IddObjectType(openstudio::IddObjectType::SetpointManager_SingleZone_Reheat), spm.iddObject().type());
  EXPECT_FALSE(spm.nameString().empty());
}

TEST_F(EPModelFixture, SetpointManagerSingleZoneReheat_ScalarAccessors_RoundTrip) {
  Model model;
  SetpointManagerSingleZoneReheat spm(model);

  EXPECT_EQ("Temperature", spm.controlVariable());
  EXPECT_DOUBLE_EQ(-99.0, spm.minimumSupplyAirTemperature());
  EXPECT_DOUBLE_EQ(99.0, spm.maximumSupplyAirTemperature());

  const auto controlVariableValues = SetpointManagerSingleZoneReheat::controlVariableValues();
  ASSERT_FALSE(controlVariableValues.empty());
  ASSERT_TRUE(spm.setControlVariable(controlVariableValues.front()));
  ASSERT_TRUE(spm.setMinimumSupplyAirTemperature(14.25));
  ASSERT_TRUE(spm.setMaximumSupplyAirTemperature(22.75));

  EXPECT_DOUBLE_EQ(14.25, spm.minimumSupplyAirTemperature());
  EXPECT_DOUBLE_EQ(22.75, spm.maximumSupplyAirTemperature());
}

TEST_F(EPModelFixture, SetpointManagerSingleZoneReheat_RemovalClearsManagedNodePointers) {
  Model model;
  Node zoneInletNode(model);
  SetpointManagerSingleZoneReheat spm(model);

  ASSERT_TRUE(spm.setPointer(openstudio::SetpointManager_SingleZone_ReheatFields::ZoneInletNodeName, zoneInletNode.handle()));
  ASSERT_EQ(1u, zoneInletNode.sources().size());
  EXPECT_EQ(spm.handle(), zoneInletNode.sources().front().handle());

  EXPECT_FALSE(spm.remove().empty());
  EXPECT_TRUE(zoneInletNode.sources().empty());
}

TEST_F(EPModelFixture, SetpointManagerColdest_DefaultConstructor) {
  Model model;
  SetpointManagerColdest spm(model);
  EXPECT_EQ(openstudio::IddObjectType(openstudio::IddObjectType::SetpointManager_Coldest), spm.iddObject().type());
  EXPECT_FALSE(spm.nameString().empty());
}

TEST_F(EPModelFixture, SetpointManagerColdest_ScalarAccessors_RoundTrip) {
  Model model;
  SetpointManagerColdest spm(model);

  EXPECT_DOUBLE_EQ(20.0, spm.minimumSetpointTemperature());
  EXPECT_DOUBLE_EQ(50.0, spm.maximumSetpointTemperature());
  EXPECT_EQ("MinimumTemperature", spm.strategy());

  ASSERT_TRUE(spm.setMinimumSetpointTemperature(12.5));
  ASSERT_TRUE(spm.setMaximumSetpointTemperature(34.75));

  const auto strategyValues = SetpointManagerColdest::strategyValues();
  ASSERT_FALSE(strategyValues.empty());
  const auto strategy = strategyValues.front();
  ASSERT_TRUE(spm.setStrategy(strategy));

  EXPECT_DOUBLE_EQ(12.5, spm.minimumSetpointTemperature());
  EXPECT_DOUBLE_EQ(34.75, spm.maximumSetpointTemperature());
  EXPECT_EQ(strategy, spm.strategy());
}

TEST_F(EPModelFixture, SetpointManagerWarmest_DefaultConstructor) {
  Model model;
  SetpointManagerWarmest spm(model);
  EXPECT_EQ(openstudio::IddObjectType(openstudio::IddObjectType::SetpointManager_Warmest), spm.iddObject().type());
  EXPECT_FALSE(spm.nameString().empty());
}

TEST_F(EPModelFixture, SetpointManagerWarmest_ScalarAccessors_RoundTrip) {
  Model model;
  SetpointManagerWarmest spm(model);

  EXPECT_DOUBLE_EQ(12.2, spm.minimumSetpointTemperature());
  EXPECT_DOUBLE_EQ(15.6, spm.maximumSetpointTemperature());
  EXPECT_EQ("MaximumTemperature", spm.strategy());

  ASSERT_TRUE(spm.setMinimumSetpointTemperature(13.1));
  ASSERT_TRUE(spm.setMaximumSetpointTemperature(17.4));

  const auto strategyValues = SetpointManagerWarmest::strategyValues();
  ASSERT_FALSE(strategyValues.empty());
  const auto strategy = strategyValues.front();
  ASSERT_TRUE(spm.setStrategy(strategy));

  EXPECT_DOUBLE_EQ(13.1, spm.minimumSetpointTemperature());
  EXPECT_DOUBLE_EQ(17.4, spm.maximumSetpointTemperature());
  EXPECT_EQ(strategy, spm.strategy());
}

TEST_F(EPModelFixture, SetpointManagerWarmestTemperatureFlow_DefaultConstructor) {
  Model model;
  SetpointManagerWarmestTemperatureFlow spm(model);
  EXPECT_EQ(openstudio::IddObjectType(openstudio::IddObjectType::SetpointManager_WarmestTemperatureFlow), spm.iddObject().type());
  EXPECT_FALSE(spm.nameString().empty());
}

TEST_F(EPModelFixture, SetpointManagerWarmestTemperatureFlow_ScalarAccessors_RoundTrip) {
  Model model;
  SetpointManagerWarmestTemperatureFlow spm(model);

  EXPECT_DOUBLE_EQ(12.0, spm.minimumSetpointTemperature());
  EXPECT_DOUBLE_EQ(18.0, spm.maximumSetpointTemperature());
  EXPECT_EQ("TemperatureFirst", spm.strategy());
  EXPECT_DOUBLE_EQ(0.2, spm.minimumTurndownRatio());

  ASSERT_TRUE(spm.setMinimumSetpointTemperature(13.4));
  ASSERT_TRUE(spm.setMaximumSetpointTemperature(19.8));
  ASSERT_TRUE(spm.setMinimumTurndownRatio(0.45));

  const auto strategyValues = SetpointManagerWarmestTemperatureFlow::strategyValues();
  ASSERT_FALSE(strategyValues.empty());
  const auto strategy = strategyValues.front();
  ASSERT_TRUE(spm.setStrategy(strategy));

  EXPECT_DOUBLE_EQ(13.4, spm.minimumSetpointTemperature());
  EXPECT_DOUBLE_EQ(19.8, spm.maximumSetpointTemperature());
  EXPECT_EQ(strategy, spm.strategy());
  EXPECT_DOUBLE_EQ(0.45, spm.minimumTurndownRatio());
}

TEST_F(EPModelFixture, SetpointManagerFollowGroundTemperature_DefaultConstructor) {
  Model model;
  SetpointManagerFollowGroundTemperature spm(model);
  EXPECT_EQ(openstudio::IddObjectType(openstudio::IddObjectType::SetpointManager_FollowGroundTemperature), spm.iddObject().type());
  EXPECT_FALSE(spm.nameString().empty());
}

TEST_F(EPModelFixture, SetpointManagerFollowGroundTemperature_ScalarAccessors_RoundTrip) {
  Model model;
  SetpointManagerFollowGroundTemperature spm(model);

  EXPECT_EQ("Site:GroundTemperature:BuildingSurface", spm.referenceGroundTemperatureObjectType());
  EXPECT_DOUBLE_EQ(0.0, spm.offsetTemperatureDifference());
  EXPECT_DOUBLE_EQ(80.0, spm.maximumSetpointTemperature());
  EXPECT_DOUBLE_EQ(10.0, spm.minimumSetpointTemperature());

  const auto referenceValues = SetpointManagerFollowGroundTemperature::referenceGroundTemperatureObjectTypeValues();
  ASSERT_FALSE(referenceValues.empty());
  const auto referenceType = referenceValues.front();

  ASSERT_TRUE(spm.setReferenceGroundTemperatureObjectType(referenceType));
  ASSERT_TRUE(spm.setOffsetTemperatureDifference(1.5));
  ASSERT_TRUE(spm.setMaximumSetpointTemperature(65.0));
  ASSERT_TRUE(spm.setMinimumSetpointTemperature(12.0));

  EXPECT_EQ(referenceType, spm.referenceGroundTemperatureObjectType());
  EXPECT_DOUBLE_EQ(1.5, spm.offsetTemperatureDifference());
  EXPECT_DOUBLE_EQ(65.0, spm.maximumSetpointTemperature());
  EXPECT_DOUBLE_EQ(12.0, spm.minimumSetpointTemperature());
}

TEST_F(EPModelFixture, SetpointManagerFollowOutdoorAirTemperature_DefaultConstructor) {
  Model model;
  SetpointManagerFollowOutdoorAirTemperature spm(model);
  EXPECT_EQ(openstudio::IddObjectType(openstudio::IddObjectType::SetpointManager_FollowOutdoorAirTemperature), spm.iddObject().type());
  EXPECT_FALSE(spm.nameString().empty());
}

TEST_F(EPModelFixture, SetpointManagerFollowOutdoorAirTemperature_ScalarAccessors_RoundTrip) {
  Model model;
  SetpointManagerFollowOutdoorAirTemperature spm(model);

  EXPECT_EQ("Temperature", spm.controlVariable());
  EXPECT_EQ("OutdoorAirWetBulb", spm.referenceTemperatureType());
  EXPECT_DOUBLE_EQ(1.5, spm.offsetTemperatureDifference());
  EXPECT_DOUBLE_EQ(80.0, spm.maximumSetpointTemperature());
  EXPECT_DOUBLE_EQ(6.0, spm.minimumSetpointTemperature());

  ASSERT_TRUE(spm.setControlVariable("MaximumTemperature"));
  ASSERT_TRUE(spm.setReferenceTemperatureType("OutdoorAirDryBulb"));
  ASSERT_TRUE(spm.setOffsetTemperatureDifference(2.25));
  ASSERT_TRUE(spm.setMaximumSetpointTemperature(62.5));
  ASSERT_TRUE(spm.setMinimumSetpointTemperature(11.5));

  EXPECT_EQ("MaximumTemperature", spm.controlVariable());
  EXPECT_EQ("OutdoorAirDryBulb", spm.referenceTemperatureType());
  EXPECT_DOUBLE_EQ(2.25, spm.offsetTemperatureDifference());
  EXPECT_DOUBLE_EQ(62.5, spm.maximumSetpointTemperature());
  EXPECT_DOUBLE_EQ(11.5, spm.minimumSetpointTemperature());

  EXPECT_FALSE(spm.setReferenceTemperatureType("InvalidValue"));
}

TEST_F(EPModelFixture, SetpointManagerFollowSystemNodeTemperature_DefaultConstructor) {
  Model model;
  SetpointManagerFollowSystemNodeTemperature spm(model);
  EXPECT_EQ(openstudio::IddObjectType(openstudio::IddObjectType::SetpointManager_FollowSystemNodeTemperature), spm.iddObject().type());
  EXPECT_FALSE(spm.nameString().empty());
}

TEST_F(EPModelFixture, SetpointManagerFollowSystemNodeTemperature_ScalarAccessors_RoundTrip) {
  Model model;
  SetpointManagerFollowSystemNodeTemperature spm(model);

  EXPECT_EQ("Temperature", spm.controlVariable());
  EXPECT_EQ("NodeDryBulb", spm.referenceTemperatureType());
  EXPECT_DOUBLE_EQ(0.0, spm.offsetTemperatureDifference());
  EXPECT_DOUBLE_EQ(100.0, spm.maximumLimitSetpointTemperature());
  EXPECT_DOUBLE_EQ(0.0, spm.minimumLimitSetpointTemperature());

  const auto controlVariableValues = SetpointManagerFollowSystemNodeTemperature::controlVariableValues();
  ASSERT_FALSE(controlVariableValues.empty());
  const auto referenceTemperatureTypeValues = SetpointManagerFollowSystemNodeTemperature::referenceTemperatureTypeValues();
  ASSERT_FALSE(referenceTemperatureTypeValues.empty());

  const auto controlVariable = controlVariableValues.front();
  const auto referenceTemperatureType = referenceTemperatureTypeValues.front();
  ASSERT_TRUE(spm.setControlVariable(controlVariable));
  ASSERT_TRUE(spm.setReferenceTemperatureType(referenceTemperatureType));
  ASSERT_TRUE(spm.setOffsetTemperatureDifference(2.5));
  ASSERT_TRUE(spm.setMaximumLimitSetpointTemperature(75.0));
  ASSERT_TRUE(spm.setMinimumLimitSetpointTemperature(5.0));

  EXPECT_EQ(controlVariable, spm.controlVariable());
  EXPECT_EQ(referenceTemperatureType, spm.referenceTemperatureType());
  EXPECT_DOUBLE_EQ(2.5, spm.offsetTemperatureDifference());
  EXPECT_DOUBLE_EQ(75.0, spm.maximumLimitSetpointTemperature());
  EXPECT_DOUBLE_EQ(5.0, spm.minimumLimitSetpointTemperature());

  EXPECT_FALSE(spm.setReferenceTemperatureType("InvalidValue"));
}

TEST_F(EPModelFixture, SetpointManagerFollowSystemNodeTemperature_ReferenceNodeValidationAndRawReset) {
  Model model;
  AirLoopHVAC airLoop(model);
  PlantLoop plantLoop(model);
  SetpointManagerFollowSystemNodeTemperature spm(model);
  auto setpointNode = airLoop.supplyOutletNode();
  auto airReferenceNode = airLoop.supplyInletNode();
  auto plantReferenceNode = plantLoop.supplyInletNode();

  EXPECT_FALSE(spm.referenceNode());
  ASSERT_TRUE(spm.addToNode(setpointNode));
  ASSERT_TRUE(spm.setReferenceNode(airReferenceNode));
  ASSERT_TRUE(spm.referenceNode());
  EXPECT_EQ(airReferenceNode, *spm.referenceNode());
  ASSERT_TRUE(spm.setpointNode());
  EXPECT_EQ(setpointNode, *spm.setpointNode());
  EXPECT_NE(*spm.referenceNode(), *spm.setpointNode());

  ASSERT_TRUE(spm.setReferenceNode(plantReferenceNode));
  ASSERT_TRUE(spm.referenceNode());
  EXPECT_EQ(plantReferenceNode, *spm.referenceNode());
  EXPECT_EQ(setpointNode, *spm.setpointNode());

  Model foreignModel;
  AirLoopHVAC foreignAirLoop(foreignModel);
  const auto foreignReferenceNode = foreignAirLoop.supplyInletNode();
  EXPECT_FALSE(spm.setReferenceNode(foreignReferenceNode));
  ASSERT_TRUE(spm.referenceNode());
  EXPECT_EQ(plantReferenceNode, *spm.referenceNode());
  EXPECT_EQ(setpointNode, *spm.setpointNode());

  SetpointManagerFollowSystemNodeTemperature malformed(model);
  auto malformedImpl = malformed.getImpl<openstudio::detail::WorkspaceObject_Impl>();
  ASSERT_TRUE(malformedImpl);
  constexpr auto referenceField = openstudio::SetpointManager_FollowSystemNodeTemperatureFields::ReferenceNodeName;

  // This unresolved raw field represents imported malformed state that validated public setters cannot create.
  ASSERT_TRUE(malformedImpl->setPointer(referenceField, openstudio::Handle(), false));
  ASSERT_TRUE(malformedImpl->openstudio::detail::IdfObject_Impl::setString(referenceField, "Missing Follow-System Reference Node", false));
  EXPECT_FALSE(malformed.referenceNode());
  EXPECT_EQ("Missing Follow-System Reference Node",
            malformedImpl->openstudio::detail::IdfObject_Impl::getString(referenceField, false, true).value_or(""));
  EXPECT_FALSE(malformed.setReferenceNode(foreignReferenceNode));
  EXPECT_EQ("Missing Follow-System Reference Node",
            malformedImpl->openstudio::detail::IdfObject_Impl::getString(referenceField, false, true).value_or(""));

  malformed.resetReferenceNode();
  EXPECT_FALSE(malformed.referenceNode());
  EXPECT_EQ("", malformedImpl->openstudio::detail::IdfObject_Impl::getString(referenceField, false, true).value_or(""));
}

TEST_F(EPModelFixture, SetpointManagerFollowSystemNodeTemperature_CanonicalizesUniqueRawReferenceNodeName) {
  Model model;
  AirLoopHVAC airLoop(model);
  SetpointManagerFollowSystemNodeTemperature spm(model);
  const auto referenceNode = airLoop.supplyInletNode();
  auto spmImpl = spm.getImpl<openstudio::detail::WorkspaceObject_Impl>();
  ASSERT_TRUE(spmImpl);
  constexpr auto referenceField = openstudio::SetpointManager_FollowSystemNodeTemperatureFields::ReferenceNodeName;

  // A persisted node name has no managed pointer until load canonicalization repairs the imported relationship.
  ASSERT_TRUE(spmImpl->setPointer(referenceField, openstudio::Handle(), false));
  ASSERT_TRUE(spmImpl->openstudio::detail::IdfObject_Impl::setString(referenceField, referenceNode.nameString(), false));
  EXPECT_FALSE(spm.referenceNode());

  const auto report = model.canonicalize();
  EXPECT_EQ(0u, report.errorCount);
  ASSERT_TRUE(spm.referenceNode());
  EXPECT_EQ(referenceNode, *spm.referenceNode());
}

TEST_F(EPModelFixture, SetpointManagerFollowSystemNodeTemperature_MalformedRawNamesRemainObservational) {
  Model model;
  Node duplicateFirst(model);
  Node duplicateSecond(model);
  ASSERT_TRUE(duplicateFirst.setName("Ambiguous Follow-System Reference Node"));
  auto duplicateSecondImpl = duplicateSecond.getImpl<openstudio::detail::WorkspaceObject_Impl>();
  ASSERT_TRUE(duplicateSecondImpl);
  // A duplicate persisted transient name is malformed evidence that the public naming API prevents.
  ASSERT_TRUE(duplicateSecondImpl->openstudio::detail::IdfObject_Impl::setString(0u, "Ambiguous Follow-System Reference Node", false));

  SetpointManagerFollowSystemNodeTemperature ambiguous(model);
  SetpointManagerFollowSystemNodeTemperature unresolved(model);
  auto ambiguousImpl = ambiguous.getImpl<openstudio::detail::WorkspaceObject_Impl>();
  auto unresolvedImpl = unresolved.getImpl<openstudio::detail::WorkspaceObject_Impl>();
  ASSERT_TRUE(ambiguousImpl);
  ASSERT_TRUE(unresolvedImpl);
  constexpr auto referenceField = openstudio::SetpointManager_FollowSystemNodeTemperatureFields::ReferenceNodeName;

  // These raw names model malformed imported evidence that public typed setters intentionally cannot create.
  ASSERT_TRUE(ambiguousImpl->setPointer(referenceField, openstudio::Handle(), false));
  ASSERT_TRUE(ambiguousImpl->openstudio::detail::IdfObject_Impl::setString(referenceField, "Ambiguous Follow-System Reference Node", false));
  ASSERT_TRUE(unresolvedImpl->setPointer(referenceField, openstudio::Handle(), false));
  ASSERT_TRUE(unresolvedImpl->openstudio::detail::IdfObject_Impl::setString(referenceField, "Unresolved Follow-System Reference Node", false));

  EXPECT_FALSE(ambiguous.referenceNode());
  EXPECT_FALSE(unresolved.referenceNode());
  Model foreignModel;
  Node foreignNode(foreignModel);
  EXPECT_FALSE(ambiguous.setReferenceNode(foreignNode));
  EXPECT_FALSE(unresolved.setReferenceNode(foreignNode));
  EXPECT_EQ("Ambiguous Follow-System Reference Node",
            ambiguousImpl->openstudio::detail::IdfObject_Impl::getString(referenceField, false, true).value_or(""));
  EXPECT_EQ("Unresolved Follow-System Reference Node",
            unresolvedImpl->openstudio::detail::IdfObject_Impl::getString(referenceField, false, true).value_or(""));
}

TEST_F(EPModelFixture, SetpointManagerFollowSystemNodeTemperature_ReferenceNodeReloadMutationAndRemoval) {
  const auto firstIdfPath = uniqueSetpointManagerIdfPath("epmodel-follow-system-node-temperature-first");
  const auto secondIdfPath = uniqueSetpointManagerIdfPath("epmodel-follow-system-node-temperature-second");
  const ScopedSetpointManagerFileRemoval removeFirstIdf(firstIdfPath);
  const ScopedSetpointManagerFileRemoval removeSecondIdf(secondIdfPath);

  Model model;
  AirLoopHVAC airLoop(model);
  PlantLoop plantLoop(model);
  SetpointManagerFollowSystemNodeTemperature spm(model);
  ASSERT_TRUE(airLoop.setName("Follow-System Reference Air Loop"));
  ASSERT_TRUE(plantLoop.setName("Follow-System Reference Plant Loop"));
  ASSERT_TRUE(spm.setName("Follow System Node Temperature Manager"));
  auto setpointNode = airLoop.supplyOutletNode();
  const auto initialReferenceNode = plantLoop.supplyInletNode();
  ASSERT_TRUE(spm.addToNode(setpointNode));
  ASSERT_TRUE(spm.setReferenceNode(initialReferenceNode));
  ASSERT_TRUE(model.save(firstIdfPath, true));

  auto loadedModel = Model::load(firstIdfPath);
  ASSERT_TRUE(loadedModel);
  auto loadedAirLoop = loadedModel->getConcreteModelObjectByName<AirLoopHVAC>("Follow-System Reference Air Loop");
  auto loadedPlantLoop = loadedModel->getConcreteModelObjectByName<PlantLoop>("Follow-System Reference Plant Loop");
  auto loadedManager =
    loadedModel->getConcreteModelObjectByName<SetpointManagerFollowSystemNodeTemperature>("Follow System Node Temperature Manager");
  ASSERT_TRUE(loadedAirLoop);
  ASSERT_TRUE(loadedPlantLoop);
  ASSERT_TRUE(loadedManager);
  const auto loadedSetpointNode = loadedAirLoop->supplyOutletNode();
  const auto loadedInitialReferenceNode = loadedPlantLoop->supplyInletNode();
  ASSERT_TRUE(loadedManager->setpointNode());
  ASSERT_TRUE(loadedManager->referenceNode());
  EXPECT_EQ(loadedSetpointNode, *loadedManager->setpointNode());
  EXPECT_EQ(loadedInitialReferenceNode, *loadedManager->referenceNode());

  loadedManager->resetReferenceNode();
  EXPECT_FALSE(loadedManager->referenceNode());
  ASSERT_TRUE(loadedManager->setpointNode());
  EXPECT_EQ(loadedSetpointNode, *loadedManager->setpointNode());
  const auto replacementReferenceNode = loadedAirLoop->demandOutletNode();
  ASSERT_TRUE(loadedManager->setReferenceNode(replacementReferenceNode));
  ASSERT_TRUE(loadedManager->setpointNode());
  EXPECT_EQ(loadedSetpointNode, *loadedManager->setpointNode());
  ASSERT_TRUE(loadedModel->save(secondIdfPath, true));

  auto reloadedModel = Model::load(secondIdfPath);
  ASSERT_TRUE(reloadedModel);
  auto reloadedAirLoop = reloadedModel->getConcreteModelObjectByName<AirLoopHVAC>("Follow-System Reference Air Loop");
  auto reloadedPlantLoop = reloadedModel->getConcreteModelObjectByName<PlantLoop>("Follow-System Reference Plant Loop");
  auto reloadedManager =
    reloadedModel->getConcreteModelObjectByName<SetpointManagerFollowSystemNodeTemperature>("Follow System Node Temperature Manager");
  ASSERT_TRUE(reloadedAirLoop);
  ASSERT_TRUE(reloadedPlantLoop);
  ASSERT_TRUE(reloadedManager);
  const auto reloadedSetpointNode = reloadedAirLoop->supplyOutletNode();
  const auto reloadedReferenceNode = reloadedAirLoop->demandOutletNode();
  const auto retainedPlantNode = reloadedPlantLoop->supplyInletNode();
  ASSERT_TRUE(reloadedManager->referenceNode());
  ASSERT_TRUE(reloadedManager->setpointNode());
  EXPECT_EQ(reloadedReferenceNode, *reloadedManager->referenceNode());
  EXPECT_EQ(reloadedSetpointNode, *reloadedManager->setpointNode());
  ASSERT_EQ(1u, reloadedSetpointNode.setpointManagers().size());
  EXPECT_EQ(*reloadedManager, reloadedSetpointNode.setpointManagers().front());

  EXPECT_FALSE(reloadedManager->remove().empty());
  EXPECT_TRUE(reloadedSetpointNode.setpointManagers().empty());
  EXPECT_TRUE(reloadedModel->getObject(reloadedAirLoop->handle()));
  EXPECT_TRUE(reloadedModel->getObject(reloadedPlantLoop->handle()));
  EXPECT_TRUE(reloadedModel->getObject(reloadedSetpointNode.handle()));
  EXPECT_TRUE(reloadedModel->getObject(reloadedReferenceNode.handle()));
  EXPECT_TRUE(reloadedModel->getObject(retainedPlantNode.handle()));
}

TEST_F(EPModelFixture, SetpointManagerScheduled_AddToNodeReplacesSameControlVariable) {
  Model model;
  AirLoopHVAC airLoop(model);
  auto node = airLoop.supplyOutletNode();

  SetpointManagerScheduled first(model);
  SetpointManagerScheduled second(model);

  ASSERT_TRUE(first.addToNode(node));
  ASSERT_TRUE(second.addToNode(node));

  auto scheduledManagers = model.getConcreteModelObjects<SetpointManagerScheduled>();
  ASSERT_EQ(1u, scheduledManagers.size());
  EXPECT_EQ(second, scheduledManagers.front());
}

TEST_F(EPModelFixture, SetpointManagerScheduled_AddToNodeRejectsOutboardOANode) {
  Model model;
  AirLoopHVAC airLoop(model);
  AirLoopHVACOutdoorAirSystem oaSystem(model);
  auto supplyInletNode = airLoop.supplyInletNode();
  ASSERT_TRUE(oaSystem.addToNode(supplyInletNode));

  auto outboardOANode = oaSystem.outboardOANode();
  ASSERT_TRUE(outboardOANode);

  SetpointManagerScheduled spm(model);
  EXPECT_FALSE(spm.addToNode(*outboardOANode));

  auto outboardReliefNode = oaSystem.outboardReliefNode();
  ASSERT_TRUE(outboardReliefNode);
  EXPECT_FALSE(spm.addToNode(*outboardReliefNode));

  auto mixedAirObject = oaSystem.mixedAirModelObject();
  ASSERT_TRUE(mixedAirObject);
  auto mixedAirNode = mixedAirObject->optionalCast<Node>();
  ASSERT_TRUE(mixedAirNode);
  ASSERT_TRUE(spm.addToNode(*mixedAirNode));
  ASSERT_TRUE(spm.airLoopHVACOutdoorAirSystem());
  ASSERT_TRUE(spm.airLoopHVAC());
  ASSERT_TRUE(spm.loop());
  EXPECT_EQ(oaSystem, *spm.airLoopHVACOutdoorAirSystem());
  EXPECT_EQ(airLoop, *spm.airLoopHVAC());
  EXPECT_EQ(airLoop.handle(), spm.loop()->handle());
}

TEST_F(EPModelFixture, SetpointManagerMixedAir_AddToNodeSetsReferenceAndFanNodes) {
  Model model;
  AirLoopHVAC airLoop(model);
  FanConstantVolume fan(model);
  auto supplyInletNode = airLoop.supplyInletNode();
  ASSERT_TRUE(fan.addToNode(supplyInletNode));

  SetpointManagerMixedAir spm(model);
  auto setpointNode = airLoop.supplyOutletNode();
  ASSERT_TRUE(spm.addToNode(setpointNode));

  auto expectedInlet = fan.inletModelObject();
  auto expectedOutlet = fan.outletModelObject();
  ASSERT_TRUE(expectedInlet);
  ASSERT_TRUE(expectedOutlet);
  auto expectedInletNode = expectedInlet->optionalCast<Node>();
  auto expectedOutletNode = expectedOutlet->optionalCast<Node>();
  ASSERT_TRUE(expectedInletNode);
  ASSERT_TRUE(expectedOutletNode);

  auto spmSetpoint = spm.setpointNode();
  ASSERT_TRUE(spmSetpoint);
  EXPECT_EQ(setpointNode, *spmSetpoint);
  auto referenceNode = spm.referenceSetpointNode();
  ASSERT_TRUE(referenceNode);
  EXPECT_EQ(airLoop.supplyOutletNode(), *referenceNode);
  auto fanInletNode = spm.fanInletNode();
  auto fanOutletNode = spm.fanOutletNode();
  ASSERT_TRUE(fanInletNode);
  ASSERT_TRUE(fanOutletNode);
  EXPECT_EQ(*expectedInletNode, *fanInletNode);
  EXPECT_EQ(*expectedOutletNode, *fanOutletNode);
}

TEST_F(EPModelFixture, SetpointManagerMixedAir_EagerRefreshAfterSupplyTopologyChange) {
  Model model;
  AirLoopHVAC airLoop(model);

  FanConstantVolume upstreamFan(model);
  auto supplyInletNode = airLoop.supplyInletNode();
  ASSERT_TRUE(upstreamFan.addToNode(supplyInletNode));

  SetpointManagerMixedAir spm(model);
  auto setpointNode = airLoop.supplyOutletNode();
  ASSERT_TRUE(spm.addToNode(setpointNode));

  FanConstantVolume downstreamFan(model);
  auto supplyOutletNode = airLoop.supplyOutletNode();
  ASSERT_TRUE(downstreamFan.addToNode(supplyOutletNode));

  auto expectedInlet = downstreamFan.inletModelObject();
  auto expectedOutlet = downstreamFan.outletModelObject();
  ASSERT_TRUE(expectedInlet);
  ASSERT_TRUE(expectedOutlet);
  auto expectedInletNode = expectedInlet->optionalCast<Node>();
  auto expectedOutletNode = expectedOutlet->optionalCast<Node>();
  ASSERT_TRUE(expectedInletNode);
  ASSERT_TRUE(expectedOutletNode);

  auto fanInletNode = spm.fanInletNode();
  auto fanOutletNode = spm.fanOutletNode();
  ASSERT_TRUE(fanInletNode);
  ASSERT_TRUE(fanOutletNode);
  EXPECT_EQ(*expectedInletNode, *fanInletNode);
  EXPECT_EQ(*expectedOutletNode, *fanOutletNode);
}

TEST_F(EPModelFixture, SetpointManagerSingleZoneReheat_AddToNodeSetsControlZoneFromDemandPath) {
  Model model;
  AirLoopHVAC airLoop(model);

  auto splitterOutletObject = airLoop.zoneSplitter().lastOutletModelObject();
  ASSERT_TRUE(splitterOutletObject);
  auto demandBranchNode = splitterOutletObject->optionalCast<openstudio::epmodel::Node>();
  ASSERT_TRUE(demandBranchNode);

  ThermalZone zone(model);
  ASSERT_TRUE(zone.addToNode(*demandBranchNode));

  SetpointManagerSingleZoneReheat spm(model);
  auto setpointNode = airLoop.supplyOutletNode();
  ASSERT_TRUE(spm.addToNode(setpointNode));

  auto controlZone = spm.controlZone();
  ASSERT_TRUE(controlZone);
  EXPECT_EQ(zone, *controlZone);

  auto zoneNode = spm.getModelObjectTarget<Node>(openstudio::SetpointManager_SingleZone_ReheatFields::ZoneNodeName);
  auto zoneInletNode = spm.getModelObjectTarget<Node>(openstudio::SetpointManager_SingleZone_ReheatFields::ZoneInletNodeName);
  auto resolvedSetpointNode = spm.getModelObjectTarget<Node>(openstudio::SetpointManager_SingleZone_ReheatFields::SetpointNodeorNodeListName);
  ASSERT_TRUE(zoneNode);
  ASSERT_TRUE(zoneInletNode);
  ASSERT_TRUE(resolvedSetpointNode);
  EXPECT_EQ(zone.zoneAirNode(), *zoneNode);
  EXPECT_EQ(zone.nameString() + " Demand Branch Node", zoneInletNode->nameString());
  EXPECT_EQ(setpointNode, *resolvedSetpointNode);
  const auto expectedZoneInletNode = *zoneInletNode;

  ASSERT_TRUE(spm.setString(openstudio::SetpointManager_SingleZone_ReheatFields::ZoneNodeName, ""));
  ASSERT_TRUE(spm.setString(openstudio::SetpointManager_SingleZone_ReheatFields::ZoneInletNodeName, ""));
  const auto report = model.canonicalize();
  EXPECT_EQ(0u, report.errorCount);
  zoneNode = spm.getModelObjectTarget<Node>(openstudio::SetpointManager_SingleZone_ReheatFields::ZoneNodeName);
  zoneInletNode = spm.getModelObjectTarget<Node>(openstudio::SetpointManager_SingleZone_ReheatFields::ZoneInletNodeName);
  ASSERT_TRUE(zoneNode);
  ASSERT_TRUE(zoneInletNode);
  EXPECT_EQ(zone.zoneAirNode(), *zoneNode);
  EXPECT_EQ(expectedZoneInletNode, *zoneInletNode);

  Node unrelatedZoneNode(model);
  Node unrelatedZoneInletNode(model);
  ASSERT_TRUE(spm.setPointer(openstudio::SetpointManager_SingleZone_ReheatFields::ZoneNodeName, unrelatedZoneNode.handle()));
  ASSERT_TRUE(spm.setPointer(openstudio::SetpointManager_SingleZone_ReheatFields::ZoneInletNodeName, unrelatedZoneInletNode.handle()));
  const auto mismatchReport = model.canonicalize();
  EXPECT_EQ(0u, mismatchReport.errorCount);
  zoneNode = spm.getModelObjectTarget<Node>(openstudio::SetpointManager_SingleZone_ReheatFields::ZoneNodeName);
  zoneInletNode = spm.getModelObjectTarget<Node>(openstudio::SetpointManager_SingleZone_ReheatFields::ZoneInletNodeName);
  ASSERT_TRUE(zoneNode);
  ASSERT_TRUE(zoneInletNode);
  EXPECT_EQ(zone.zoneAirNode(), *zoneNode);
  EXPECT_EQ(expectedZoneInletNode, *zoneInletNode);
}

TEST_F(EPModelFixture, SetpointManagerSingleZoneReheat_LoadRepairsMissingControlZoneNodes) {
  const auto idfPath = openstudio::tempDir() / openstudio::toPath("epmodel-single-zone-reheat-missing-control-zone-nodes.idf");

  Model model;
  AirLoopHVAC airLoop(model);
  auto splitterOutletObject = airLoop.zoneSplitter().lastOutletModelObject();
  ASSERT_TRUE(splitterOutletObject);
  auto demandBranchNode = splitterOutletObject->optionalCast<Node>();
  ASSERT_TRUE(demandBranchNode);

  ThermalZone zone(model);
  ASSERT_TRUE(zone.addToNode(*demandBranchNode));

  SetpointManagerSingleZoneReheat spm(model);
  ASSERT_TRUE(spm.setName("Missing Node Setpoint Manager"));
  auto setpointNode = airLoop.supplyOutletNode();
  ASSERT_TRUE(spm.addToNode(setpointNode));

  const auto expectedZoneNodeName = zone.zoneAirNode().nameString();
  auto expectedZoneInletNode = spm.getModelObjectTarget<Node>(openstudio::SetpointManager_SingleZone_ReheatFields::ZoneInletNodeName);
  ASSERT_TRUE(expectedZoneInletNode);
  const auto expectedZoneInletNodeName = expectedZoneInletNode->nameString();
  auto equipmentConnections = model.getConcreteModelObjects<ZoneHVACEquipmentConnections>();
  ASSERT_EQ(1u, equipmentConnections.size());

  ASSERT_TRUE(spm.setString(openstudio::SetpointManager_SingleZone_ReheatFields::ZoneNodeName, ""));
  ASSERT_TRUE(spm.setString(openstudio::SetpointManager_SingleZone_ReheatFields::ZoneInletNodeName, ""));
  ASSERT_TRUE(equipmentConnections.front().setString(openstudio::ZoneHVAC_EquipmentConnectionsFields::ZoneAirNodeName, ""));
  ASSERT_TRUE(model.save(idfPath, true));

  auto loadedModel = Model::load(idfPath);
  ASSERT_TRUE(loadedModel);
  auto loadedSpm = loadedModel->getConcreteModelObjectByName<SetpointManagerSingleZoneReheat>("Missing Node Setpoint Manager");
  ASSERT_TRUE(loadedSpm);
  auto loadedZoneNode = loadedSpm->getModelObjectTarget<Node>(openstudio::SetpointManager_SingleZone_ReheatFields::ZoneNodeName);
  auto loadedZoneInletNode = loadedSpm->getModelObjectTarget<Node>(openstudio::SetpointManager_SingleZone_ReheatFields::ZoneInletNodeName);
  ASSERT_TRUE(loadedZoneNode);
  ASSERT_TRUE(loadedZoneInletNode);
  EXPECT_EQ(expectedZoneNodeName, loadedZoneNode->nameString());
  EXPECT_EQ(expectedZoneInletNodeName, loadedZoneInletNode->nameString());
}
