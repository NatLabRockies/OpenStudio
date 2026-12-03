/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "StraightComponent/EvaporativeCoolerDirectResearchSpecial.hpp"
#include "StraightComponent/EvaporativeCoolerDirectResearchSpecial_Impl.hpp"

#include "Curve/Curve.hpp"
#include "Curve/Curve_Impl.hpp"
#include "HVACComponent/AirLoopHVACOutdoorAirSystem.hpp"
#include "Loop/AirLoopHVAC.hpp"
#include "Model.hpp"
#include "Schedule/Schedule.hpp"
#include "Schedule/Schedule_Impl.hpp"
#include "StraightComponent/Node.hpp"

#include <algorithm>
#include <utilities/core/Assert.hpp>
#include <utilities/core/Exception.hpp>
#include <utilities/core/Logger.hpp>
#include <utilities/core/StringHelpers.hpp>
#include <utilities/idd/EvaporativeCooler_Direct_ResearchSpecial_FieldEnums.hxx>
#include <utilities/idd/IddEnums.hxx>

namespace openstudio {
namespace epmodel {

  EvaporativeCoolerDirectResearchSpecial::EvaporativeCoolerDirectResearchSpecial(const Model& model)
    : StraightComponent(EvaporativeCoolerDirectResearchSpecial::iddObjectType(), model) {
    auto alwaysOn = model.alwaysOnDiscreteSchedule();
    bool ok = setAvailabilitySchedule(alwaysOn);
    OS_ASSERT(ok);
    ok = setCoolerDesignEffectiveness(1.0);
    OS_ASSERT(ok);
    ok = setRecirculatingWaterPumpPowerConsumption(0.0);
    OS_ASSERT(ok);
    ok = getImpl<detail::EvaporativeCoolerDirectResearchSpecial_Impl>()->setString(
      openstudio::EvaporativeCooler_Direct_ResearchSpecialFields::PrimaryAirDesignFlowRate, "");
    OS_ASSERT(ok);
    ok = setDriftLossFraction(0.0);
    OS_ASSERT(ok);
    ok = setBlowdownConcentrationRatio(2.0);
    OS_ASSERT(ok);
    // NOTE: [model-parity-override] Water Pump Power Sizing Factor: Model 0.1, E+ default 90.0
    ok = setWaterPumpPowerSizingFactor(0.1);
    OS_ASSERT(ok);
    ok = setEvaporativeOperationMinimumDrybulbTemperature(16.0);
    OS_ASSERT(ok);
    ok = setEvaporativeOperationMaximumLimitWetbulbTemperature(24.0);
    OS_ASSERT(ok);
    ok = setEvaporativeOperationMaximumLimitDrybulbTemperature(28.0);
    OS_ASSERT(ok);
  }

  EvaporativeCoolerDirectResearchSpecial::EvaporativeCoolerDirectResearchSpecial(const Model& model, Schedule& schedule)
    : StraightComponent(EvaporativeCoolerDirectResearchSpecial::iddObjectType(), model) {
    OS_ASSERT(getImpl<detail::EvaporativeCoolerDirectResearchSpecial_Impl>());
    if (!setAvailabilitySchedule(schedule)) {
      remove();
      throw openstudio::Exception("Unable to set " + briefDescription() + "'s availability schedule to " + schedule.briefDescription() + ".");
    }

    bool ok = setCoolerDesignEffectiveness(1.0);
    OS_ASSERT(ok);
    ok = setRecirculatingWaterPumpPowerConsumption(0.0);
    OS_ASSERT(ok);
    ok = getImpl<detail::EvaporativeCoolerDirectResearchSpecial_Impl>()->setString(
      openstudio::EvaporativeCooler_Direct_ResearchSpecialFields::PrimaryAirDesignFlowRate, "");
    OS_ASSERT(ok);
    ok = setDriftLossFraction(0.0);
    OS_ASSERT(ok);
    ok = setBlowdownConcentrationRatio(2.0);
    OS_ASSERT(ok);
    // NOTE: [model-parity-override] Water Pump Power Sizing Factor: Model 0.1, E+ default 90.0
    ok = setWaterPumpPowerSizingFactor(0.1);
    OS_ASSERT(ok);
    ok = setEvaporativeOperationMinimumDrybulbTemperature(16.0);
    OS_ASSERT(ok);
    ok = setEvaporativeOperationMaximumLimitWetbulbTemperature(24.0);
    OS_ASSERT(ok);
    ok = setEvaporativeOperationMaximumLimitDrybulbTemperature(28.0);
    OS_ASSERT(ok);
  }

  EvaporativeCoolerDirectResearchSpecial::EvaporativeCoolerDirectResearchSpecial(
    std::shared_ptr<detail::EvaporativeCoolerDirectResearchSpecial_Impl> impl)
    : StraightComponent(std::move(impl)) {}

  IddObjectType EvaporativeCoolerDirectResearchSpecial::iddObjectType() {
    return IddObjectType::EvaporativeCooler_Direct_ResearchSpecial;
  }

  Schedule EvaporativeCoolerDirectResearchSpecial::availabilitySchedule() const {
    return getImpl<detail::EvaporativeCoolerDirectResearchSpecial_Impl>()->availabilitySchedule();
  }

  Schedule EvaporativeCoolerDirectResearchSpecial::availableSchedule() const {
    return getImpl<detail::EvaporativeCoolerDirectResearchSpecial_Impl>()->availabilitySchedule();
  }

  bool EvaporativeCoolerDirectResearchSpecial::setAvailabilitySchedule(Schedule& schedule) {
    return getImpl<detail::EvaporativeCoolerDirectResearchSpecial_Impl>()->setAvailabilitySchedule(schedule);
  }

  bool EvaporativeCoolerDirectResearchSpecial::setAvailableSchedule(Schedule& schedule) {
    return getImpl<detail::EvaporativeCoolerDirectResearchSpecial_Impl>()->setAvailabilitySchedule(schedule);
  }

  double EvaporativeCoolerDirectResearchSpecial::coolerDesignEffectiveness() const {
    return getImpl<detail::EvaporativeCoolerDirectResearchSpecial_Impl>()->coolerDesignEffectiveness();
  }

  double EvaporativeCoolerDirectResearchSpecial::coolerEffectiveness() const {
    return getImpl<detail::EvaporativeCoolerDirectResearchSpecial_Impl>()->coolerDesignEffectiveness();
  }

  bool EvaporativeCoolerDirectResearchSpecial::setCoolerDesignEffectiveness(double value) {
    return getImpl<detail::EvaporativeCoolerDirectResearchSpecial_Impl>()->setCoolerDesignEffectiveness(value);
  }

  bool EvaporativeCoolerDirectResearchSpecial::setCoolerEffectiveness(double value) {
    return getImpl<detail::EvaporativeCoolerDirectResearchSpecial_Impl>()->setCoolerDesignEffectiveness(value);
  }

  boost::optional<double> EvaporativeCoolerDirectResearchSpecial::recirculatingWaterPumpPowerConsumption() const {
    return getImpl<detail::EvaporativeCoolerDirectResearchSpecial_Impl>()->recirculatingWaterPumpPowerConsumption();
  }

  bool EvaporativeCoolerDirectResearchSpecial::setRecirculatingWaterPumpPowerConsumption(double value) {
    return getImpl<detail::EvaporativeCoolerDirectResearchSpecial_Impl>()->setRecirculatingWaterPumpPowerConsumption(value);
  }

  void EvaporativeCoolerDirectResearchSpecial::autosizeRecirculatingWaterPumpPowerConsumption() {
    getImpl<detail::EvaporativeCoolerDirectResearchSpecial_Impl>()->autosizeRecirculatingWaterPumpPowerConsumption();
  }

  bool EvaporativeCoolerDirectResearchSpecial::isRecirculatingWaterPumpPowerConsumptionAutosized() const {
    return getImpl<detail::EvaporativeCoolerDirectResearchSpecial_Impl>()->isRecirculatingWaterPumpPowerConsumptionAutosized();
  }

  boost::optional<double> EvaporativeCoolerDirectResearchSpecial::autosizedRecirculatingWaterPumpPowerConsumption() const {
    return getImpl<detail::EvaporativeCoolerDirectResearchSpecial_Impl>()->autosizedRecirculatingWaterPumpPowerConsumption();
  }

  boost::optional<double> EvaporativeCoolerDirectResearchSpecial::primaryAirDesignFlowRate() const {
    return getImpl<detail::EvaporativeCoolerDirectResearchSpecial_Impl>()->primaryAirDesignFlowRate();
  }

  bool EvaporativeCoolerDirectResearchSpecial::setPrimaryAirDesignFlowRate(double value) {
    return getImpl<detail::EvaporativeCoolerDirectResearchSpecial_Impl>()->setPrimaryAirDesignFlowRate(value);
  }

  void EvaporativeCoolerDirectResearchSpecial::autosizePrimaryAirDesignFlowRate() {
    getImpl<detail::EvaporativeCoolerDirectResearchSpecial_Impl>()->autosizePrimaryAirDesignFlowRate();
  }

  bool EvaporativeCoolerDirectResearchSpecial::isPrimaryAirDesignFlowRateAutosized() const {
    return getImpl<detail::EvaporativeCoolerDirectResearchSpecial_Impl>()->isPrimaryAirDesignFlowRateAutosized();
  }

  boost::optional<double> EvaporativeCoolerDirectResearchSpecial::autosizedPrimaryAirDesignFlowRate() const {
    return getImpl<detail::EvaporativeCoolerDirectResearchSpecial_Impl>()->autosizedPrimaryAirDesignFlowRate();
  }

  boost::optional<Node> EvaporativeCoolerDirectResearchSpecial::sensorNode() const {
    return getImpl<detail::EvaporativeCoolerDirectResearchSpecial_Impl>()->sensorNode();
  }

  bool EvaporativeCoolerDirectResearchSpecial::setSensorNode(const Node& node) {
    return getImpl<detail::EvaporativeCoolerDirectResearchSpecial_Impl>()->setSensorNode(node);
  }

  double EvaporativeCoolerDirectResearchSpecial::driftLossFraction() const {
    return getImpl<detail::EvaporativeCoolerDirectResearchSpecial_Impl>()->driftLossFraction();
  }

  bool EvaporativeCoolerDirectResearchSpecial::setDriftLossFraction(double value) {
    return getImpl<detail::EvaporativeCoolerDirectResearchSpecial_Impl>()->setDriftLossFraction(value);
  }

  double EvaporativeCoolerDirectResearchSpecial::blowdownConcentrationRatio() const {
    return getImpl<detail::EvaporativeCoolerDirectResearchSpecial_Impl>()->blowdownConcentrationRatio();
  }

  bool EvaporativeCoolerDirectResearchSpecial::setBlowdownConcentrationRatio(double value) {
    return getImpl<detail::EvaporativeCoolerDirectResearchSpecial_Impl>()->setBlowdownConcentrationRatio(value);
  }

  boost::optional<Curve> EvaporativeCoolerDirectResearchSpecial::effectivenessFlowRatioModifierCurve() const {
    return getImpl<detail::EvaporativeCoolerDirectResearchSpecial_Impl>()->effectivenessFlowRatioModifierCurve();
  }

  bool EvaporativeCoolerDirectResearchSpecial::setEffectivenessFlowRatioModifierCurve(const Curve& curve) {
    return getImpl<detail::EvaporativeCoolerDirectResearchSpecial_Impl>()->setEffectivenessFlowRatioModifierCurve(curve);
  }

  void EvaporativeCoolerDirectResearchSpecial::resetEffectivenessFlowRatioModifierCurve() {
    getImpl<detail::EvaporativeCoolerDirectResearchSpecial_Impl>()->resetEffectivenessFlowRatioModifierCurve();
  }

  double EvaporativeCoolerDirectResearchSpecial::waterPumpPowerSizingFactor() const {
    return getImpl<detail::EvaporativeCoolerDirectResearchSpecial_Impl>()->waterPumpPowerSizingFactor();
  }

  bool EvaporativeCoolerDirectResearchSpecial::setWaterPumpPowerSizingFactor(double waterPumpPowerSizingFactor) {
    return getImpl<detail::EvaporativeCoolerDirectResearchSpecial_Impl>()->setWaterPumpPowerSizingFactor(waterPumpPowerSizingFactor);
  }

  boost::optional<Curve> EvaporativeCoolerDirectResearchSpecial::waterPumpPowerModifierCurve() const {
    return getImpl<detail::EvaporativeCoolerDirectResearchSpecial_Impl>()->waterPumpPowerModifierCurve();
  }

  bool EvaporativeCoolerDirectResearchSpecial::setWaterPumpPowerModifierCurve(const Curve& curve) {
    return getImpl<detail::EvaporativeCoolerDirectResearchSpecial_Impl>()->setWaterPumpPowerModifierCurve(curve);
  }

  void EvaporativeCoolerDirectResearchSpecial::resetWaterPumpPowerModifierCurve() {
    getImpl<detail::EvaporativeCoolerDirectResearchSpecial_Impl>()->resetWaterPumpPowerModifierCurve();
  }

  double EvaporativeCoolerDirectResearchSpecial::evaporativeOperationMinimumDrybulbTemperature() const {
    return getImpl<detail::EvaporativeCoolerDirectResearchSpecial_Impl>()->evaporativeOperationMinimumDrybulbTemperature();
  }

  bool
    EvaporativeCoolerDirectResearchSpecial::setEvaporativeOperationMinimumDrybulbTemperature(double evaporativeOperationMinimumDrybulbTemperature) {
    return getImpl<detail::EvaporativeCoolerDirectResearchSpecial_Impl>()->setEvaporativeOperationMinimumDrybulbTemperature(
      evaporativeOperationMinimumDrybulbTemperature);
  }

  double EvaporativeCoolerDirectResearchSpecial::evaporativeOperationMaximumLimitWetbulbTemperature() const {
    return getImpl<detail::EvaporativeCoolerDirectResearchSpecial_Impl>()->evaporativeOperationMaximumLimitWetbulbTemperature();
  }

  bool EvaporativeCoolerDirectResearchSpecial::setEvaporativeOperationMaximumLimitWetbulbTemperature(
    double evaporativeOperationMaximumLimitWetbulbTemperature) {
    return getImpl<detail::EvaporativeCoolerDirectResearchSpecial_Impl>()->setEvaporativeOperationMaximumLimitWetbulbTemperature(
      evaporativeOperationMaximumLimitWetbulbTemperature);
  }

  double EvaporativeCoolerDirectResearchSpecial::evaporativeOperationMaximumLimitDrybulbTemperature() const {
    return getImpl<detail::EvaporativeCoolerDirectResearchSpecial_Impl>()->evaporativeOperationMaximumLimitDrybulbTemperature();
  }

  bool EvaporativeCoolerDirectResearchSpecial::setEvaporativeOperationMaximumLimitDrybulbTemperature(
    double evaporativeOperationMaximumLimitDrybulbTemperature) {
    return getImpl<detail::EvaporativeCoolerDirectResearchSpecial_Impl>()->setEvaporativeOperationMaximumLimitDrybulbTemperature(
      evaporativeOperationMaximumLimitDrybulbTemperature);
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    const std::vector<std::string>& EvaporativeCoolerDirectResearchSpecial_Impl::outputVariableNames() const {
      static const std::vector<std::string> result{
        "Evaporative Cooler Electricity Rate", "Evaporative Cooler Stage Effectiveness", "Evaporative Cooler Electricity Energy",
        "Evaporative Cooler Water Volume", "Evaporative Cooler Mains Water Volume"

        // Doc doesn't specify, but 95% sure this is only
        // If Supply Water Storage Tank Name is specified:
        // TODO: if storage tank gets implemented
        //"Evaporative Cooler Storage Tank Water Volume",
        //"Evaporative Cooler Starved Water Volume",
        //"Evaporative Cooler Starved Mains Water Volume"
      };
      return result;
    }

    bool EvaporativeCoolerDirectResearchSpecial_Impl::addToNode(Node& node) {
      if (node.airLoopHVACOutdoorAirSystem()) {
        if (StraightComponent_Impl::addToNode(node)) {
          if (auto outletNode = outletModelObject()->optionalCast<Node>()) {
            setSensorNode(*outletNode);
          }
          return true;
        }
        return false;
      }

      auto airLoop = node.airLoopHVAC();

      if (!(airLoop && airLoop->supplyComponent(node.handle()))) {
        return false;
      }

      if (StraightComponent_Impl::addToNode(node)) {
        if (auto outletNode = outletModelObject()->optionalCast<Node>()) {
          setSensorNode(*outletNode);
        }
        return true;
      }

      return false;
    }

    Schedule EvaporativeCoolerDirectResearchSpecial_Impl::availabilitySchedule() const {
      auto schedule =
        getObject<ModelObject>().getModelObjectTarget<Schedule>(openstudio::EvaporativeCooler_Direct_ResearchSpecialFields::AvailabilityScheduleName);
      if (!schedule) {
        LOG_FREE(Error, "openstudio.epmodel.EvaporativeCoolerDirectResearchSpecial",
                 "Required availability schedule not set, repairing persisted state with the model always-on discrete schedule");
        schedule = model().alwaysOnDiscreteSchedule();
        const bool ok = const_cast<EvaporativeCoolerDirectResearchSpecial_Impl*>(this)->setAvailabilitySchedule(*schedule);
        OS_ASSERT(ok);
        schedule = getObject<ModelObject>().getModelObjectTarget<Schedule>(
          openstudio::EvaporativeCooler_Direct_ResearchSpecialFields::AvailabilityScheduleName);
      }
      OS_ASSERT(schedule);
      return *schedule;
    }

    bool EvaporativeCoolerDirectResearchSpecial_Impl::setAvailabilitySchedule(Schedule& schedule) {
      return ModelObject_Impl::setSchedule(openstudio::EvaporativeCooler_Direct_ResearchSpecialFields::AvailabilityScheduleName,
                                           "EvaporativeCoolerDirectResearchSpecial", "Availability", schedule);
    }

    unsigned EvaporativeCoolerDirectResearchSpecial_Impl::inletPort() const {
      return openstudio::EvaporativeCooler_Direct_ResearchSpecialFields::AirInletNodeName;
    }

    unsigned EvaporativeCoolerDirectResearchSpecial_Impl::outletPort() const {
      return openstudio::EvaporativeCooler_Direct_ResearchSpecialFields::AirOutletNodeName;
    }

    double EvaporativeCoolerDirectResearchSpecial_Impl::coolerDesignEffectiveness() const {
      const auto value = getDouble(openstudio::EvaporativeCooler_Direct_ResearchSpecialFields::CoolerDesignEffectiveness, true);
      OS_ASSERT(value);
      return *value;
    }

    bool EvaporativeCoolerDirectResearchSpecial_Impl::setCoolerDesignEffectiveness(double value) {
      return setDouble(openstudio::EvaporativeCooler_Direct_ResearchSpecialFields::CoolerDesignEffectiveness, value);
    }

    boost::optional<double> EvaporativeCoolerDirectResearchSpecial_Impl::recirculatingWaterPumpPowerConsumption() const {
      return getDouble(openstudio::EvaporativeCooler_Direct_ResearchSpecialFields::RecirculatingWaterPumpDesignPower, true);
    }

    bool EvaporativeCoolerDirectResearchSpecial_Impl::setRecirculatingWaterPumpPowerConsumption(double value) {
      return setDouble(openstudio::EvaporativeCooler_Direct_ResearchSpecialFields::RecirculatingWaterPumpDesignPower, value);
    }

    void EvaporativeCoolerDirectResearchSpecial_Impl::autosizeRecirculatingWaterPumpPowerConsumption() {
      OS_ASSERT(setString(openstudio::EvaporativeCooler_Direct_ResearchSpecialFields::RecirculatingWaterPumpDesignPower, "Autosize"));
    }

    bool EvaporativeCoolerDirectResearchSpecial_Impl::isRecirculatingWaterPumpPowerConsumptionAutosized() const {
      if (auto value = getString(openstudio::EvaporativeCooler_Direct_ResearchSpecialFields::RecirculatingWaterPumpDesignPower, true)) {
        return openstudio::istringEqual(*value, "autosize");
      }
      return false;
    }

    boost::optional<double> EvaporativeCoolerDirectResearchSpecial_Impl::primaryAirDesignFlowRate() const {
      return getDouble(openstudio::EvaporativeCooler_Direct_ResearchSpecialFields::PrimaryAirDesignFlowRate, true);
    }

    bool EvaporativeCoolerDirectResearchSpecial_Impl::setPrimaryAirDesignFlowRate(double value) {
      return setDouble(openstudio::EvaporativeCooler_Direct_ResearchSpecialFields::PrimaryAirDesignFlowRate, value);
    }

    void EvaporativeCoolerDirectResearchSpecial_Impl::autosizePrimaryAirDesignFlowRate() {
      OS_ASSERT(setString(openstudio::EvaporativeCooler_Direct_ResearchSpecialFields::PrimaryAirDesignFlowRate, "Autosize"));
    }

    bool EvaporativeCoolerDirectResearchSpecial_Impl::isPrimaryAirDesignFlowRateAutosized() const {
      if (auto value = getString(openstudio::EvaporativeCooler_Direct_ResearchSpecialFields::PrimaryAirDesignFlowRate, false)) {
        return openstudio::istringEqual(*value, "autosize");
      }
      return false;
    }

    boost::optional<Node> EvaporativeCoolerDirectResearchSpecial_Impl::sensorNode() const {
      return resolvedNodeTarget(openstudio::EvaporativeCooler_Direct_ResearchSpecialFields::SensorNodeName);
    }

    bool EvaporativeCoolerDirectResearchSpecial_Impl::setSensorNode(const Node& node) {
      return setPointer(openstudio::EvaporativeCooler_Direct_ResearchSpecialFields::SensorNodeName, node.handle(), false);
    }

    double EvaporativeCoolerDirectResearchSpecial_Impl::driftLossFraction() const {
      const auto value = getDouble(openstudio::EvaporativeCooler_Direct_ResearchSpecialFields::DriftLossFraction, true);
      OS_ASSERT(value);
      return *value;
    }

    bool EvaporativeCoolerDirectResearchSpecial_Impl::setDriftLossFraction(double value) {
      return setDouble(openstudio::EvaporativeCooler_Direct_ResearchSpecialFields::DriftLossFraction, value);
    }

    double EvaporativeCoolerDirectResearchSpecial_Impl::blowdownConcentrationRatio() const {
      const auto value = getDouble(openstudio::EvaporativeCooler_Direct_ResearchSpecialFields::BlowdownConcentrationRatio, true);
      OS_ASSERT(value);
      return *value;
    }

    bool EvaporativeCoolerDirectResearchSpecial_Impl::setBlowdownConcentrationRatio(double value) {
      return setDouble(openstudio::EvaporativeCooler_Direct_ResearchSpecialFields::BlowdownConcentrationRatio, value);
    }

    boost::optional<Curve> EvaporativeCoolerDirectResearchSpecial_Impl::effectivenessFlowRatioModifierCurve() const {
      return getObject<ModelObject>().getModelObjectTarget<Curve>(
        openstudio::EvaporativeCooler_Direct_ResearchSpecialFields::EffectivenessFlowRatioModifierCurveName);
    }

    bool EvaporativeCoolerDirectResearchSpecial_Impl::setEffectivenessFlowRatioModifierCurve(const Curve& curve) {
      return setPointer(openstudio::EvaporativeCooler_Direct_ResearchSpecialFields::EffectivenessFlowRatioModifierCurveName, curve.handle(), false);
    }

    void EvaporativeCoolerDirectResearchSpecial_Impl::resetEffectivenessFlowRatioModifierCurve() {
      OS_ASSERT(setString(openstudio::EvaporativeCooler_Direct_ResearchSpecialFields::EffectivenessFlowRatioModifierCurveName, ""));
    }

    double EvaporativeCoolerDirectResearchSpecial_Impl::waterPumpPowerSizingFactor() const {
      const auto value = getDouble(openstudio::EvaporativeCooler_Direct_ResearchSpecialFields::WaterPumpPowerSizingFactor, true);
      OS_ASSERT(value);
      return *value;
    }

    bool EvaporativeCoolerDirectResearchSpecial_Impl::setWaterPumpPowerSizingFactor(double waterPumpPowerSizingFactor) {
      const bool result =
        setDouble(openstudio::EvaporativeCooler_Direct_ResearchSpecialFields::WaterPumpPowerSizingFactor, waterPumpPowerSizingFactor);
      OS_ASSERT(result);
      return result;
    }

    boost::optional<Curve> EvaporativeCoolerDirectResearchSpecial_Impl::waterPumpPowerModifierCurve() const {
      return getObject<ModelObject>().getModelObjectTarget<Curve>(
        openstudio::EvaporativeCooler_Direct_ResearchSpecialFields::WaterPumpPowerModifierCurveName);
    }

    bool EvaporativeCoolerDirectResearchSpecial_Impl::setWaterPumpPowerModifierCurve(const Curve& curve) {
      return setPointer(openstudio::EvaporativeCooler_Direct_ResearchSpecialFields::WaterPumpPowerModifierCurveName, curve.handle(), false);
    }

    void EvaporativeCoolerDirectResearchSpecial_Impl::resetWaterPumpPowerModifierCurve() {
      OS_ASSERT(setString(openstudio::EvaporativeCooler_Direct_ResearchSpecialFields::WaterPumpPowerModifierCurveName, ""));
    }

    double EvaporativeCoolerDirectResearchSpecial_Impl::evaporativeOperationMinimumDrybulbTemperature() const {
      const auto value = getDouble(openstudio::EvaporativeCooler_Direct_ResearchSpecialFields::EvaporativeOperationMinimumDrybulbTemperature, true);
      OS_ASSERT(value);
      return *value;
    }

    bool EvaporativeCoolerDirectResearchSpecial_Impl::setEvaporativeOperationMinimumDrybulbTemperature(
      double evaporativeOperationMinimumDrybulbTemperature) {
      return setDouble(openstudio::EvaporativeCooler_Direct_ResearchSpecialFields::EvaporativeOperationMinimumDrybulbTemperature,
                       evaporativeOperationMinimumDrybulbTemperature);
    }

    double EvaporativeCoolerDirectResearchSpecial_Impl::evaporativeOperationMaximumLimitWetbulbTemperature() const {
      const auto value =
        getDouble(openstudio::EvaporativeCooler_Direct_ResearchSpecialFields::EvaporativeOperationMaximumLimitWetbulbTemperature, true);
      OS_ASSERT(value);
      return *value;
    }

    bool EvaporativeCoolerDirectResearchSpecial_Impl::setEvaporativeOperationMaximumLimitWetbulbTemperature(
      double evaporativeOperationMaximumLimitWetbulbTemperature) {
      return setDouble(openstudio::EvaporativeCooler_Direct_ResearchSpecialFields::EvaporativeOperationMaximumLimitWetbulbTemperature,
                       evaporativeOperationMaximumLimitWetbulbTemperature);
    }

    double EvaporativeCoolerDirectResearchSpecial_Impl::evaporativeOperationMaximumLimitDrybulbTemperature() const {
      const auto value =
        getDouble(openstudio::EvaporativeCooler_Direct_ResearchSpecialFields::EvaporativeOperationMaximumLimitDrybulbTemperature, true);
      OS_ASSERT(value);
      return *value;
    }

    bool EvaporativeCoolerDirectResearchSpecial_Impl::setEvaporativeOperationMaximumLimitDrybulbTemperature(
      double evaporativeOperationMaximumLimitDrybulbTemperature) {
      return setDouble(openstudio::EvaporativeCooler_Direct_ResearchSpecialFields::EvaporativeOperationMaximumLimitDrybulbTemperature,
                       evaporativeOperationMaximumLimitDrybulbTemperature);
    }

    boost::optional<double> EvaporativeCoolerDirectResearchSpecial_Impl::autosizedRecirculatingWaterPumpPowerConsumption() const {
      // epmodel does not currently resolve autosized values from SQL results.
      return boost::none;
    }

    boost::optional<double> EvaporativeCoolerDirectResearchSpecial_Impl::autosizedPrimaryAirDesignFlowRate() const {
      // epmodel does not currently resolve autosized values from SQL results.
      return boost::none;
    }

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio
