/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "ModelObject/RefrigerationSystem.hpp"
#include "ModelObject/RefrigerationSystem_Impl.hpp"
#include "HVACComponent/ThermalZone.hpp"
#include "HVACComponent/ThermalZone_Impl.hpp"

#include "Model.hpp"

#include <utility>
#include <utilities/core/Assert.hpp>
#include <utilities/core/Logger.hpp>
#include <utilities/idd/IddFactory.hxx>
#include <utilities/idd/IddEnums.hxx>
#include <utilities/idd/Refrigeration_System_FieldEnums.hxx>
#include <utilities/idf/IdfObject_Impl.hpp>

namespace openstudio {
namespace epmodel {

  // Schema Alignment Note: Refrigeration:TransferLoadList objects contain only a name entry, so the only scalar coverage
  // is provided indirectly by the base ModelObject name APIs while relationships feed into the energyplus transfer list.

  RefrigerationSystem::RefrigerationSystem(const Model& model) : ModelObject(RefrigerationSystem::iddObjectType(), model) {
    OS_ASSERT(setMinimumCondensingTemperature(21.0));
    OS_ASSERT(setSuctionTemperatureControlType("ConstantSuctionTemperature"));
  }

  RefrigerationSystem::RefrigerationSystem(std::shared_ptr<detail::RefrigerationSystem_Impl> impl) : ModelObject(std::move(impl)) {}

  IddObjectType RefrigerationSystem::iddObjectType() {
    return IddObjectType::Refrigeration_System;
  }

  std::vector<std::string> RefrigerationSystem::refrigerationSystemWorkingFluidTypeValues() {
    return getIddKeyNames(IddFactory::instance().getObject(iddObjectType()).get(),
                          openstudio::Refrigeration_SystemFields::RefrigerationSystemWorkingFluidType);
  }

  std::vector<std::string> RefrigerationSystem::suctionTemperatureControlTypeValues() {
    return getIddKeyNames(IddFactory::instance().getObject(iddObjectType()).get(),
                          openstudio::Refrigeration_SystemFields::SuctionTemperatureControlType);
  }

  std::vector<std::string> RefrigerationSystem::intercoolerTypeValues() {
    return getIddKeyNames(IddFactory::instance().getObject(iddObjectType()).get(), openstudio::Refrigeration_SystemFields::IntercoolerType);
  }

  double RefrigerationSystem::minimumCondensingTemperature() const {
    return getImpl<detail::RefrigerationSystem_Impl>()->minimumCondensingTemperature();
  }

  bool RefrigerationSystem::setMinimumCondensingTemperature(double minimumCondensingTemperature) {
    return getImpl<detail::RefrigerationSystem_Impl>()->setMinimumCondensingTemperature(minimumCondensingTemperature);
  }

  std::string RefrigerationSystem::refrigerationSystemWorkingFluidType() const {
    return getImpl<detail::RefrigerationSystem_Impl>()->refrigerationSystemWorkingFluidType();
  }

  bool RefrigerationSystem::setRefrigerationSystemWorkingFluidType(const std::string& refrigerationSystemWorkingFluidType) {
    return getImpl<detail::RefrigerationSystem_Impl>()->setRefrigerationSystemWorkingFluidType(refrigerationSystemWorkingFluidType);
  }

  std::string RefrigerationSystem::suctionTemperatureControlType() const {
    return getImpl<detail::RefrigerationSystem_Impl>()->suctionTemperatureControlType();
  }

  bool RefrigerationSystem::setSuctionTemperatureControlType(const std::string& suctionTemperatureControlType) {
    return getImpl<detail::RefrigerationSystem_Impl>()->setSuctionTemperatureControlType(suctionTemperatureControlType);
  }

  bool RefrigerationSystem::isSuctionTemperatureControlTypeDefaulted() const {
    return getImpl<detail::RefrigerationSystem_Impl>()->isSuctionTemperatureControlTypeDefaulted();
  }

  void RefrigerationSystem::resetSuctionTemperatureControlType() {
    getImpl<detail::RefrigerationSystem_Impl>()->resetSuctionTemperatureControlType();
  }

  double RefrigerationSystem::sumUASuctionPiping() const {
    return getImpl<detail::RefrigerationSystem_Impl>()->sumUASuctionPiping();
  }

  bool RefrigerationSystem::setSumUASuctionPiping(double sumUASuctionPiping) {
    return getImpl<detail::RefrigerationSystem_Impl>()->setSumUASuctionPiping(sumUASuctionPiping);
  }

  bool RefrigerationSystem::isSumUASuctionPipingDefaulted() const {
    return getImpl<detail::RefrigerationSystem_Impl>()->isSumUASuctionPipingDefaulted();
  }

  void RefrigerationSystem::resetSumUASuctionPiping() {
    getImpl<detail::RefrigerationSystem_Impl>()->resetSumUASuctionPiping();
  }

  boost::optional<ThermalZone> RefrigerationSystem::suctionPipingZone() const {
    return getImpl<detail::RefrigerationSystem_Impl>()->suctionPipingZone();
  }

  bool RefrigerationSystem::setSuctionPipingZone(const ThermalZone& thermalZone) {
    return getImpl<detail::RefrigerationSystem_Impl>()->setSuctionPipingZone(thermalZone);
  }

  void RefrigerationSystem::resetSuctionPipingZone() {
    getImpl<detail::RefrigerationSystem_Impl>()->resetSuctionPipingZone();
  }

  std::string RefrigerationSystem::endUseSubcategory() const {
    return getImpl<detail::RefrigerationSystem_Impl>()->endUseSubcategory();
  }

  bool RefrigerationSystem::setEndUseSubcategory(const std::string& endUseSubcategory) {
    return getImpl<detail::RefrigerationSystem_Impl>()->setEndUseSubcategory(endUseSubcategory);
  }

  bool RefrigerationSystem::isEndUseSubcategoryDefaulted() const {
    return getImpl<detail::RefrigerationSystem_Impl>()->isEndUseSubcategoryDefaulted();
  }

  void RefrigerationSystem::resetEndUseSubcategory() {
    getImpl<detail::RefrigerationSystem_Impl>()->resetEndUseSubcategory();
  }

  std::string RefrigerationSystem::intercoolerType() const {
    return getImpl<detail::RefrigerationSystem_Impl>()->intercoolerType();
  }

  bool RefrigerationSystem::setIntercoolerType(const std::string& intercoolerType) {
    return getImpl<detail::RefrigerationSystem_Impl>()->setIntercoolerType(intercoolerType);
  }

  bool RefrigerationSystem::isIntercoolerTypeDefaulted() const {
    return getImpl<detail::RefrigerationSystem_Impl>()->isIntercoolerTypeDefaulted();
  }

  void RefrigerationSystem::resetIntercoolerType() {
    getImpl<detail::RefrigerationSystem_Impl>()->resetIntercoolerType();
  }

  double RefrigerationSystem::shellandCoilIntercoolerEffectiveness() const {
    return getImpl<detail::RefrigerationSystem_Impl>()->shellandCoilIntercoolerEffectiveness();
  }

  bool RefrigerationSystem::setShellandCoilIntercoolerEffectiveness(double shellandCoilIntercoolerEffectiveness) {
    return getImpl<detail::RefrigerationSystem_Impl>()->setShellandCoilIntercoolerEffectiveness(shellandCoilIntercoolerEffectiveness);
  }

  bool RefrigerationSystem::isShellandCoilIntercoolerEffectivenessDefaulted() const {
    return getImpl<detail::RefrigerationSystem_Impl>()->isShellandCoilIntercoolerEffectivenessDefaulted();
  }

  void RefrigerationSystem::resetShellandCoilIntercoolerEffectiveness() {
    getImpl<detail::RefrigerationSystem_Impl>()->resetShellandCoilIntercoolerEffectiveness();
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    const std::vector<std::string>& RefrigerationSystem_Impl::outputVariableNames() const {
      static const std::vector<std::string> result{
        // TODO: Implement checks
        // THE FOLLOWING OUTPUTS ARE AVAILABLE FOR SYSTEMS THAT SERVE CASES AND/OR WALKINS:
        "Refrigeration System Total Compressor Electricity Rate", "Refrigeration System Total Compressor Electricity Energy",
        "Refrigeration System Average Compressor COP", "Refrigeration System Total Compressor Heat Transfer Rate",
        "Refrigeration System Total Compressor Heat Transfer Energy", "Refrigeration System Total Cases and Walk Ins Heat Transfer Rate",
        "Refrigeration System Total Cases and Walk Ins Heat Transfer Energy", "Refrigeration System Total Transferred Load Heat Transfer Rate",
        "Refrigeration System Total Transferred Load Heat Transfer Energy", "Refrigeration System Total Suction Pipe Heat Gain Rate",
        "Refrigeration System Total Suction Pipe Heat Gain Energy", "Refrigeration System Net Rejected Heat Transfer Rate",
        "Refrigeration System Net Rejected Heat Transfer Energy", "Refrigeration System Estimated Refrigerant Inventory Mass",
        "Refrigeration System Liquid Suction Subcooler Heat Transfer Rate", "Refrigeration System Liquid Suction Subcooler Heat Transfer Energy",
        "Refrigeration System Estimated Refrigerant Mass Flow Rate", "Refrigeration System Condensing Temperature",
        "Refrigeration System Evaporating Temperature", "Refrigeration System Suction Pipe Suction Temperature",
        "Refrigeration System Thermostatic Expansion Valve Liquid Temperature",
        "Refrigeration System Estimated High Stage Refrigerant Mass Flow Rate", "Refrigeration System Total High Stage Compressor Electricity Energy",
        "Refrigeration System Total High Stage Compressor Electricity Rate", "Refrigeration System Total High Stage Compressor Heat Transfer Energy",
        "Refrigeration System Total High Stage Compressor Heat Transfer Rate",
        "Refrigeration System Total Low and High Stage Compressor Electricity Energy",
        "Refrigeration System Total Low Stage Compressor Electricity Energy", "Refrigeration System Total Low Stage Compressor Electricity Rate",
        "Refrigeration System Total Low Stage Compressor Heat Transfer Energy", "Refrigeration System Total Low Stage Compressor Heat Transfer Rate",
        "Refrigeration System Estimated Low Stage Refrigerant Mass Flow Rate",
        // THE FOLLOWING OUTPUTS ARE AVAILABLE FOR SYSTEMS THAT SERVE AIR CHILLERS:
        "Refrigeration Air Chiller System Total Compressor Electricity Rate", "Refrigeration Air Chiller System Total Compressor Electricity Energy",
        "Refrigeration Air Chiller System Average Compressor COP", "Refrigeration Air Chiller System Total Compressor Heat Transfer Rate",
        "Refrigeration Air Chiller System Total Compressor Heat Transfer Energy",
        "Refrigeration Air Chiller System Total Air Chiller Heat Transfer Rate",
        "Refrigeration Air Chiller System Total Case and Walk In Heat Transfer Energy",
        "Refrigeration Air Chiller System Total Transferred Load Heat Transfer Rate",
        "Refrigeration Air Chiller System Total Transferred Load Heat Transfer Energy",
        "Refrigeration Air Chiller System Total Suction Pipe Heat Gain Rate", "Refrigeration Air Chiller System Total Suction Pipe Heat Gain Energy",
        "Refrigeration Air Chiller System Net Rejected Heat Transfer Rate", "Refrigeration Air Chiller System Net Rejected Heat Transfer Energy",
        "Refrigeration Air Chiller System Liquid Suction Subcooler Heat Transfer Rate",
        "Refrigeration Air Chiller System Liquid Suction Subcooler Heat Transfer Energy",
        "Refrigeration Air Chiller System Estimated Refrigerant Inventory Mass",
        "Refrigeration Air Chiller System Estimated Refrigerant Mass Flow Rate", "Refrigeration Air Chiller System Intercooler Temperature",
        "Refrigeration Air Chiller System Intercooler Pressure", "Refrigeration Air Chiller System Condensing Temperature",
        "Refrigeration Air Chiller System Evaporating Temperature", "Refrigeration Air Chiller System Suction Temperature",
        "Refrigeration Air Chiller System TXV Liquid Temperature", "Refrigeration Air Chiller System Estimated High Stage Refrigerant Mass Flow Rate",
        "Refrigeration Air Chiller System Total High Stage Compressor Electricity Energy",
        "Refrigeration Air Chiller System Total High Stage Compressor Electricity Rate",
        "Refrigeration Air Chiller System Total High Stage Compressor Heat Transfer Energy",
        "Refrigeration Air Chiller System Total High Stage Compressor Heat Transfer Rate",
        "Refrigeration Air Chiller System Total Low and High Stage Compressor Electricity Energy",
        "Refrigeration Air Chiller System Total Low Stage Compressor Electricity Energy",
        "Refrigeration Air Chiller System Total Low Stage Compressor Electricity Rate",
        "Refrigeration Air Chiller System Total Low Stage Compressor Heat Transfer Energy",
        "Refrigeration Air Chiller System Total Low Stage Compressor Heat Transfer Rate",
        "Refrigeration Air Chiller System Estimated Low Stage Refrigerant Mass Flow Rate", "Refrigeration System Intercooler Pressure",
        "Refrigeration System Intercooler Temperature"};
      return result;
    }

    double RefrigerationSystem_Impl::minimumCondensingTemperature() const {
      auto value = getDouble(openstudio::Refrigeration_SystemFields::MinimumCondensingTemperature, true);
      OS_ASSERT(value);
      return *value;
    }

    bool RefrigerationSystem_Impl::setMinimumCondensingTemperature(double minimumCondensingTemperature) {
      bool result = setDouble(openstudio::Refrigeration_SystemFields::MinimumCondensingTemperature, minimumCondensingTemperature);
      OS_ASSERT(result);
      return result;
    }

    std::string RefrigerationSystem_Impl::refrigerationSystemWorkingFluidType() const {
      auto value = getString(openstudio::Refrigeration_SystemFields::RefrigerationSystemWorkingFluidType, true);
      OS_ASSERT(value);
      return *value;
    }

    bool RefrigerationSystem_Impl::setRefrigerationSystemWorkingFluidType(const std::string& refrigerationSystemWorkingFluidType) {
      bool result = setString(openstudio::Refrigeration_SystemFields::RefrigerationSystemWorkingFluidType, refrigerationSystemWorkingFluidType);
      return result;
    }

    std::string RefrigerationSystem_Impl::suctionTemperatureControlType() const {
      auto value = getString(openstudio::Refrigeration_SystemFields::SuctionTemperatureControlType, true);
      OS_ASSERT(value);
      return *value;
    }

    bool RefrigerationSystem_Impl::setSuctionTemperatureControlType(const std::string& suctionTemperatureControlType) {
      bool result = setString(openstudio::Refrigeration_SystemFields::SuctionTemperatureControlType, suctionTemperatureControlType);
      return result;
    }

    bool RefrigerationSystem_Impl::isSuctionTemperatureControlTypeDefaulted() const {
      return isEmpty(openstudio::Refrigeration_SystemFields::SuctionTemperatureControlType);
    }

    void RefrigerationSystem_Impl::resetSuctionTemperatureControlType() {
      bool result = setString(openstudio::Refrigeration_SystemFields::SuctionTemperatureControlType, "");
      OS_ASSERT(result);
    }

    double RefrigerationSystem_Impl::sumUASuctionPiping() const {
      auto value = getDouble(openstudio::Refrigeration_SystemFields::SumUASuctionPiping, true);
      OS_ASSERT(value);
      return *value;
    }

    bool RefrigerationSystem_Impl::setSumUASuctionPiping(double sumUASuctionPiping) {
      bool result = setDouble(openstudio::Refrigeration_SystemFields::SumUASuctionPiping, sumUASuctionPiping);
      OS_ASSERT(result);
      return result;
    }

    bool RefrigerationSystem_Impl::isSumUASuctionPipingDefaulted() const {
      return isEmpty(openstudio::Refrigeration_SystemFields::SumUASuctionPiping);
    }

    void RefrigerationSystem_Impl::resetSumUASuctionPiping() {
      bool result = setString(openstudio::Refrigeration_SystemFields::SumUASuctionPiping, "");
      OS_ASSERT(result);
    }

    boost::optional<ThermalZone> RefrigerationSystem_Impl::suctionPipingZone() const {
      return getObject<ModelObject>().getModelObjectTarget<ThermalZone>(openstudio::Refrigeration_SystemFields::SuctionPipingZoneName);
    }

    bool RefrigerationSystem_Impl::setSuctionPipingZone(const ThermalZone& thermalZone) {
      constexpr auto field = openstudio::Refrigeration_SystemFields::SuctionPipingZoneName;
      if (thermalZone.model() != model()) {
        LOG_FREE(Warn, "openstudio.epmodel.RefrigerationSystem", "Cannot set the suction-piping zone because it belongs to a different model.");
        return false;
      }
      if (!model().canBeTarget(thermalZone.handle(), iddObject().objectLists(field))) {
        LOG_FREE(Warn, "openstudio.epmodel.RefrigerationSystem",
                 "Cannot set the suction-piping zone because ThermalZone is not accepted by the field.");
        return false;
      }
      return setPointer(field, thermalZone.handle(), false);
    }

    void RefrigerationSystem_Impl::resetSuctionPipingZone() {
      constexpr auto field = openstudio::Refrigeration_SystemFields::SuctionPipingZoneName;
      OS_ASSERT(setPointer(field, Handle(), false));
      OS_ASSERT(openstudio::detail::IdfObject_Impl::setString(field, "", false));
    }

    std::string RefrigerationSystem_Impl::endUseSubcategory() const {
      auto value = getString(openstudio::Refrigeration_SystemFields::EndUseSubcategory, true);
      OS_ASSERT(value);
      return *value;
    }

    bool RefrigerationSystem_Impl::setEndUseSubcategory(const std::string& endUseSubcategory) {
      bool result = setString(openstudio::Refrigeration_SystemFields::EndUseSubcategory, endUseSubcategory);
      OS_ASSERT(result);
      return result;
    }

    bool RefrigerationSystem_Impl::isEndUseSubcategoryDefaulted() const {
      return isEmpty(openstudio::Refrigeration_SystemFields::EndUseSubcategory);
    }

    void RefrigerationSystem_Impl::resetEndUseSubcategory() {
      bool result = setString(openstudio::Refrigeration_SystemFields::EndUseSubcategory, "");
      OS_ASSERT(result);
    }

    std::string RefrigerationSystem_Impl::intercoolerType() const {
      auto value = getString(openstudio::Refrigeration_SystemFields::IntercoolerType, true);
      OS_ASSERT(value);
      return *value;
    }

    bool RefrigerationSystem_Impl::setIntercoolerType(const std::string& intercoolerType) {
      bool result = setString(openstudio::Refrigeration_SystemFields::IntercoolerType, intercoolerType);
      return result;
    }

    bool RefrigerationSystem_Impl::isIntercoolerTypeDefaulted() const {
      return isEmpty(openstudio::Refrigeration_SystemFields::IntercoolerType);
    }

    void RefrigerationSystem_Impl::resetIntercoolerType() {
      bool result = setString(openstudio::Refrigeration_SystemFields::IntercoolerType, "");
      OS_ASSERT(result);
    }

    double RefrigerationSystem_Impl::shellandCoilIntercoolerEffectiveness() const {
      auto value = getDouble(openstudio::Refrigeration_SystemFields::ShellandCoilIntercoolerEffectiveness, true);
      OS_ASSERT(value);
      return *value;
    }

    bool RefrigerationSystem_Impl::setShellandCoilIntercoolerEffectiveness(double shellandCoilIntercoolerEffectiveness) {
      bool result = setDouble(openstudio::Refrigeration_SystemFields::ShellandCoilIntercoolerEffectiveness, shellandCoilIntercoolerEffectiveness);
      OS_ASSERT(result);
      return result;
    }

    bool RefrigerationSystem_Impl::isShellandCoilIntercoolerEffectivenessDefaulted() const {
      return isEmpty(openstudio::Refrigeration_SystemFields::ShellandCoilIntercoolerEffectiveness);
    }

    void RefrigerationSystem_Impl::resetShellandCoilIntercoolerEffectiveness() {
      bool result = setString(openstudio::Refrigeration_SystemFields::ShellandCoilIntercoolerEffectiveness, "");
      OS_ASSERT(result);
    }

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio
