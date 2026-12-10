/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "ParentObject/ElectricLoadCenterStorageConverter.hpp"
#include "ParentObject/ElectricLoadCenterStorageConverter_Impl.hpp"

#include "Curve/Curve.hpp"
#include "Curve/Curve_Impl.hpp"
#include "HVACComponent/ThermalZone.hpp"
#include "HVACComponent/ThermalZone_Impl.hpp"
#include "Model.hpp"
#include "ParentObject/ElectricLoadCenterDistribution.hpp"
#include "ParentObject/ElectricLoadCenterDistribution_Impl.hpp"
#include "Schedule/Schedule.hpp"
#include "Schedule/Schedule_Impl.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/idd/ElectricLoadCenter_Storage_Converter_FieldEnums.hxx>
#include <utilities/idd/IddEnums.hxx>
#include <utilities/idd/IddFactory.hxx>
#include <utilities/idd/IddObject.hpp>

namespace openstudio {
namespace epmodel {

  ElectricLoadCenterStorageConverter::ElectricLoadCenterStorageConverter(const Model& model)
    : ParentObject(ElectricLoadCenterStorageConverter::iddObjectType(), model) {
    const bool ok = setSimpleFixedEfficiency(0.95);
    OS_ASSERT(ok);
  }

  ElectricLoadCenterStorageConverter::ElectricLoadCenterStorageConverter(std::shared_ptr<detail::ElectricLoadCenterStorageConverter_Impl> impl)
    : ParentObject(std::move(impl)) {}

  IddObjectType ElectricLoadCenterStorageConverter::iddObjectType() {
    return IddObjectType::ElectricLoadCenter_Storage_Converter;
  }

  std::vector<std::string> ElectricLoadCenterStorageConverter::powerConversionEfficiencyMethodValues() {
    return getIddKeyNames(IddFactory::instance().getObject(iddObjectType()).get(),
                          openstudio::ElectricLoadCenter_Storage_ConverterFields::PowerConversionEfficiencyMethod);
  }

  boost::optional<ElectricLoadCenterDistribution> ElectricLoadCenterStorageConverter::electricLoadCenterDistribution() const {
    return getImpl<detail::ElectricLoadCenterStorageConverter_Impl>()->electricLoadCenterDistribution();
  }

  Schedule ElectricLoadCenterStorageConverter::availabilitySchedule() const {
    return getImpl<detail::ElectricLoadCenterStorageConverter_Impl>()->availabilitySchedule();
  }

  bool ElectricLoadCenterStorageConverter::isAvailabilityScheduleDefaulted() const {
    return getImpl<detail::ElectricLoadCenterStorageConverter_Impl>()->isAvailabilityScheduleDefaulted();
  }

  bool ElectricLoadCenterStorageConverter::setAvailabilitySchedule(Schedule& schedule) {
    return getImpl<detail::ElectricLoadCenterStorageConverter_Impl>()->setAvailabilitySchedule(schedule);
  }

  void ElectricLoadCenterStorageConverter::resetAvailabilitySchedule() {
    getImpl<detail::ElectricLoadCenterStorageConverter_Impl>()->resetAvailabilitySchedule();
  }

  std::string ElectricLoadCenterStorageConverter::powerConversionEfficiencyMethod() const {
    return getImpl<detail::ElectricLoadCenterStorageConverter_Impl>()->powerConversionEfficiencyMethod();
  }

  boost::optional<double> ElectricLoadCenterStorageConverter::simpleFixedEfficiency() const {
    return getImpl<detail::ElectricLoadCenterStorageConverter_Impl>()->simpleFixedEfficiency();
  }

  bool ElectricLoadCenterStorageConverter::setSimpleFixedEfficiency(double simpleFixedEfficiency) {
    return getImpl<detail::ElectricLoadCenterStorageConverter_Impl>()->setSimpleFixedEfficiency(simpleFixedEfficiency);
  }

  boost::optional<double> ElectricLoadCenterStorageConverter::designMaximumContinuousInputPower() const {
    return getImpl<detail::ElectricLoadCenterStorageConverter_Impl>()->designMaximumContinuousInputPower();
  }

  bool ElectricLoadCenterStorageConverter::setDesignMaximumContinuousInputPower(double designMaximumContinuousInputPower) {
    return getImpl<detail::ElectricLoadCenterStorageConverter_Impl>()->setDesignMaximumContinuousInputPower(designMaximumContinuousInputPower);
  }

  boost::optional<Curve> ElectricLoadCenterStorageConverter::efficiencyFunctionofPowerCurve() const {
    return getImpl<detail::ElectricLoadCenterStorageConverter_Impl>()->efficiencyFunctionofPowerCurve();
  }

  bool ElectricLoadCenterStorageConverter::setEfficiencyFunctionofPowerCurve(const Curve& efficiencyFunctionofPowerCurve) {
    return getImpl<detail::ElectricLoadCenterStorageConverter_Impl>()->setEfficiencyFunctionofPowerCurve(efficiencyFunctionofPowerCurve);
  }

  double ElectricLoadCenterStorageConverter::ancillaryPowerConsumedInStandby() const {
    return getImpl<detail::ElectricLoadCenterStorageConverter_Impl>()->ancillaryPowerConsumedInStandby();
  }

  bool ElectricLoadCenterStorageConverter::isAncillaryPowerConsumedInStandbyDefaulted() const {
    return getImpl<detail::ElectricLoadCenterStorageConverter_Impl>()->isAncillaryPowerConsumedInStandbyDefaulted();
  }

  bool ElectricLoadCenterStorageConverter::setAncillaryPowerConsumedInStandby(double ancillaryPowerConsumedInStandby) {
    return getImpl<detail::ElectricLoadCenterStorageConverter_Impl>()->setAncillaryPowerConsumedInStandby(ancillaryPowerConsumedInStandby);
  }

  void ElectricLoadCenterStorageConverter::resetAncillaryPowerConsumedInStandby() {
    getImpl<detail::ElectricLoadCenterStorageConverter_Impl>()->resetAncillaryPowerConsumedInStandby();
  }

  boost::optional<ThermalZone> ElectricLoadCenterStorageConverter::thermalZone() const {
    return getImpl<detail::ElectricLoadCenterStorageConverter_Impl>()->thermalZone();
  }

  bool ElectricLoadCenterStorageConverter::setThermalZone(const ThermalZone& thermalZone) {
    return getImpl<detail::ElectricLoadCenterStorageConverter_Impl>()->setThermalZone(thermalZone);
  }

  void ElectricLoadCenterStorageConverter::resetThermalZone() {
    getImpl<detail::ElectricLoadCenterStorageConverter_Impl>()->resetThermalZone();
  }

  double ElectricLoadCenterStorageConverter::radiativeFraction() const {
    return getImpl<detail::ElectricLoadCenterStorageConverter_Impl>()->radiativeFraction();
  }

  bool ElectricLoadCenterStorageConverter::isRadiativeFractionDefaulted() const {
    return getImpl<detail::ElectricLoadCenterStorageConverter_Impl>()->isRadiativeFractionDefaulted();
  }

  bool ElectricLoadCenterStorageConverter::setRadiativeFraction(double radiativeFraction) {
    return getImpl<detail::ElectricLoadCenterStorageConverter_Impl>()->setRadiativeFraction(radiativeFraction);
  }

  void ElectricLoadCenterStorageConverter::resetRadiativeFraction() {
    getImpl<detail::ElectricLoadCenterStorageConverter_Impl>()->resetRadiativeFraction();
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    boost::optional<ElectricLoadCenterDistribution> ElectricLoadCenterStorageConverter_Impl::electricLoadCenterDistribution() const {
      // Like Model, a converter shared by several load centers has no single owner
      const auto loadCenters = getObject<ModelObject>().getModelObjectSources<ElectricLoadCenterDistribution>();
      if (loadCenters.size() == 1) {
        return loadCenters.front();
      }
      return boost::none;
    }

    Schedule ElectricLoadCenterStorageConverter_Impl::availabilitySchedule() const {
      // A blank field means always on, so return the always-on schedule like Model
      if (auto schedule = getObject<ModelObject>().getModelObjectTarget<Schedule>(openstudio::ElectricLoadCenter_Storage_ConverterFields::AvailabilityScheduleName)) {
        return *schedule;
      }
      return model().alwaysOnDiscreteSchedule();
    }

    bool ElectricLoadCenterStorageConverter_Impl::isAvailabilityScheduleDefaulted() const {
      return isEmpty(openstudio::ElectricLoadCenter_Storage_ConverterFields::AvailabilityScheduleName);
    }

    bool ElectricLoadCenterStorageConverter_Impl::setAvailabilitySchedule(Schedule& schedule) {
      return setSchedule(openstudio::ElectricLoadCenter_Storage_ConverterFields::AvailabilityScheduleName, "ElectricLoadCenterStorageConverter", "Availability", schedule);
    }

    void ElectricLoadCenterStorageConverter_Impl::resetAvailabilitySchedule() {
      const bool result = setPointer(openstudio::ElectricLoadCenter_Storage_ConverterFields::AvailabilityScheduleName, Handle());
      OS_ASSERT(result);
    }

    std::string ElectricLoadCenterStorageConverter_Impl::powerConversionEfficiencyMethod() const {
      const auto value = getString(openstudio::ElectricLoadCenter_Storage_ConverterFields::PowerConversionEfficiencyMethod, true);
      OS_ASSERT(value);
      return *value;
    }

    boost::optional<double> ElectricLoadCenterStorageConverter_Impl::simpleFixedEfficiency() const {
      return getDouble(openstudio::ElectricLoadCenter_Storage_ConverterFields::SimpleFixedEfficiency, false);
    }

    bool ElectricLoadCenterStorageConverter_Impl::setSimpleFixedEfficiency(double simpleFixedEfficiency) {
      bool result = setDouble(openstudio::ElectricLoadCenter_Storage_ConverterFields::SimpleFixedEfficiency, simpleFixedEfficiency);
      if (result) {
        result = setString(openstudio::ElectricLoadCenter_Storage_ConverterFields::PowerConversionEfficiencyMethod, "SimpleFixed");
        OS_ASSERT(result);
        result = setString(openstudio::ElectricLoadCenter_Storage_ConverterFields::DesignMaximumContinuousInputPower, "");
        OS_ASSERT(result);
        result = setString(openstudio::ElectricLoadCenter_Storage_ConverterFields::EfficiencyFunctionofPowerCurveName, "");
        OS_ASSERT(result);
      }
      return result;
    }

    boost::optional<double> ElectricLoadCenterStorageConverter_Impl::designMaximumContinuousInputPower() const {
      return getDouble(openstudio::ElectricLoadCenter_Storage_ConverterFields::DesignMaximumContinuousInputPower, true);
    }

    bool ElectricLoadCenterStorageConverter_Impl::setDesignMaximumContinuousInputPower(double designMaximumContinuousInputPower) {
      bool result =
        setDouble(openstudio::ElectricLoadCenter_Storage_ConverterFields::DesignMaximumContinuousInputPower, designMaximumContinuousInputPower);
      if (result) {
        result = setString(openstudio::ElectricLoadCenter_Storage_ConverterFields::PowerConversionEfficiencyMethod, "FunctionOfPower");
        OS_ASSERT(result);
        result = setString(openstudio::ElectricLoadCenter_Storage_ConverterFields::SimpleFixedEfficiency, "");
        OS_ASSERT(result);
      }
      return result;
    }

    boost::optional<Curve> ElectricLoadCenterStorageConverter_Impl::efficiencyFunctionofPowerCurve() const {
      return getObject<ModelObject>().getModelObjectTarget<Curve>(openstudio::ElectricLoadCenter_Storage_ConverterFields::EfficiencyFunctionofPowerCurveName);
    }

    bool ElectricLoadCenterStorageConverter_Impl::setEfficiencyFunctionofPowerCurve(const Curve& efficiencyFunctionofPowerCurve) {
      if (efficiencyFunctionofPowerCurve.model() != model()) {
        LOG(Warn, "Cannot set the efficiency function of power curve of " << briefDescription()
                                                                             << " because the curve belongs to a different model.");
        return false;
      }
      constexpr auto field = openstudio::ElectricLoadCenter_Storage_ConverterFields::EfficiencyFunctionofPowerCurveName;
      if (!model().canBeTarget(efficiencyFunctionofPowerCurve.handle(), iddObject().objectLists(field))) {
        LOG(Warn, "Cannot set the efficiency function of power curve of " << briefDescription() << " because curve type '"
                                                                             << efficiencyFunctionofPowerCurve.iddObject().name()
                                                                             << "' is not accepted by that field.");
        return false;
      }
      bool result = setPointer(field, efficiencyFunctionofPowerCurve.handle(), false);
      if (result) {
        // Like Model, choosing a curve switches the method and clears the fixed efficiency
        result = setString(openstudio::ElectricLoadCenter_Storage_ConverterFields::PowerConversionEfficiencyMethod, "FunctionOfPower");
        OS_ASSERT(result);
        result = setString(openstudio::ElectricLoadCenter_Storage_ConverterFields::SimpleFixedEfficiency, "");
        OS_ASSERT(result);
      }
      return result;
    }

    double ElectricLoadCenterStorageConverter_Impl::ancillaryPowerConsumedInStandby() const {
      // The EnergyPlus IDD has no default for this field, so report Model's IDD default (EnergyPlus treats it as 0 when blank)
      if (auto value = getDouble(openstudio::ElectricLoadCenter_Storage_ConverterFields::AncillaryPowerConsumedInStandby, true)) {
        return *value;
      }
      return 0.0;
    }

    bool ElectricLoadCenterStorageConverter_Impl::isAncillaryPowerConsumedInStandbyDefaulted() const {
      return isEmpty(openstudio::ElectricLoadCenter_Storage_ConverterFields::AncillaryPowerConsumedInStandby);
    }

    bool ElectricLoadCenterStorageConverter_Impl::setAncillaryPowerConsumedInStandby(double ancillaryPowerConsumedInStandby) {
      const bool result =
        setDouble(openstudio::ElectricLoadCenter_Storage_ConverterFields::AncillaryPowerConsumedInStandby, ancillaryPowerConsumedInStandby);
      OS_ASSERT(result);
      return result;
    }

    void ElectricLoadCenterStorageConverter_Impl::resetAncillaryPowerConsumedInStandby() {
      OS_ASSERT(setString(openstudio::ElectricLoadCenter_Storage_ConverterFields::AncillaryPowerConsumedInStandby, ""));
    }

    boost::optional<ThermalZone> ElectricLoadCenterStorageConverter_Impl::thermalZone() const {
      return getObject<ModelObject>().getModelObjectTarget<ThermalZone>(openstudio::ElectricLoadCenter_Storage_ConverterFields::ZoneName);
    }

    bool ElectricLoadCenterStorageConverter_Impl::setThermalZone(const ThermalZone& thermalZone) {
      if (thermalZone.model() != model()) {
        LOG(Warn, "Cannot set the zone of " << briefDescription() << " because " << thermalZone.briefDescription()
                                            << " belongs to a different model.");
        return false;
      }
      return setPointer(openstudio::ElectricLoadCenter_Storage_ConverterFields::ZoneName, thermalZone.handle());
    }

    void ElectricLoadCenterStorageConverter_Impl::resetThermalZone() {
      const bool result = setPointer(openstudio::ElectricLoadCenter_Storage_ConverterFields::ZoneName, Handle());
      OS_ASSERT(result);
    }

    double ElectricLoadCenterStorageConverter_Impl::radiativeFraction() const {
      // The EnergyPlus IDD has no default for this field, so report Model's IDD default (EnergyPlus treats it as 0 when blank)
      if (auto value = getDouble(openstudio::ElectricLoadCenter_Storage_ConverterFields::RadiativeFraction, true)) {
        return *value;
      }
      return 0.0;
    }

    bool ElectricLoadCenterStorageConverter_Impl::isRadiativeFractionDefaulted() const {
      return isEmpty(openstudio::ElectricLoadCenter_Storage_ConverterFields::RadiativeFraction);
    }

    bool ElectricLoadCenterStorageConverter_Impl::setRadiativeFraction(double radiativeFraction) {
      const bool result = setDouble(openstudio::ElectricLoadCenter_Storage_ConverterFields::RadiativeFraction, radiativeFraction);
      OS_ASSERT(result);
      return result;
    }

    void ElectricLoadCenterStorageConverter_Impl::resetRadiativeFraction() {
      OS_ASSERT(setString(openstudio::ElectricLoadCenter_Storage_ConverterFields::RadiativeFraction, ""));
    }

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio
