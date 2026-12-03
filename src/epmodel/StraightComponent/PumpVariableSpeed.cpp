/***********************************************************************************************************************
 *  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
 *  See also https://openstudio.net/license
 ***********************************************************************************************************************/

#include "StraightComponent/PumpVariableSpeed.hpp"
#include "StraightComponent/PumpVariableSpeed_Impl.hpp"

#include "Curve/Curve.hpp"
#include "Curve/Curve_Impl.hpp"
#include "HVACComponent/ThermalZone.hpp"
#include "HVACComponent/ThermalZone_Impl.hpp"
#include "Loop/PlantLoop.hpp"
#include "Loop/PlantLoop_Impl.hpp"
#include "Node.hpp"
#include "Model.hpp"
#include "Schedule/Schedule.hpp"
#include "Schedule/Schedule_Impl.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/core/Logger.hpp>
#include <utilities/core/StringHelpers.hpp>
#include <utilities/idd/IddEnums.hxx>
#include <utilities/idd/IddFactory.hxx>
#include <utilities/idd/Pump_VariableSpeed_FieldEnums.hxx>

namespace openstudio {
namespace epmodel {

  PumpVariableSpeed::PumpVariableSpeed(const Model& model) : StraightComponent(PumpVariableSpeed::iddObjectType(), model) {
    auto impl = getImpl<detail::PumpVariableSpeed_Impl>();
    OS_ASSERT(impl);
    detail::LoadContext context{const_cast<Model&>(model), SanitizationPolicy::Repair, SanitizationReport{}, {}};  // NOLINT
    impl->canonicalize(context);

    // NOTE: [model-parity-override] Pump Control Type: Model Intermittent, E+ default Continuous
    OS_ASSERT(setPumpControlType("Intermittent"));
    OS_ASSERT(setSkinLossRadiativeFraction(0.5));
    OS_ASSERT(setDesignPowerSizingMethod("PowerPerFlowPerPressure"));
    OS_ASSERT(setDesignElectricPowerPerUnitFlowRate(348701.1));
    OS_ASSERT(setDesignShaftPowerPerUnitFlowRatePerUnitHead(1.282051282));
    OS_ASSERT(setDesignMinimumFlowRateFraction(0.0));
    OS_ASSERT(setEndUseSubcategory("General"));
  }

  PumpVariableSpeed::PumpVariableSpeed(std::shared_ptr<detail::PumpVariableSpeed_Impl> impl) : StraightComponent(std::move(impl)) {}

  IddObjectType PumpVariableSpeed::iddObjectType() {
    return IddObjectType::Pump_VariableSpeed;
  }

  std::vector<std::string> PumpVariableSpeed::pumpControlTypeValues() {
    return getIddKeyNames(IddFactory::instance().getObject(iddObjectType()).get(), openstudio::Pump_VariableSpeedFields::PumpControlType);
  }

  std::vector<std::string> PumpVariableSpeed::designPowerSizingMethodValues() {
    return getIddKeyNames(IddFactory::instance().getObject(iddObjectType()).get(), openstudio::Pump_VariableSpeedFields::DesignPowerSizingMethod);
  }

  std::vector<std::string> PumpVariableSpeed::validPumpControlTypeValues() {
    return pumpControlTypeValues();
  }

  std::vector<std::string> PumpVariableSpeed::vfdControlTypeValues() {
    return getIddKeyNames(IddFactory::instance().getObject(iddObjectType()).get(), openstudio::Pump_VariableSpeedFields::VFDControlType);
  }

  boost::optional<double> PumpVariableSpeed::ratedFlowRate() const {
    return getImpl<detail::PumpVariableSpeed_Impl>()->ratedFlowRate();
  }

  bool PumpVariableSpeed::isRatedFlowRateDefaulted() const {
    return getImpl<detail::PumpVariableSpeed_Impl>()->isRatedFlowRateDefaulted();
  }

  bool PumpVariableSpeed::isRatedFlowRateAutosized() const {
    return getImpl<detail::PumpVariableSpeed_Impl>()->isRatedFlowRateAutosized();
  }

  bool PumpVariableSpeed::setRatedFlowRate(double ratedFlowRate) {
    return getImpl<detail::PumpVariableSpeed_Impl>()->setRatedFlowRate(ratedFlowRate);
  }

  void PumpVariableSpeed::resetRatedFlowRate() {
    getImpl<detail::PumpVariableSpeed_Impl>()->resetRatedFlowRate();
  }

  void PumpVariableSpeed::autosizeRatedFlowRate() {
    getImpl<detail::PumpVariableSpeed_Impl>()->autosizeRatedFlowRate();
  }

  double PumpVariableSpeed::ratedPumpHead() const {
    return getImpl<detail::PumpVariableSpeed_Impl>()->ratedPumpHead();
  }

  bool PumpVariableSpeed::isRatedPumpHeadDefaulted() const {
    return getImpl<detail::PumpVariableSpeed_Impl>()->isRatedPumpHeadDefaulted();
  }

  bool PumpVariableSpeed::setRatedPumpHead(double ratedPumpHead) {
    return getImpl<detail::PumpVariableSpeed_Impl>()->setRatedPumpHead(ratedPumpHead);
  }

  void PumpVariableSpeed::resetRatedPumpHead() {
    getImpl<detail::PumpVariableSpeed_Impl>()->resetRatedPumpHead();
  }

  boost::optional<double> PumpVariableSpeed::ratedPowerConsumption() const {
    return getImpl<detail::PumpVariableSpeed_Impl>()->ratedPowerConsumption();
  }

  bool PumpVariableSpeed::isRatedPowerConsumptionDefaulted() const {
    return getImpl<detail::PumpVariableSpeed_Impl>()->isRatedPowerConsumptionDefaulted();
  }

  bool PumpVariableSpeed::isRatedPowerConsumptionAutosized() const {
    return getImpl<detail::PumpVariableSpeed_Impl>()->isRatedPowerConsumptionAutosized();
  }

  bool PumpVariableSpeed::setRatedPowerConsumption(double ratedPowerConsumption) {
    return getImpl<detail::PumpVariableSpeed_Impl>()->setRatedPowerConsumption(ratedPowerConsumption);
  }

  void PumpVariableSpeed::resetRatedPowerConsumption() {
    getImpl<detail::PumpVariableSpeed_Impl>()->resetRatedPowerConsumption();
  }

  void PumpVariableSpeed::autosizeRatedPowerConsumption() {
    getImpl<detail::PumpVariableSpeed_Impl>()->autosizeRatedPowerConsumption();
  }

  double PumpVariableSpeed::motorEfficiency() const {
    return getImpl<detail::PumpVariableSpeed_Impl>()->motorEfficiency();
  }

  bool PumpVariableSpeed::isMotorEfficiencyDefaulted() const {
    return getImpl<detail::PumpVariableSpeed_Impl>()->isMotorEfficiencyDefaulted();
  }

  bool PumpVariableSpeed::setMotorEfficiency(double motorEfficiency) {
    return getImpl<detail::PumpVariableSpeed_Impl>()->setMotorEfficiency(motorEfficiency);
  }

  void PumpVariableSpeed::resetMotorEfficiency() {
    getImpl<detail::PumpVariableSpeed_Impl>()->resetMotorEfficiency();
  }

  double PumpVariableSpeed::fractionofMotorInefficienciestoFluidStream() const {
    return getImpl<detail::PumpVariableSpeed_Impl>()->fractionofMotorInefficienciestoFluidStream();
  }

  bool PumpVariableSpeed::isFractionofMotorInefficienciestoFluidStreamDefaulted() const {
    return getImpl<detail::PumpVariableSpeed_Impl>()->isFractionofMotorInefficienciestoFluidStreamDefaulted();
  }

  bool PumpVariableSpeed::setFractionofMotorInefficienciestoFluidStream(double fractionofMotorInefficienciestoFluidStream) {
    return getImpl<detail::PumpVariableSpeed_Impl>()->setFractionofMotorInefficienciestoFluidStream(fractionofMotorInefficienciestoFluidStream);
  }

  void PumpVariableSpeed::resetFractionofMotorInefficienciestoFluidStream() {
    getImpl<detail::PumpVariableSpeed_Impl>()->resetFractionofMotorInefficienciestoFluidStream();
  }

  double PumpVariableSpeed::coefficient1ofthePartLoadPerformanceCurve() const {
    return getImpl<detail::PumpVariableSpeed_Impl>()->coefficient1ofthePartLoadPerformanceCurve();
  }

  bool PumpVariableSpeed::isCoefficient1ofthePartLoadPerformanceCurveDefaulted() const {
    return getImpl<detail::PumpVariableSpeed_Impl>()->isCoefficient1ofthePartLoadPerformanceCurveDefaulted();
  }

  bool PumpVariableSpeed::setCoefficient1ofthePartLoadPerformanceCurve(double coefficient1ofthePartLoadPerformanceCurve) {
    return getImpl<detail::PumpVariableSpeed_Impl>()->setCoefficient1ofthePartLoadPerformanceCurve(coefficient1ofthePartLoadPerformanceCurve);
  }

  void PumpVariableSpeed::resetCoefficient1ofthePartLoadPerformanceCurve() {
    getImpl<detail::PumpVariableSpeed_Impl>()->resetCoefficient1ofthePartLoadPerformanceCurve();
  }

  double PumpVariableSpeed::coefficient2ofthePartLoadPerformanceCurve() const {
    return getImpl<detail::PumpVariableSpeed_Impl>()->coefficient2ofthePartLoadPerformanceCurve();
  }

  bool PumpVariableSpeed::isCoefficient2ofthePartLoadPerformanceCurveDefaulted() const {
    return getImpl<detail::PumpVariableSpeed_Impl>()->isCoefficient2ofthePartLoadPerformanceCurveDefaulted();
  }

  bool PumpVariableSpeed::setCoefficient2ofthePartLoadPerformanceCurve(double coefficient2ofthePartLoadPerformanceCurve) {
    return getImpl<detail::PumpVariableSpeed_Impl>()->setCoefficient2ofthePartLoadPerformanceCurve(coefficient2ofthePartLoadPerformanceCurve);
  }

  void PumpVariableSpeed::resetCoefficient2ofthePartLoadPerformanceCurve() {
    getImpl<detail::PumpVariableSpeed_Impl>()->resetCoefficient2ofthePartLoadPerformanceCurve();
  }

  double PumpVariableSpeed::coefficient3ofthePartLoadPerformanceCurve() const {
    return getImpl<detail::PumpVariableSpeed_Impl>()->coefficient3ofthePartLoadPerformanceCurve();
  }

  bool PumpVariableSpeed::isCoefficient3ofthePartLoadPerformanceCurveDefaulted() const {
    return getImpl<detail::PumpVariableSpeed_Impl>()->isCoefficient3ofthePartLoadPerformanceCurveDefaulted();
  }

  bool PumpVariableSpeed::setCoefficient3ofthePartLoadPerformanceCurve(double coefficient3ofthePartLoadPerformanceCurve) {
    return getImpl<detail::PumpVariableSpeed_Impl>()->setCoefficient3ofthePartLoadPerformanceCurve(coefficient3ofthePartLoadPerformanceCurve);
  }

  void PumpVariableSpeed::resetCoefficient3ofthePartLoadPerformanceCurve() {
    getImpl<detail::PumpVariableSpeed_Impl>()->resetCoefficient3ofthePartLoadPerformanceCurve();
  }

  double PumpVariableSpeed::coefficient4ofthePartLoadPerformanceCurve() const {
    return getImpl<detail::PumpVariableSpeed_Impl>()->coefficient4ofthePartLoadPerformanceCurve();
  }

  bool PumpVariableSpeed::isCoefficient4ofthePartLoadPerformanceCurveDefaulted() const {
    return getImpl<detail::PumpVariableSpeed_Impl>()->isCoefficient4ofthePartLoadPerformanceCurveDefaulted();
  }

  bool PumpVariableSpeed::setCoefficient4ofthePartLoadPerformanceCurve(double coefficient4ofthePartLoadPerformanceCurve) {
    return getImpl<detail::PumpVariableSpeed_Impl>()->setCoefficient4ofthePartLoadPerformanceCurve(coefficient4ofthePartLoadPerformanceCurve);
  }

  void PumpVariableSpeed::resetCoefficient4ofthePartLoadPerformanceCurve() {
    getImpl<detail::PumpVariableSpeed_Impl>()->resetCoefficient4ofthePartLoadPerformanceCurve();
  }

  double PumpVariableSpeed::minimumFlowRate() const {
    return getImpl<detail::PumpVariableSpeed_Impl>()->minimumFlowRate();
  }

  bool PumpVariableSpeed::isMinimumFlowRateDefaulted() const {
    return getImpl<detail::PumpVariableSpeed_Impl>()->isMinimumFlowRateDefaulted();
  }

  bool PumpVariableSpeed::setMinimumFlowRate(double minimumFlowRate) {
    return getImpl<detail::PumpVariableSpeed_Impl>()->setMinimumFlowRate(minimumFlowRate);
  }

  void PumpVariableSpeed::resetMinimumFlowRate() {
    getImpl<detail::PumpVariableSpeed_Impl>()->resetMinimumFlowRate();
  }

  std::string PumpVariableSpeed::pumpControlType() const {
    return getImpl<detail::PumpVariableSpeed_Impl>()->pumpControlType();
  }

  bool PumpVariableSpeed::isPumpControlTypeDefaulted() const {
    return getImpl<detail::PumpVariableSpeed_Impl>()->isPumpControlTypeDefaulted();
  }

  bool PumpVariableSpeed::setPumpControlType(const std::string& pumpControlType) {
    return getImpl<detail::PumpVariableSpeed_Impl>()->setPumpControlType(pumpControlType);
  }

  void PumpVariableSpeed::resetPumpControlType() {
    getImpl<detail::PumpVariableSpeed_Impl>()->resetPumpControlType();
  }

  boost::optional<Schedule> PumpVariableSpeed::pumpFlowRateSchedule() const {
    return getImpl<detail::PumpVariableSpeed_Impl>()->pumpFlowRateSchedule();
  }

  bool PumpVariableSpeed::setPumpFlowRateSchedule(Schedule& schedule) {
    return getImpl<detail::PumpVariableSpeed_Impl>()->setPumpFlowRateSchedule(schedule);
  }

  void PumpVariableSpeed::resetPumpFlowRateSchedule() {
    getImpl<detail::PumpVariableSpeed_Impl>()->resetPumpFlowRateSchedule();
  }

  boost::optional<Curve> PumpVariableSpeed::pumpCurve() const {
    return getImpl<detail::PumpVariableSpeed_Impl>()->pumpCurve();
  }

  bool PumpVariableSpeed::setPumpCurve(const Curve& curve) {
    return getImpl<detail::PumpVariableSpeed_Impl>()->setPumpCurve(curve);
  }

  void PumpVariableSpeed::resetPumpCurve() {
    getImpl<detail::PumpVariableSpeed_Impl>()->resetPumpCurve();
  }

  boost::optional<double> PumpVariableSpeed::impellerDiameter() const {
    return getImpl<detail::PumpVariableSpeed_Impl>()->impellerDiameter();
  }

  bool PumpVariableSpeed::setImpellerDiameter(double impellerDiameter) {
    return getImpl<detail::PumpVariableSpeed_Impl>()->setImpellerDiameter(impellerDiameter);
  }

  void PumpVariableSpeed::resetImpellerDiameter() {
    getImpl<detail::PumpVariableSpeed_Impl>()->resetImpellerDiameter();
  }

  boost::optional<std::string> PumpVariableSpeed::vFDControlType() const {
    return getImpl<detail::PumpVariableSpeed_Impl>()->vFDControlType();
  }

  bool PumpVariableSpeed::setVFDControlType(const std::string& vFDControlType) {
    return getImpl<detail::PumpVariableSpeed_Impl>()->setVFDControlType(vFDControlType);
  }

  void PumpVariableSpeed::resetVFDControlType() {
    getImpl<detail::PumpVariableSpeed_Impl>()->resetVFDControlType();
  }

  boost::optional<Schedule> PumpVariableSpeed::pumpRPMSchedule() const {
    return getImpl<detail::PumpVariableSpeed_Impl>()->pumpRPMSchedule();
  }

  bool PumpVariableSpeed::setPumpRPMSchedule(Schedule& schedule) {
    return getImpl<detail::PumpVariableSpeed_Impl>()->setPumpRPMSchedule(schedule);
  }

  void PumpVariableSpeed::resetPumpRPMSchedule() {
    getImpl<detail::PumpVariableSpeed_Impl>()->resetPumpRPMSchedule();
  }

  boost::optional<Schedule> PumpVariableSpeed::minimumRPMSchedule() const {
    return getImpl<detail::PumpVariableSpeed_Impl>()->minimumRPMSchedule();
  }

  bool PumpVariableSpeed::setMinimumRPMSchedule(Schedule& schedule) {
    return getImpl<detail::PumpVariableSpeed_Impl>()->setMinimumRPMSchedule(schedule);
  }

  void PumpVariableSpeed::resetMinimumRPMSchedule() {
    getImpl<detail::PumpVariableSpeed_Impl>()->resetMinimumRPMSchedule();
  }

  boost::optional<Schedule> PumpVariableSpeed::maximumRPMSchedule() const {
    return getImpl<detail::PumpVariableSpeed_Impl>()->maximumRPMSchedule();
  }

  bool PumpVariableSpeed::setMaximumRPMSchedule(Schedule& schedule) {
    return getImpl<detail::PumpVariableSpeed_Impl>()->setMaximumRPMSchedule(schedule);
  }

  void PumpVariableSpeed::resetMaximumRPMSchedule() {
    getImpl<detail::PumpVariableSpeed_Impl>()->resetMaximumRPMSchedule();
  }

  boost::optional<ThermalZone> PumpVariableSpeed::zone() const {
    return getImpl<detail::PumpVariableSpeed_Impl>()->zone();
  }

  bool PumpVariableSpeed::setZone(const ThermalZone& thermalZone) {
    return getImpl<detail::PumpVariableSpeed_Impl>()->setZone(thermalZone);
  }

  void PumpVariableSpeed::resetZone() {
    getImpl<detail::PumpVariableSpeed_Impl>()->resetZone();
  }

  boost::optional<Schedule> PumpVariableSpeed::minimumPressureSchedule() const {
    return getImpl<detail::PumpVariableSpeed_Impl>()->minimumPressureSchedule();
  }

  bool PumpVariableSpeed::setMinimumPressureSchedule(Schedule& schedule) {
    return getImpl<detail::PumpVariableSpeed_Impl>()->setMinimumPressureSchedule(schedule);
  }

  void PumpVariableSpeed::resetMinimumPressureSchedule() {
    getImpl<detail::PumpVariableSpeed_Impl>()->resetMinimumPressureSchedule();
  }

  boost::optional<Schedule> PumpVariableSpeed::maximumPressureSchedule() const {
    return getImpl<detail::PumpVariableSpeed_Impl>()->maximumPressureSchedule();
  }

  bool PumpVariableSpeed::setMaximumPressureSchedule(Schedule& schedule) {
    return getImpl<detail::PumpVariableSpeed_Impl>()->setMaximumPressureSchedule(schedule);
  }

  void PumpVariableSpeed::resetMaximumPressureSchedule() {
    getImpl<detail::PumpVariableSpeed_Impl>()->resetMaximumPressureSchedule();
  }

  std::string PumpVariableSpeed::endUseSubcategory() const {
    return getImpl<detail::PumpVariableSpeed_Impl>()->endUseSubcategory();
  }

  bool PumpVariableSpeed::setEndUseSubcategory(const std::string& endUseSubcategory) {
    return getImpl<detail::PumpVariableSpeed_Impl>()->setEndUseSubcategory(endUseSubcategory);
  }

  double PumpVariableSpeed::skinLossRadiativeFraction() const {
    return getImpl<detail::PumpVariableSpeed_Impl>()->skinLossRadiativeFraction();
  }

  bool PumpVariableSpeed::setSkinLossRadiativeFraction(double skinLossRadiativeFraction) {
    return getImpl<detail::PumpVariableSpeed_Impl>()->setSkinLossRadiativeFraction(skinLossRadiativeFraction);
  }

  std::string PumpVariableSpeed::designPowerSizingMethod() const {
    return getImpl<detail::PumpVariableSpeed_Impl>()->designPowerSizingMethod();
  }

  bool PumpVariableSpeed::setDesignPowerSizingMethod(const std::string& designPowerSizingMethod) {
    return getImpl<detail::PumpVariableSpeed_Impl>()->setDesignPowerSizingMethod(designPowerSizingMethod);
  }

  double PumpVariableSpeed::designElectricPowerPerUnitFlowRate() const {
    return getImpl<detail::PumpVariableSpeed_Impl>()->designElectricPowerPerUnitFlowRate();
  }

  bool PumpVariableSpeed::setDesignElectricPowerPerUnitFlowRate(double designElectricPowerPerUnitFlowRate) {
    return getImpl<detail::PumpVariableSpeed_Impl>()->setDesignElectricPowerPerUnitFlowRate(designElectricPowerPerUnitFlowRate);
  }

  double PumpVariableSpeed::designShaftPowerPerUnitFlowRatePerUnitHead() const {
    return getImpl<detail::PumpVariableSpeed_Impl>()->designShaftPowerPerUnitFlowRatePerUnitHead();
  }

  bool PumpVariableSpeed::setDesignShaftPowerPerUnitFlowRatePerUnitHead(double designShaftPowerPerUnitFlowRatePerUnitHead) {
    return getImpl<detail::PumpVariableSpeed_Impl>()->setDesignShaftPowerPerUnitFlowRatePerUnitHead(designShaftPowerPerUnitFlowRatePerUnitHead);
  }

  double PumpVariableSpeed::designMinimumFlowRateFraction() const {
    return getImpl<detail::PumpVariableSpeed_Impl>()->designMinimumFlowRateFraction();
  }

  bool PumpVariableSpeed::setDesignMinimumFlowRateFraction(double designMinimumFlowRateFraction) {
    return getImpl<detail::PumpVariableSpeed_Impl>()->setDesignMinimumFlowRateFraction(designMinimumFlowRateFraction);
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    const std::vector<std::string>& PumpVariableSpeed_Impl::outputVariableNames() const {
      static const std::vector<std::string> result{
        "Pump Electricity Rate", "Pump Electricity Energy", "Pump Shaft Power", "Pump Fluid Heat Gain Rate", "Pump Fluid Heat Gain Energy",
        "Pump Outlet Temperature", "Pump Mass Flow Rate", "Pump Operating Pumps Count",

        // The Key is the Pump, not the zone, so it's right to report here
        // EnergyPlus/Pumps.cc::GetPumpInput()
        // TODO: Implement this check and make not static above once ModelObject return type has changed
        //if (! p.zone().empty() ) {
        "Pump Zone Total Heating Rate", "Pump Zone Total Heating Energy", "Pump Zone Convective Heating Rate", "Pump Zone Radiative Heating Rate"
        // }
      };
      return result;
    }

    unsigned PumpVariableSpeed_Impl::inletPort() const {
      return openstudio::Pump_VariableSpeedFields::InletNodeName;
    }

    unsigned PumpVariableSpeed_Impl::outletPort() const {
      return openstudio::Pump_VariableSpeedFields::OutletNodeName;
    }

    std::vector<std::string> PumpVariableSpeed_Impl::pumpControlTypeValues() const {
      return PumpVariableSpeed::pumpControlTypeValues();
    }

    std::vector<std::string> PumpVariableSpeed_Impl::designPowerSizingMethodValues() const {
      return PumpVariableSpeed::designPowerSizingMethodValues();
    }

    std::vector<std::string> PumpVariableSpeed_Impl::vfdControlTypeValues() const {
      return PumpVariableSpeed::vfdControlTypeValues();
    }

    boost::optional<double> PumpVariableSpeed_Impl::ratedFlowRate() const {
      return getDouble(openstudio::Pump_VariableSpeedFields::DesignMaximumFlowRate, true);
    }

    bool PumpVariableSpeed_Impl::isRatedFlowRateDefaulted() const {
      return isEmpty(openstudio::Pump_VariableSpeedFields::DesignMaximumFlowRate);
    }

    bool PumpVariableSpeed_Impl::isRatedFlowRateAutosized() const {
      if (const auto value = getString(openstudio::Pump_VariableSpeedFields::DesignMaximumFlowRate, true)) {
        return openstudio::istringEqual(value.get(), "autosize");
      }
      return false;
    }

    bool PumpVariableSpeed_Impl::setRatedFlowRate(double ratedFlowRate) {
      const bool result = setDouble(openstudio::Pump_VariableSpeedFields::DesignMaximumFlowRate, ratedFlowRate);
      OS_ASSERT(result);
      return result;
    }

    void PumpVariableSpeed_Impl::resetRatedFlowRate() {
      const bool result = setString(openstudio::Pump_VariableSpeedFields::DesignMaximumFlowRate, "");
      OS_ASSERT(result);
    }

    void PumpVariableSpeed_Impl::autosizeRatedFlowRate() {
      const bool result = setString(openstudio::Pump_VariableSpeedFields::DesignMaximumFlowRate, "autosize");
      OS_ASSERT(result);
    }

    double PumpVariableSpeed_Impl::ratedPumpHead() const {
      const auto result = getDouble(openstudio::Pump_VariableSpeedFields::DesignPumpHead, true);
      OS_ASSERT(result);
      return result.get();
    }

    bool PumpVariableSpeed_Impl::isRatedPumpHeadDefaulted() const {
      return isEmpty(openstudio::Pump_VariableSpeedFields::DesignPumpHead);
    }

    bool PumpVariableSpeed_Impl::setRatedPumpHead(double ratedPumpHead) {
      const bool result = setDouble(openstudio::Pump_VariableSpeedFields::DesignPumpHead, ratedPumpHead);
      OS_ASSERT(result);
      return result;
    }

    void PumpVariableSpeed_Impl::resetRatedPumpHead() {
      const bool result = setString(openstudio::Pump_VariableSpeedFields::DesignPumpHead, "");
      OS_ASSERT(result);
    }

    boost::optional<double> PumpVariableSpeed_Impl::ratedPowerConsumption() const {
      return getDouble(openstudio::Pump_VariableSpeedFields::DesignPowerConsumption, true);
    }

    bool PumpVariableSpeed_Impl::isRatedPowerConsumptionDefaulted() const {
      return isEmpty(openstudio::Pump_VariableSpeedFields::DesignPowerConsumption);
    }

    bool PumpVariableSpeed_Impl::isRatedPowerConsumptionAutosized() const {
      if (const auto value = getString(openstudio::Pump_VariableSpeedFields::DesignPowerConsumption, true)) {
        return openstudio::istringEqual(value.get(), "autosize");
      }
      return false;
    }

    bool PumpVariableSpeed_Impl::setRatedPowerConsumption(double ratedPowerConsumption) {
      const bool result = setDouble(openstudio::Pump_VariableSpeedFields::DesignPowerConsumption, ratedPowerConsumption);
      OS_ASSERT(result);
      return result;
    }

    void PumpVariableSpeed_Impl::resetRatedPowerConsumption() {
      const bool result = setString(openstudio::Pump_VariableSpeedFields::DesignPowerConsumption, "");
      OS_ASSERT(result);
    }

    void PumpVariableSpeed_Impl::autosizeRatedPowerConsumption() {
      const bool result = setString(openstudio::Pump_VariableSpeedFields::DesignPowerConsumption, "autosize");
      OS_ASSERT(result);
    }

    double PumpVariableSpeed_Impl::motorEfficiency() const {
      const auto result = getDouble(openstudio::Pump_VariableSpeedFields::MotorEfficiency, true);
      OS_ASSERT(result);
      return result.get();
    }

    bool PumpVariableSpeed_Impl::isMotorEfficiencyDefaulted() const {
      return isEmpty(openstudio::Pump_VariableSpeedFields::MotorEfficiency);
    }

    bool PumpVariableSpeed_Impl::setMotorEfficiency(double motorEfficiency) {
      const bool result = setDouble(openstudio::Pump_VariableSpeedFields::MotorEfficiency, motorEfficiency);
      return result;
    }

    void PumpVariableSpeed_Impl::resetMotorEfficiency() {
      const bool result = setString(openstudio::Pump_VariableSpeedFields::MotorEfficiency, "");
      OS_ASSERT(result);
    }

    double PumpVariableSpeed_Impl::fractionofMotorInefficienciestoFluidStream() const {
      const auto result = getDouble(openstudio::Pump_VariableSpeedFields::FractionofMotorInefficienciestoFluidStream, true);
      OS_ASSERT(result);
      return result.get();
    }

    bool PumpVariableSpeed_Impl::isFractionofMotorInefficienciestoFluidStreamDefaulted() const {
      return isEmpty(openstudio::Pump_VariableSpeedFields::FractionofMotorInefficienciestoFluidStream);
    }

    bool PumpVariableSpeed_Impl::setFractionofMotorInefficienciestoFluidStream(double fractionofMotorInefficienciestoFluidStream) {
      const bool result =
        setDouble(openstudio::Pump_VariableSpeedFields::FractionofMotorInefficienciestoFluidStream, fractionofMotorInefficienciestoFluidStream);
      return result;
    }

    void PumpVariableSpeed_Impl::resetFractionofMotorInefficienciestoFluidStream() {
      const bool result = setString(openstudio::Pump_VariableSpeedFields::FractionofMotorInefficienciestoFluidStream, "");
      OS_ASSERT(result);
    }

    double PumpVariableSpeed_Impl::coefficient1ofthePartLoadPerformanceCurve() const {
      const auto result = getDouble(openstudio::Pump_VariableSpeedFields::Coefficient1ofthePartLoadPerformanceCurve, true);
      OS_ASSERT(result);
      return result.get();
    }

    bool PumpVariableSpeed_Impl::isCoefficient1ofthePartLoadPerformanceCurveDefaulted() const {
      return isEmpty(openstudio::Pump_VariableSpeedFields::Coefficient1ofthePartLoadPerformanceCurve);
    }

    bool PumpVariableSpeed_Impl::setCoefficient1ofthePartLoadPerformanceCurve(double coefficient1ofthePartLoadPerformanceCurve) {
      const bool result =
        setDouble(openstudio::Pump_VariableSpeedFields::Coefficient1ofthePartLoadPerformanceCurve, coefficient1ofthePartLoadPerformanceCurve);
      OS_ASSERT(result);
      return result;
    }

    void PumpVariableSpeed_Impl::resetCoefficient1ofthePartLoadPerformanceCurve() {
      const bool result = setString(openstudio::Pump_VariableSpeedFields::Coefficient1ofthePartLoadPerformanceCurve, "");
      OS_ASSERT(result);
    }

    double PumpVariableSpeed_Impl::coefficient2ofthePartLoadPerformanceCurve() const {
      const auto result = getDouble(openstudio::Pump_VariableSpeedFields::Coefficient2ofthePartLoadPerformanceCurve, true);
      OS_ASSERT(result);
      return result.get();
    }

    bool PumpVariableSpeed_Impl::isCoefficient2ofthePartLoadPerformanceCurveDefaulted() const {
      return isEmpty(openstudio::Pump_VariableSpeedFields::Coefficient2ofthePartLoadPerformanceCurve);
    }

    bool PumpVariableSpeed_Impl::setCoefficient2ofthePartLoadPerformanceCurve(double coefficient2ofthePartLoadPerformanceCurve) {
      const bool result =
        setDouble(openstudio::Pump_VariableSpeedFields::Coefficient2ofthePartLoadPerformanceCurve, coefficient2ofthePartLoadPerformanceCurve);
      OS_ASSERT(result);
      return result;
    }

    void PumpVariableSpeed_Impl::resetCoefficient2ofthePartLoadPerformanceCurve() {
      const bool result = setString(openstudio::Pump_VariableSpeedFields::Coefficient2ofthePartLoadPerformanceCurve, "");
      OS_ASSERT(result);
    }

    double PumpVariableSpeed_Impl::coefficient3ofthePartLoadPerformanceCurve() const {
      const auto result = getDouble(openstudio::Pump_VariableSpeedFields::Coefficient3ofthePartLoadPerformanceCurve, true);
      OS_ASSERT(result);
      return result.get();
    }

    bool PumpVariableSpeed_Impl::isCoefficient3ofthePartLoadPerformanceCurveDefaulted() const {
      return isEmpty(openstudio::Pump_VariableSpeedFields::Coefficient3ofthePartLoadPerformanceCurve);
    }

    bool PumpVariableSpeed_Impl::setCoefficient3ofthePartLoadPerformanceCurve(double coefficient3ofthePartLoadPerformanceCurve) {
      const bool result =
        setDouble(openstudio::Pump_VariableSpeedFields::Coefficient3ofthePartLoadPerformanceCurve, coefficient3ofthePartLoadPerformanceCurve);
      OS_ASSERT(result);
      return result;
    }

    void PumpVariableSpeed_Impl::resetCoefficient3ofthePartLoadPerformanceCurve() {
      const bool result = setString(openstudio::Pump_VariableSpeedFields::Coefficient3ofthePartLoadPerformanceCurve, "");
      OS_ASSERT(result);
    }

    double PumpVariableSpeed_Impl::coefficient4ofthePartLoadPerformanceCurve() const {
      const auto result = getDouble(openstudio::Pump_VariableSpeedFields::Coefficient4ofthePartLoadPerformanceCurve, true);
      OS_ASSERT(result);
      return result.get();
    }

    bool PumpVariableSpeed_Impl::isCoefficient4ofthePartLoadPerformanceCurveDefaulted() const {
      return isEmpty(openstudio::Pump_VariableSpeedFields::Coefficient4ofthePartLoadPerformanceCurve);
    }

    bool PumpVariableSpeed_Impl::setCoefficient4ofthePartLoadPerformanceCurve(double coefficient4ofthePartLoadPerformanceCurve) {
      const bool result =
        setDouble(openstudio::Pump_VariableSpeedFields::Coefficient4ofthePartLoadPerformanceCurve, coefficient4ofthePartLoadPerformanceCurve);
      OS_ASSERT(result);
      return result;
    }

    void PumpVariableSpeed_Impl::resetCoefficient4ofthePartLoadPerformanceCurve() {
      const bool result = setString(openstudio::Pump_VariableSpeedFields::Coefficient4ofthePartLoadPerformanceCurve, "");
      OS_ASSERT(result);
    }

    double PumpVariableSpeed_Impl::minimumFlowRate() const {
      const auto result = getDouble(openstudio::Pump_VariableSpeedFields::DesignMinimumFlowRate, true);
      OS_ASSERT(result);
      return result.get();
    }

    bool PumpVariableSpeed_Impl::isMinimumFlowRateDefaulted() const {
      return isEmpty(openstudio::Pump_VariableSpeedFields::DesignMinimumFlowRate);
    }

    bool PumpVariableSpeed_Impl::setMinimumFlowRate(double minimumFlowRate) {
      const bool result = setDouble(openstudio::Pump_VariableSpeedFields::DesignMinimumFlowRate, minimumFlowRate);
      OS_ASSERT(result);
      return result;
    }

    void PumpVariableSpeed_Impl::resetMinimumFlowRate() {
      const bool result = setString(openstudio::Pump_VariableSpeedFields::DesignMinimumFlowRate, "");
      OS_ASSERT(result);
    }

    std::string PumpVariableSpeed_Impl::pumpControlType() const {
      const auto result = getString(openstudio::Pump_VariableSpeedFields::PumpControlType, true);
      OS_ASSERT(result);
      return result.get();
    }

    bool PumpVariableSpeed_Impl::isPumpControlTypeDefaulted() const {
      return isEmpty(openstudio::Pump_VariableSpeedFields::PumpControlType);
    }

    bool PumpVariableSpeed_Impl::setPumpControlType(const std::string& pumpControlType) {
      return setString(openstudio::Pump_VariableSpeedFields::PumpControlType, pumpControlType);
    }

    void PumpVariableSpeed_Impl::resetPumpControlType() {
      const bool result = setString(openstudio::Pump_VariableSpeedFields::PumpControlType, "");
      OS_ASSERT(result);
    }

    boost::optional<Schedule> PumpVariableSpeed_Impl::pumpFlowRateSchedule() const {
      return getObject<ModelObject>().getModelObjectTarget<Schedule>(openstudio::Pump_VariableSpeedFields::PumpFlowRateScheduleName);
    }

    bool PumpVariableSpeed_Impl::setPumpFlowRateSchedule(Schedule& schedule) {
      return setSchedule(openstudio::Pump_VariableSpeedFields::PumpFlowRateScheduleName, "PumpVariableSpeed", "Pump Flow Rate", schedule);
    }

    void PumpVariableSpeed_Impl::resetPumpFlowRateSchedule() {
      OS_ASSERT(setPointer(openstudio::Pump_VariableSpeedFields::PumpFlowRateScheduleName, Handle(), false));
    }

    boost::optional<Curve> PumpVariableSpeed_Impl::pumpCurve() const {
      return getObject<ModelObject>().getModelObjectTarget<Curve>(openstudio::Pump_VariableSpeedFields::PumpCurveName);
    }

    bool PumpVariableSpeed_Impl::setPumpCurve(const Curve& curve) {
      if (curve.model() != model()) {
        return false;
      }

      const auto type = curve.iddObject().type();
      if ((type != IddObjectType::Curve_Linear) && (type != IddObjectType::Curve_Quadratic) && (type != IddObjectType::Curve_Cubic)
          && (type != IddObjectType::Curve_Quartic)) {
        return false;
      }

      return setPointer(openstudio::Pump_VariableSpeedFields::PumpCurveName, curve.handle(), false);
    }

    void PumpVariableSpeed_Impl::resetPumpCurve() {
      OS_ASSERT(setPointer(openstudio::Pump_VariableSpeedFields::PumpCurveName, Handle(), false));
    }

    boost::optional<double> PumpVariableSpeed_Impl::impellerDiameter() const {
      return getDouble(openstudio::Pump_VariableSpeedFields::ImpellerDiameter, true);
    }

    bool PumpVariableSpeed_Impl::setImpellerDiameter(double impellerDiameter) {
      const bool result = setDouble(openstudio::Pump_VariableSpeedFields::ImpellerDiameter, impellerDiameter);
      OS_ASSERT(result);
      return result;
    }

    void PumpVariableSpeed_Impl::resetImpellerDiameter() {
      const bool result = setString(openstudio::Pump_VariableSpeedFields::ImpellerDiameter, "");
      OS_ASSERT(result);
    }

    boost::optional<std::string> PumpVariableSpeed_Impl::vFDControlType() const {
      return getString(openstudio::Pump_VariableSpeedFields::VFDControlType, true);
    }

    bool PumpVariableSpeed_Impl::setVFDControlType(const std::string& vFDControlType) {
      const bool result = setString(openstudio::Pump_VariableSpeedFields::VFDControlType, vFDControlType);
      OS_ASSERT(result);
      return result;
    }

    void PumpVariableSpeed_Impl::resetVFDControlType() {
      const bool result = setString(openstudio::Pump_VariableSpeedFields::VFDControlType, "");
      OS_ASSERT(result);
    }

    boost::optional<Schedule> PumpVariableSpeed_Impl::pumpRPMSchedule() const {
      return getObject<ModelObject>().getModelObjectTarget<Schedule>(openstudio::Pump_VariableSpeedFields::PumpRPMScheduleName);
    }

    bool PumpVariableSpeed_Impl::setPumpRPMSchedule(Schedule& schedule) {
      return setSchedule(openstudio::Pump_VariableSpeedFields::PumpRPMScheduleName, "PumpVariableSpeed", "Pump RPM", schedule);
    }

    void PumpVariableSpeed_Impl::resetPumpRPMSchedule() {
      OS_ASSERT(setPointer(openstudio::Pump_VariableSpeedFields::PumpRPMScheduleName, Handle(), false));
    }

    boost::optional<Schedule> PumpVariableSpeed_Impl::minimumRPMSchedule() const {
      return getObject<ModelObject>().getModelObjectTarget<Schedule>(openstudio::Pump_VariableSpeedFields::MinimumRPMSchedule);
    }

    bool PumpVariableSpeed_Impl::setMinimumRPMSchedule(Schedule& schedule) {
      return setSchedule(openstudio::Pump_VariableSpeedFields::MinimumRPMSchedule, "PumpVariableSpeed", "Minimum RPM", schedule);
    }

    void PumpVariableSpeed_Impl::resetMinimumRPMSchedule() {
      OS_ASSERT(setPointer(openstudio::Pump_VariableSpeedFields::MinimumRPMSchedule, Handle(), false));
    }

    boost::optional<Schedule> PumpVariableSpeed_Impl::maximumRPMSchedule() const {
      return getObject<ModelObject>().getModelObjectTarget<Schedule>(openstudio::Pump_VariableSpeedFields::MaximumRPMSchedule);
    }

    bool PumpVariableSpeed_Impl::setMaximumRPMSchedule(Schedule& schedule) {
      return setSchedule(openstudio::Pump_VariableSpeedFields::MaximumRPMSchedule, "PumpVariableSpeed", "Maximum RPM", schedule);
    }

    void PumpVariableSpeed_Impl::resetMaximumRPMSchedule() {
      OS_ASSERT(setPointer(openstudio::Pump_VariableSpeedFields::MaximumRPMSchedule, Handle(), false));
    }

    boost::optional<ThermalZone> PumpVariableSpeed_Impl::zone() const {
      return getObject<ModelObject>().getModelObjectTarget<ThermalZone>(openstudio::Pump_VariableSpeedFields::ZoneName);
    }

    bool PumpVariableSpeed_Impl::setZone(const ThermalZone& thermalZone) {
      if (thermalZone.model() != model()) {
        LOG_FREE(Warn, "openstudio.epmodel.PumpVariableSpeed", "Cannot set the zone because the thermal zone belongs to a different model.");
        return false;
      }

      const auto field = openstudio::Pump_VariableSpeedFields::ZoneName;
      if (!model().canBeTarget(thermalZone.handle(), iddObject().objectLists(field))) {
        LOG_FREE(Warn, "openstudio.epmodel.PumpVariableSpeed",
                 "Cannot set the zone because ThermalZone is not accepted by the Pump:VariableSpeed zone field.");
        return false;
      }

      if (!setPointer(field, thermalZone.handle(), false)) {
        LOG_FREE(Warn, "openstudio.epmodel.PumpVariableSpeed", "Failed to set the zone relationship.");
        return false;
      }
      return true;
    }

    void PumpVariableSpeed_Impl::resetZone() {
      OS_ASSERT(setPointer(openstudio::Pump_VariableSpeedFields::ZoneName, Handle(), false));
    }
    boost::optional<Schedule> PumpVariableSpeed_Impl::minimumPressureSchedule() const {
      return getObject<ModelObject>().getModelObjectTarget<Schedule>(openstudio::Pump_VariableSpeedFields::MinimumPressureSchedule);
    }

    bool PumpVariableSpeed_Impl::setMinimumPressureSchedule(Schedule& schedule) {
      return setSchedule(openstudio::Pump_VariableSpeedFields::MinimumPressureSchedule, "PumpVariableSpeed", "Minimum Pressure", schedule);
    }

    void PumpVariableSpeed_Impl::resetMinimumPressureSchedule() {
      OS_ASSERT(setPointer(openstudio::Pump_VariableSpeedFields::MinimumPressureSchedule, Handle(), false));
    }

    boost::optional<Schedule> PumpVariableSpeed_Impl::maximumPressureSchedule() const {
      return getObject<ModelObject>().getModelObjectTarget<Schedule>(openstudio::Pump_VariableSpeedFields::MaximumPressureSchedule);
    }

    bool PumpVariableSpeed_Impl::setMaximumPressureSchedule(Schedule& schedule) {
      return setSchedule(openstudio::Pump_VariableSpeedFields::MaximumPressureSchedule, "PumpVariableSpeed", "Maximum Pressure", schedule);
    }

    void PumpVariableSpeed_Impl::resetMaximumPressureSchedule() {
      OS_ASSERT(setPointer(openstudio::Pump_VariableSpeedFields::MaximumPressureSchedule, Handle(), false));
    }

    double PumpVariableSpeed_Impl::skinLossRadiativeFraction() const {
      const auto result = getDouble(openstudio::Pump_VariableSpeedFields::SkinLossRadiativeFraction, true);
      OS_ASSERT(result);
      return result.get();
    }

    bool PumpVariableSpeed_Impl::setSkinLossRadiativeFraction(double skinLossRadiativeFraction) {
      const bool result = setDouble(openstudio::Pump_VariableSpeedFields::SkinLossRadiativeFraction, skinLossRadiativeFraction);
      OS_ASSERT(result);
      return result;
    }

    std::string PumpVariableSpeed_Impl::designPowerSizingMethod() const {
      const auto result = getString(openstudio::Pump_VariableSpeedFields::DesignPowerSizingMethod, true);
      OS_ASSERT(result);
      return result.get();
    }

    bool PumpVariableSpeed_Impl::setDesignPowerSizingMethod(const std::string& designPowerSizingMethod) {
      const bool result = setString(openstudio::Pump_VariableSpeedFields::DesignPowerSizingMethod, designPowerSizingMethod);
      OS_ASSERT(result);
      return result;
    }

    double PumpVariableSpeed_Impl::designElectricPowerPerUnitFlowRate() const {
      const auto result = getDouble(openstudio::Pump_VariableSpeedFields::DesignElectricPowerperUnitFlowRate, true);
      OS_ASSERT(result);
      return result.get();
    }

    bool PumpVariableSpeed_Impl::setDesignElectricPowerPerUnitFlowRate(double designElectricPowerPerUnitFlowRate) {
      const bool result = setDouble(openstudio::Pump_VariableSpeedFields::DesignElectricPowerperUnitFlowRate, designElectricPowerPerUnitFlowRate);
      OS_ASSERT(result);
      return result;
    }

    double PumpVariableSpeed_Impl::designShaftPowerPerUnitFlowRatePerUnitHead() const {
      const auto result = getDouble(openstudio::Pump_VariableSpeedFields::DesignShaftPowerperUnitFlowRateperUnitHead, true);
      OS_ASSERT(result);
      return result.get();
    }

    bool PumpVariableSpeed_Impl::setDesignShaftPowerPerUnitFlowRatePerUnitHead(double designShaftPowerPerUnitFlowRatePerUnitHead) {
      const bool result =
        setDouble(openstudio::Pump_VariableSpeedFields::DesignShaftPowerperUnitFlowRateperUnitHead, designShaftPowerPerUnitFlowRatePerUnitHead);
      OS_ASSERT(result);
      return result;
    }

    double PumpVariableSpeed_Impl::designMinimumFlowRateFraction() const {
      const auto result = getDouble(openstudio::Pump_VariableSpeedFields::DesignMinimumFlowRateFraction, true);
      OS_ASSERT(result);
      return result.get();
    }

    bool PumpVariableSpeed_Impl::setDesignMinimumFlowRateFraction(double designMinimumFlowRateFraction) {
      const bool result = setDouble(openstudio::Pump_VariableSpeedFields::DesignMinimumFlowRateFraction, designMinimumFlowRateFraction);
      OS_ASSERT(result);
      return result;
    }

    std::string PumpVariableSpeed_Impl::endUseSubcategory() const {
      const auto result = getString(openstudio::Pump_VariableSpeedFields::EndUseSubcategory, true);
      OS_ASSERT(result);
      return result.get();
    }

    bool PumpVariableSpeed_Impl::setEndUseSubcategory(const std::string& endUseSubcategory) {
      const bool result = setString(openstudio::Pump_VariableSpeedFields::EndUseSubcategory, endUseSubcategory);
      OS_ASSERT(result);
      return result;
    }

    bool PumpVariableSpeed_Impl::addToNode(Node& node) {
      for (const auto& plant : model().getConcreteModelObjects<openstudio::epmodel::PlantLoop>()) {
        if (plant.component(node.handle())) {
          return StraightComponent_Impl::addToNode(node);
        }
      }

      return false;
    }

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio
