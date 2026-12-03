/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "RefrigerationTranscriticalSystem.hpp"
#include "RefrigerationTranscriticalSystem_Impl.hpp"
#include "HVACComponent/ThermalZone.hpp"
#include "HVACComponent/ThermalZone_Impl.hpp"
#include "ModelObject/FluidPropertiesName.hpp"

#include "Model.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/core/Logger.hpp>
#include <utilities/idd/Refrigeration_TranscriticalSystem_FieldEnums.hxx>
#include <utilities/idd/IddEnums.hxx>
#include <utilities/idd/IddFactory.hxx>
#include <utilities/idf/IdfObject_Impl.hpp>

namespace openstudio {
namespace epmodel {

  RefrigerationTranscriticalSystem::RefrigerationTranscriticalSystem(const Model& model)
    : ModelObject(RefrigerationTranscriticalSystem::iddObjectType(), model) {
    OS_ASSERT(getImpl<detail::RefrigerationTranscriticalSystem_Impl>());

    FluidPropertiesName fluid(model);
    OS_ASSERT(!fluid.fluidTypeValues().empty());
    OS_ASSERT(fluid.setFluidName("R744"));
    OS_ASSERT(fluid.setFluidType(fluid.fluidTypeValues().front()));

    // NOTE: [model-parity-override] Receiver Pressure: Model 3500000.0, E+ default 4000000
    OS_ASSERT(setReceiverPressure(3500000.0));
    OS_ASSERT(setSubcoolerEffectiveness(0.4));
    OS_ASSERT(setRefrigerationSystemWorkingFluidType(fluid.fluidName()));
    OS_ASSERT(setSumUASuctionPipingforMediumTemperatureLoads(0.0));
    OS_ASSERT(setSumUASuctionPipingforLowTemperatureLoads(0.0));
  }

  RefrigerationTranscriticalSystem::RefrigerationTranscriticalSystem(std::shared_ptr<detail::RefrigerationTranscriticalSystem_Impl> impl)
    : ModelObject(std::move(impl)) {}

  IddObjectType RefrigerationTranscriticalSystem::iddObjectType() {
    return IddObjectType::Refrigeration_TranscriticalSystem;
  }

  std::vector<std::string> RefrigerationTranscriticalSystem::refrigerationSystemWorkingFluidTypeValues() {
    return getIddKeyNames(IddFactory::instance().getObject(iddObjectType()).get(),
                          openstudio::Refrigeration_TranscriticalSystemFields::RefrigerationSystemWorkingFluidType);
  }

  double RefrigerationTranscriticalSystem::receiverPressure() const {
    return getImpl<detail::RefrigerationTranscriticalSystem_Impl>()->receiverPressure();
  }

  bool RefrigerationTranscriticalSystem::isReceiverPressureDefaulted() const {
    return getImpl<detail::RefrigerationTranscriticalSystem_Impl>()->isReceiverPressureDefaulted();
  }

  bool RefrigerationTranscriticalSystem::setReceiverPressure(double receiverPressure) {
    return getImpl<detail::RefrigerationTranscriticalSystem_Impl>()->setReceiverPressure(receiverPressure);
  }

  void RefrigerationTranscriticalSystem::resetReceiverPressure() {
    getImpl<detail::RefrigerationTranscriticalSystem_Impl>()->resetReceiverPressure();
  }

  double RefrigerationTranscriticalSystem::subcoolerEffectiveness() const {
    return getImpl<detail::RefrigerationTranscriticalSystem_Impl>()->subcoolerEffectiveness();
  }

  bool RefrigerationTranscriticalSystem::isSubcoolerEffectivenessDefaulted() const {
    return getImpl<detail::RefrigerationTranscriticalSystem_Impl>()->isSubcoolerEffectivenessDefaulted();
  }

  bool RefrigerationTranscriticalSystem::setSubcoolerEffectiveness(double subcoolerEffectiveness) {
    return getImpl<detail::RefrigerationTranscriticalSystem_Impl>()->setSubcoolerEffectiveness(subcoolerEffectiveness);
  }

  void RefrigerationTranscriticalSystem::resetSubcoolerEffectiveness() {
    getImpl<detail::RefrigerationTranscriticalSystem_Impl>()->resetSubcoolerEffectiveness();
  }

  std::string RefrigerationTranscriticalSystem::refrigerationSystemWorkingFluidType() const {
    return getImpl<detail::RefrigerationTranscriticalSystem_Impl>()->refrigerationSystemWorkingFluidType();
  }

  bool RefrigerationTranscriticalSystem::setRefrigerationSystemWorkingFluidType(const std::string& refrigerationSystemWorkingFluidType) {
    return getImpl<detail::RefrigerationTranscriticalSystem_Impl>()->setRefrigerationSystemWorkingFluidType(refrigerationSystemWorkingFluidType);
  }

  double RefrigerationTranscriticalSystem::sumUASuctionPipingforMediumTemperatureLoads() const {
    return getImpl<detail::RefrigerationTranscriticalSystem_Impl>()->sumUASuctionPipingforMediumTemperatureLoads();
  }

  bool RefrigerationTranscriticalSystem::isSumUASuctionPipingforMediumTemperatureLoadsDefaulted() const {
    return getImpl<detail::RefrigerationTranscriticalSystem_Impl>()->isSumUASuctionPipingforMediumTemperatureLoadsDefaulted();
  }

  bool RefrigerationTranscriticalSystem::setSumUASuctionPipingforMediumTemperatureLoads(double sumUASuctionPipingforMediumTemperatureLoads) {
    return getImpl<detail::RefrigerationTranscriticalSystem_Impl>()->setSumUASuctionPipingforMediumTemperatureLoads(
      sumUASuctionPipingforMediumTemperatureLoads);
  }

  void RefrigerationTranscriticalSystem::resetSumUASuctionPipingforMediumTemperatureLoads() {
    getImpl<detail::RefrigerationTranscriticalSystem_Impl>()->resetSumUASuctionPipingforMediumTemperatureLoads();
  }

  boost::optional<ThermalZone> RefrigerationTranscriticalSystem::mediumTemperatureSuctionPipingZone() const {
    return getImpl<detail::RefrigerationTranscriticalSystem_Impl>()->mediumTemperatureSuctionPipingZone();
  }

  bool RefrigerationTranscriticalSystem::setMediumTemperatureSuctionPipingZone(const ThermalZone& thermalZone) {
    return getImpl<detail::RefrigerationTranscriticalSystem_Impl>()->setMediumTemperatureSuctionPipingZone(thermalZone);
  }

  void RefrigerationTranscriticalSystem::resetMediumTemperatureSuctionPipingZone() {
    getImpl<detail::RefrigerationTranscriticalSystem_Impl>()->resetMediumTemperatureSuctionPipingZone();
  }

  double RefrigerationTranscriticalSystem::sumUASuctionPipingforLowTemperatureLoads() const {
    return getImpl<detail::RefrigerationTranscriticalSystem_Impl>()->sumUASuctionPipingforLowTemperatureLoads();
  }

  bool RefrigerationTranscriticalSystem::isSumUASuctionPipingforLowTemperatureLoadsDefaulted() const {
    return getImpl<detail::RefrigerationTranscriticalSystem_Impl>()->isSumUASuctionPipingforLowTemperatureLoadsDefaulted();
  }

  bool RefrigerationTranscriticalSystem::setSumUASuctionPipingforLowTemperatureLoads(double sumUASuctionPipingforLowTemperatureLoads) {
    return getImpl<detail::RefrigerationTranscriticalSystem_Impl>()->setSumUASuctionPipingforLowTemperatureLoads(
      sumUASuctionPipingforLowTemperatureLoads);
  }

  void RefrigerationTranscriticalSystem::resetSumUASuctionPipingforLowTemperatureLoads() {
    getImpl<detail::RefrigerationTranscriticalSystem_Impl>()->resetSumUASuctionPipingforLowTemperatureLoads();
  }

  boost::optional<ThermalZone> RefrigerationTranscriticalSystem::lowTemperatureSuctionPipingZone() const {
    return getImpl<detail::RefrigerationTranscriticalSystem_Impl>()->lowTemperatureSuctionPipingZone();
  }

  bool RefrigerationTranscriticalSystem::setLowTemperatureSuctionPipingZone(const ThermalZone& thermalZone) {
    return getImpl<detail::RefrigerationTranscriticalSystem_Impl>()->setLowTemperatureSuctionPipingZone(thermalZone);
  }

  void RefrigerationTranscriticalSystem::resetLowTemperatureSuctionPipingZone() {
    getImpl<detail::RefrigerationTranscriticalSystem_Impl>()->resetLowTemperatureSuctionPipingZone();
  }

  std::string RefrigerationTranscriticalSystem::endUseSubcategory() const {
    return getImpl<detail::RefrigerationTranscriticalSystem_Impl>()->endUseSubcategory();
  }

  bool RefrigerationTranscriticalSystem::isEndUseSubcategoryDefaulted() const {
    return getImpl<detail::RefrigerationTranscriticalSystem_Impl>()->isEndUseSubcategoryDefaulted();
  }

  bool RefrigerationTranscriticalSystem::setEndUseSubcategory(const std::string& endUseSubcategory) {
    return getImpl<detail::RefrigerationTranscriticalSystem_Impl>()->setEndUseSubcategory(endUseSubcategory);
  }

  void RefrigerationTranscriticalSystem::resetEndUseSubcategory() {
    getImpl<detail::RefrigerationTranscriticalSystem_Impl>()->resetEndUseSubcategory();
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    const std::vector<std::string>& RefrigerationTranscriticalSystem_Impl::outputVariableNames() const {
      static const std::vector<std::string> result{"Refrigeration Transcritical System Total High Pressure Compressor Electricity Rate",
                                                   "Refrigeration Transcritical System Total High Pressure Compressor Electricity Energy",
                                                   "Refrigeration Transcritical System Low Pressure Compressor Electricity Rate",
                                                   "Refrigeration Transcritical System Low Pressure Compressor Electricity Energy",
                                                   "Refrigeration Transcritical System Total Compressor Electricity Energy",
                                                   "Refrigeration Transcritical System Average COP",
                                                   "Refrigeration Transcritical System Medium Temperature Cases and Walk Ins Heat Transfer Rate",
                                                   "Refrigeration Transcritical System Medium Temperature Cases and Walk Ins Heat Transfer Energy",
                                                   "Refrigeration Transcritical System Low Temperature Cases and Walk Ins Heat Transfer Rate",
                                                   "Refrigeration Transcritical System Low Temperature Cases and Walk Ins Heat Transfer Energy",
                                                   "Refrigeration Transcritical System Total Cases and Walk Ins Heat Transfer Energy",
                                                   "Refrigeration Transcritical System Medium Temperature Suction Pipe Heat Transfer Rate",
                                                   "Refrigeration Transcritical System Medium Temperature Suction Pipe Heat Transfer Energy",
                                                   "Refrigeration Transcritical System Low Temperature Suction Pipe Heat Transfer Rate",
                                                   "Refrigeration Transcritical System Low Temperature Suction Pipe Heat Transfer Energy",
                                                   "Refrigeration Transcritical System High Pressure Compressor Heat Transfer Rate",
                                                   "Refrigeration Transcritical System High Pressure Compressor Heat Transfer Energy",
                                                   "Refrigeration Transcritical System Low Pressure Compressor Heat Transfer Rate",
                                                   "Refrigeration Transcritical System Low Pressure Compressor Heat Transfer Energy",
                                                   "Refrigeration Transcritical System Net Rejected Heat Transfer Rate",
                                                   "Refrigeration Transcritical System Net Rejected Heat Transfer Energy",
                                                   "Refrigeration Transcritical System Estimated Refrigerant Inventory Mass",
                                                   "Refrigeration Transcritical System Refrigerant Mass Flow Rate",
                                                   "Refrigeration Transcritical System Medium Temperature Evaporating Temperature",
                                                   "Refrigeration Transcritical System Medium Temperature Suction Temperature",
                                                   "Refrigeration Transcritical System Low Temperature Evaporating Temperature",
                                                   "Refrigeration Transcritical System Low Temperature Suction Temperature"};
      return result;
    }

    double RefrigerationTranscriticalSystem_Impl::receiverPressure() const {
      boost::optional<double> value = getDouble(openstudio::Refrigeration_TranscriticalSystemFields::ReceiverPressure, true);
      OS_ASSERT(value);
      return value.get();
    }

    bool RefrigerationTranscriticalSystem_Impl::isReceiverPressureDefaulted() const {
      return isEmpty(openstudio::Refrigeration_TranscriticalSystemFields::ReceiverPressure);
    }

    bool RefrigerationTranscriticalSystem_Impl::setReceiverPressure(double receiverPressure) {
      bool result = setDouble(openstudio::Refrigeration_TranscriticalSystemFields::ReceiverPressure, receiverPressure);
      OS_ASSERT(result);
      return result;
    }

    void RefrigerationTranscriticalSystem_Impl::resetReceiverPressure() {
      bool result = setString(openstudio::Refrigeration_TranscriticalSystemFields::ReceiverPressure, "");
      OS_ASSERT(result);
    }

    double RefrigerationTranscriticalSystem_Impl::subcoolerEffectiveness() const {
      boost::optional<double> value = getDouble(openstudio::Refrigeration_TranscriticalSystemFields::SubcoolerEffectiveness, true);
      OS_ASSERT(value);
      return value.get();
    }

    bool RefrigerationTranscriticalSystem_Impl::isSubcoolerEffectivenessDefaulted() const {
      return isEmpty(openstudio::Refrigeration_TranscriticalSystemFields::SubcoolerEffectiveness);
    }

    bool RefrigerationTranscriticalSystem_Impl::setSubcoolerEffectiveness(double subcoolerEffectiveness) {
      bool result = setDouble(openstudio::Refrigeration_TranscriticalSystemFields::SubcoolerEffectiveness, subcoolerEffectiveness);
      OS_ASSERT(result);
      return result;
    }

    void RefrigerationTranscriticalSystem_Impl::resetSubcoolerEffectiveness() {
      bool result = setString(openstudio::Refrigeration_TranscriticalSystemFields::SubcoolerEffectiveness, "");
      OS_ASSERT(result);
    }

    std::string RefrigerationTranscriticalSystem_Impl::refrigerationSystemWorkingFluidType() const {
      boost::optional<std::string> value = getString(openstudio::Refrigeration_TranscriticalSystemFields::RefrigerationSystemWorkingFluidType, true);
      OS_ASSERT(value);
      return value.get();
    }

    bool RefrigerationTranscriticalSystem_Impl::setRefrigerationSystemWorkingFluidType(const std::string& refrigerationSystemWorkingFluidType) {
      return setString(openstudio::Refrigeration_TranscriticalSystemFields::RefrigerationSystemWorkingFluidType, refrigerationSystemWorkingFluidType);
    }

    double RefrigerationTranscriticalSystem_Impl::sumUASuctionPipingforMediumTemperatureLoads() const {
      boost::optional<double> value =
        getDouble(openstudio::Refrigeration_TranscriticalSystemFields::SumUASuctionPipingforMediumTemperatureLoads, true);
      OS_ASSERT(value);
      return value.get();
    }

    bool RefrigerationTranscriticalSystem_Impl::isSumUASuctionPipingforMediumTemperatureLoadsDefaulted() const {
      return isEmpty(openstudio::Refrigeration_TranscriticalSystemFields::SumUASuctionPipingforMediumTemperatureLoads);
    }

    bool RefrigerationTranscriticalSystem_Impl::setSumUASuctionPipingforMediumTemperatureLoads(double sumUASuctionPipingforMediumTemperatureLoads) {
      bool result = setDouble(openstudio::Refrigeration_TranscriticalSystemFields::SumUASuctionPipingforMediumTemperatureLoads,
                              sumUASuctionPipingforMediumTemperatureLoads);
      OS_ASSERT(result);
      return result;
    }

    void RefrigerationTranscriticalSystem_Impl::resetSumUASuctionPipingforMediumTemperatureLoads() {
      bool result = setString(openstudio::Refrigeration_TranscriticalSystemFields::SumUASuctionPipingforMediumTemperatureLoads, "");
      OS_ASSERT(result);
    }

    boost::optional<ThermalZone> RefrigerationTranscriticalSystem_Impl::mediumTemperatureSuctionPipingZone() const {
      return getObject<ModelObject>().getModelObjectTarget<ThermalZone>(
        openstudio::Refrigeration_TranscriticalSystemFields::MediumTemperatureSuctionPipingZoneName);
    }

    bool RefrigerationTranscriticalSystem_Impl::setMediumTemperatureSuctionPipingZone(const ThermalZone& thermalZone) {
      constexpr auto field = openstudio::Refrigeration_TranscriticalSystemFields::MediumTemperatureSuctionPipingZoneName;
      if (thermalZone.model() != model()) {
        LOG_FREE(Warn, "openstudio.epmodel.RefrigerationTranscriticalSystem",
                 "Cannot set the medium-temperature suction-piping zone because it belongs to a different model.");
        return false;
      }
      if (!model().canBeTarget(thermalZone.handle(), iddObject().objectLists(field))) {
        LOG_FREE(Warn, "openstudio.epmodel.RefrigerationTranscriticalSystem",
                 "Cannot set the medium-temperature suction-piping zone because ThermalZone is not accepted by the field.");
        return false;
      }
      return setPointer(field, thermalZone.handle(), false);
    }

    void RefrigerationTranscriticalSystem_Impl::resetMediumTemperatureSuctionPipingZone() {
      constexpr auto field = openstudio::Refrigeration_TranscriticalSystemFields::MediumTemperatureSuctionPipingZoneName;
      OS_ASSERT(setPointer(field, Handle(), false));
      OS_ASSERT(openstudio::detail::IdfObject_Impl::setString(field, "", false));
    }

    double RefrigerationTranscriticalSystem_Impl::sumUASuctionPipingforLowTemperatureLoads() const {
      boost::optional<double> value = getDouble(openstudio::Refrigeration_TranscriticalSystemFields::SumUASuctionPipingforLowTemperatureLoads, true);
      OS_ASSERT(value);
      return value.get();
    }

    bool RefrigerationTranscriticalSystem_Impl::isSumUASuctionPipingforLowTemperatureLoadsDefaulted() const {
      return isEmpty(openstudio::Refrigeration_TranscriticalSystemFields::SumUASuctionPipingforLowTemperatureLoads);
    }

    bool RefrigerationTranscriticalSystem_Impl::setSumUASuctionPipingforLowTemperatureLoads(double sumUASuctionPipingforLowTemperatureLoads) {
      bool result = setDouble(openstudio::Refrigeration_TranscriticalSystemFields::SumUASuctionPipingforLowTemperatureLoads,
                              sumUASuctionPipingforLowTemperatureLoads);
      OS_ASSERT(result);
      return result;
    }

    void RefrigerationTranscriticalSystem_Impl::resetSumUASuctionPipingforLowTemperatureLoads() {
      bool result = setString(openstudio::Refrigeration_TranscriticalSystemFields::SumUASuctionPipingforLowTemperatureLoads, "");
      OS_ASSERT(result);
    }

    boost::optional<ThermalZone> RefrigerationTranscriticalSystem_Impl::lowTemperatureSuctionPipingZone() const {
      return getObject<ModelObject>().getModelObjectTarget<ThermalZone>(
        openstudio::Refrigeration_TranscriticalSystemFields::LowTemperatureSuctionPipingZoneName);
    }

    bool RefrigerationTranscriticalSystem_Impl::setLowTemperatureSuctionPipingZone(const ThermalZone& thermalZone) {
      constexpr auto field = openstudio::Refrigeration_TranscriticalSystemFields::LowTemperatureSuctionPipingZoneName;
      if (thermalZone.model() != model()) {
        LOG_FREE(Warn, "openstudio.epmodel.RefrigerationTranscriticalSystem",
                 "Cannot set the low-temperature suction-piping zone because it belongs to a different model.");
        return false;
      }
      if (!model().canBeTarget(thermalZone.handle(), iddObject().objectLists(field))) {
        LOG_FREE(Warn, "openstudio.epmodel.RefrigerationTranscriticalSystem",
                 "Cannot set the low-temperature suction-piping zone because ThermalZone is not accepted by the field.");
        return false;
      }
      return setPointer(field, thermalZone.handle(), false);
    }

    void RefrigerationTranscriticalSystem_Impl::resetLowTemperatureSuctionPipingZone() {
      constexpr auto field = openstudio::Refrigeration_TranscriticalSystemFields::LowTemperatureSuctionPipingZoneName;
      OS_ASSERT(setPointer(field, Handle(), false));
      OS_ASSERT(openstudio::detail::IdfObject_Impl::setString(field, "", false));
    }

    std::string RefrigerationTranscriticalSystem_Impl::endUseSubcategory() const {
      boost::optional<std::string> value = getString(openstudio::Refrigeration_TranscriticalSystemFields::EndUseSubcategory, true);
      OS_ASSERT(value);
      return value.get();
    }

    bool RefrigerationTranscriticalSystem_Impl::isEndUseSubcategoryDefaulted() const {
      return isEmpty(openstudio::Refrigeration_TranscriticalSystemFields::EndUseSubcategory);
    }

    bool RefrigerationTranscriticalSystem_Impl::setEndUseSubcategory(const std::string& endUseSubcategory) {
      bool result = setString(openstudio::Refrigeration_TranscriticalSystemFields::EndUseSubcategory, endUseSubcategory);
      OS_ASSERT(result);
      return result;
    }

    void RefrigerationTranscriticalSystem_Impl::resetEndUseSubcategory() {
      bool result = setString(openstudio::Refrigeration_TranscriticalSystemFields::EndUseSubcategory, "");
      OS_ASSERT(result);
    }

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio
