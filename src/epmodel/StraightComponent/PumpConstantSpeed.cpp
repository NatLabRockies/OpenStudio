/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "StraightComponent/PumpConstantSpeed.hpp"
#include "StraightComponent/PumpConstantSpeed_Impl.hpp"

#include "Curve/Curve.hpp"
#include "Curve/Curve_Impl.hpp"
#include "HVACComponent/ThermalZone.hpp"
#include "HVACComponent/ThermalZone_Impl.hpp"
#include "Model.hpp"
#include "Loop/PlantLoop.hpp"
#include "Schedule/Schedule.hpp"
#include "Schedule/Schedule_Impl.hpp"
#include "StraightComponent/Node.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/core/Logger.hpp>
#include <utilities/core/StringHelpers.hpp>
#include <utilities/idd/IddEnums.hxx>
#include <utilities/idd/IddFactory.hxx>
#include <utilities/idd/IddObject.hpp>
#include <utilities/idd/Pump_ConstantSpeed_FieldEnums.hxx>

namespace openstudio {
namespace epmodel {

  PumpConstantSpeed::PumpConstantSpeed(const Model& model) : StraightComponent(PumpConstantSpeed::iddObjectType(), model) {
    autosizeRatedFlowRate();
    autosizeRatedPowerConsumption();
    OS_ASSERT(setRatedPumpHead(179352.0));
    OS_ASSERT(setMotorEfficiency(0.9));
    // NOTE: [model-parity-override] Pump Control Type: Model Intermittent, E+ default Continuous
    OS_ASSERT(setPumpControlType("Intermittent"));
    OS_ASSERT(setFractionofMotorInefficienciestoFluidStream(0.0));
    OS_ASSERT(setDesignPowerSizingMethod("PowerPerFlowPerPressure"));
    OS_ASSERT(setDesignElectricPowerPerUnitFlowRate(348701.1));
    OS_ASSERT(setDesignShaftPowerPerUnitFlowRatePerUnitHead(1.282051282));
    setString(openstudio::Pump_ConstantSpeedFields::PumpFlowRateScheduleName, "");
    setString(openstudio::Pump_ConstantSpeedFields::PumpCurveName, "");
    setString(openstudio::Pump_ConstantSpeedFields::ImpellerDiameter, "");
    setString(openstudio::Pump_ConstantSpeedFields::RotationalSpeed, "");
    setString(openstudio::Pump_ConstantSpeedFields::ZoneName, "");
    setString(openstudio::Pump_ConstantSpeedFields::SkinLossRadiativeFraction, "");
    setEndUseSubcategory("General");
  }

  PumpConstantSpeed::PumpConstantSpeed(std::shared_ptr<detail::PumpConstantSpeed_Impl> impl) : StraightComponent(std::move(impl)) {}

  IddObjectType PumpConstantSpeed::iddObjectType() {
    return IddObjectType::Pump_ConstantSpeed;
  }

  std::vector<std::string> PumpConstantSpeed::pumpControlTypeValues() {
    return getIddKeyNames(IddFactory::instance().getObject(iddObjectType()).get(), openstudio::Pump_ConstantSpeedFields::PumpControlType);
  }

  std::vector<std::string> PumpConstantSpeed::designPowerSizingMethodValues() {
    return getIddKeyNames(IddFactory::instance().getObject(iddObjectType()).get(), openstudio::Pump_ConstantSpeedFields::DesignPowerSizingMethod);
  }

  boost::optional<double> PumpConstantSpeed::ratedFlowRate() const {
    return getImpl<detail::PumpConstantSpeed_Impl>()->ratedFlowRate();
  }

  bool PumpConstantSpeed::isRatedFlowRateAutosized() const {
    return getImpl<detail::PumpConstantSpeed_Impl>()->isRatedFlowRateAutosized();
  }

  bool PumpConstantSpeed::setRatedFlowRate(double ratedFlowRate) {
    return getImpl<detail::PumpConstantSpeed_Impl>()->setRatedFlowRate(ratedFlowRate);
  }

  void PumpConstantSpeed::resetRatedFlowRate() {
    getImpl<detail::PumpConstantSpeed_Impl>()->resetRatedFlowRate();
  }

  void PumpConstantSpeed::autosizeRatedFlowRate() {
    getImpl<detail::PumpConstantSpeed_Impl>()->autosizeRatedFlowRate();
  }

  double PumpConstantSpeed::ratedPumpHead() const {
    return getImpl<detail::PumpConstantSpeed_Impl>()->ratedPumpHead();
  }

  bool PumpConstantSpeed::isRatedPumpHeadDefaulted() const {
    return getImpl<detail::PumpConstantSpeed_Impl>()->isRatedPumpHeadDefaulted();
  }

  bool PumpConstantSpeed::setRatedPumpHead(double ratedPumpHead) {
    return getImpl<detail::PumpConstantSpeed_Impl>()->setRatedPumpHead(ratedPumpHead);
  }

  void PumpConstantSpeed::resetRatedPumpHead() {
    getImpl<detail::PumpConstantSpeed_Impl>()->resetRatedPumpHead();
  }

  boost::optional<double> PumpConstantSpeed::ratedPowerConsumption() const {
    return getImpl<detail::PumpConstantSpeed_Impl>()->ratedPowerConsumption();
  }

  bool PumpConstantSpeed::isRatedPowerConsumptionAutosized() const {
    return getImpl<detail::PumpConstantSpeed_Impl>()->isRatedPowerConsumptionAutosized();
  }

  bool PumpConstantSpeed::setRatedPowerConsumption(double ratedPowerConsumption) {
    return getImpl<detail::PumpConstantSpeed_Impl>()->setRatedPowerConsumption(ratedPowerConsumption);
  }

  void PumpConstantSpeed::resetRatedPowerConsumption() {
    getImpl<detail::PumpConstantSpeed_Impl>()->resetRatedPowerConsumption();
  }

  void PumpConstantSpeed::autosizeRatedPowerConsumption() {
    getImpl<detail::PumpConstantSpeed_Impl>()->autosizeRatedPowerConsumption();
  }

  double PumpConstantSpeed::motorEfficiency() const {
    return getImpl<detail::PumpConstantSpeed_Impl>()->motorEfficiency();
  }

  bool PumpConstantSpeed::isMotorEfficiencyDefaulted() const {
    return getImpl<detail::PumpConstantSpeed_Impl>()->isMotorEfficiencyDefaulted();
  }

  bool PumpConstantSpeed::setMotorEfficiency(double motorEfficiency) {
    return getImpl<detail::PumpConstantSpeed_Impl>()->setMotorEfficiency(motorEfficiency);
  }

  void PumpConstantSpeed::resetMotorEfficiency() {
    getImpl<detail::PumpConstantSpeed_Impl>()->resetMotorEfficiency();
  }

  double PumpConstantSpeed::fractionofMotorInefficienciestoFluidStream() const {
    return getImpl<detail::PumpConstantSpeed_Impl>()->fractionofMotorInefficienciestoFluidStream();
  }

  bool PumpConstantSpeed::isFractionofMotorInefficienciestoFluidStreamDefaulted() const {
    return getImpl<detail::PumpConstantSpeed_Impl>()->isFractionofMotorInefficienciestoFluidStreamDefaulted();
  }

  bool PumpConstantSpeed::setFractionofMotorInefficienciestoFluidStream(double fractionofMotorInefficienciestoFluidStream) {
    return getImpl<detail::PumpConstantSpeed_Impl>()->setFractionofMotorInefficienciestoFluidStream(fractionofMotorInefficienciestoFluidStream);
  }

  void PumpConstantSpeed::resetFractionofMotorInefficienciestoFluidStream() {
    getImpl<detail::PumpConstantSpeed_Impl>()->resetFractionofMotorInefficienciestoFluidStream();
  }

  std::string PumpConstantSpeed::pumpControlType() const {
    return getImpl<detail::PumpConstantSpeed_Impl>()->pumpControlType();
  }

  bool PumpConstantSpeed::isPumpControlTypeDefaulted() const {
    return getImpl<detail::PumpConstantSpeed_Impl>()->isPumpControlTypeDefaulted();
  }

  bool PumpConstantSpeed::setPumpControlType(const std::string& pumpControlType) {
    return getImpl<detail::PumpConstantSpeed_Impl>()->setPumpControlType(pumpControlType);
  }

  void PumpConstantSpeed::resetPumpControlType() {
    getImpl<detail::PumpConstantSpeed_Impl>()->resetPumpControlType();
  }

  boost::optional<Schedule> PumpConstantSpeed::pumpFlowRateSchedule() const {
    return getImpl<detail::PumpConstantSpeed_Impl>()->pumpFlowRateSchedule();
  }

  bool PumpConstantSpeed::setPumpFlowRateSchedule(Schedule& schedule) {
    return getImpl<detail::PumpConstantSpeed_Impl>()->setPumpFlowRateSchedule(schedule);
  }

  void PumpConstantSpeed::resetPumpFlowRateSchedule() {
    getImpl<detail::PumpConstantSpeed_Impl>()->resetPumpFlowRateSchedule();
  }

  boost::optional<Curve> PumpConstantSpeed::pumpCurve() const {
    return getImpl<detail::PumpConstantSpeed_Impl>()->pumpCurve();
  }

  bool PumpConstantSpeed::setPumpCurve(const Curve& curve) {
    return getImpl<detail::PumpConstantSpeed_Impl>()->setPumpCurve(curve);
  }

  void PumpConstantSpeed::resetPumpCurve() {
    getImpl<detail::PumpConstantSpeed_Impl>()->resetPumpCurve();
  }

  boost::optional<double> PumpConstantSpeed::impellerDiameter() const {
    return getImpl<detail::PumpConstantSpeed_Impl>()->impellerDiameter();
  }

  bool PumpConstantSpeed::setImpellerDiameter(double impellerDiameter) {
    return getImpl<detail::PumpConstantSpeed_Impl>()->setImpellerDiameter(impellerDiameter);
  }

  void PumpConstantSpeed::resetImpellerDiameter() {
    getImpl<detail::PumpConstantSpeed_Impl>()->resetImpellerDiameter();
  }

  boost::optional<double> PumpConstantSpeed::rotationalSpeed() const {
    return getImpl<detail::PumpConstantSpeed_Impl>()->rotationalSpeed();
  }

  bool PumpConstantSpeed::setRotationalSpeed(double rotationalSpeed) {
    return getImpl<detail::PumpConstantSpeed_Impl>()->setRotationalSpeed(rotationalSpeed);
  }

  void PumpConstantSpeed::resetRotationalSpeed() {
    getImpl<detail::PumpConstantSpeed_Impl>()->resetRotationalSpeed();
  }

  boost::optional<ThermalZone> PumpConstantSpeed::zone() const {
    return getImpl<detail::PumpConstantSpeed_Impl>()->zone();
  }

  bool PumpConstantSpeed::setZone(const ThermalZone& thermalZone) {
    return getImpl<detail::PumpConstantSpeed_Impl>()->setZone(thermalZone);
  }

  void PumpConstantSpeed::resetZone() {
    getImpl<detail::PumpConstantSpeed_Impl>()->resetZone();
  }

  boost::optional<double> PumpConstantSpeed::skinLossRadiativeFraction() const {
    return getImpl<detail::PumpConstantSpeed_Impl>()->skinLossRadiativeFraction();
  }

  bool PumpConstantSpeed::setSkinLossRadiativeFraction(double skinLossRadiativeFraction) {
    return getImpl<detail::PumpConstantSpeed_Impl>()->setSkinLossRadiativeFraction(skinLossRadiativeFraction);
  }

  void PumpConstantSpeed::resetSkinLossRadiativeFraction() {
    getImpl<detail::PumpConstantSpeed_Impl>()->resetSkinLossRadiativeFraction();
  }

  std::string PumpConstantSpeed::designPowerSizingMethod() const {
    return getImpl<detail::PumpConstantSpeed_Impl>()->designPowerSizingMethod();
  }

  bool PumpConstantSpeed::setDesignPowerSizingMethod(const std::string& designPowerSizingMethod) {
    return getImpl<detail::PumpConstantSpeed_Impl>()->setDesignPowerSizingMethod(designPowerSizingMethod);
  }

  double PumpConstantSpeed::designElectricPowerPerUnitFlowRate() const {
    return getImpl<detail::PumpConstantSpeed_Impl>()->designElectricPowerPerUnitFlowRate();
  }

  bool PumpConstantSpeed::setDesignElectricPowerPerUnitFlowRate(double designElectricPowerPerUnitFlowRate) {
    return getImpl<detail::PumpConstantSpeed_Impl>()->setDesignElectricPowerPerUnitFlowRate(designElectricPowerPerUnitFlowRate);
  }

  double PumpConstantSpeed::designShaftPowerPerUnitFlowRatePerUnitHead() const {
    return getImpl<detail::PumpConstantSpeed_Impl>()->designShaftPowerPerUnitFlowRatePerUnitHead();
  }

  bool PumpConstantSpeed::setDesignShaftPowerPerUnitFlowRatePerUnitHead(double designShaftPowerPerUnitFlowRatePerUnitHead) {
    return getImpl<detail::PumpConstantSpeed_Impl>()->setDesignShaftPowerPerUnitFlowRatePerUnitHead(designShaftPowerPerUnitFlowRatePerUnitHead);
  }

  std::string PumpConstantSpeed::endUseSubcategory() const {
    return getImpl<detail::PumpConstantSpeed_Impl>()->endUseSubcategory();
  }

  bool PumpConstantSpeed::setEndUseSubcategory(const std::string& endUseSubcategory) {
    return getImpl<detail::PumpConstantSpeed_Impl>()->setEndUseSubcategory(endUseSubcategory);
  }

  bool PumpConstantSpeed::addToNode(Node& node) {
    return getImpl<detail::PumpConstantSpeed_Impl>()->addToNode(node);
  }

  boost::optional<double> PumpConstantSpeed::autosizedRatedFlowRate() const {
    return getImpl<detail::PumpConstantSpeed_Impl>()->autosizedRatedFlowRate();
  }

  boost::optional<double> PumpConstantSpeed::autosizedRatedPowerConsumption() const {
    return getImpl<detail::PumpConstantSpeed_Impl>()->autosizedRatedPowerConsumption();
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    const std::vector<std::string>& PumpConstantSpeed_Impl::outputVariableNames() const {
      static const std::vector<std::string> result{
        "Pump Electricity Rate", "Pump Electricity Energy", "Pump Shaft Power", "Pump Fluid Heat Gain Rate", "Pump Fluid Heat Gain Energy",
        "Pump Outlet Temperature", "Pump Mass Flow Rate",
        // The Key is the Pump, not the zone, so it's right to report here
        // EnergyPlus/Pumps.cc::GetPumpInput()
        // TODO: Implement this check and make not static above once ModelObject return type has changed
        // if (! p.zone().empty() ) {
        "Pump Zone Total Heating Rate", "Pump Zone Total Heating Energy", "Pump Zone Convective Heating Rate", "Pump Zone Radiative Heating Rate"
        // }
      };
      return result;
    }

    unsigned PumpConstantSpeed_Impl::inletPort() const {
      return openstudio::Pump_ConstantSpeedFields::InletNodeName;
    }

    unsigned PumpConstantSpeed_Impl::outletPort() const {
      return openstudio::Pump_ConstantSpeedFields::OutletNodeName;
    }

    bool PumpConstantSpeed_Impl::addToNode(Node& node) {
      if (node.plantLoop()) {
        return StraightComponent_Impl::addToNode(node);
      }

      return false;
    }

    boost::optional<double> PumpConstantSpeed_Impl::ratedFlowRate() const {
      return getDouble(openstudio::Pump_ConstantSpeedFields::DesignFlowRate, true);
    }

    bool PumpConstantSpeed_Impl::isRatedFlowRateAutosized() const {
      if (m_isRatedFlowRateAutosized) {
        return true;
      }
      if (const auto value = getString(openstudio::Pump_ConstantSpeedFields::DesignFlowRate, true)) {
        return openstudio::istringEqual(*value, "autosize");
      }
      return false;
    }

    double PumpConstantSpeed_Impl::ratedPumpHead() const {
      const auto value = getDouble(openstudio::Pump_ConstantSpeedFields::DesignPumpHead, true);
      OS_ASSERT(value);
      return *value;
    }

    bool PumpConstantSpeed_Impl::isRatedPumpHeadDefaulted() const {
      return isEmpty(openstudio::Pump_ConstantSpeedFields::DesignPumpHead);
    }

    boost::optional<double> PumpConstantSpeed_Impl::ratedPowerConsumption() const {
      return getDouble(openstudio::Pump_ConstantSpeedFields::DesignPowerConsumption, true);
    }

    bool PumpConstantSpeed_Impl::isRatedPowerConsumptionAutosized() const {
      if (m_isRatedPowerConsumptionAutosized) {
        return true;
      }
      if (const auto value = getString(openstudio::Pump_ConstantSpeedFields::DesignPowerConsumption, true)) {
        return openstudio::istringEqual(*value, "autosize");
      }
      return false;
    }

    double PumpConstantSpeed_Impl::motorEfficiency() const {
      const auto value = getDouble(openstudio::Pump_ConstantSpeedFields::MotorEfficiency, true);
      OS_ASSERT(value);
      return *value;
    }

    bool PumpConstantSpeed_Impl::isMotorEfficiencyDefaulted() const {
      return isEmpty(openstudio::Pump_ConstantSpeedFields::MotorEfficiency);
    }

    double PumpConstantSpeed_Impl::fractionofMotorInefficienciestoFluidStream() const {
      const auto value = getDouble(openstudio::Pump_ConstantSpeedFields::FractionofMotorInefficienciestoFluidStream, true);
      OS_ASSERT(value);
      return *value;
    }

    bool PumpConstantSpeed_Impl::isFractionofMotorInefficienciestoFluidStreamDefaulted() const {
      return isEmpty(openstudio::Pump_ConstantSpeedFields::FractionofMotorInefficienciestoFluidStream);
    }

    std::string PumpConstantSpeed_Impl::pumpControlType() const {
      const auto value = getString(openstudio::Pump_ConstantSpeedFields::PumpControlType, true);
      OS_ASSERT(value);
      return *value;
    }

    bool PumpConstantSpeed_Impl::isPumpControlTypeDefaulted() const {
      return isEmpty(openstudio::Pump_ConstantSpeedFields::PumpControlType);
    }

    boost::optional<double> PumpConstantSpeed_Impl::impellerDiameter() const {
      return getDouble(openstudio::Pump_ConstantSpeedFields::ImpellerDiameter, true);
    }

    boost::optional<double> PumpConstantSpeed_Impl::rotationalSpeed() const {
      return getDouble(openstudio::Pump_ConstantSpeedFields::RotationalSpeed, true);
    }

    boost::optional<double> PumpConstantSpeed_Impl::skinLossRadiativeFraction() const {
      return getDouble(openstudio::Pump_ConstantSpeedFields::SkinLossRadiativeFraction, true);
    }

    std::string PumpConstantSpeed_Impl::designPowerSizingMethod() const {
      const auto value = getString(openstudio::Pump_ConstantSpeedFields::DesignPowerSizingMethod, true);
      OS_ASSERT(value);
      return *value;
    }

    double PumpConstantSpeed_Impl::designElectricPowerPerUnitFlowRate() const {
      const auto value = getDouble(openstudio::Pump_ConstantSpeedFields::DesignElectricPowerperUnitFlowRate, true);
      OS_ASSERT(value);
      return *value;
    }

    double PumpConstantSpeed_Impl::designShaftPowerPerUnitFlowRatePerUnitHead() const {
      const auto value = getDouble(openstudio::Pump_ConstantSpeedFields::DesignShaftPowerperUnitFlowRateperUnitHead, true);
      OS_ASSERT(value);
      return *value;
    }

    std::string PumpConstantSpeed_Impl::endUseSubcategory() const {
      const auto value = getString(openstudio::Pump_ConstantSpeedFields::EndUseSubcategory, true);
      OS_ASSERT(value);
      return *value;
    }

    bool PumpConstantSpeed_Impl::setRatedFlowRate(double ratedFlowRate) {
      const bool result = setDouble(openstudio::Pump_ConstantSpeedFields::DesignFlowRate, ratedFlowRate);
      if (result) {
        m_isRatedFlowRateAutosized = false;
      }
      return result;
    }

    void PumpConstantSpeed_Impl::resetRatedFlowRate() {
      setString(openstudio::Pump_ConstantSpeedFields::DesignFlowRate, "", false);
      m_isRatedFlowRateAutosized = true;
    }

    void PumpConstantSpeed_Impl::autosizeRatedFlowRate() {
      setString(openstudio::Pump_ConstantSpeedFields::DesignFlowRate, "Autosize", false);
      m_isRatedFlowRateAutosized = true;
    }

    bool PumpConstantSpeed_Impl::setRatedPumpHead(double ratedPumpHead) {
      return setDouble(openstudio::Pump_ConstantSpeedFields::DesignPumpHead, ratedPumpHead, false);
    }

    void PumpConstantSpeed_Impl::resetRatedPumpHead() {
      const bool result = setString(openstudio::Pump_ConstantSpeedFields::DesignPumpHead, "");
      OS_ASSERT(result);
    }

    bool PumpConstantSpeed_Impl::setRatedPowerConsumption(double ratedPowerConsumption) {
      const bool result = setDouble(openstudio::Pump_ConstantSpeedFields::DesignPowerConsumption, ratedPowerConsumption);
      if (result) {
        m_isRatedPowerConsumptionAutosized = false;
      }
      return result;
    }

    void PumpConstantSpeed_Impl::resetRatedPowerConsumption() {
      setString(openstudio::Pump_ConstantSpeedFields::DesignPowerConsumption, "", false);
      m_isRatedPowerConsumptionAutosized = true;
    }

    void PumpConstantSpeed_Impl::autosizeRatedPowerConsumption() {
      setString(openstudio::Pump_ConstantSpeedFields::DesignPowerConsumption, "Autosize", false);
      m_isRatedPowerConsumptionAutosized = true;
    }

    bool PumpConstantSpeed_Impl::setMotorEfficiency(double motorEfficiency) {
      return setDouble(openstudio::Pump_ConstantSpeedFields::MotorEfficiency, motorEfficiency, false);
    }

    void PumpConstantSpeed_Impl::resetMotorEfficiency() {
      const bool result = setString(openstudio::Pump_ConstantSpeedFields::MotorEfficiency, "");
      OS_ASSERT(result);
    }

    bool PumpConstantSpeed_Impl::setFractionofMotorInefficienciestoFluidStream(double fractionofMotorInefficienciestoFluidStream) {
      return setDouble(openstudio::Pump_ConstantSpeedFields::FractionofMotorInefficienciestoFluidStream, fractionofMotorInefficienciestoFluidStream,
                       false);
    }

    void PumpConstantSpeed_Impl::resetFractionofMotorInefficienciestoFluidStream() {
      const bool result = setString(openstudio::Pump_ConstantSpeedFields::FractionofMotorInefficienciestoFluidStream, "");
      OS_ASSERT(result);
    }

    bool PumpConstantSpeed_Impl::setPumpControlType(const std::string& pumpControlType) {
      return setString(openstudio::Pump_ConstantSpeedFields::PumpControlType, pumpControlType, false);
    }

    void PumpConstantSpeed_Impl::resetPumpControlType() {
      setString(openstudio::Pump_ConstantSpeedFields::PumpControlType, "", false);
    }

    boost::optional<Schedule> PumpConstantSpeed_Impl::pumpFlowRateSchedule() const {
      return getObject<ModelObject>().getModelObjectTarget<Schedule>(openstudio::Pump_ConstantSpeedFields::PumpFlowRateScheduleName);
    }

    bool PumpConstantSpeed_Impl::setPumpFlowRateSchedule(Schedule& schedule) {
      if (schedule.model() != model()) {
        LOG_FREE(Warn, "openstudio.epmodel.PumpConstantSpeed",
                 "Cannot set the pump flow rate schedule because the schedule belongs to a different model.");
        return false;
      }

      const bool result =
        setSchedule(openstudio::Pump_ConstantSpeedFields::PumpFlowRateScheduleName, "PumpConstantSpeed", "Pump Flow Rate", schedule);
      if (!result) {
        LOG_FREE(Warn, "openstudio.epmodel.PumpConstantSpeed",
                 "Cannot set the pump flow rate schedule because its ScheduleTypeLimits are incompatible.");
      }
      return result;
    }

    void PumpConstantSpeed_Impl::resetPumpFlowRateSchedule() {
      OS_ASSERT(setPointer(openstudio::Pump_ConstantSpeedFields::PumpFlowRateScheduleName, Handle(), false));
    }

    boost::optional<Curve> PumpConstantSpeed_Impl::pumpCurve() const {
      return getObject<ModelObject>().getModelObjectTarget<Curve>(openstudio::Pump_ConstantSpeedFields::PumpCurveName);
    }

    bool PumpConstantSpeed_Impl::setPumpCurve(const Curve& curve) {
      if (curve.model() != model()) {
        LOG_FREE(Warn, "openstudio.epmodel.PumpConstantSpeed", "Cannot set the pump curve because the curve belongs to a different model.");
        return false;
      }

      const auto field = openstudio::Pump_ConstantSpeedFields::PumpCurveName;
      if (!model().canBeTarget(curve.handle(), iddObject().objectLists(field))) {
        LOG_FREE(Warn, "openstudio.epmodel.PumpConstantSpeed",
                 "Cannot set the pump curve because curve type '" << curve.iddObject().type().valueName()
                                                                  << "' is not accepted by the Pump:ConstantSpeed pump curve field.");
        return false;
      }

      const bool result = setPointer(field, curve.handle(), false);
      if (!result) {
        LOG_FREE(Warn, "openstudio.epmodel.PumpConstantSpeed", "Failed to set the pump curve relationship.");
      }
      return result;
    }

    void PumpConstantSpeed_Impl::resetPumpCurve() {
      OS_ASSERT(setPointer(openstudio::Pump_ConstantSpeedFields::PumpCurveName, Handle(), false));
    }

    bool PumpConstantSpeed_Impl::setImpellerDiameter(double impellerDiameter) {
      return setDouble(openstudio::Pump_ConstantSpeedFields::ImpellerDiameter, impellerDiameter);
    }

    void PumpConstantSpeed_Impl::resetImpellerDiameter() {
      const bool result = setString(openstudio::Pump_ConstantSpeedFields::ImpellerDiameter, "");
      OS_ASSERT(result);
    }

    bool PumpConstantSpeed_Impl::setRotationalSpeed(double rotationalSpeed) {
      return setDouble(openstudio::Pump_ConstantSpeedFields::RotationalSpeed, rotationalSpeed);
    }

    void PumpConstantSpeed_Impl::resetRotationalSpeed() {
      const bool result = setString(openstudio::Pump_ConstantSpeedFields::RotationalSpeed, "");
      OS_ASSERT(result);
    }

    boost::optional<ThermalZone> PumpConstantSpeed_Impl::zone() const {
      return getObject<ModelObject>().getModelObjectTarget<ThermalZone>(openstudio::Pump_ConstantSpeedFields::ZoneName);
    }

    bool PumpConstantSpeed_Impl::setZone(const ThermalZone& thermalZone) {
      if (thermalZone.model() != model()) {
        LOG_FREE(Warn, "openstudio.epmodel.PumpConstantSpeed", "Cannot set the zone because the thermal zone belongs to a different model.");
        return false;
      }

      const auto field = openstudio::Pump_ConstantSpeedFields::ZoneName;
      if (!model().canBeTarget(thermalZone.handle(), iddObject().objectLists(field))) {
        LOG_FREE(Warn, "openstudio.epmodel.PumpConstantSpeed",
                 "Cannot set the zone because ThermalZone is not accepted by the Pump:ConstantSpeed zone field.");
        return false;
      }

      if (!setPointer(field, thermalZone.handle(), false)) {
        LOG_FREE(Warn, "openstudio.epmodel.PumpConstantSpeed", "Failed to set the zone relationship.");
        return false;
      }
      return true;
    }

    void PumpConstantSpeed_Impl::resetZone() {
      OS_ASSERT(setPointer(openstudio::Pump_ConstantSpeedFields::ZoneName, Handle(), false));
    }
    bool PumpConstantSpeed_Impl::setSkinLossRadiativeFraction(double skinLossRadiativeFraction) {
      return setDouble(openstudio::Pump_ConstantSpeedFields::SkinLossRadiativeFraction, skinLossRadiativeFraction);
    }

    void PumpConstantSpeed_Impl::resetSkinLossRadiativeFraction() {
      const bool result = setString(openstudio::Pump_ConstantSpeedFields::SkinLossRadiativeFraction, "");
      OS_ASSERT(result);
    }

    bool PumpConstantSpeed_Impl::setDesignPowerSizingMethod(const std::string& designPowerSizingMethod) {
      return setString(openstudio::Pump_ConstantSpeedFields::DesignPowerSizingMethod, designPowerSizingMethod, false);
    }

    bool PumpConstantSpeed_Impl::setDesignElectricPowerPerUnitFlowRate(double designElectricPowerPerUnitFlowRate) {
      return setDouble(openstudio::Pump_ConstantSpeedFields::DesignElectricPowerperUnitFlowRate, designElectricPowerPerUnitFlowRate, false);
    }

    bool PumpConstantSpeed_Impl::setDesignShaftPowerPerUnitFlowRatePerUnitHead(double designShaftPowerPerUnitFlowRatePerUnitHead) {
      return setDouble(openstudio::Pump_ConstantSpeedFields::DesignShaftPowerperUnitFlowRateperUnitHead, designShaftPowerPerUnitFlowRatePerUnitHead,
                       false);
    }

    bool PumpConstantSpeed_Impl::setEndUseSubcategory(const std::string& endUseSubcategory) {
      return setString(openstudio::Pump_ConstantSpeedFields::EndUseSubcategory, endUseSubcategory, false);
    }

    boost::optional<double> PumpConstantSpeed_Impl::autosizedRatedFlowRate() const {
      // epmodel does not currently resolve autosized values from SQL results.
      return boost::none;
    }

    boost::optional<double> PumpConstantSpeed_Impl::autosizedRatedPowerConsumption() const {
      // epmodel does not currently resolve autosized values from SQL results.
      return boost::none;
    }

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio
