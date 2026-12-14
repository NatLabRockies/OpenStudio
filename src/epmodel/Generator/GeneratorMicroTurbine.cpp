/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "GeneratorMicroTurbine.hpp"
#include "GeneratorMicroTurbine_Impl.hpp"

#include "Curve/Curve.hpp"
#include "Curve/Curve_Impl.hpp"
#include "Model.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/idd/Generator_MicroTurbine_FieldEnums.hxx>
#include <utilities/idd/IddEnums.hxx>
#include <utilities/idd/IddFactory.hxx>
#include <utilities/idd/IddObject.hpp>

namespace openstudio {
namespace epmodel {

  GeneratorMicroTurbine::GeneratorMicroTurbine(const Model& model) : Generator(GeneratorMicroTurbine::iddObjectType(), model) {
    // Like Model (Capstone C65), set the required fields, which have no IDD default; unlike Model, create no curves
    bool ok = setReferenceElectricalPowerOutput(65000.0);
    OS_ASSERT(ok);
    ok = setReferenceElectricalEfficiencyUsingLowerHeatingValue(0.29);
    OS_ASSERT(ok);
  }

  GeneratorMicroTurbine::GeneratorMicroTurbine(std::shared_ptr<detail::GeneratorMicroTurbine_Impl> impl) : Generator(std::move(impl)) {}

  IddObjectType GeneratorMicroTurbine::iddObjectType() {
    return IddObjectType::Generator_MicroTurbine;
  }

  std::vector<std::string> GeneratorMicroTurbine::validFuelTypeValues() {
    return getIddKeyNames(IddFactory::instance().getObject(iddObjectType()).get(), openstudio::Generator_MicroTurbineFields::FuelType);
  }

  double GeneratorMicroTurbine::referenceElectricalPowerOutput() const {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->referenceElectricalPowerOutput();
  }

  bool GeneratorMicroTurbine::setReferenceElectricalPowerOutput(double referenceElectricalPowerOutput) {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->setReferenceElectricalPowerOutput(referenceElectricalPowerOutput);
  }

  double GeneratorMicroTurbine::minimumFullLoadElectricalPowerOutput() const {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->minimumFullLoadElectricalPowerOutput();
  }

  bool GeneratorMicroTurbine::isMinimumFullLoadElectricalPowerOutputDefaulted() const {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->isMinimumFullLoadElectricalPowerOutputDefaulted();
  }

  bool GeneratorMicroTurbine::setMinimumFullLoadElectricalPowerOutput(double minimumFullLoadElectricalPowerOutput) {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->setMinimumFullLoadElectricalPowerOutput(minimumFullLoadElectricalPowerOutput);
  }

  void GeneratorMicroTurbine::resetMinimumFullLoadElectricalPowerOutput() {
    getImpl<detail::GeneratorMicroTurbine_Impl>()->resetMinimumFullLoadElectricalPowerOutput();
  }

  double GeneratorMicroTurbine::maximumFullLoadElectricalPowerOutput() const {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->maximumFullLoadElectricalPowerOutput();
  }

  bool GeneratorMicroTurbine::isMaximumFullLoadElectricalPowerOutputDefaulted() const {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->isMaximumFullLoadElectricalPowerOutputDefaulted();
  }

  bool GeneratorMicroTurbine::setMaximumFullLoadElectricalPowerOutput(double maximumFullLoadElectricalPowerOutput) {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->setMaximumFullLoadElectricalPowerOutput(maximumFullLoadElectricalPowerOutput);
  }

  void GeneratorMicroTurbine::resetMaximumFullLoadElectricalPowerOutput() {
    getImpl<detail::GeneratorMicroTurbine_Impl>()->resetMaximumFullLoadElectricalPowerOutput();
  }

  double GeneratorMicroTurbine::referenceElectricalEfficiencyUsingLowerHeatingValue() const {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->referenceElectricalEfficiencyUsingLowerHeatingValue();
  }

  bool GeneratorMicroTurbine::setReferenceElectricalEfficiencyUsingLowerHeatingValue(double referenceElectricalEfficiencyUsingLowerHeatingValue) {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->setReferenceElectricalEfficiencyUsingLowerHeatingValue(
      referenceElectricalEfficiencyUsingLowerHeatingValue);
  }

  double GeneratorMicroTurbine::referenceCombustionAirInletTemperature() const {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->referenceCombustionAirInletTemperature();
  }

  bool GeneratorMicroTurbine::isReferenceCombustionAirInletTemperatureDefaulted() const {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->isReferenceCombustionAirInletTemperatureDefaulted();
  }

  bool GeneratorMicroTurbine::setReferenceCombustionAirInletTemperature(double referenceCombustionAirInletTemperature) {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->setReferenceCombustionAirInletTemperature(referenceCombustionAirInletTemperature);
  }

  void GeneratorMicroTurbine::resetReferenceCombustionAirInletTemperature() {
    getImpl<detail::GeneratorMicroTurbine_Impl>()->resetReferenceCombustionAirInletTemperature();
  }

  double GeneratorMicroTurbine::referenceCombustionAirInletHumidityRatio() const {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->referenceCombustionAirInletHumidityRatio();
  }

  bool GeneratorMicroTurbine::isReferenceCombustionAirInletHumidityRatioDefaulted() const {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->isReferenceCombustionAirInletHumidityRatioDefaulted();
  }

  bool GeneratorMicroTurbine::setReferenceCombustionAirInletHumidityRatio(double referenceCombustionAirInletHumidityRatio) {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->setReferenceCombustionAirInletHumidityRatio(referenceCombustionAirInletHumidityRatio);
  }

  void GeneratorMicroTurbine::resetReferenceCombustionAirInletHumidityRatio() {
    getImpl<detail::GeneratorMicroTurbine_Impl>()->resetReferenceCombustionAirInletHumidityRatio();
  }

  double GeneratorMicroTurbine::referenceElevation() const {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->referenceElevation();
  }

  bool GeneratorMicroTurbine::isReferenceElevationDefaulted() const {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->isReferenceElevationDefaulted();
  }

  bool GeneratorMicroTurbine::setReferenceElevation(double referenceElevation) {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->setReferenceElevation(referenceElevation);
  }

  void GeneratorMicroTurbine::resetReferenceElevation() {
    getImpl<detail::GeneratorMicroTurbine_Impl>()->resetReferenceElevation();
  }

  boost::optional<Curve> GeneratorMicroTurbine::electricalPowerFunctionofTemperatureandElevationCurve() const {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->electricalPowerFunctionofTemperatureandElevationCurve();
  }

  bool GeneratorMicroTurbine::setElectricalPowerFunctionofTemperatureandElevationCurve(const Curve& curve) {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->setElectricalPowerFunctionofTemperatureandElevationCurve(curve);
  }

  boost::optional<Curve> GeneratorMicroTurbine::electricalEfficiencyFunctionofTemperatureCurve() const {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->electricalEfficiencyFunctionofTemperatureCurve();
  }

  bool GeneratorMicroTurbine::setElectricalEfficiencyFunctionofTemperatureCurve(const Curve& curve) {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->setElectricalEfficiencyFunctionofTemperatureCurve(curve);
  }

  boost::optional<Curve> GeneratorMicroTurbine::electricalEfficiencyFunctionofPartLoadRatioCurve() const {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->electricalEfficiencyFunctionofPartLoadRatioCurve();
  }

  bool GeneratorMicroTurbine::setElectricalEfficiencyFunctionofPartLoadRatioCurve(const Curve& curve) {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->setElectricalEfficiencyFunctionofPartLoadRatioCurve(curve);
  }

  std::string GeneratorMicroTurbine::fuelType() const {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->fuelType();
  }

  bool GeneratorMicroTurbine::isFuelTypeDefaulted() const {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->isFuelTypeDefaulted();
  }

  bool GeneratorMicroTurbine::setFuelType(const std::string& fuelType) {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->setFuelType(fuelType);
  }

  void GeneratorMicroTurbine::resetFuelType() {
    getImpl<detail::GeneratorMicroTurbine_Impl>()->resetFuelType();
  }

  double GeneratorMicroTurbine::fuelHigherHeatingValue() const {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->fuelHigherHeatingValue();
  }

  bool GeneratorMicroTurbine::isFuelHigherHeatingValueDefaulted() const {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->isFuelHigherHeatingValueDefaulted();
  }

  bool GeneratorMicroTurbine::setFuelHigherHeatingValue(double fuelHigherHeatingValue) {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->setFuelHigherHeatingValue(fuelHigherHeatingValue);
  }

  void GeneratorMicroTurbine::resetFuelHigherHeatingValue() {
    getImpl<detail::GeneratorMicroTurbine_Impl>()->resetFuelHigherHeatingValue();
  }

  double GeneratorMicroTurbine::fuelLowerHeatingValue() const {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->fuelLowerHeatingValue();
  }

  bool GeneratorMicroTurbine::isFuelLowerHeatingValueDefaulted() const {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->isFuelLowerHeatingValueDefaulted();
  }

  bool GeneratorMicroTurbine::setFuelLowerHeatingValue(double fuelLowerHeatingValue) {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->setFuelLowerHeatingValue(fuelLowerHeatingValue);
  }

  void GeneratorMicroTurbine::resetFuelLowerHeatingValue() {
    getImpl<detail::GeneratorMicroTurbine_Impl>()->resetFuelLowerHeatingValue();
  }

  double GeneratorMicroTurbine::standbyPower() const {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->standbyPower();
  }

  bool GeneratorMicroTurbine::isStandbyPowerDefaulted() const {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->isStandbyPowerDefaulted();
  }

  bool GeneratorMicroTurbine::setStandbyPower(double standbyPower) {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->setStandbyPower(standbyPower);
  }

  void GeneratorMicroTurbine::resetStandbyPower() {
    getImpl<detail::GeneratorMicroTurbine_Impl>()->resetStandbyPower();
  }

  double GeneratorMicroTurbine::ancillaryPower() const {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->ancillaryPower();
  }

  bool GeneratorMicroTurbine::isAncillaryPowerDefaulted() const {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->isAncillaryPowerDefaulted();
  }

  bool GeneratorMicroTurbine::setAncillaryPower(double ancillaryPower) {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->setAncillaryPower(ancillaryPower);
  }

  void GeneratorMicroTurbine::resetAncillaryPower() {
    getImpl<detail::GeneratorMicroTurbine_Impl>()->resetAncillaryPower();
  }

  boost::optional<Curve> GeneratorMicroTurbine::ancillaryPowerFunctionofFuelInputCurve() const {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->ancillaryPowerFunctionofFuelInputCurve();
  }

  bool GeneratorMicroTurbine::setAncillaryPowerFunctionofFuelInputCurve(const Curve& curve) {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->setAncillaryPowerFunctionofFuelInputCurve(curve);
  }

  void GeneratorMicroTurbine::resetAncillaryPowerFunctionofFuelInputCurve() {
    getImpl<detail::GeneratorMicroTurbine_Impl>()->resetAncillaryPowerFunctionofFuelInputCurve();
  }

  boost::optional<double> GeneratorMicroTurbine::referenceExhaustAirMassFlowRate() const {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->referenceExhaustAirMassFlowRate();
  }

  bool GeneratorMicroTurbine::setReferenceExhaustAirMassFlowRate(double referenceExhaustAirMassFlowRate) {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->setReferenceExhaustAirMassFlowRate(referenceExhaustAirMassFlowRate);
  }

  void GeneratorMicroTurbine::resetReferenceExhaustAirMassFlowRate() {
    getImpl<detail::GeneratorMicroTurbine_Impl>()->resetReferenceExhaustAirMassFlowRate();
  }

  boost::optional<Curve> GeneratorMicroTurbine::exhaustAirFlowRateFunctionofTemperatureCurve() const {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->exhaustAirFlowRateFunctionofTemperatureCurve();
  }

  bool GeneratorMicroTurbine::setExhaustAirFlowRateFunctionofTemperatureCurve(const Curve& curve) {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->setExhaustAirFlowRateFunctionofTemperatureCurve(curve);
  }

  void GeneratorMicroTurbine::resetExhaustAirFlowRateFunctionofTemperatureCurve() {
    getImpl<detail::GeneratorMicroTurbine_Impl>()->resetExhaustAirFlowRateFunctionofTemperatureCurve();
  }

  boost::optional<Curve> GeneratorMicroTurbine::exhaustAirFlowRateFunctionofPartLoadRatioCurve() const {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->exhaustAirFlowRateFunctionofPartLoadRatioCurve();
  }

  bool GeneratorMicroTurbine::setExhaustAirFlowRateFunctionofPartLoadRatioCurve(const Curve& curve) {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->setExhaustAirFlowRateFunctionofPartLoadRatioCurve(curve);
  }

  void GeneratorMicroTurbine::resetExhaustAirFlowRateFunctionofPartLoadRatioCurve() {
    getImpl<detail::GeneratorMicroTurbine_Impl>()->resetExhaustAirFlowRateFunctionofPartLoadRatioCurve();
  }

  boost::optional<double> GeneratorMicroTurbine::nominalExhaustAirOutletTemperature() const {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->nominalExhaustAirOutletTemperature();
  }

  bool GeneratorMicroTurbine::setNominalExhaustAirOutletTemperature(double nominalExhaustAirOutletTemperature) {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->setNominalExhaustAirOutletTemperature(nominalExhaustAirOutletTemperature);
  }

  void GeneratorMicroTurbine::resetNominalExhaustAirOutletTemperature() {
    getImpl<detail::GeneratorMicroTurbine_Impl>()->resetNominalExhaustAirOutletTemperature();
  }

  boost::optional<Curve> GeneratorMicroTurbine::exhaustAirTemperatureFunctionofTemperatureCurve() const {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->exhaustAirTemperatureFunctionofTemperatureCurve();
  }

  bool GeneratorMicroTurbine::setExhaustAirTemperatureFunctionofTemperatureCurve(const Curve& curve) {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->setExhaustAirTemperatureFunctionofTemperatureCurve(curve);
  }

  void GeneratorMicroTurbine::resetExhaustAirTemperatureFunctionofTemperatureCurve() {
    getImpl<detail::GeneratorMicroTurbine_Impl>()->resetExhaustAirTemperatureFunctionofTemperatureCurve();
  }

  boost::optional<Curve> GeneratorMicroTurbine::exhaustAirTemperatureFunctionofPartLoadRatioCurve() const {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->exhaustAirTemperatureFunctionofPartLoadRatioCurve();
  }

  bool GeneratorMicroTurbine::setExhaustAirTemperatureFunctionofPartLoadRatioCurve(const Curve& curve) {
    return getImpl<detail::GeneratorMicroTurbine_Impl>()->setExhaustAirTemperatureFunctionofPartLoadRatioCurve(curve);
  }

  void GeneratorMicroTurbine::resetExhaustAirTemperatureFunctionofPartLoadRatioCurve() {
    getImpl<detail::GeneratorMicroTurbine_Impl>()->resetExhaustAirTemperatureFunctionofPartLoadRatioCurve();
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    double GeneratorMicroTurbine_Impl::referenceElectricalPowerOutput() const {
      const auto value = getDouble(openstudio::Generator_MicroTurbineFields::ReferenceElectricalPowerOutput, true);
      OS_ASSERT(value);
      return *value;
    }

    bool GeneratorMicroTurbine_Impl::setReferenceElectricalPowerOutput(double referenceElectricalPowerOutput) {
      const bool result = setDouble(openstudio::Generator_MicroTurbineFields::ReferenceElectricalPowerOutput, referenceElectricalPowerOutput);
      if (result) {
        updateElectricLoadCenterRows();
      }
      return result;
    }

    double GeneratorMicroTurbine_Impl::minimumFullLoadElectricalPowerOutput() const {
      if (auto value = getDouble(openstudio::Generator_MicroTurbineFields::MinimumFullLoadElectricalPowerOutput, false)) {
        return *value;
      }
      return 0.0;
    }

    bool GeneratorMicroTurbine_Impl::isMinimumFullLoadElectricalPowerOutputDefaulted() const {
      return isEmpty(openstudio::Generator_MicroTurbineFields::MinimumFullLoadElectricalPowerOutput);
    }

    bool GeneratorMicroTurbine_Impl::setMinimumFullLoadElectricalPowerOutput(double minimumFullLoadElectricalPowerOutput) {
      return setDouble(openstudio::Generator_MicroTurbineFields::MinimumFullLoadElectricalPowerOutput, minimumFullLoadElectricalPowerOutput);
    }

    void GeneratorMicroTurbine_Impl::resetMinimumFullLoadElectricalPowerOutput() {
      OS_ASSERT(setString(openstudio::Generator_MicroTurbineFields::MinimumFullLoadElectricalPowerOutput, ""));
    }

    double GeneratorMicroTurbine_Impl::maximumFullLoadElectricalPowerOutput() const {
      if (auto value = getDouble(openstudio::Generator_MicroTurbineFields::MaximumFullLoadElectricalPowerOutput, true)) {
        return *value;
      }
      return referenceElectricalPowerOutput();
    }

    bool GeneratorMicroTurbine_Impl::isMaximumFullLoadElectricalPowerOutputDefaulted() const {
      return isEmpty(openstudio::Generator_MicroTurbineFields::MaximumFullLoadElectricalPowerOutput);
    }

    bool GeneratorMicroTurbine_Impl::setMaximumFullLoadElectricalPowerOutput(double maximumFullLoadElectricalPowerOutput) {
      return setDouble(openstudio::Generator_MicroTurbineFields::MaximumFullLoadElectricalPowerOutput, maximumFullLoadElectricalPowerOutput);
    }

    void GeneratorMicroTurbine_Impl::resetMaximumFullLoadElectricalPowerOutput() {
      OS_ASSERT(setString(openstudio::Generator_MicroTurbineFields::MaximumFullLoadElectricalPowerOutput, ""));
    }

    double GeneratorMicroTurbine_Impl::referenceElectricalEfficiencyUsingLowerHeatingValue() const {
      const auto value = getDouble(openstudio::Generator_MicroTurbineFields::ReferenceElectricalEfficiencyUsingLowerHeatingValue, true);
      OS_ASSERT(value);
      return *value;
    }

    bool
      GeneratorMicroTurbine_Impl::setReferenceElectricalEfficiencyUsingLowerHeatingValue(double referenceElectricalEfficiencyUsingLowerHeatingValue) {
      return setDouble(openstudio::Generator_MicroTurbineFields::ReferenceElectricalEfficiencyUsingLowerHeatingValue,
                       referenceElectricalEfficiencyUsingLowerHeatingValue);
    }

    double GeneratorMicroTurbine_Impl::referenceCombustionAirInletTemperature() const {
      if (auto value = getDouble(openstudio::Generator_MicroTurbineFields::ReferenceCombustionAirInletTemperature, false)) {
        return *value;
      }
      return 15.0;
    }

    bool GeneratorMicroTurbine_Impl::isReferenceCombustionAirInletTemperatureDefaulted() const {
      return isEmpty(openstudio::Generator_MicroTurbineFields::ReferenceCombustionAirInletTemperature);
    }

    bool GeneratorMicroTurbine_Impl::setReferenceCombustionAirInletTemperature(double referenceCombustionAirInletTemperature) {
      const bool result =
        setDouble(openstudio::Generator_MicroTurbineFields::ReferenceCombustionAirInletTemperature, referenceCombustionAirInletTemperature);
      OS_ASSERT(result);
      return result;
    }

    void GeneratorMicroTurbine_Impl::resetReferenceCombustionAirInletTemperature() {
      OS_ASSERT(setString(openstudio::Generator_MicroTurbineFields::ReferenceCombustionAirInletTemperature, ""));
    }

    double GeneratorMicroTurbine_Impl::referenceCombustionAirInletHumidityRatio() const {
      if (auto value = getDouble(openstudio::Generator_MicroTurbineFields::ReferenceCombustionAirInletHumidityRatio, false)) {
        return *value;
      }
      return 0.00638;
    }

    bool GeneratorMicroTurbine_Impl::isReferenceCombustionAirInletHumidityRatioDefaulted() const {
      return isEmpty(openstudio::Generator_MicroTurbineFields::ReferenceCombustionAirInletHumidityRatio);
    }

    bool GeneratorMicroTurbine_Impl::setReferenceCombustionAirInletHumidityRatio(double referenceCombustionAirInletHumidityRatio) {
      return setDouble(openstudio::Generator_MicroTurbineFields::ReferenceCombustionAirInletHumidityRatio, referenceCombustionAirInletHumidityRatio);
    }

    void GeneratorMicroTurbine_Impl::resetReferenceCombustionAirInletHumidityRatio() {
      OS_ASSERT(setString(openstudio::Generator_MicroTurbineFields::ReferenceCombustionAirInletHumidityRatio, ""));
    }

    double GeneratorMicroTurbine_Impl::referenceElevation() const {
      if (auto value = getDouble(openstudio::Generator_MicroTurbineFields::ReferenceElevation, false)) {
        return *value;
      }
      return 0.0;
    }

    bool GeneratorMicroTurbine_Impl::isReferenceElevationDefaulted() const {
      return isEmpty(openstudio::Generator_MicroTurbineFields::ReferenceElevation);
    }

    bool GeneratorMicroTurbine_Impl::setReferenceElevation(double referenceElevation) {
      return setDouble(openstudio::Generator_MicroTurbineFields::ReferenceElevation, referenceElevation);
    }

    void GeneratorMicroTurbine_Impl::resetReferenceElevation() {
      OS_ASSERT(setString(openstudio::Generator_MicroTurbineFields::ReferenceElevation, ""));
    }

    boost::optional<Curve> GeneratorMicroTurbine_Impl::electricalPowerFunctionofTemperatureandElevationCurve() const {
      return getObject<ModelObject>().getModelObjectTarget<Curve>(openstudio::Generator_MicroTurbineFields::ElectricalPowerFunctionofTemperatureandElevationCurveName);
    }

    bool GeneratorMicroTurbine_Impl::setElectricalPowerFunctionofTemperatureandElevationCurve(const Curve& curve) {
      if (curve.model() != model()) {
        LOG_FREE(Warn, "openstudio.epmodel.GeneratorMicroTurbine",
                 "Cannot set the electrical power function of temperature and elevation curve of " << briefDescription() << " because the curve belongs to a different model.");
        return false;
      }
      constexpr auto field = openstudio::Generator_MicroTurbineFields::ElectricalPowerFunctionofTemperatureandElevationCurveName;
      if (!model().canBeTarget(curve.handle(), iddObject().objectLists(field))) {
        LOG_FREE(Warn, "openstudio.epmodel.GeneratorMicroTurbine",
                 "Cannot set the electrical power function of temperature and elevation curve of " << briefDescription() << " because curve type '" << curve.iddObject().name()
                                          << "' is not accepted by that field.");
        return false;
      }
      return setPointer(field, curve.handle(), false);
    }

    boost::optional<Curve> GeneratorMicroTurbine_Impl::electricalEfficiencyFunctionofTemperatureCurve() const {
      return getObject<ModelObject>().getModelObjectTarget<Curve>(openstudio::Generator_MicroTurbineFields::ElectricalEfficiencyFunctionofTemperatureCurveName);
    }

    bool GeneratorMicroTurbine_Impl::setElectricalEfficiencyFunctionofTemperatureCurve(const Curve& curve) {
      if (curve.model() != model()) {
        LOG_FREE(Warn, "openstudio.epmodel.GeneratorMicroTurbine",
                 "Cannot set the electrical efficiency function of temperature curve of " << briefDescription() << " because the curve belongs to a different model.");
        return false;
      }
      constexpr auto field = openstudio::Generator_MicroTurbineFields::ElectricalEfficiencyFunctionofTemperatureCurveName;
      if (!model().canBeTarget(curve.handle(), iddObject().objectLists(field))) {
        LOG_FREE(Warn, "openstudio.epmodel.GeneratorMicroTurbine",
                 "Cannot set the electrical efficiency function of temperature curve of " << briefDescription() << " because curve type '" << curve.iddObject().name()
                                          << "' is not accepted by that field.");
        return false;
      }
      return setPointer(field, curve.handle(), false);
    }

    boost::optional<Curve> GeneratorMicroTurbine_Impl::electricalEfficiencyFunctionofPartLoadRatioCurve() const {
      return getObject<ModelObject>().getModelObjectTarget<Curve>(openstudio::Generator_MicroTurbineFields::ElectricalEfficiencyFunctionofPartLoadRatioCurveName);
    }

    bool GeneratorMicroTurbine_Impl::setElectricalEfficiencyFunctionofPartLoadRatioCurve(const Curve& curve) {
      if (curve.model() != model()) {
        LOG_FREE(Warn, "openstudio.epmodel.GeneratorMicroTurbine",
                 "Cannot set the electrical efficiency function of part load ratio curve of " << briefDescription() << " because the curve belongs to a different model.");
        return false;
      }
      constexpr auto field = openstudio::Generator_MicroTurbineFields::ElectricalEfficiencyFunctionofPartLoadRatioCurveName;
      if (!model().canBeTarget(curve.handle(), iddObject().objectLists(field))) {
        LOG_FREE(Warn, "openstudio.epmodel.GeneratorMicroTurbine",
                 "Cannot set the electrical efficiency function of part load ratio curve of " << briefDescription() << " because curve type '" << curve.iddObject().name()
                                          << "' is not accepted by that field.");
        return false;
      }
      return setPointer(field, curve.handle(), false);
    }

    std::string GeneratorMicroTurbine_Impl::fuelType() const {
      if (auto value = getString(openstudio::Generator_MicroTurbineFields::FuelType, false)) {
        if (!value->empty()) {
          return *value;
        }
      }
      return "NaturalGas";
    }

    bool GeneratorMicroTurbine_Impl::isFuelTypeDefaulted() const {
      return isEmpty(openstudio::Generator_MicroTurbineFields::FuelType);
    }

    bool GeneratorMicroTurbine_Impl::setFuelType(const std::string& fuelType) {
      return setString(openstudio::Generator_MicroTurbineFields::FuelType, fuelType);
    }

    void GeneratorMicroTurbine_Impl::resetFuelType() {
      OS_ASSERT(setString(openstudio::Generator_MicroTurbineFields::FuelType, ""));
    }

    double GeneratorMicroTurbine_Impl::fuelHigherHeatingValue() const {
      if (auto value = getDouble(openstudio::Generator_MicroTurbineFields::FuelHigherHeatingValue, false)) {
        return *value;
      }
      return 50000.0;
    }

    bool GeneratorMicroTurbine_Impl::isFuelHigherHeatingValueDefaulted() const {
      return isEmpty(openstudio::Generator_MicroTurbineFields::FuelHigherHeatingValue);
    }

    bool GeneratorMicroTurbine_Impl::setFuelHigherHeatingValue(double fuelHigherHeatingValue) {
      return setDouble(openstudio::Generator_MicroTurbineFields::FuelHigherHeatingValue, fuelHigherHeatingValue);
    }

    void GeneratorMicroTurbine_Impl::resetFuelHigherHeatingValue() {
      OS_ASSERT(setString(openstudio::Generator_MicroTurbineFields::FuelHigherHeatingValue, ""));
    }

    double GeneratorMicroTurbine_Impl::fuelLowerHeatingValue() const {
      if (auto value = getDouble(openstudio::Generator_MicroTurbineFields::FuelLowerHeatingValue, false)) {
        return *value;
      }
      return 45450.0;
    }

    bool GeneratorMicroTurbine_Impl::isFuelLowerHeatingValueDefaulted() const {
      return isEmpty(openstudio::Generator_MicroTurbineFields::FuelLowerHeatingValue);
    }

    bool GeneratorMicroTurbine_Impl::setFuelLowerHeatingValue(double fuelLowerHeatingValue) {
      return setDouble(openstudio::Generator_MicroTurbineFields::FuelLowerHeatingValue, fuelLowerHeatingValue);
    }

    void GeneratorMicroTurbine_Impl::resetFuelLowerHeatingValue() {
      OS_ASSERT(setString(openstudio::Generator_MicroTurbineFields::FuelLowerHeatingValue, ""));
    }

    double GeneratorMicroTurbine_Impl::standbyPower() const {
      if (auto value = getDouble(openstudio::Generator_MicroTurbineFields::StandbyPower, false)) {
        return *value;
      }
      return 0.0;
    }

    bool GeneratorMicroTurbine_Impl::isStandbyPowerDefaulted() const {
      return isEmpty(openstudio::Generator_MicroTurbineFields::StandbyPower);
    }

    bool GeneratorMicroTurbine_Impl::setStandbyPower(double standbyPower) {
      return setDouble(openstudio::Generator_MicroTurbineFields::StandbyPower, standbyPower);
    }

    void GeneratorMicroTurbine_Impl::resetStandbyPower() {
      OS_ASSERT(setString(openstudio::Generator_MicroTurbineFields::StandbyPower, ""));
    }

    double GeneratorMicroTurbine_Impl::ancillaryPower() const {
      if (auto value = getDouble(openstudio::Generator_MicroTurbineFields::AncillaryPower, false)) {
        return *value;
      }
      return 0.0;
    }

    bool GeneratorMicroTurbine_Impl::isAncillaryPowerDefaulted() const {
      return isEmpty(openstudio::Generator_MicroTurbineFields::AncillaryPower);
    }

    bool GeneratorMicroTurbine_Impl::setAncillaryPower(double ancillaryPower) {
      return setDouble(openstudio::Generator_MicroTurbineFields::AncillaryPower, ancillaryPower);
    }

    void GeneratorMicroTurbine_Impl::resetAncillaryPower() {
      OS_ASSERT(setString(openstudio::Generator_MicroTurbineFields::AncillaryPower, ""));
    }

    boost::optional<Curve> GeneratorMicroTurbine_Impl::ancillaryPowerFunctionofFuelInputCurve() const {
      return getObject<ModelObject>().getModelObjectTarget<Curve>(openstudio::Generator_MicroTurbineFields::AncillaryPowerFunctionofFuelInputCurveName);
    }

    bool GeneratorMicroTurbine_Impl::setAncillaryPowerFunctionofFuelInputCurve(const Curve& curve) {
      if (curve.model() != model()) {
        LOG_FREE(Warn, "openstudio.epmodel.GeneratorMicroTurbine",
                 "Cannot set the ancillary power function of fuel input curve of " << briefDescription() << " because the curve belongs to a different model.");
        return false;
      }
      constexpr auto field = openstudio::Generator_MicroTurbineFields::AncillaryPowerFunctionofFuelInputCurveName;
      if (!model().canBeTarget(curve.handle(), iddObject().objectLists(field))) {
        LOG_FREE(Warn, "openstudio.epmodel.GeneratorMicroTurbine",
                 "Cannot set the ancillary power function of fuel input curve of " << briefDescription() << " because curve type '" << curve.iddObject().name()
                                             << "' is not accepted by that field.");
        return false;
      }
      return setPointer(field, curve.handle(), false);
    }

    void GeneratorMicroTurbine_Impl::resetAncillaryPowerFunctionofFuelInputCurve() {
      const bool result = setPointer(openstudio::Generator_MicroTurbineFields::AncillaryPowerFunctionofFuelInputCurveName, Handle());
      OS_ASSERT(result);
    }

    boost::optional<double> GeneratorMicroTurbine_Impl::referenceExhaustAirMassFlowRate() const {
      return getDouble(openstudio::Generator_MicroTurbineFields::ReferenceExhaustAirMassFlowRate, true);
    }

    bool GeneratorMicroTurbine_Impl::setReferenceExhaustAirMassFlowRate(double referenceExhaustAirMassFlowRate) {
      return setDouble(openstudio::Generator_MicroTurbineFields::ReferenceExhaustAirMassFlowRate, referenceExhaustAirMassFlowRate);
    }

    void GeneratorMicroTurbine_Impl::resetReferenceExhaustAirMassFlowRate() {
      OS_ASSERT(setString(openstudio::Generator_MicroTurbineFields::ReferenceExhaustAirMassFlowRate, ""));
    }

    boost::optional<Curve> GeneratorMicroTurbine_Impl::exhaustAirFlowRateFunctionofTemperatureCurve() const {
      return getObject<ModelObject>().getModelObjectTarget<Curve>(openstudio::Generator_MicroTurbineFields::ExhaustAirFlowRateFunctionofTemperatureCurveName);
    }

    bool GeneratorMicroTurbine_Impl::setExhaustAirFlowRateFunctionofTemperatureCurve(const Curve& curve) {
      if (curve.model() != model()) {
        LOG_FREE(Warn, "openstudio.epmodel.GeneratorMicroTurbine",
                 "Cannot set the exhaust air flow rate function of temperature curve of " << briefDescription() << " because the curve belongs to a different model.");
        return false;
      }
      constexpr auto field = openstudio::Generator_MicroTurbineFields::ExhaustAirFlowRateFunctionofTemperatureCurveName;
      if (!model().canBeTarget(curve.handle(), iddObject().objectLists(field))) {
        LOG_FREE(Warn, "openstudio.epmodel.GeneratorMicroTurbine",
                 "Cannot set the exhaust air flow rate function of temperature curve of " << briefDescription() << " because curve type '" << curve.iddObject().name()
                                             << "' is not accepted by that field.");
        return false;
      }
      return setPointer(field, curve.handle(), false);
    }

    void GeneratorMicroTurbine_Impl::resetExhaustAirFlowRateFunctionofTemperatureCurve() {
      const bool result = setPointer(openstudio::Generator_MicroTurbineFields::ExhaustAirFlowRateFunctionofTemperatureCurveName, Handle());
      OS_ASSERT(result);
    }

    boost::optional<Curve> GeneratorMicroTurbine_Impl::exhaustAirFlowRateFunctionofPartLoadRatioCurve() const {
      return getObject<ModelObject>().getModelObjectTarget<Curve>(openstudio::Generator_MicroTurbineFields::ExhaustAirFlowRateFunctionofPartLoadRatioCurveName);
    }

    bool GeneratorMicroTurbine_Impl::setExhaustAirFlowRateFunctionofPartLoadRatioCurve(const Curve& curve) {
      if (curve.model() != model()) {
        LOG_FREE(Warn, "openstudio.epmodel.GeneratorMicroTurbine",
                 "Cannot set the exhaust air flow rate function of part load ratio curve of " << briefDescription() << " because the curve belongs to a different model.");
        return false;
      }
      constexpr auto field = openstudio::Generator_MicroTurbineFields::ExhaustAirFlowRateFunctionofPartLoadRatioCurveName;
      if (!model().canBeTarget(curve.handle(), iddObject().objectLists(field))) {
        LOG_FREE(Warn, "openstudio.epmodel.GeneratorMicroTurbine",
                 "Cannot set the exhaust air flow rate function of part load ratio curve of " << briefDescription() << " because curve type '" << curve.iddObject().name()
                                             << "' is not accepted by that field.");
        return false;
      }
      return setPointer(field, curve.handle(), false);
    }

    void GeneratorMicroTurbine_Impl::resetExhaustAirFlowRateFunctionofPartLoadRatioCurve() {
      const bool result = setPointer(openstudio::Generator_MicroTurbineFields::ExhaustAirFlowRateFunctionofPartLoadRatioCurveName, Handle());
      OS_ASSERT(result);
    }

    boost::optional<double> GeneratorMicroTurbine_Impl::nominalExhaustAirOutletTemperature() const {
      return getDouble(openstudio::Generator_MicroTurbineFields::NominalExhaustAirOutletTemperature, true);
    }

    bool GeneratorMicroTurbine_Impl::setNominalExhaustAirOutletTemperature(double nominalExhaustAirOutletTemperature) {
      const bool result = setDouble(openstudio::Generator_MicroTurbineFields::NominalExhaustAirOutletTemperature, nominalExhaustAirOutletTemperature);
      OS_ASSERT(result);
      return result;
    }

    void GeneratorMicroTurbine_Impl::resetNominalExhaustAirOutletTemperature() {
      OS_ASSERT(setString(openstudio::Generator_MicroTurbineFields::NominalExhaustAirOutletTemperature, ""));
    }

    boost::optional<Curve> GeneratorMicroTurbine_Impl::exhaustAirTemperatureFunctionofTemperatureCurve() const {
      return getObject<ModelObject>().getModelObjectTarget<Curve>(openstudio::Generator_MicroTurbineFields::ExhaustAirTemperatureFunctionofTemperatureCurveName);
    }

    bool GeneratorMicroTurbine_Impl::setExhaustAirTemperatureFunctionofTemperatureCurve(const Curve& curve) {
      if (curve.model() != model()) {
        LOG_FREE(Warn, "openstudio.epmodel.GeneratorMicroTurbine",
                 "Cannot set the exhaust air temperature function of temperature curve of " << briefDescription() << " because the curve belongs to a different model.");
        return false;
      }
      constexpr auto field = openstudio::Generator_MicroTurbineFields::ExhaustAirTemperatureFunctionofTemperatureCurveName;
      if (!model().canBeTarget(curve.handle(), iddObject().objectLists(field))) {
        LOG_FREE(Warn, "openstudio.epmodel.GeneratorMicroTurbine",
                 "Cannot set the exhaust air temperature function of temperature curve of " << briefDescription() << " because curve type '" << curve.iddObject().name()
                                             << "' is not accepted by that field.");
        return false;
      }
      return setPointer(field, curve.handle(), false);
    }

    void GeneratorMicroTurbine_Impl::resetExhaustAirTemperatureFunctionofTemperatureCurve() {
      const bool result = setPointer(openstudio::Generator_MicroTurbineFields::ExhaustAirTemperatureFunctionofTemperatureCurveName, Handle());
      OS_ASSERT(result);
    }

    boost::optional<Curve> GeneratorMicroTurbine_Impl::exhaustAirTemperatureFunctionofPartLoadRatioCurve() const {
      return getObject<ModelObject>().getModelObjectTarget<Curve>(openstudio::Generator_MicroTurbineFields::ExhaustAirTemperatureFunctionofPartLoadRatioCurveName);
    }

    bool GeneratorMicroTurbine_Impl::setExhaustAirTemperatureFunctionofPartLoadRatioCurve(const Curve& curve) {
      if (curve.model() != model()) {
        LOG_FREE(Warn, "openstudio.epmodel.GeneratorMicroTurbine",
                 "Cannot set the exhaust air temperature function of part load ratio curve of " << briefDescription() << " because the curve belongs to a different model.");
        return false;
      }
      constexpr auto field = openstudio::Generator_MicroTurbineFields::ExhaustAirTemperatureFunctionofPartLoadRatioCurveName;
      if (!model().canBeTarget(curve.handle(), iddObject().objectLists(field))) {
        LOG_FREE(Warn, "openstudio.epmodel.GeneratorMicroTurbine",
                 "Cannot set the exhaust air temperature function of part load ratio curve of " << briefDescription() << " because curve type '" << curve.iddObject().name()
                                             << "' is not accepted by that field.");
        return false;
      }
      return setPointer(field, curve.handle(), false);
    }

    void GeneratorMicroTurbine_Impl::resetExhaustAirTemperatureFunctionofPartLoadRatioCurve() {
      const bool result = setPointer(openstudio::Generator_MicroTurbineFields::ExhaustAirTemperatureFunctionofPartLoadRatioCurveName, Handle());
      OS_ASSERT(result);
    }

    std::vector<std::string> GeneratorMicroTurbine_Impl::validFuelTypeValues() const {
      return openstudio::epmodel::GeneratorMicroTurbine::validFuelTypeValues();
    }

    boost::optional<double> GeneratorMicroTurbine_Impl::ratedElectricPowerOutput() const {
      // The field is required with no default, so it is blank on a new object
      return getDouble(openstudio::Generator_MicroTurbineFields::ReferenceElectricalPowerOutput, true);
    }

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio
