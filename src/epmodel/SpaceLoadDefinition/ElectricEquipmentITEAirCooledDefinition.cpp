/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "ElectricEquipmentITEAirCooledDefinition.hpp"
#include "ElectricEquipmentITEAirCooledDefinition_Impl.hpp"
#include "Curve/Curve.hpp"
#include "Curve/Curve_Impl.hpp"
#include "Curve/CurveBiquadratic.hpp"
#include "Curve/CurveQuadratic.hpp"
#include "Schedule/Schedule.hpp"
#include "Schedule/Schedule_Impl.hpp"

#include "Model.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/core/Compare.hpp>
#include <utilities/math/FloatCompare.hpp>
#include <utilities/idd/ElectricEquipment_ITE_AirCooled_Definition_FieldEnums.hxx>
#include <utilities/idd/IddEnums.hxx>
#include <utilities/idd/IddFactory.hxx>
#include <utilities/idd/IddObject.hpp>

namespace openstudio {
namespace epmodel {

  ElectricEquipmentITEAirCooledDefinition::ElectricEquipmentITEAirCooledDefinition(const Model& model)
    : SpaceLoadDefinition(ElectricEquipmentITEAirCooledDefinition::iddObjectType(), model) {
    // Same curves as the OpenStudio Model. Reference: Comparative Study of High Ambient Inlet Temperature Effects on the
    // Performance of Air vs. Liquid Cooled IT Equipment.
    CurveBiquadratic cpuCurve(model);
    cpuCurve.setName("Data Center Servers Power fLoadTemp");
    OS_ASSERT(cpuCurve.setCoefficient1Constant(-0.035289));
    OS_ASSERT(cpuCurve.setCoefficient2x(1.0));
    OS_ASSERT(cpuCurve.setCoefficient3xPOW2(0.0));
    OS_ASSERT(cpuCurve.setCoefficient4y(0.0015684));
    OS_ASSERT(cpuCurve.setCoefficient5yPOW2(0.0));
    OS_ASSERT(cpuCurve.setCoefficient6xTIMESY(0.0));
    OS_ASSERT(cpuCurve.setMinimumValueofx(0.0));
    OS_ASSERT(cpuCurve.setMaximumValueofx(1.5));
    OS_ASSERT(cpuCurve.setMinimumValueofy(-10.0));
    OS_ASSERT(cpuCurve.setMaximumValueofy(99.0));
    OS_ASSERT(setCPUPowerInputFunctionofLoadingandAirTemperatureCurve(cpuCurve));

    CurveBiquadratic airFlowCurve(model);
    airFlowCurve.setName("Data Center Servers Airflow fLoadTemp");
    OS_ASSERT(airFlowCurve.setCoefficient1Constant(-1.025));
    OS_ASSERT(airFlowCurve.setCoefficient2x(0.9));
    OS_ASSERT(airFlowCurve.setCoefficient3xPOW2(0.0));
    OS_ASSERT(airFlowCurve.setCoefficient4y(0.05));
    OS_ASSERT(airFlowCurve.setCoefficient5yPOW2(0.0));
    OS_ASSERT(airFlowCurve.setCoefficient6xTIMESY(0.0));
    OS_ASSERT(airFlowCurve.setMinimumValueofx(0.0));
    OS_ASSERT(airFlowCurve.setMaximumValueofx(1.5));
    OS_ASSERT(airFlowCurve.setMinimumValueofy(-10.0));
    OS_ASSERT(airFlowCurve.setMaximumValueofy(99.0));
    OS_ASSERT(setAirFlowFunctionofLoadingandAirTemperatureCurve(airFlowCurve));

    CurveQuadratic fanCurve(model);
    fanCurve.setName("ECM FanPower fFlow");
    OS_ASSERT(fanCurve.setCoefficient1Constant(0.0));
    OS_ASSERT(fanCurve.setCoefficient2x(1.0));
    OS_ASSERT(fanCurve.setCoefficient3xPOW2(0.0));
    OS_ASSERT(fanCurve.setMinimumValueofx(0.0));
    OS_ASSERT(fanCurve.setMaximumValueofx(99.0));
    OS_ASSERT(setFanPowerInputFunctionofFlowCurve(fanCurve));

    OS_ASSERT(setDesignLevel(0.0));
    // EnergyPlus requires this field and has no default. 0.0001 m3/s-W is the value used by the openstudio-standards data center
    // prototypes and the EnergyPlus data center example files.
    OS_ASSERT(setDesignFanAirFlowRateperPowerInput(0.0001));
  }

  ElectricEquipmentITEAirCooledDefinition::ElectricEquipmentITEAirCooledDefinition(const Model& model,
                                                                                   const Curve& cPUPowerInputFunctionofLoadingandAirTemperatureCurve,
                                                                                   const Curve& airFlowFunctionofLoadingandAirTemperatureCurve,
                                                                                   const Curve& fanPowerInputFunctionofFlowCurve)
    : SpaceLoadDefinition(ElectricEquipmentITEAirCooledDefinition::iddObjectType(), model) {
    bool ok = setCPUPowerInputFunctionofLoadingandAirTemperatureCurve(cPUPowerInputFunctionofLoadingandAirTemperatureCurve);
    ok = setAirFlowFunctionofLoadingandAirTemperatureCurve(airFlowFunctionofLoadingandAirTemperatureCurve) && ok;
    ok = setFanPowerInputFunctionofFlowCurve(fanPowerInputFunctionofFlowCurve) && ok;
    if (!ok) {
      remove();
      LOG_FREE_AND_THROW("openstudio.epmodel.ElectricEquipmentITEAirCooledDefinition",
                         "Unable to create ElectricEquipmentITEAirCooledDefinition: the curves must be in the same model and of a compatible type.");
    }
    OS_ASSERT(setDesignLevel(0.0));
    // EnergyPlus requires this field and has no default. 0.0001 m3/s-W is the value used by the openstudio-standards data center
    // prototypes and the EnergyPlus data center example files.
    OS_ASSERT(setDesignFanAirFlowRateperPowerInput(0.0001));
  }

  ElectricEquipmentITEAirCooledDefinition::ElectricEquipmentITEAirCooledDefinition(
    std::shared_ptr<detail::ElectricEquipmentITEAirCooledDefinition_Impl> impl)
    : SpaceLoadDefinition(std::move(impl)) {}

  IddObjectType ElectricEquipmentITEAirCooledDefinition::iddObjectType() {
    return IddObjectType::ElectricEquipment_ITE_AirCooled_Definition;
  }

  std::vector<std::string> ElectricEquipmentITEAirCooledDefinition::validAirFlowCalculationMethodValues() {
    return getIddKeyNames(IddFactory::instance().getObject(iddObjectType()).get(),
                          openstudio::ElectricEquipment_ITE_AirCooled_DefinitionFields::AirFlowCalculationMethod);
  }

  std::vector<std::string> ElectricEquipmentITEAirCooledDefinition::validDesignPowerInputCalculationMethodValues() {
    return getIddKeyNames(IddFactory::instance().getObject(iddObjectType()).get(),
                          openstudio::ElectricEquipment_ITE_AirCooled_DefinitionFields::DesignPowerInputCalculationMethod);
  }

  std::vector<std::string> ElectricEquipmentITEAirCooledDefinition::validEnvironmentalClassValues() {
    return getIddKeyNames(IddFactory::instance().getObject(iddObjectType()).get(),
                          openstudio::ElectricEquipment_ITE_AirCooled_DefinitionFields::EnvironmentalClass);
  }

  std::vector<std::string> ElectricEquipmentITEAirCooledDefinition::validAirInletConnectionTypeValues() {
    return getIddKeyNames(IddFactory::instance().getObject(iddObjectType()).get(),
                          openstudio::ElectricEquipment_ITE_AirCooled_DefinitionFields::AirInletConnectionType);
  }

  std::string ElectricEquipmentITEAirCooledDefinition::airFlowCalculationMethod() const {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->airFlowCalculationMethod();
  }

  bool ElectricEquipmentITEAirCooledDefinition::setAirFlowCalculationMethod(const std::string& airFlowCalculationMethod) {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->setAirFlowCalculationMethod(airFlowCalculationMethod);
  }

  std::string ElectricEquipmentITEAirCooledDefinition::designPowerInputCalculationMethod() const {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->designPowerInputCalculationMethod();
  }

  bool ElectricEquipmentITEAirCooledDefinition::setDesignPowerInputCalculationMethod(const std::string& designPowerInputCalculationMethod,
                                                                                     double floorArea) {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->setDesignPowerInputCalculationMethod(designPowerInputCalculationMethod,
                                                                                                                 floorArea);
  }

  boost::optional<double> ElectricEquipmentITEAirCooledDefinition::designLevel() const {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->designLevel();
  }

  bool ElectricEquipmentITEAirCooledDefinition::setDesignLevel(double designLevel) {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->setDesignLevel(designLevel);
  }

  boost::optional<double> ElectricEquipmentITEAirCooledDefinition::wattsperSpaceFloorArea() const {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->wattsperSpaceFloorArea();
  }

  bool ElectricEquipmentITEAirCooledDefinition::setWattsperSpaceFloorArea(double wattsperSpaceFloorArea) {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->setWattsperSpaceFloorArea(wattsperSpaceFloorArea);
  }

  Curve ElectricEquipmentITEAirCooledDefinition::cPUPowerInputFunctionofLoadingandAirTemperatureCurve() const {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->cPUPowerInputFunctionofLoadingandAirTemperatureCurve();
  }

  bool ElectricEquipmentITEAirCooledDefinition::setCPUPowerInputFunctionofLoadingandAirTemperatureCurve(const Curve& curve) {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->setCPUPowerInputFunctionofLoadingandAirTemperatureCurve(curve);
  }

  double ElectricEquipmentITEAirCooledDefinition::designFanPowerInputFraction() const {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->designFanPowerInputFraction();
  }

  bool ElectricEquipmentITEAirCooledDefinition::isDesignFanPowerInputFractionDefaulted() const {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->isDesignFanPowerInputFractionDefaulted();
  }

  bool ElectricEquipmentITEAirCooledDefinition::setDesignFanPowerInputFraction(double designFanPowerInputFraction) {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->setDesignFanPowerInputFraction(designFanPowerInputFraction);
  }

  void ElectricEquipmentITEAirCooledDefinition::resetDesignFanPowerInputFraction() {
    getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->resetDesignFanPowerInputFraction();
  }

  boost::optional<double> ElectricEquipmentITEAirCooledDefinition::designFanAirFlowRateperPowerInput() const {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->designFanAirFlowRateperPowerInput();
  }

  bool ElectricEquipmentITEAirCooledDefinition::setDesignFanAirFlowRateperPowerInput(double designFanAirFlowRateperPowerInput) {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->setDesignFanAirFlowRateperPowerInput(designFanAirFlowRateperPowerInput);
  }

  Curve ElectricEquipmentITEAirCooledDefinition::airFlowFunctionofLoadingandAirTemperatureCurve() const {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->airFlowFunctionofLoadingandAirTemperatureCurve();
  }

  bool ElectricEquipmentITEAirCooledDefinition::setAirFlowFunctionofLoadingandAirTemperatureCurve(const Curve& curve) {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->setAirFlowFunctionofLoadingandAirTemperatureCurve(curve);
  }

  Curve ElectricEquipmentITEAirCooledDefinition::fanPowerInputFunctionofFlowCurve() const {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->fanPowerInputFunctionofFlowCurve();
  }

  bool ElectricEquipmentITEAirCooledDefinition::setFanPowerInputFunctionofFlowCurve(const Curve& curve) {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->setFanPowerInputFunctionofFlowCurve(curve);
  }

  double ElectricEquipmentITEAirCooledDefinition::designEnteringAirTemperature() const {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->designEnteringAirTemperature();
  }

  bool ElectricEquipmentITEAirCooledDefinition::isDesignEnteringAirTemperatureDefaulted() const {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->isDesignEnteringAirTemperatureDefaulted();
  }

  bool ElectricEquipmentITEAirCooledDefinition::setDesignEnteringAirTemperature(double designEnteringAirTemperature) {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->setDesignEnteringAirTemperature(designEnteringAirTemperature);
  }

  void ElectricEquipmentITEAirCooledDefinition::resetDesignEnteringAirTemperature() {
    getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->resetDesignEnteringAirTemperature();
  }

  std::string ElectricEquipmentITEAirCooledDefinition::environmentalClass() const {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->environmentalClass();
  }

  bool ElectricEquipmentITEAirCooledDefinition::setEnvironmentalClass(const std::string& environmentalClass) {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->setEnvironmentalClass(environmentalClass);
  }

  std::string ElectricEquipmentITEAirCooledDefinition::airInletConnectionType() const {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->airInletConnectionType();
  }

  bool ElectricEquipmentITEAirCooledDefinition::setAirInletConnectionType(const std::string& airInletConnectionType) {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->setAirInletConnectionType(airInletConnectionType);
  }

  double ElectricEquipmentITEAirCooledDefinition::designRecirculationFraction() const {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->designRecirculationFraction();
  }

  bool ElectricEquipmentITEAirCooledDefinition::isDesignRecirculationFractionDefaulted() const {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->isDesignRecirculationFractionDefaulted();
  }

  bool ElectricEquipmentITEAirCooledDefinition::setDesignRecirculationFraction(double designRecirculationFraction) {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->setDesignRecirculationFraction(designRecirculationFraction);
  }

  void ElectricEquipmentITEAirCooledDefinition::resetDesignRecirculationFraction() {
    getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->resetDesignRecirculationFraction();
  }

  boost::optional<Curve> ElectricEquipmentITEAirCooledDefinition::recirculationFunctionofLoadingandSupplyTemperatureCurve() const {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->recirculationFunctionofLoadingandSupplyTemperatureCurve();
  }

  bool ElectricEquipmentITEAirCooledDefinition::setRecirculationFunctionofLoadingandSupplyTemperatureCurve(const Curve& curve) {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->setRecirculationFunctionofLoadingandSupplyTemperatureCurve(curve);
  }

  void ElectricEquipmentITEAirCooledDefinition::resetRecirculationFunctionofLoadingandSupplyTemperatureCurve() {
    getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->resetRecirculationFunctionofLoadingandSupplyTemperatureCurve();
  }

  double ElectricEquipmentITEAirCooledDefinition::designElectricPowerSupplyEfficiency() const {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->designElectricPowerSupplyEfficiency();
  }

  bool ElectricEquipmentITEAirCooledDefinition::isDesignElectricPowerSupplyEfficiencyDefaulted() const {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->isDesignElectricPowerSupplyEfficiencyDefaulted();
  }

  bool ElectricEquipmentITEAirCooledDefinition::setDesignElectricPowerSupplyEfficiency(double designElectricPowerSupplyEfficiency) {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->setDesignElectricPowerSupplyEfficiency(
      designElectricPowerSupplyEfficiency);
  }

  void ElectricEquipmentITEAirCooledDefinition::resetDesignElectricPowerSupplyEfficiency() {
    getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->resetDesignElectricPowerSupplyEfficiency();
  }

  boost::optional<Curve> ElectricEquipmentITEAirCooledDefinition::electricPowerSupplyEfficiencyFunctionofPartLoadRatioCurve() const {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->electricPowerSupplyEfficiencyFunctionofPartLoadRatioCurve();
  }

  bool ElectricEquipmentITEAirCooledDefinition::setElectricPowerSupplyEfficiencyFunctionofPartLoadRatioCurve(const Curve& curve) {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->setElectricPowerSupplyEfficiencyFunctionofPartLoadRatioCurve(curve);
  }

  void ElectricEquipmentITEAirCooledDefinition::resetElectricPowerSupplyEfficiencyFunctionofPartLoadRatioCurve() {
    getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->resetElectricPowerSupplyEfficiencyFunctionofPartLoadRatioCurve();
  }

  double ElectricEquipmentITEAirCooledDefinition::fractionofElectricPowerSupplyLossestoZone() const {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->fractionofElectricPowerSupplyLossestoZone();
  }

  bool ElectricEquipmentITEAirCooledDefinition::isFractionofElectricPowerSupplyLossestoZoneDefaulted() const {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->isFractionofElectricPowerSupplyLossestoZoneDefaulted();
  }

  bool ElectricEquipmentITEAirCooledDefinition::setFractionofElectricPowerSupplyLossestoZone(double fractionofElectricPowerSupplyLossestoZone) {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->setFractionofElectricPowerSupplyLossestoZone(
      fractionofElectricPowerSupplyLossestoZone);
  }

  void ElectricEquipmentITEAirCooledDefinition::resetFractionofElectricPowerSupplyLossestoZone() {
    getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->resetFractionofElectricPowerSupplyLossestoZone();
  }

  boost::optional<double> ElectricEquipmentITEAirCooledDefinition::supplyTemperatureDifference() const {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->supplyTemperatureDifference();
  }

  bool ElectricEquipmentITEAirCooledDefinition::isSupplyTemperatureDifferenceDefaulted() const {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->isSupplyTemperatureDifferenceDefaulted();
  }

  bool ElectricEquipmentITEAirCooledDefinition::setSupplyTemperatureDifference(double supplyTemperatureDifference) {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->setSupplyTemperatureDifference(supplyTemperatureDifference);
  }

  void ElectricEquipmentITEAirCooledDefinition::resetSupplyTemperatureDifference() {
    getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->resetSupplyTemperatureDifference();
  }

  boost::optional<Schedule> ElectricEquipmentITEAirCooledDefinition::supplyTemperatureDifferenceSchedule() const {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->supplyTemperatureDifferenceSchedule();
  }

  bool ElectricEquipmentITEAirCooledDefinition::setSupplyTemperatureDifferenceSchedule(Schedule& schedule) {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->setSupplyTemperatureDifferenceSchedule(schedule);
  }

  void ElectricEquipmentITEAirCooledDefinition::resetSupplyTemperatureDifferenceSchedule() {
    getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->resetSupplyTemperatureDifferenceSchedule();
  }

  boost::optional<double> ElectricEquipmentITEAirCooledDefinition::returnTemperatureDifference() const {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->returnTemperatureDifference();
  }

  bool ElectricEquipmentITEAirCooledDefinition::isReturnTemperatureDifferenceDefaulted() const {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->isReturnTemperatureDifferenceDefaulted();
  }

  bool ElectricEquipmentITEAirCooledDefinition::setReturnTemperatureDifference(double returnTemperatureDifference) {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->setReturnTemperatureDifference(returnTemperatureDifference);
  }

  void ElectricEquipmentITEAirCooledDefinition::resetReturnTemperatureDifference() {
    getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->resetReturnTemperatureDifference();
  }

  boost::optional<Schedule> ElectricEquipmentITEAirCooledDefinition::returnTemperatureDifferenceSchedule() const {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->returnTemperatureDifferenceSchedule();
  }

  bool ElectricEquipmentITEAirCooledDefinition::setReturnTemperatureDifferenceSchedule(Schedule& schedule) {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->setReturnTemperatureDifferenceSchedule(schedule);
  }

  void ElectricEquipmentITEAirCooledDefinition::resetReturnTemperatureDifferenceSchedule() {
    getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->resetReturnTemperatureDifferenceSchedule();
  }

  double ElectricEquipmentITEAirCooledDefinition::getDesignLevel(double floorArea) const {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->getDesignLevel(floorArea);
  }

  double ElectricEquipmentITEAirCooledDefinition::getPowerPerFloorArea(double floorArea) const {
    return getImpl<detail::ElectricEquipmentITEAirCooledDefinition_Impl>()->getPowerPerFloorArea(floorArea);
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    using ITEDefinitionFields = openstudio::ElectricEquipment_ITE_AirCooled_DefinitionFields;

    std::string ElectricEquipmentITEAirCooledDefinition_Impl::airFlowCalculationMethod() const {
      auto value = getString(ITEDefinitionFields::AirFlowCalculationMethod, true);
      OS_ASSERT(value);
      return *value;
    }

    bool ElectricEquipmentITEAirCooledDefinition_Impl::setAirFlowCalculationMethod(const std::string& airFlowCalculationMethod) {
      if (!setString(ITEDefinitionFields::AirFlowCalculationMethod, airFlowCalculationMethod)) {
        return false;
      }
      if (istringEqual("FlowControlWithApproachTemperatures", airFlowCalculationMethod)) {
        // EnergyPlus needs either the value or the schedule; use the OpenStudio Model defaults.
        if (!supplyTemperatureDifference() && !supplyTemperatureDifferenceSchedule()) {
          OS_ASSERT(setSupplyTemperatureDifference(5.0));
        }
        if (!returnTemperatureDifference() && !returnTemperatureDifferenceSchedule()) {
          OS_ASSERT(setReturnTemperatureDifference(2.0));
        }
      }
      return true;
    }

    std::string ElectricEquipmentITEAirCooledDefinition_Impl::designPowerInputCalculationMethod() const {
      auto value = getString(ITEDefinitionFields::DesignPowerInputCalculationMethod, true);
      OS_ASSERT(value);
      return *value;
    }

    bool ElectricEquipmentITEAirCooledDefinition_Impl::setDesignPowerInputCalculationMethod(const std::string& designPowerInputCalculationMethod,
                                                                                            double floorArea) {
      // Watts/Unit is the OpenStudio Model name of EquipmentLevel.
      if (istringEqual("EquipmentLevel", designPowerInputCalculationMethod) || istringEqual("Watts/Unit", designPowerInputCalculationMethod)) {
        return setDesignLevel(getDesignLevel(floorArea));
      }
      if (istringEqual("Watts/Area", designPowerInputCalculationMethod)) {
        return setWattsperSpaceFloorArea(getPowerPerFloorArea(floorArea));
      }
      return false;
    }

    boost::optional<double> ElectricEquipmentITEAirCooledDefinition_Impl::designLevel() const {
      if (istringEqual("EquipmentLevel", designPowerInputCalculationMethod())) {
        return getDouble(ITEDefinitionFields::WattsperUnit, true);
      }
      return boost::none;
    }

    bool ElectricEquipmentITEAirCooledDefinition_Impl::setDesignLevel(double designLevel) {
      // The IDD rejects invalid values; write the value first so nothing else changes on failure.
      if (!setDouble(ITEDefinitionFields::WattsperUnit, designLevel)) {
        return false;
      }
      OS_ASSERT(setString(ITEDefinitionFields::DesignPowerInputCalculationMethod, "EquipmentLevel"));
      OS_ASSERT(setString(ITEDefinitionFields::WattsperFloorArea, ""));
      return true;
    }

    boost::optional<double> ElectricEquipmentITEAirCooledDefinition_Impl::wattsperSpaceFloorArea() const {
      if (istringEqual("Watts/Area", designPowerInputCalculationMethod())) {
        return getDouble(ITEDefinitionFields::WattsperFloorArea, true);
      }
      return boost::none;
    }

    bool ElectricEquipmentITEAirCooledDefinition_Impl::setWattsperSpaceFloorArea(double wattsperSpaceFloorArea) {
      // The IDD rejects invalid values; write the value first so nothing else changes on failure.
      if (!setDouble(ITEDefinitionFields::WattsperFloorArea, wattsperSpaceFloorArea)) {
        return false;
      }
      OS_ASSERT(setString(ITEDefinitionFields::DesignPowerInputCalculationMethod, "Watts/Area"));
      OS_ASSERT(setString(ITEDefinitionFields::WattsperUnit, ""));
      return true;
    }

    boost::optional<Curve> ElectricEquipmentITEAirCooledDefinition_Impl::optionalCurve(unsigned fieldIndex) const {
      return getObject<ModelObject>().getModelObjectTarget<Curve>(fieldIndex);
    }

    Curve ElectricEquipmentITEAirCooledDefinition_Impl::cPUPowerInputFunctionofLoadingandAirTemperatureCurve() const {
      auto value = optionalCurve(ITEDefinitionFields::CPUPowerInputFunctionofLoadingandAirTemperatureCurveName);
      if (!value) {
        LOG_AND_THROW(briefDescription() << " does not have a CPU Power Input Function of Loading and Air Temperature Curve attached.");
      }
      return *value;
    }

    bool ElectricEquipmentITEAirCooledDefinition_Impl::setCPUPowerInputFunctionofLoadingandAirTemperatureCurve(const Curve& curve) {
      if (curve.model() != model()) {
        return false;
      }
      return setPointer(ITEDefinitionFields::CPUPowerInputFunctionofLoadingandAirTemperatureCurveName, curve.handle());
    }

    double ElectricEquipmentITEAirCooledDefinition_Impl::designFanPowerInputFraction() const {
      auto value = getDouble(ITEDefinitionFields::DesignFanPowerInputFraction, true);
      OS_ASSERT(value);
      return *value;
    }

    bool ElectricEquipmentITEAirCooledDefinition_Impl::isDesignFanPowerInputFractionDefaulted() const {
      return isEmpty(ITEDefinitionFields::DesignFanPowerInputFraction);
    }

    bool ElectricEquipmentITEAirCooledDefinition_Impl::setDesignFanPowerInputFraction(double designFanPowerInputFraction) {
      return setDouble(ITEDefinitionFields::DesignFanPowerInputFraction, designFanPowerInputFraction);
    }

    void ElectricEquipmentITEAirCooledDefinition_Impl::resetDesignFanPowerInputFraction() {
      OS_ASSERT(setString(ITEDefinitionFields::DesignFanPowerInputFraction, ""));
    }

    boost::optional<double> ElectricEquipmentITEAirCooledDefinition_Impl::designFanAirFlowRateperPowerInput() const {
      return getDouble(ITEDefinitionFields::DesignFanAirFlowRateperPowerInput, true);
    }

    bool ElectricEquipmentITEAirCooledDefinition_Impl::setDesignFanAirFlowRateperPowerInput(double designFanAirFlowRateperPowerInput) {
      return setDouble(ITEDefinitionFields::DesignFanAirFlowRateperPowerInput, designFanAirFlowRateperPowerInput);
    }

    Curve ElectricEquipmentITEAirCooledDefinition_Impl::airFlowFunctionofLoadingandAirTemperatureCurve() const {
      auto value = optionalCurve(ITEDefinitionFields::AirFlowFunctionofLoadingandAirTemperatureCurveName);
      if (!value) {
        LOG_AND_THROW(briefDescription() << " does not have an Air Flow Function of Loading and Air Temperature Curve attached.");
      }
      return *value;
    }

    bool ElectricEquipmentITEAirCooledDefinition_Impl::setAirFlowFunctionofLoadingandAirTemperatureCurve(const Curve& curve) {
      if (curve.model() != model()) {
        return false;
      }
      return setPointer(ITEDefinitionFields::AirFlowFunctionofLoadingandAirTemperatureCurveName, curve.handle());
    }

    Curve ElectricEquipmentITEAirCooledDefinition_Impl::fanPowerInputFunctionofFlowCurve() const {
      auto value = optionalCurve(ITEDefinitionFields::FanPowerInputFunctionofFlowCurveName);
      if (!value) {
        LOG_AND_THROW(briefDescription() << " does not have a Fan Power Input Function of Flow Curve attached.");
      }
      return *value;
    }

    bool ElectricEquipmentITEAirCooledDefinition_Impl::setFanPowerInputFunctionofFlowCurve(const Curve& curve) {
      if (curve.model() != model()) {
        return false;
      }
      return setPointer(ITEDefinitionFields::FanPowerInputFunctionofFlowCurveName, curve.handle());
    }

    double ElectricEquipmentITEAirCooledDefinition_Impl::designEnteringAirTemperature() const {
      auto value = getDouble(ITEDefinitionFields::DesignEnteringAirTemperature, true);
      OS_ASSERT(value);
      return *value;
    }

    bool ElectricEquipmentITEAirCooledDefinition_Impl::isDesignEnteringAirTemperatureDefaulted() const {
      return isEmpty(ITEDefinitionFields::DesignEnteringAirTemperature);
    }

    bool ElectricEquipmentITEAirCooledDefinition_Impl::setDesignEnteringAirTemperature(double designEnteringAirTemperature) {
      return setDouble(ITEDefinitionFields::DesignEnteringAirTemperature, designEnteringAirTemperature);
    }

    void ElectricEquipmentITEAirCooledDefinition_Impl::resetDesignEnteringAirTemperature() {
      OS_ASSERT(setString(ITEDefinitionFields::DesignEnteringAirTemperature, ""));
    }

    std::string ElectricEquipmentITEAirCooledDefinition_Impl::environmentalClass() const {
      auto value = getString(ITEDefinitionFields::EnvironmentalClass, true);
      OS_ASSERT(value);
      return *value;
    }

    bool ElectricEquipmentITEAirCooledDefinition_Impl::setEnvironmentalClass(const std::string& environmentalClass) {
      return setString(ITEDefinitionFields::EnvironmentalClass, environmentalClass);
    }

    std::string ElectricEquipmentITEAirCooledDefinition_Impl::airInletConnectionType() const {
      auto value = getString(ITEDefinitionFields::AirInletConnectionType, true);
      OS_ASSERT(value);
      return *value;
    }

    bool ElectricEquipmentITEAirCooledDefinition_Impl::setAirInletConnectionType(const std::string& airInletConnectionType) {
      return setString(ITEDefinitionFields::AirInletConnectionType, airInletConnectionType);
    }

    double ElectricEquipmentITEAirCooledDefinition_Impl::designRecirculationFraction() const {
      auto value = getDouble(ITEDefinitionFields::DesignRecirculationFraction, true);
      OS_ASSERT(value);
      return *value;
    }

    bool ElectricEquipmentITEAirCooledDefinition_Impl::isDesignRecirculationFractionDefaulted() const {
      return isEmpty(ITEDefinitionFields::DesignRecirculationFraction);
    }

    bool ElectricEquipmentITEAirCooledDefinition_Impl::setDesignRecirculationFraction(double designRecirculationFraction) {
      return setDouble(ITEDefinitionFields::DesignRecirculationFraction, designRecirculationFraction);
    }

    void ElectricEquipmentITEAirCooledDefinition_Impl::resetDesignRecirculationFraction() {
      OS_ASSERT(setString(ITEDefinitionFields::DesignRecirculationFraction, ""));
    }

    boost::optional<Curve> ElectricEquipmentITEAirCooledDefinition_Impl::recirculationFunctionofLoadingandSupplyTemperatureCurve() const {
      return optionalCurve(ITEDefinitionFields::RecirculationFunctionofLoadingandSupplyTemperatureCurveName);
    }

    bool ElectricEquipmentITEAirCooledDefinition_Impl::setRecirculationFunctionofLoadingandSupplyTemperatureCurve(const Curve& curve) {
      if (curve.model() != model()) {
        return false;
      }
      return setPointer(ITEDefinitionFields::RecirculationFunctionofLoadingandSupplyTemperatureCurveName, curve.handle());
    }

    void ElectricEquipmentITEAirCooledDefinition_Impl::resetRecirculationFunctionofLoadingandSupplyTemperatureCurve() {
      OS_ASSERT(setString(ITEDefinitionFields::RecirculationFunctionofLoadingandSupplyTemperatureCurveName, ""));
    }

    double ElectricEquipmentITEAirCooledDefinition_Impl::designElectricPowerSupplyEfficiency() const {
      auto value = getDouble(ITEDefinitionFields::DesignElectricPowerSupplyEfficiency, true);
      OS_ASSERT(value);
      return *value;
    }

    bool ElectricEquipmentITEAirCooledDefinition_Impl::isDesignElectricPowerSupplyEfficiencyDefaulted() const {
      return isEmpty(ITEDefinitionFields::DesignElectricPowerSupplyEfficiency);
    }

    bool ElectricEquipmentITEAirCooledDefinition_Impl::setDesignElectricPowerSupplyEfficiency(double designElectricPowerSupplyEfficiency) {
      return setDouble(ITEDefinitionFields::DesignElectricPowerSupplyEfficiency, designElectricPowerSupplyEfficiency);
    }

    void ElectricEquipmentITEAirCooledDefinition_Impl::resetDesignElectricPowerSupplyEfficiency() {
      OS_ASSERT(setString(ITEDefinitionFields::DesignElectricPowerSupplyEfficiency, ""));
    }

    boost::optional<Curve> ElectricEquipmentITEAirCooledDefinition_Impl::electricPowerSupplyEfficiencyFunctionofPartLoadRatioCurve() const {
      return optionalCurve(ITEDefinitionFields::ElectricPowerSupplyEfficiencyFunctionofPartLoadRatioCurveName);
    }

    bool ElectricEquipmentITEAirCooledDefinition_Impl::setElectricPowerSupplyEfficiencyFunctionofPartLoadRatioCurve(const Curve& curve) {
      if (curve.model() != model()) {
        return false;
      }
      return setPointer(ITEDefinitionFields::ElectricPowerSupplyEfficiencyFunctionofPartLoadRatioCurveName, curve.handle());
    }

    void ElectricEquipmentITEAirCooledDefinition_Impl::resetElectricPowerSupplyEfficiencyFunctionofPartLoadRatioCurve() {
      OS_ASSERT(setString(ITEDefinitionFields::ElectricPowerSupplyEfficiencyFunctionofPartLoadRatioCurveName, ""));
    }

    double ElectricEquipmentITEAirCooledDefinition_Impl::fractionofElectricPowerSupplyLossestoZone() const {
      auto value = getDouble(ITEDefinitionFields::FractionofElectricPowerSupplyLossestoZone, true);
      OS_ASSERT(value);
      return *value;
    }

    bool ElectricEquipmentITEAirCooledDefinition_Impl::isFractionofElectricPowerSupplyLossestoZoneDefaulted() const {
      return isEmpty(ITEDefinitionFields::FractionofElectricPowerSupplyLossestoZone);
    }

    bool
      ElectricEquipmentITEAirCooledDefinition_Impl::setFractionofElectricPowerSupplyLossestoZone(double fractionofElectricPowerSupplyLossestoZone) {
      return setDouble(ITEDefinitionFields::FractionofElectricPowerSupplyLossestoZone, fractionofElectricPowerSupplyLossestoZone);
    }

    void ElectricEquipmentITEAirCooledDefinition_Impl::resetFractionofElectricPowerSupplyLossestoZone() {
      OS_ASSERT(setString(ITEDefinitionFields::FractionofElectricPowerSupplyLossestoZone, ""));
    }

    boost::optional<double> ElectricEquipmentITEAirCooledDefinition_Impl::supplyTemperatureDifference() const {
      return getDouble(ITEDefinitionFields::SupplyTemperatureDifference, true);
    }

    bool ElectricEquipmentITEAirCooledDefinition_Impl::isSupplyTemperatureDifferenceDefaulted() const {
      return isEmpty(ITEDefinitionFields::SupplyTemperatureDifference);
    }

    bool ElectricEquipmentITEAirCooledDefinition_Impl::setSupplyTemperatureDifference(double supplyTemperatureDifference) {
      return setDouble(ITEDefinitionFields::SupplyTemperatureDifference, supplyTemperatureDifference);
    }

    void ElectricEquipmentITEAirCooledDefinition_Impl::resetSupplyTemperatureDifference() {
      OS_ASSERT(setString(ITEDefinitionFields::SupplyTemperatureDifference, ""));
    }

    boost::optional<Schedule> ElectricEquipmentITEAirCooledDefinition_Impl::supplyTemperatureDifferenceSchedule() const {
      return getObject<ModelObject>().getModelObjectTarget<Schedule>(ITEDefinitionFields::SupplyTemperatureDifferenceSchedule);
    }

    bool ElectricEquipmentITEAirCooledDefinition_Impl::setSupplyTemperatureDifferenceSchedule(Schedule& schedule) {
      return ModelObject_Impl::setSchedule(ITEDefinitionFields::SupplyTemperatureDifferenceSchedule, "ElectricEquipmentITEAirCooledDefinition",
                                           "Supply Temperature Difference Schedule", schedule);
    }

    void ElectricEquipmentITEAirCooledDefinition_Impl::resetSupplyTemperatureDifferenceSchedule() {
      OS_ASSERT(setString(ITEDefinitionFields::SupplyTemperatureDifferenceSchedule, ""));
    }

    boost::optional<double> ElectricEquipmentITEAirCooledDefinition_Impl::returnTemperatureDifference() const {
      return getDouble(ITEDefinitionFields::ReturnTemperatureDifference, true);
    }

    bool ElectricEquipmentITEAirCooledDefinition_Impl::isReturnTemperatureDifferenceDefaulted() const {
      return isEmpty(ITEDefinitionFields::ReturnTemperatureDifference);
    }

    bool ElectricEquipmentITEAirCooledDefinition_Impl::setReturnTemperatureDifference(double returnTemperatureDifference) {
      return setDouble(ITEDefinitionFields::ReturnTemperatureDifference, returnTemperatureDifference);
    }

    void ElectricEquipmentITEAirCooledDefinition_Impl::resetReturnTemperatureDifference() {
      OS_ASSERT(setString(ITEDefinitionFields::ReturnTemperatureDifference, ""));
    }

    boost::optional<Schedule> ElectricEquipmentITEAirCooledDefinition_Impl::returnTemperatureDifferenceSchedule() const {
      return getObject<ModelObject>().getModelObjectTarget<Schedule>(ITEDefinitionFields::ReturnTemperatureDifferenceSchedule);
    }

    bool ElectricEquipmentITEAirCooledDefinition_Impl::setReturnTemperatureDifferenceSchedule(Schedule& schedule) {
      return ModelObject_Impl::setSchedule(ITEDefinitionFields::ReturnTemperatureDifferenceSchedule, "ElectricEquipmentITEAirCooledDefinition",
                                           "Return Temperature Difference Schedule", schedule);
    }

    void ElectricEquipmentITEAirCooledDefinition_Impl::resetReturnTemperatureDifferenceSchedule() {
      OS_ASSERT(setString(ITEDefinitionFields::ReturnTemperatureDifferenceSchedule, ""));
    }

    // Canonical form guarantees that the value for the selected method is present, see doCanonicalize.
    double ElectricEquipmentITEAirCooledDefinition_Impl::getDesignLevel(double floorArea) const {
      const auto method = designPowerInputCalculationMethod();
      if (istringEqual("EquipmentLevel", method)) {
        return designLevel().get();
      }
      if (istringEqual("Watts/Area", method)) {
        return wattsperSpaceFloorArea().get() * floorArea;
      }
      OS_ASSERT(false);
      return 0.0;
    }

    double ElectricEquipmentITEAirCooledDefinition_Impl::getPowerPerFloorArea(double floorArea) const {
      const auto method = designPowerInputCalculationMethod();
      if (istringEqual("EquipmentLevel", method)) {
        if (equal(floorArea, 0.0)) {
          LOG_AND_THROW("Calculation would require division by zero.");
        }
        return designLevel().get() / floorArea;
      }
      if (istringEqual("Watts/Area", method)) {
        return wattsperSpaceFloorArea().get();
      }
      OS_ASSERT(false);
      return 0.0;
    }

    void ElectricEquipmentITEAirCooledDefinition_Impl::doCanonicalize(LoadContext& context) {
      const std::string description = "ElectricEquipment:ITE:AirCooled:Definition '" + nameString() + "'";

      // getDesignLevel() and friends rely on the value for the selected method being present.
      const auto method = designPowerInputCalculationMethod();
      const unsigned activeField = istringEqual("Watts/Area", method) ? ITEDefinitionFields::WattsperFloorArea : ITEDefinitionFields::WattsperUnit;
      if (!getDouble(activeField)) {
        if (!context.repairEnabled()) {
          addLoadWarning(context, description + " has no value for its '" + method + "' design power input calculation method.");
        } else {
          OS_ASSERT(setDouble(activeField, 0.0));
          addLoadWarning(context, "Set the blank '" + method + "' value of " + description + " to zero.");
        }
      }

      // The required curves have no sensible default for an existing object: report them, don't invent them.
      if (!optionalCurve(ITEDefinitionFields::CPUPowerInputFunctionofLoadingandAirTemperatureCurveName)) {
        addLoadWarning(context, description + " has no CPU Power Input Function of Loading and Air Temperature Curve.");
      }
      if (!optionalCurve(ITEDefinitionFields::AirFlowFunctionofLoadingandAirTemperatureCurveName)) {
        addLoadWarning(context, description + " has no Air Flow Function of Loading and Air Temperature Curve.");
      }
      if (!optionalCurve(ITEDefinitionFields::FanPowerInputFunctionofFlowCurveName)) {
        addLoadWarning(context, description + " has no Fan Power Input Function of Flow Curve.");
      }
      if (!designFanAirFlowRateperPowerInput()) {
        addLoadWarning(context, description + " has no Design Fan Air Flow Rate per Power Input.");
      }
    }

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio
