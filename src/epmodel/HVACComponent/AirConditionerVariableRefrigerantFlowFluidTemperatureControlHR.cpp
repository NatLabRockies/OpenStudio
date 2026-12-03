/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "HVACComponent/AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR.hpp"
#include "HVACComponent/AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl.hpp"

#include "Model.hpp"
#include "ModelObject.hpp"
#include "Curve/Curve.hpp"
#include "Curve/Curve_Impl.hpp"
#include "Curve/CurveBiquadratic.hpp"
#include "Curve/CurveQuadratic.hpp"
#include "Schedule/Schedule.hpp"
#include "Schedule/Schedule_Impl.hpp"
#include "ZoneHVACComponent/ZoneHVACTerminalUnitVariableRefrigerantFlow.hpp"
#include "ZoneHVACComponent/ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/core/Logger.hpp>
#include <utilities/core/StringHelpers.hpp>
#include <utilities/idd/AirConditioner_VariableRefrigerantFlow_FluidTemperatureControl_HR_FieldEnums.hxx>
#include <utilities/idd/IddEnums.hxx>
#include <utilities/idd/IddFactory.hxx>
#include <utilities/idd/IddObject.hpp>
#include <utilities/idd/ZoneTerminalUnitList_FieldEnums.hxx>
#include <utilities/idf/IdfObject.hpp>
#include <utilities/idf/WorkspaceExtensibleGroup.hpp>

#include <algorithm>
#include <array>
#include <set>

namespace openstudio {
namespace epmodel {

  AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR(const Model& model)
    : HVACComponent(AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::iddObjectType(), model) {
    OS_ASSERT(setRefrigerantType("R410a"));
    auto alwaysOn = model.alwaysOnDiscreteSchedule();
    OS_ASSERT(setAvailabilitySchedule(alwaysOn));
    auto impl = getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>();
    OS_ASSERT(impl->ensureTerminalUnitList());
    impl->createDefaultPerformance();
  }

  AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR(
    std::shared_ptr<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl> impl)
    : HVACComponent(std::move(impl)) {}

  IddObjectType AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::iddObjectType() {
    return IddObjectType::AirConditioner_VariableRefrigerantFlow_FluidTemperatureControl_HR;
  }

  std::vector<std::string> AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::refrigerantTypeValues() {
    return {"R11", "R12", "R22", "R123", "R134a", "R404a", "R407a", "R410a", "NH3", "R507a", "R744"};
  }

  std::vector<std::string>
    AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::refrigerantTemperatureControlAlgorithmforIndoorUnitValues() {
    return getIddKeyNames(
      IddFactory::instance().getObject(iddObjectType()).get(),
      openstudio::AirConditioner_VariableRefrigerantFlow_FluidTemperatureControl_HRFields::RefrigerantTemperatureControlAlgorithmforIndoorUnit);
  }

  std::vector<std::string> AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::defrostStrategyValues() {
    return getIddKeyNames(IddFactory::instance().getObject(iddObjectType()).get(),
                          openstudio::AirConditioner_VariableRefrigerantFlow_FluidTemperatureControl_HRFields::DefrostStrategy);
  }

  std::vector<std::string> AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::defrostControlValues() {
    return getIddKeyNames(IddFactory::instance().getObject(iddObjectType()).get(),
                          openstudio::AirConditioner_VariableRefrigerantFlow_FluidTemperatureControl_HRFields::DefrostControl);
  }

  Schedule AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::availabilitySchedule() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->availabilitySchedule();
  }

  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setAvailabilitySchedule(Schedule& schedule) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->setAvailabilitySchedule(schedule);
  }

  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::addTerminal(ZoneHVACTerminalUnitVariableRefrigerantFlow& terminal) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->addTerminal(terminal);
  }

  void AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::removeTerminal(ZoneHVACTerminalUnitVariableRefrigerantFlow& terminal) {
    getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->removeTerminal(terminal);
  }

  void AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::removeAllTerminals() {
    getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->removeAllTerminals();
  }

  std::vector<ZoneHVACTerminalUnitVariableRefrigerantFlow> AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::terminals() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->terminals();
  }

  std::string AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::refrigerantType() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->refrigerantType();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setRefrigerantType(const std::string& value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->setRefrigerantType(value);
  }

  boost::optional<double> AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::ratedEvaporativeCapacity() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->ratedEvaporativeCapacity();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::isRatedEvaporativeCapacityAutosized() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->isRatedEvaporativeCapacityAutosized();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setRatedEvaporativeCapacity(double value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->setRatedEvaporativeCapacity(value);
  }
  void AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::autosizeRatedEvaporativeCapacity() {
    getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->autosizeRatedEvaporativeCapacity();
  }

  double AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::ratedCompressorPowerPerUnitofRatedEvaporativeCapacity() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()
      ->ratedCompressorPowerPerUnitofRatedEvaporativeCapacity();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setRatedCompressorPowerPerUnitofRatedEvaporativeCapacity(double value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()
      ->setRatedCompressorPowerPerUnitofRatedEvaporativeCapacity(value);
  }
  double AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::minimumOutdoorAirTemperatureinCoolingOnlyMode() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->minimumOutdoorAirTemperatureinCoolingOnlyMode();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setMinimumOutdoorAirTemperatureinCoolingOnlyMode(double value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->setMinimumOutdoorAirTemperatureinCoolingOnlyMode(
      value);
  }
  double AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::maximumOutdoorAirTemperatureinCoolingOnlyMode() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->maximumOutdoorAirTemperatureinCoolingOnlyMode();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setMaximumOutdoorAirTemperatureinCoolingOnlyMode(double value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->setMaximumOutdoorAirTemperatureinCoolingOnlyMode(
      value);
  }
  double AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::minimumOutdoorAirTemperatureinHeatingOnlyMode() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->minimumOutdoorAirTemperatureinHeatingOnlyMode();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setMinimumOutdoorAirTemperatureinHeatingOnlyMode(double value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->setMinimumOutdoorAirTemperatureinHeatingOnlyMode(
      value);
  }
  double AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::maximumOutdoorAirTemperatureinHeatingOnlyMode() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->maximumOutdoorAirTemperatureinHeatingOnlyMode();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setMaximumOutdoorAirTemperatureinHeatingOnlyMode(double value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->setMaximumOutdoorAirTemperatureinHeatingOnlyMode(
      value);
  }
  double AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::minimumOutdoorTemperatureinHeatRecoveryMode() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->minimumOutdoorTemperatureinHeatRecoveryMode();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setMinimumOutdoorTemperatureinHeatRecoveryMode(double value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->setMinimumOutdoorTemperatureinHeatRecoveryMode(
      value);
  }
  double AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::maximumOutdoorTemperatureinHeatRecoveryMode() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->maximumOutdoorTemperatureinHeatRecoveryMode();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setMaximumOutdoorTemperatureinHeatRecoveryMode(double value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->setMaximumOutdoorTemperatureinHeatRecoveryMode(
      value);
  }
  std::string AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::refrigerantTemperatureControlAlgorithmforIndoorUnit() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()
      ->refrigerantTemperatureControlAlgorithmforIndoorUnit();
  }
  bool
    AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setRefrigerantTemperatureControlAlgorithmforIndoorUnit(const std::string& value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()
      ->setRefrigerantTemperatureControlAlgorithmforIndoorUnit(value);
  }
  double AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::referenceEvaporatingTemperatureforIndoorUnit() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->referenceEvaporatingTemperatureforIndoorUnit();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setReferenceEvaporatingTemperatureforIndoorUnit(double value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->setReferenceEvaporatingTemperatureforIndoorUnit(
      value);
  }
  double AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::referenceCondensingTemperatureforIndoorUnit() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->referenceCondensingTemperatureforIndoorUnit();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setReferenceCondensingTemperatureforIndoorUnit(double value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->setReferenceCondensingTemperatureforIndoorUnit(
      value);
  }
  double AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::variableEvaporatingTemperatureMinimumforIndoorUnit() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()
      ->variableEvaporatingTemperatureMinimumforIndoorUnit();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setVariableEvaporatingTemperatureMinimumforIndoorUnit(double value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()
      ->setVariableEvaporatingTemperatureMinimumforIndoorUnit(value);
  }
  double AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::variableEvaporatingTemperatureMaximumforIndoorUnit() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()
      ->variableEvaporatingTemperatureMaximumforIndoorUnit();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setVariableEvaporatingTemperatureMaximumforIndoorUnit(double value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()
      ->setVariableEvaporatingTemperatureMaximumforIndoorUnit(value);
  }
  double AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::variableCondensingTemperatureMinimumforIndoorUnit() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()
      ->variableCondensingTemperatureMinimumforIndoorUnit();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setVariableCondensingTemperatureMinimumforIndoorUnit(double value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()
      ->setVariableCondensingTemperatureMinimumforIndoorUnit(value);
  }
  double AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::variableCondensingTemperatureMaximumforIndoorUnit() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()
      ->variableCondensingTemperatureMaximumforIndoorUnit();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setVariableCondensingTemperatureMaximumforIndoorUnit(double value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()
      ->setVariableCondensingTemperatureMaximumforIndoorUnit(value);
  }
  double AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::outdoorUnitEvaporatorReferenceSuperheating() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->outdoorUnitEvaporatorReferenceSuperheating();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setOutdoorUnitEvaporatorReferenceSuperheating(double value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->setOutdoorUnitEvaporatorReferenceSuperheating(
      value);
  }
  double AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::outdoorUnitCondenserReferenceSubcooling() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->outdoorUnitCondenserReferenceSubcooling();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setOutdoorUnitCondenserReferenceSubcooling(double value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->setOutdoorUnitCondenserReferenceSubcooling(value);
  }
  double AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::outdoorUnitEvaporatorRatedBypassFactor() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->outdoorUnitEvaporatorRatedBypassFactor();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setOutdoorUnitEvaporatorRatedBypassFactor(double value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->setOutdoorUnitEvaporatorRatedBypassFactor(value);
  }
  double AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::outdoorUnitCondenserRatedBypassFactor() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->outdoorUnitCondenserRatedBypassFactor();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setOutdoorUnitCondenserRatedBypassFactor(double value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->setOutdoorUnitCondenserRatedBypassFactor(value);
  }
  double AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::
    differencebetweenOutdoorUnitEvaporatingTemperatureandOutdoorAirTemperatureinHeatRecoveryMode() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()
      ->differencebetweenOutdoorUnitEvaporatingTemperatureandOutdoorAirTemperatureinHeatRecoveryMode();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::
    setDifferencebetweenOutdoorUnitEvaporatingTemperatureandOutdoorAirTemperatureinHeatRecoveryMode(double value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()
      ->setDifferencebetweenOutdoorUnitEvaporatingTemperatureandOutdoorAirTemperatureinHeatRecoveryMode(value);
  }
  double AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::outdoorUnitHeatExchangerCapacityRatio() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->outdoorUnitHeatExchangerCapacityRatio();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setOutdoorUnitHeatExchangerCapacityRatio(double value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->setOutdoorUnitHeatExchangerCapacityRatio(value);
  }
  double AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::outdoorUnitFanPowerPerUnitofRatedEvaporativeCapacity() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()
      ->outdoorUnitFanPowerPerUnitofRatedEvaporativeCapacity();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setOutdoorUnitFanPowerPerUnitofRatedEvaporativeCapacity(double value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()
      ->setOutdoorUnitFanPowerPerUnitofRatedEvaporativeCapacity(value);
  }
  double AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::outdoorUnitFanFlowRatePerUnitofRatedEvaporativeCapacity() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()
      ->outdoorUnitFanFlowRatePerUnitofRatedEvaporativeCapacity();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setOutdoorUnitFanFlowRatePerUnitofRatedEvaporativeCapacity(double value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()
      ->setOutdoorUnitFanFlowRatePerUnitofRatedEvaporativeCapacity(value);
  }
  Curve AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::outdoorUnitEvaporatingTemperatureFunctionofSuperheatingCurve() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()
      ->outdoorUnitEvaporatingTemperatureFunctionofSuperheatingCurve();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setOutdoorUnitEvaporatingTemperatureFunctionofSuperheatingCurve(
    const Curve& curve) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()
      ->setOutdoorUnitEvaporatingTemperatureFunctionofSuperheatingCurve(curve);
  }
  Curve AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::outdoorUnitCondensingTemperatureFunctionofSubcoolingCurve() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()
      ->outdoorUnitCondensingTemperatureFunctionofSubcoolingCurve();
  }
  bool
    AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setOutdoorUnitCondensingTemperatureFunctionofSubcoolingCurve(const Curve& curve) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()
      ->setOutdoorUnitCondensingTemperatureFunctionofSubcoolingCurve(curve);
  }
  double AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::diameterofMainPipeforSuctionGas() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->diameterofMainPipeforSuctionGas();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setDiameterofMainPipeforSuctionGas(double value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->setDiameterofMainPipeforSuctionGas(value);
  }
  double AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::diameterofMainPipeforDischargeGas() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->diameterofMainPipeforDischargeGas();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setDiameterofMainPipeforDischargeGas(double value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->setDiameterofMainPipeforDischargeGas(value);
  }
  double AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::lengthofMainPipeConnectingOutdoorUnittotheFirstBranchJoint() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()
      ->lengthofMainPipeConnectingOutdoorUnittotheFirstBranchJoint();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setLengthofMainPipeConnectingOutdoorUnittotheFirstBranchJoint(double value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()
      ->setLengthofMainPipeConnectingOutdoorUnittotheFirstBranchJoint(value);
  }
  double
    AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::equivalentLengthofMainPipeConnectingOutdoorUnittotheFirstBranchJoint() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()
      ->equivalentLengthofMainPipeConnectingOutdoorUnittotheFirstBranchJoint();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setEquivalentLengthofMainPipeConnectingOutdoorUnittotheFirstBranchJoint(
    double value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()
      ->setEquivalentLengthofMainPipeConnectingOutdoorUnittotheFirstBranchJoint(value);
  }
  double AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::heightDifferenceBetweenOutdoorUnitandIndoorUnits() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->heightDifferenceBetweenOutdoorUnitandIndoorUnits();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setHeightDifferenceBetweenOutdoorUnitandIndoorUnits(double value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()
      ->setHeightDifferenceBetweenOutdoorUnitandIndoorUnits(value);
  }
  double AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::mainPipeInsulationThickness() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->mainPipeInsulationThickness();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setMainPipeInsulationThickness(double value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->setMainPipeInsulationThickness(value);
  }
  double AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::mainPipeInsulationThermalConductivity() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->mainPipeInsulationThermalConductivity();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setMainPipeInsulationThermalConductivity(double value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->setMainPipeInsulationThermalConductivity(value);
  }
  double AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::crankcaseHeaterPowerperCompressor() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->crankcaseHeaterPowerperCompressor();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setCrankcaseHeaterPowerperCompressor(double value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->setCrankcaseHeaterPowerperCompressor(value);
  }
  int AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::numberofCompressors() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->numberofCompressors();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setNumberofCompressors(int value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->setNumberofCompressors(value);
  }
  double AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::ratioofCompressorSizetoTotalCompressorCapacity() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->ratioofCompressorSizetoTotalCompressorCapacity();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setRatioofCompressorSizetoTotalCompressorCapacity(double value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->setRatioofCompressorSizetoTotalCompressorCapacity(
      value);
  }
  double AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::maximumOutdoorDryBulbTemperatureforCrankcaseHeater() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()
      ->maximumOutdoorDryBulbTemperatureforCrankcaseHeater();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setMaximumOutdoorDryBulbTemperatureforCrankcaseHeater(double value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()
      ->setMaximumOutdoorDryBulbTemperatureforCrankcaseHeater(value);
  }
  std::string AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::defrostStrategy() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->defrostStrategy();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setDefrostStrategy(const std::string& value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->setDefrostStrategy(value);
  }
  std::string AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::defrostControl() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->defrostControl();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setDefrostControl(const std::string& value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->setDefrostControl(value);
  }
  boost::optional<Curve>
    AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::defrostEnergyInputRatioModifierFunctionofTemperatureCurve() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()
      ->defrostEnergyInputRatioModifierFunctionofTemperatureCurve();
  }
  bool
    AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setDefrostEnergyInputRatioModifierFunctionofTemperatureCurve(const Curve& curve) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()
      ->setDefrostEnergyInputRatioModifierFunctionofTemperatureCurve(curve);
  }
  void AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::resetDefrostEnergyInputRatioModifierFunctionofTemperatureCurve() {
    getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()
      ->resetDefrostEnergyInputRatioModifierFunctionofTemperatureCurve();
  }
  double AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::defrostTimePeriodFraction() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->defrostTimePeriodFraction();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setDefrostTimePeriodFraction(double value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->setDefrostTimePeriodFraction(value);
  }
  boost::optional<double> AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::resistiveDefrostHeaterCapacity() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->resistiveDefrostHeaterCapacity();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::isResistiveDefrostHeaterCapacityAutosized() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->isResistiveDefrostHeaterCapacityAutosized();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setResistiveDefrostHeaterCapacity(double value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->setResistiveDefrostHeaterCapacity(value);
  }
  void AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::autosizeResistiveDefrostHeaterCapacity() {
    getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->autosizeResistiveDefrostHeaterCapacity();
  }
  double AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::maximumOutdoorDrybulbTemperatureforDefrostOperation() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()
      ->maximumOutdoorDrybulbTemperatureforDefrostOperation();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setMaximumOutdoorDrybulbTemperatureforDefrostOperation(double value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()
      ->setMaximumOutdoorDrybulbTemperatureforDefrostOperation(value);
  }
  double AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::initialHeatRecoveryCoolingCapacityFraction() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->initialHeatRecoveryCoolingCapacityFraction();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setInitialHeatRecoveryCoolingCapacityFraction(double value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->setInitialHeatRecoveryCoolingCapacityFraction(
      value);
  }
  double AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::heatRecoveryCoolingCapacityTimeConstant() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->heatRecoveryCoolingCapacityTimeConstant();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setHeatRecoveryCoolingCapacityTimeConstant(double value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->setHeatRecoveryCoolingCapacityTimeConstant(value);
  }
  double AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::initialHeatRecoveryCoolingEnergyFraction() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->initialHeatRecoveryCoolingEnergyFraction();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setInitialHeatRecoveryCoolingEnergyFraction(double value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->setInitialHeatRecoveryCoolingEnergyFraction(value);
  }
  double AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::heatRecoveryCoolingEnergyTimeConstant() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->heatRecoveryCoolingEnergyTimeConstant();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setHeatRecoveryCoolingEnergyTimeConstant(double value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->setHeatRecoveryCoolingEnergyTimeConstant(value);
  }
  double AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::initialHeatRecoveryHeatingCapacityFraction() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->initialHeatRecoveryHeatingCapacityFraction();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setInitialHeatRecoveryHeatingCapacityFraction(double value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->setInitialHeatRecoveryHeatingCapacityFraction(
      value);
  }
  double AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::heatRecoveryHeatingCapacityTimeConstant() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->heatRecoveryHeatingCapacityTimeConstant();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setHeatRecoveryHeatingCapacityTimeConstant(double value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->setHeatRecoveryHeatingCapacityTimeConstant(value);
  }
  double AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::initialHeatRecoveryHeatingEnergyFraction() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->initialHeatRecoveryHeatingEnergyFraction();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setInitialHeatRecoveryHeatingEnergyFraction(double value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->setInitialHeatRecoveryHeatingEnergyFraction(value);
  }
  double AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::heatRecoveryHeatingEnergyTimeConstant() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->heatRecoveryHeatingEnergyTimeConstant();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setHeatRecoveryHeatingEnergyTimeConstant(double value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->setHeatRecoveryHeatingEnergyTimeConstant(value);
  }
  double AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::compressorMaximumDeltaPressure() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->compressorMaximumDeltaPressure();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setCompressorMaximumDeltaPressure(double value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->setCompressorMaximumDeltaPressure(value);
  }
  double AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::compressorInverterEfficiency() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->compressorInverterEfficiency();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setCompressorInverterEfficiency(double value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->setCompressorInverterEfficiency(value);
  }
  double AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::compressorEvaporativeCapacityCorrectionFactor() const {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->compressorEvaporativeCapacityCorrectionFactor();
  }
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::setCompressorEvaporativeCapacityCorrectionFactor(double value) {
    return getImpl<detail::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl>()->setCompressorEvaporativeCapacityCorrectionFactor(
      value);
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    const std::vector<std::string>& AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl::outputVariableNames() const {
      static const std::vector<std::string> result{"VRF Heat Pump Total Cooling Rate",
                                                   "VRF Heat Pump Total Heating Rate",
                                                   "VRF Heat Pump Cooling Electricity Rate",
                                                   "VRF Heat Pump Cooling Electricity Energy",
                                                   "VRF Heat Pump Heating Electricity Rate",
                                                   "VRF Heat Pump Heating Electricity Energy",
                                                   "VRF Heat Pump Cooling COP",
                                                   "VRF Heat Pump Heating COP",
                                                   "VRF Heat Pump COP",
                                                   "VRF Heat Pump Compressor Electricity Rate",
                                                   "VRF Heat Pump Outdoor Unit Fan Power",
                                                   "VRF Heat Pump Compressor Rotating Speed",
                                                   "VRF Heat Pump Indoor Unit Evaporating Temperature",
                                                   "VRF Heat Pump Outdoor Unit Condensing Temperature",
                                                   "VRF Heat Pump Indoor Unit Condensing Temperature",
                                                   "VRF Heat Pump Outdoor Unit Evaporating Temperature",
                                                   "VRF Heat Pump Cooling Capacity at Max Compressor Speed",
                                                   "VRF Heat Pump Heating Capacity at Max Compressor Speed",
                                                   "VRF Heat Pump Indoor Unit Piping Correction for Cooling",
                                                   "VRF Heat Pump Indoor Unit Piping Correction for Heating",
                                                   "VRF Heat Pump Outdoor Unit Evaporator Heat Extract Rate",
                                                   "VRF Heat Pump Outdoor Unit Condenser Heat Release Rate",
                                                   "VRF Heat Pump Defrost Electricity Rate",
                                                   "VRF Heat Pump Defrost Electricity Energy",
                                                   "VRF Heat Pump Part Load Ratio",
                                                   "VRF Heat Pump Runtime Fraction",
                                                   "VRF Heat Pump Cycling Ratio",
                                                   "VRF Heat Pump Operating Mode",
                                                   "VRF Heat Pump Condenser Inlet Temperature",
                                                   "VRF Heat Pump Crankcase Heater Electricity Rate",
                                                   "VRF Heat Pump Crankcase Heater Electricity Energy",
                                                   "VRF Heat Pump Terminal Unit Cooling Load Rate",
                                                   "VRF Heat Pump Terminal Unit Heating Load Rate",
                                                   "VRF Heat Pump Heat Recovery Status Change Multiplier",
                                                   "VRF Heat Pump Simultaneous Cooling and Heating Efficiency",
                                                   "VRF Heat Pump Heat Recovery Rate",
                                                   "VRF Heat Pump Heat Recovery Energy"};
      return result;
    }

#define REQUIRED_STRING_GETTER(Method, Field)                                                                                       \
  std::string AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl::Method() const {                                 \
    const auto value = getString(openstudio::AirConditioner_VariableRefrigerantFlow_FluidTemperatureControl_HRFields::Field, true); \
    OS_ASSERT(value);                                                                                                               \
    return *value;                                                                                                                  \
  }

#define REQUIRED_DOUBLE_GETTER(Method, Field)                                                                                       \
  double AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl::Method() const {                                      \
    const auto value = getDouble(openstudio::AirConditioner_VariableRefrigerantFlow_FluidTemperatureControl_HRFields::Field, true); \
    OS_ASSERT(value);                                                                                                               \
    return *value;                                                                                                                  \
  }

#define REQUIRED_INT_GETTER(Method, Field)                                                                                       \
  int AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl::Method() const {                                      \
    const auto value = getInt(openstudio::AirConditioner_VariableRefrigerantFlow_FluidTemperatureControl_HRFields::Field, true); \
    OS_ASSERT(value);                                                                                                            \
    return *value;                                                                                                               \
  }

#define OPTIONAL_DOUBLE_GETTER(Method, Field)                                                                           \
  boost::optional<double> AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl::Method() const {         \
    return getDouble(openstudio::AirConditioner_VariableRefrigerantFlow_FluidTemperatureControl_HRFields::Field, true); \
  }

#define STRING_SETTER(Method, Field)                                                                                     \
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl::Method(const std::string& value) {           \
    return setString(openstudio::AirConditioner_VariableRefrigerantFlow_FluidTemperatureControl_HRFields::Field, value); \
  }

#define DOUBLE_SETTER(Method, Field)                                                                                     \
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl::Method(double value) {                       \
    return setDouble(openstudio::AirConditioner_VariableRefrigerantFlow_FluidTemperatureControl_HRFields::Field, value); \
  }

#define INT_SETTER(Method, Field)                                                                                     \
  bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl::Method(int value) {                       \
    return setInt(openstudio::AirConditioner_VariableRefrigerantFlow_FluidTemperatureControl_HRFields::Field, value); \
  }

    void AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl::createDefaultPerformance() {
      const auto systemName = nameString();

      CurveQuadratic evaporatingTemperatureCurve(model());
      OS_ASSERT(evaporatingTemperatureCurve.setName(systemName + " OUEvapTempCurve"));
      OS_ASSERT(evaporatingTemperatureCurve.setCoefficient1Constant(0.0));
      OS_ASSERT(evaporatingTemperatureCurve.setCoefficient2x(0.605));
      OS_ASSERT(evaporatingTemperatureCurve.setCoefficient3xPOW2(0.025));
      OS_ASSERT(evaporatingTemperatureCurve.setMinimumValueofx(0.0));
      OS_ASSERT(evaporatingTemperatureCurve.setMaximumValueofx(15.0));
      OS_ASSERT(setOutdoorUnitEvaporatingTemperatureFunctionofSuperheatingCurve(evaporatingTemperatureCurve));

      CurveQuadratic condensingTemperatureCurve(model());
      OS_ASSERT(condensingTemperatureCurve.setName(systemName + " OUCondTempCurve"));
      OS_ASSERT(condensingTemperatureCurve.setCoefficient1Constant(0.0));
      OS_ASSERT(condensingTemperatureCurve.setCoefficient2x(-2.91));
      OS_ASSERT(condensingTemperatureCurve.setCoefficient3xPOW2(1.180));
      OS_ASSERT(condensingTemperatureCurve.setMinimumValueofx(0.0));
      OS_ASSERT(condensingTemperatureCurve.setMaximumValueofx(5.0));
      OS_ASSERT(setOutdoorUnitCondensingTemperatureFunctionofSubcoolingCurve(condensingTemperatureCurve));

      struct LoadingCurveDefinition
      {
        const char* nameSuffix;
        std::array<double, 6> coefficients;
      };

      const std::array<LoadingCurveDefinition, 6> definitions = {{
        {" MinSpdCooling", {0.319, -0.00126, -0.0000215, 0.012, 0.000105, -0.0000866}},
        {" MinSpdPower", {0.0879, -0.000172, 0.0000693, -0.0000338, -0.00000810, -0.0000104}},
        {" Spd1Cooling", {0.812, -0.00423, -0.0000411, 0.0297, 0.000267, -0.000223}},
        {" Spd1Power", {0.326, -0.00220, 0.000142, 0.00282, 0.0000286, -0.0000350}},
        {" Spd2Cooling", {1.32, -0.00620, -0.0000710, 0.0489, 0.000459, -0.000367}},
        {" Spd2Power", {0.656, -0.00371, 0.000207, 0.0105, 0.0000736, -0.000157}},
      }};

      std::vector<CurveBiquadratic> loadingCurves;
      loadingCurves.reserve(definitions.size());
      for (const auto& definition : definitions) {
        CurveBiquadratic curve(model());
        OS_ASSERT(curve.setName(systemName + definition.nameSuffix));
        OS_ASSERT(curve.setCoefficient1Constant(definition.coefficients[0]));
        OS_ASSERT(curve.setCoefficient2x(definition.coefficients[1]));
        OS_ASSERT(curve.setCoefficient3xPOW2(definition.coefficients[2]));
        OS_ASSERT(curve.setCoefficient4y(definition.coefficients[3]));
        OS_ASSERT(curve.setCoefficient5yPOW2(definition.coefficients[4]));
        OS_ASSERT(curve.setCoefficient6xTIMESY(definition.coefficients[5]));
        OS_ASSERT(curve.setMinimumValueofx(15.0));
        OS_ASSERT(curve.setMaximumValueofx(65.0));
        OS_ASSERT(curve.setMinimumValueofy(-30.0));
        OS_ASSERT(curve.setMaximumValueofy(15.0));
        loadingCurves.push_back(curve);
      }

      const std::array<double, 3> compressorSpeeds = {1500.0, 3600.0, 6000.0};
      OS_ASSERT(setInt(openstudio::AirConditioner_VariableRefrigerantFlow_FluidTemperatureControl_HRFields::NumberofCompressorLoadingIndexEntries,
                       static_cast<int>(compressorSpeeds.size())));

      auto system = getObject<ModelObject>();
      for (size_t i = 0; i < compressorSpeeds.size(); ++i) {
        auto group = system.pushExtensibleGroup().cast<openstudio::WorkspaceExtensibleGroup>();
        OS_ASSERT(group.setDouble(
          openstudio::AirConditioner_VariableRefrigerantFlow_FluidTemperatureControl_HRExtensibleFields::CompressorSpeedatLoadingIndex,
          compressorSpeeds[i]));
        OS_ASSERT(group.setPointer(openstudio::AirConditioner_VariableRefrigerantFlow_FluidTemperatureControl_HRExtensibleFields::
                                     LoadingIndexEvaporativeCapacityMultiplierFunctionofTemperatureCurveName,
                                   loadingCurves[2 * i].handle(), false));
        OS_ASSERT(group.setPointer(openstudio::AirConditioner_VariableRefrigerantFlow_FluidTemperatureControl_HRExtensibleFields::
                                     LoadingIndexCompressorPowerMultiplierFunctionofTemperatureCurveName,
                                   loadingCurves[2 * i + 1].handle(), false));
      }
    }

    boost::optional<ModelObject> AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl::terminalUnitList() const {
      auto list = getObject<ModelObject>().getModelObjectTarget<ModelObject>(
        openstudio::AirConditioner_VariableRefrigerantFlow_FluidTemperatureControl_HRFields::ZoneTerminalUnitListName);
      if (list && list->iddObject().type() == openstudio::IddObjectType::ZoneTerminalUnitList) {
        return list;
      }
      return boost::none;
    }

    boost::optional<ModelObject> AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl::ensureTerminalUnitList() {
      if (auto list = terminalUnitList()) {
        return list;
      }

      IdfObject listIdfObject(openstudio::IddObjectType::ZoneTerminalUnitList);
      if (!listIdfObject.setName(model().nextName(openstudio::IddObjectType::ZoneTerminalUnitList, true))) {
        return boost::none;
      }
      auto addedObject = model().addObject(listIdfObject);
      if (!addedObject) {
        return boost::none;
      }
      auto list = addedObject->optionalCast<ModelObject>();
      if (!list) {
        addedObject->remove();
        return boost::none;
      }
      if (!setPointer(openstudio::AirConditioner_VariableRefrigerantFlow_FluidTemperatureControl_HRFields::ZoneTerminalUnitListName, list->handle(),
                      false)) {
        list->remove();
        return boost::none;
      }
      return list;
    }

    Schedule AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl::availabilitySchedule() const {
      auto schedule = getObject<ModelObject>().getModelObjectTarget<Schedule>(
        openstudio::AirConditioner_VariableRefrigerantFlow_FluidTemperatureControl_HRFields::AvailabilityScheduleName);
      OS_ASSERT(schedule);
      return *schedule;
    }

    bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl::setAvailabilitySchedule(Schedule& schedule) {
      return setPointer(openstudio::AirConditioner_VariableRefrigerantFlow_FluidTemperatureControl_HRFields::AvailabilityScheduleName,
                        schedule.handle(), false);
    }

    std::vector<ZoneHVACTerminalUnitVariableRefrigerantFlow> AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl::terminals() const {
      std::vector<ZoneHVACTerminalUnitVariableRefrigerantFlow> result;
      auto list = terminalUnitList();
      if (!list) {
        return result;
      }

      std::set<Handle> seen;
      for (const auto& group : list->extensibleGroups()) {
        auto workspaceGroup = group.optionalCast<openstudio::WorkspaceExtensibleGroup>();
        if (!workspaceGroup) {
          continue;
        }
        auto target = workspaceGroup->getTarget(openstudio::ZoneTerminalUnitListExtensibleFields::ZoneTerminalUnitName);
        if (!target) {
          continue;
        }
        auto terminal = target->optionalCast<ZoneHVACTerminalUnitVariableRefrigerantFlow>();
        if (terminal && seen.insert(terminal->handle()).second) {
          result.push_back(*terminal);
        }
      }
      return result;
    }

    bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl::addTerminal(ZoneHVACTerminalUnitVariableRefrigerantFlow& terminal) {
      if (terminal.model() != model()) {
        return false;
      }
      auto terminalImpl = terminal.getImpl<ZoneHVACTerminalUnitVariableRefrigerantFlow_Impl>();
      OS_ASSERT(terminalImpl);
      if (!terminalImpl->isFluidTemperatureControl()) {
        return false;
      }

      if (auto currentSystem = terminal.vrfSystem()) {
        if (currentSystem->handle() != handle()) {
          return false;
        }
        return true;
      }

      auto list = ensureTerminalUnitList();
      if (!list) {
        return false;
      }
      auto group = list->pushExtensibleGroup().optionalCast<openstudio::WorkspaceExtensibleGroup>();
      if (!group) {
        return false;
      }
      if (!group->setPointer(openstudio::ZoneTerminalUnitListExtensibleFields::ZoneTerminalUnitName, terminal.handle())) {
        list->eraseExtensibleGroup(static_cast<unsigned>(list->extensibleGroups().size() - 1u));
        return false;
      }
      return true;
    }

    void AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl::removeTerminal(ZoneHVACTerminalUnitVariableRefrigerantFlow& terminal) {
      auto list = terminalUnitList();
      if (!list) {
        return;
      }
      auto groups = list->extensibleGroups();
      for (unsigned i = static_cast<unsigned>(groups.size()); i > 0u; --i) {
        const auto index = i - 1u;
        auto workspaceGroup = groups[index].optionalCast<openstudio::WorkspaceExtensibleGroup>();
        if (!workspaceGroup) {
          continue;
        }
        auto target = workspaceGroup->getTarget(openstudio::ZoneTerminalUnitListExtensibleFields::ZoneTerminalUnitName);
        if (target && target->handle() == terminal.handle()) {
          list->eraseExtensibleGroup(index);
        }
      }
    }

    void AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl::removeAllTerminals() {
      auto list = terminalUnitList();
      if (!list) {
        return;
      }
      while (!list->extensibleGroups().empty()) {
        list->eraseExtensibleGroup(static_cast<unsigned>(list->extensibleGroups().size() - 1u));
      }
    }

    Curve AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl::outdoorUnitEvaporatingTemperatureFunctionofSuperheatingCurve() const {
      auto curve =
        getObject<ModelObject>().getModelObjectTarget<Curve>(openstudio::AirConditioner_VariableRefrigerantFlow_FluidTemperatureControl_HRFields::
                                                               OutdoorUnitEvaporatingTemperatureFunctionofSuperheatingCurveName);
      OS_ASSERT(curve);
      return *curve;
    }

    bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl::setOutdoorUnitEvaporatingTemperatureFunctionofSuperheatingCurve(
      const Curve& curve) {
      return setPointer(openstudio::AirConditioner_VariableRefrigerantFlow_FluidTemperatureControl_HRFields::
                          OutdoorUnitEvaporatingTemperatureFunctionofSuperheatingCurveName,
                        curve.handle(), false);
    }

    Curve AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl::outdoorUnitCondensingTemperatureFunctionofSubcoolingCurve() const {
      auto curve =
        getObject<ModelObject>().getModelObjectTarget<Curve>(openstudio::AirConditioner_VariableRefrigerantFlow_FluidTemperatureControl_HRFields::
                                                               OutdoorUnitCondensingTemperatureFunctionofSubcoolingCurveName);
      OS_ASSERT(curve);
      return *curve;
    }

    bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl::setOutdoorUnitCondensingTemperatureFunctionofSubcoolingCurve(
      const Curve& curve) {
      return setPointer(openstudio::AirConditioner_VariableRefrigerantFlow_FluidTemperatureControl_HRFields::
                          OutdoorUnitCondensingTemperatureFunctionofSubcoolingCurveName,
                        curve.handle(), false);
    }

    std::vector<IdfObject> AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl::remove() {
      Model owningModel = model();
      auto list = terminalUnitList();
      std::vector<ModelObject> performanceCurves;
      std::set<Handle> seenCurves;

      const auto system = getObject<ModelObject>();
      for (const auto field : {
             openstudio::AirConditioner_VariableRefrigerantFlow_FluidTemperatureControl_HRFields::
               OutdoorUnitEvaporatingTemperatureFunctionofSuperheatingCurveName,
             openstudio::AirConditioner_VariableRefrigerantFlow_FluidTemperatureControl_HRFields::
               OutdoorUnitCondensingTemperatureFunctionofSubcoolingCurveName,
             openstudio::AirConditioner_VariableRefrigerantFlow_FluidTemperatureControl_HRFields::
               DefrostEnergyInputRatioModifierFunctionofTemperatureCurveName,
           }) {
        if (auto curve = system.getModelObjectTarget<ModelObject>(field)) {
          if (seenCurves.insert(curve->handle()).second) {
            performanceCurves.push_back(*curve);
          }
        }
      }
      for (const auto& extensibleGroup : system.extensibleGroups()) {
        auto group = extensibleGroup.optionalCast<openstudio::WorkspaceExtensibleGroup>();
        if (!group) {
          continue;
        }
        for (const auto field : {
               openstudio::AirConditioner_VariableRefrigerantFlow_FluidTemperatureControl_HRExtensibleFields::
                 LoadingIndexEvaporativeCapacityMultiplierFunctionofTemperatureCurveName,
               openstudio::AirConditioner_VariableRefrigerantFlow_FluidTemperatureControl_HRExtensibleFields::
                 LoadingIndexCompressorPowerMultiplierFunctionofTemperatureCurveName,
             }) {
          if (auto target = group->getTarget(field)) {
            if (auto curve = target->optionalCast<ModelObject>()) {
              if (seenCurves.insert(curve->handle()).second) {
                performanceCurves.push_back(*curve);
              }
            }
          }
        }
      }

      auto removedParent = HVACComponent_Impl::remove();
      if (removedParent.empty()) {
        return {};
      }

      std::vector<IdfObject> result;
      if (list) {
        auto removedList = list->remove();
        result.insert(result.end(), removedList.begin(), removedList.end());
      }
      for (auto& curve : performanceCurves) {
        if (owningModel.getObject(curve.handle()) && curve.sources().empty()) {
          auto removedCurve = curve.remove();
          result.insert(result.end(), removedCurve.begin(), removedCurve.end());
        }
      }
      result.insert(result.end(), removedParent.begin(), removedParent.end());
      return result;
    }

    REQUIRED_STRING_GETTER(refrigerantType, RefrigerantType)
    bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl::setRefrigerantType(const std::string& value) {
      const auto values = openstudio::epmodel::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::refrigerantTypeValues();
      const auto canonical =
        std::find_if(values.cbegin(), values.cend(), [&value](const auto& candidate) { return openstudio::istringEqual(value, candidate); });
      if (canonical == values.cend()) {
        return false;
      }
      auto owningModel = model();
      return owningModel.ensureRefrigerantProperties(*canonical)
             && setString(openstudio::AirConditioner_VariableRefrigerantFlow_FluidTemperatureControl_HRFields::RefrigerantType, *canonical);
    }

    OPTIONAL_DOUBLE_GETTER(ratedEvaporativeCapacity, RatedEvaporativeCapacity)
    bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl::isRatedEvaporativeCapacityAutosized() const {
      if (auto value =
            getString(openstudio::AirConditioner_VariableRefrigerantFlow_FluidTemperatureControl_HRFields::RatedEvaporativeCapacity, true)) {
        return openstudio::istringEqual(*value, "autosize");
      }
      return false;
    }
    DOUBLE_SETTER(setRatedEvaporativeCapacity, RatedEvaporativeCapacity)
    void AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl::autosizeRatedEvaporativeCapacity() {
      OS_ASSERT(setString(openstudio::AirConditioner_VariableRefrigerantFlow_FluidTemperatureControl_HRFields::RatedEvaporativeCapacity, "autosize"));
    }

    REQUIRED_DOUBLE_GETTER(ratedCompressorPowerPerUnitofRatedEvaporativeCapacity, RatedCompressorPowerPerUnitofRatedEvaporativeCapacity)
    DOUBLE_SETTER(setRatedCompressorPowerPerUnitofRatedEvaporativeCapacity, RatedCompressorPowerPerUnitofRatedEvaporativeCapacity)
    REQUIRED_DOUBLE_GETTER(minimumOutdoorAirTemperatureinCoolingOnlyMode, MinimumOutdoorAirTemperatureinCoolingOnlyMode)
    DOUBLE_SETTER(setMinimumOutdoorAirTemperatureinCoolingOnlyMode, MinimumOutdoorAirTemperatureinCoolingOnlyMode)
    REQUIRED_DOUBLE_GETTER(maximumOutdoorAirTemperatureinCoolingOnlyMode, MaximumOutdoorAirTemperatureinCoolingOnlyMode)
    DOUBLE_SETTER(setMaximumOutdoorAirTemperatureinCoolingOnlyMode, MaximumOutdoorAirTemperatureinCoolingOnlyMode)
    REQUIRED_DOUBLE_GETTER(minimumOutdoorAirTemperatureinHeatingOnlyMode, MinimumOutdoorAirTemperatureinHeatingOnlyMode)
    DOUBLE_SETTER(setMinimumOutdoorAirTemperatureinHeatingOnlyMode, MinimumOutdoorAirTemperatureinHeatingOnlyMode)
    REQUIRED_DOUBLE_GETTER(maximumOutdoorAirTemperatureinHeatingOnlyMode, MaximumOutdoorAirTemperatureinHeatingOnlyMode)
    DOUBLE_SETTER(setMaximumOutdoorAirTemperatureinHeatingOnlyMode, MaximumOutdoorAirTemperatureinHeatingOnlyMode)
    REQUIRED_DOUBLE_GETTER(minimumOutdoorTemperatureinHeatRecoveryMode, MinimumOutdoorTemperatureinHeatRecoveryMode)
    DOUBLE_SETTER(setMinimumOutdoorTemperatureinHeatRecoveryMode, MinimumOutdoorTemperatureinHeatRecoveryMode)
    REQUIRED_DOUBLE_GETTER(maximumOutdoorTemperatureinHeatRecoveryMode, MaximumOutdoorTemperatureinHeatRecoveryMode)
    DOUBLE_SETTER(setMaximumOutdoorTemperatureinHeatRecoveryMode, MaximumOutdoorTemperatureinHeatRecoveryMode)
    REQUIRED_STRING_GETTER(refrigerantTemperatureControlAlgorithmforIndoorUnit, RefrigerantTemperatureControlAlgorithmforIndoorUnit)
    STRING_SETTER(setRefrigerantTemperatureControlAlgorithmforIndoorUnit, RefrigerantTemperatureControlAlgorithmforIndoorUnit)
    REQUIRED_DOUBLE_GETTER(referenceEvaporatingTemperatureforIndoorUnit, ReferenceEvaporatingTemperatureforIndoorUnit)
    DOUBLE_SETTER(setReferenceEvaporatingTemperatureforIndoorUnit, ReferenceEvaporatingTemperatureforIndoorUnit)
    REQUIRED_DOUBLE_GETTER(referenceCondensingTemperatureforIndoorUnit, ReferenceCondensingTemperatureforIndoorUnit)
    DOUBLE_SETTER(setReferenceCondensingTemperatureforIndoorUnit, ReferenceCondensingTemperatureforIndoorUnit)
    REQUIRED_DOUBLE_GETTER(variableEvaporatingTemperatureMinimumforIndoorUnit, VariableEvaporatingTemperatureMinimumforIndoorUnit)
    DOUBLE_SETTER(setVariableEvaporatingTemperatureMinimumforIndoorUnit, VariableEvaporatingTemperatureMinimumforIndoorUnit)
    REQUIRED_DOUBLE_GETTER(variableEvaporatingTemperatureMaximumforIndoorUnit, VariableEvaporatingTemperatureMaximumforIndoorUnit)
    DOUBLE_SETTER(setVariableEvaporatingTemperatureMaximumforIndoorUnit, VariableEvaporatingTemperatureMaximumforIndoorUnit)
    REQUIRED_DOUBLE_GETTER(variableCondensingTemperatureMinimumforIndoorUnit, VariableCondensingTemperatureMinimumforIndoorUnit)
    DOUBLE_SETTER(setVariableCondensingTemperatureMinimumforIndoorUnit, VariableCondensingTemperatureMinimumforIndoorUnit)
    REQUIRED_DOUBLE_GETTER(variableCondensingTemperatureMaximumforIndoorUnit, VariableCondensingTemperatureMaximumforIndoorUnit)
    DOUBLE_SETTER(setVariableCondensingTemperatureMaximumforIndoorUnit, VariableCondensingTemperatureMaximumforIndoorUnit)
    REQUIRED_DOUBLE_GETTER(outdoorUnitEvaporatorReferenceSuperheating, OutdoorUnitEvaporatorReferenceSuperheating)
    DOUBLE_SETTER(setOutdoorUnitEvaporatorReferenceSuperheating, OutdoorUnitEvaporatorReferenceSuperheating)
    REQUIRED_DOUBLE_GETTER(outdoorUnitCondenserReferenceSubcooling, OutdoorUnitCondenserReferenceSubcooling)
    DOUBLE_SETTER(setOutdoorUnitCondenserReferenceSubcooling, OutdoorUnitCondenserReferenceSubcooling)
    REQUIRED_DOUBLE_GETTER(outdoorUnitEvaporatorRatedBypassFactor, OutdoorUnitEvaporatorRatedBypassFactor)
    DOUBLE_SETTER(setOutdoorUnitEvaporatorRatedBypassFactor, OutdoorUnitEvaporatorRatedBypassFactor)
    REQUIRED_DOUBLE_GETTER(outdoorUnitCondenserRatedBypassFactor, OutdoorUnitCondenserRatedBypassFactor)
    DOUBLE_SETTER(setOutdoorUnitCondenserRatedBypassFactor, OutdoorUnitCondenserRatedBypassFactor)
    REQUIRED_DOUBLE_GETTER(differencebetweenOutdoorUnitEvaporatingTemperatureandOutdoorAirTemperatureinHeatRecoveryMode,
                           DifferencebetweenOutdoorUnitEvaporatingTemperatureandOutdoorAirTemperatureinHeatRecoveryMode)
    DOUBLE_SETTER(setDifferencebetweenOutdoorUnitEvaporatingTemperatureandOutdoorAirTemperatureinHeatRecoveryMode,
                  DifferencebetweenOutdoorUnitEvaporatingTemperatureandOutdoorAirTemperatureinHeatRecoveryMode)
    REQUIRED_DOUBLE_GETTER(outdoorUnitHeatExchangerCapacityRatio, OutdoorUnitHeatExchangerCapacityRatio)
    DOUBLE_SETTER(setOutdoorUnitHeatExchangerCapacityRatio, OutdoorUnitHeatExchangerCapacityRatio)
    REQUIRED_DOUBLE_GETTER(outdoorUnitFanPowerPerUnitofRatedEvaporativeCapacity, OutdoorUnitFanPowerPerUnitofRatedEvaporativeCapacity)
    DOUBLE_SETTER(setOutdoorUnitFanPowerPerUnitofRatedEvaporativeCapacity, OutdoorUnitFanPowerPerUnitofRatedEvaporativeCapacity)
    REQUIRED_DOUBLE_GETTER(outdoorUnitFanFlowRatePerUnitofRatedEvaporativeCapacity, OutdoorUnitFanFlowRatePerUnitofRatedEvaporativeCapacity)
    DOUBLE_SETTER(setOutdoorUnitFanFlowRatePerUnitofRatedEvaporativeCapacity, OutdoorUnitFanFlowRatePerUnitofRatedEvaporativeCapacity)
    REQUIRED_DOUBLE_GETTER(diameterofMainPipeforSuctionGas, DiameterofMainPipeforSuctionGas)
    DOUBLE_SETTER(setDiameterofMainPipeforSuctionGas, DiameterofMainPipeforSuctionGas)
    REQUIRED_DOUBLE_GETTER(diameterofMainPipeforDischargeGas, DiameterofMainPipeforDischargeGas)
    DOUBLE_SETTER(setDiameterofMainPipeforDischargeGas, DiameterofMainPipeforDischargeGas)
    REQUIRED_DOUBLE_GETTER(lengthofMainPipeConnectingOutdoorUnittotheFirstBranchJoint, LengthofMainPipeConnectingOutdoorUnittotheFirstBranchJoint)
    DOUBLE_SETTER(setLengthofMainPipeConnectingOutdoorUnittotheFirstBranchJoint, LengthofMainPipeConnectingOutdoorUnittotheFirstBranchJoint)
    REQUIRED_DOUBLE_GETTER(equivalentLengthofMainPipeConnectingOutdoorUnittotheFirstBranchJoint,
                           EquivalentLengthofMainPipeConnectingOutdoorUnittotheFirstBranchJoint)
    DOUBLE_SETTER(setEquivalentLengthofMainPipeConnectingOutdoorUnittotheFirstBranchJoint,
                  EquivalentLengthofMainPipeConnectingOutdoorUnittotheFirstBranchJoint)
    REQUIRED_DOUBLE_GETTER(heightDifferenceBetweenOutdoorUnitandIndoorUnits, HeightDifferenceBetweenOutdoorUnitandIndoorUnits)
    DOUBLE_SETTER(setHeightDifferenceBetweenOutdoorUnitandIndoorUnits, HeightDifferenceBetweenOutdoorUnitandIndoorUnits)
    REQUIRED_DOUBLE_GETTER(mainPipeInsulationThickness, MainPipeInsulationThickness)
    DOUBLE_SETTER(setMainPipeInsulationThickness, MainPipeInsulationThickness)
    REQUIRED_DOUBLE_GETTER(mainPipeInsulationThermalConductivity, MainPipeInsulationThermalConductivity)
    DOUBLE_SETTER(setMainPipeInsulationThermalConductivity, MainPipeInsulationThermalConductivity)
    REQUIRED_DOUBLE_GETTER(crankcaseHeaterPowerperCompressor, CrankcaseHeaterPowerperCompressor)
    DOUBLE_SETTER(setCrankcaseHeaterPowerperCompressor, CrankcaseHeaterPowerperCompressor)
    REQUIRED_INT_GETTER(numberofCompressors, NumberofCompressors)
    INT_SETTER(setNumberofCompressors, NumberofCompressors)
    REQUIRED_DOUBLE_GETTER(ratioofCompressorSizetoTotalCompressorCapacity, RatioofCompressorSizetoTotalCompressorCapacity)
    DOUBLE_SETTER(setRatioofCompressorSizetoTotalCompressorCapacity, RatioofCompressorSizetoTotalCompressorCapacity)
    REQUIRED_DOUBLE_GETTER(maximumOutdoorDryBulbTemperatureforCrankcaseHeater, MaximumOutdoorDryBulbTemperatureforCrankcaseHeater)
    DOUBLE_SETTER(setMaximumOutdoorDryBulbTemperatureforCrankcaseHeater, MaximumOutdoorDryBulbTemperatureforCrankcaseHeater)
    REQUIRED_STRING_GETTER(defrostStrategy, DefrostStrategy)
    STRING_SETTER(setDefrostStrategy, DefrostStrategy)
    REQUIRED_STRING_GETTER(defrostControl, DefrostControl)
    STRING_SETTER(setDefrostControl, DefrostControl)
    boost::optional<Curve>
      AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl::defrostEnergyInputRatioModifierFunctionofTemperatureCurve() const {
      return getObject<ModelObject>().getModelObjectTarget<Curve>(
        openstudio::AirConditioner_VariableRefrigerantFlow_FluidTemperatureControl_HRFields::
          DefrostEnergyInputRatioModifierFunctionofTemperatureCurveName);
    }
    bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl::setDefrostEnergyInputRatioModifierFunctionofTemperatureCurve(
      const Curve& curve) {
      if (curve.model() != model()) {
        LOG_FREE(Warn, "openstudio.epmodel.AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR",
                 "Cannot set the defrost energy input ratio modifier curve because it belongs to a different model.");
        return false;
      }
      const auto field = openstudio::AirConditioner_VariableRefrigerantFlow_FluidTemperatureControl_HRFields::
        DefrostEnergyInputRatioModifierFunctionofTemperatureCurveName;
      if (!model().canBeTarget(curve.handle(), iddObject().objectLists(field))) {
        LOG_FREE(Warn, "openstudio.epmodel.AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR",
                 "Cannot set the defrost energy input ratio modifier curve because curve type '" << curve.iddObject().type().valueName()
                                                                                                 << "' is not accepted by the VRF field.");
        return false;
      }
      return setPointer(field, curve.handle(), false);
    }
    void AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl::resetDefrostEnergyInputRatioModifierFunctionofTemperatureCurve() {
      constexpr auto field = openstudio::AirConditioner_VariableRefrigerantFlow_FluidTemperatureControl_HRFields::
        DefrostEnergyInputRatioModifierFunctionofTemperatureCurveName;
      OS_ASSERT(setPointer(field, Handle(), false));
      OS_ASSERT(openstudio::detail::IdfObject_Impl::setString(field, "", false));
    }
    REQUIRED_DOUBLE_GETTER(defrostTimePeriodFraction, DefrostTimePeriodFraction)
    DOUBLE_SETTER(setDefrostTimePeriodFraction, DefrostTimePeriodFraction)
    OPTIONAL_DOUBLE_GETTER(resistiveDefrostHeaterCapacity, ResistiveDefrostHeaterCapacity)
    bool AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl::isResistiveDefrostHeaterCapacityAutosized() const {
      if (auto value =
            getString(openstudio::AirConditioner_VariableRefrigerantFlow_FluidTemperatureControl_HRFields::ResistiveDefrostHeaterCapacity, true)) {
        return openstudio::istringEqual(*value, "autosize");
      }
      return false;
    }
    DOUBLE_SETTER(setResistiveDefrostHeaterCapacity, ResistiveDefrostHeaterCapacity)
    void AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl::autosizeResistiveDefrostHeaterCapacity() {
      OS_ASSERT(
        setString(openstudio::AirConditioner_VariableRefrigerantFlow_FluidTemperatureControl_HRFields::ResistiveDefrostHeaterCapacity, "autosize"));
    }
    REQUIRED_DOUBLE_GETTER(maximumOutdoorDrybulbTemperatureforDefrostOperation, MaximumOutdoorDrybulbTemperatureforDefrostOperation)
    DOUBLE_SETTER(setMaximumOutdoorDrybulbTemperatureforDefrostOperation, MaximumOutdoorDrybulbTemperatureforDefrostOperation)
    REQUIRED_DOUBLE_GETTER(initialHeatRecoveryCoolingCapacityFraction, InitialHeatRecoveryCoolingCapacityFraction)
    DOUBLE_SETTER(setInitialHeatRecoveryCoolingCapacityFraction, InitialHeatRecoveryCoolingCapacityFraction)
    REQUIRED_DOUBLE_GETTER(heatRecoveryCoolingCapacityTimeConstant, HeatRecoveryCoolingCapacityTimeConstant)
    DOUBLE_SETTER(setHeatRecoveryCoolingCapacityTimeConstant, HeatRecoveryCoolingCapacityTimeConstant)
    REQUIRED_DOUBLE_GETTER(initialHeatRecoveryCoolingEnergyFraction, InitialHeatRecoveryCoolingEnergyFraction)
    DOUBLE_SETTER(setInitialHeatRecoveryCoolingEnergyFraction, InitialHeatRecoveryCoolingEnergyFraction)
    REQUIRED_DOUBLE_GETTER(heatRecoveryCoolingEnergyTimeConstant, HeatRecoveryCoolingEnergyTimeConstant)
    DOUBLE_SETTER(setHeatRecoveryCoolingEnergyTimeConstant, HeatRecoveryCoolingEnergyTimeConstant)
    REQUIRED_DOUBLE_GETTER(initialHeatRecoveryHeatingCapacityFraction, InitialHeatRecoveryHeatingCapacityFraction)
    DOUBLE_SETTER(setInitialHeatRecoveryHeatingCapacityFraction, InitialHeatRecoveryHeatingCapacityFraction)
    REQUIRED_DOUBLE_GETTER(heatRecoveryHeatingCapacityTimeConstant, HeatRecoveryHeatingCapacityTimeConstant)
    DOUBLE_SETTER(setHeatRecoveryHeatingCapacityTimeConstant, HeatRecoveryHeatingCapacityTimeConstant)
    REQUIRED_DOUBLE_GETTER(initialHeatRecoveryHeatingEnergyFraction, InitialHeatRecoveryHeatingEnergyFraction)
    DOUBLE_SETTER(setInitialHeatRecoveryHeatingEnergyFraction, InitialHeatRecoveryHeatingEnergyFraction)
    REQUIRED_DOUBLE_GETTER(heatRecoveryHeatingEnergyTimeConstant, HeatRecoveryHeatingEnergyTimeConstant)
    DOUBLE_SETTER(setHeatRecoveryHeatingEnergyTimeConstant, HeatRecoveryHeatingEnergyTimeConstant)

    // Field-enum spelling drift: use E+ enum token CompressormaximumdeltaPressure while preserving API name.
    REQUIRED_DOUBLE_GETTER(compressorMaximumDeltaPressure, CompressormaximumdeltaPressure)
    DOUBLE_SETTER(setCompressorMaximumDeltaPressure, CompressormaximumdeltaPressure)
    REQUIRED_DOUBLE_GETTER(compressorInverterEfficiency, CompressorInverterEfficiency)
    DOUBLE_SETTER(setCompressorInverterEfficiency, CompressorInverterEfficiency)
    REQUIRED_DOUBLE_GETTER(compressorEvaporativeCapacityCorrectionFactor, CompressorEvaporativeCapacityCorrectionFactor)
    DOUBLE_SETTER(setCompressorEvaporativeCapacityCorrectionFactor, CompressorEvaporativeCapacityCorrectionFactor)

#undef REQUIRED_STRING_GETTER
#undef REQUIRED_DOUBLE_GETTER
#undef REQUIRED_INT_GETTER
#undef OPTIONAL_DOUBLE_GETTER
#undef STRING_SETTER
#undef DOUBLE_SETTER
#undef INT_SETTER

    std::vector<std::string> AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl::refrigerantTypeValues() const {
      return openstudio::epmodel::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::refrigerantTypeValues();
    }

    std::vector<std::string>
      AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl::refrigerantTemperatureControlAlgorithmforIndoorUnitValues() const {
      return openstudio::epmodel::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::
        refrigerantTemperatureControlAlgorithmforIndoorUnitValues();
    }

    std::vector<std::string> AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl::defrostStrategyValues() const {
      return openstudio::epmodel::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::defrostStrategyValues();
    }

    std::vector<std::string> AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR_Impl::defrostControlValues() const {
      return openstudio::epmodel::AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR::defrostControlValues();
    }

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio
