/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "ParentObject/ElectricLoadCenterDistribution.hpp"
#include "ParentObject/ElectricLoadCenterDistribution_Impl.hpp"

#include "ElectricalStorage/ElectricalStorage.hpp"
#include "ElectricalStorage/ElectricalStorage_Impl.hpp"
#include "Generator/Generator.hpp"
#include "Generator/Generator_Impl.hpp"
#include "Inverter/Inverter.hpp"
#include "Inverter/Inverter_Impl.hpp"
#include "Model.hpp"
#include "ModelObject/ElectricLoadCenterTransformer.hpp"
#include "ModelObject/ElectricLoadCenterTransformer_Impl.hpp"
#include "ParentObject/ElectricLoadCenterStorageConverter.hpp"
#include "ParentObject/ElectricLoadCenterStorageConverter_Impl.hpp"
#include "Schedule/Schedule.hpp"
#include "Schedule/Schedule_Impl.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/idd/ElectricLoadCenter_Distribution_FieldEnums.hxx>
#include <utilities/idd/ElectricLoadCenter_Generators_FieldEnums.hxx>
#include <utilities/idd/IddEnums.hxx>
#include <utilities/idd/IddFactory.hxx>
#include <utilities/idd/IddObject.hpp>
#include <utilities/idf/IdfExtensibleGroup.hpp>
#include <utilities/idf/WorkspaceExtensibleGroup.hpp>

namespace openstudio {
namespace epmodel {

  ElectricLoadCenterDistribution::ElectricLoadCenterDistribution(const Model& model)
    : ParentObject(ElectricLoadCenterDistribution::iddObjectType(), model) {}

  ElectricLoadCenterDistribution::ElectricLoadCenterDistribution(std::shared_ptr<detail::ElectricLoadCenterDistribution_Impl> impl)
    : ParentObject(std::move(impl)) {}

  IddObjectType ElectricLoadCenterDistribution::iddObjectType() {
    return IddObjectType::ElectricLoadCenter_Distribution;
  }

  std::vector<std::string> ElectricLoadCenterDistribution::generatorOperationSchemeTypeValues() {
    return getIddKeyNames(IddFactory::instance().getObject(iddObjectType()).get(),
                          openstudio::ElectricLoadCenter_DistributionFields::GeneratorOperationSchemeType);
  }

  std::vector<std::string> ElectricLoadCenterDistribution::electricalBussTypeValues() {
    return getIddKeyNames(IddFactory::instance().getObject(iddObjectType()).get(),
                          openstudio::ElectricLoadCenter_DistributionFields::ElectricalBussType);
  }

  std::vector<std::string> ElectricLoadCenterDistribution::storageOperationSchemeValues() {
    return getIddKeyNames(IddFactory::instance().getObject(iddObjectType()).get(),
                          openstudio::ElectricLoadCenter_DistributionFields::StorageOperationScheme);
  }

  std::vector<Generator> ElectricLoadCenterDistribution::generators() const {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->generators();
  }

  bool ElectricLoadCenterDistribution::addGenerator(const Generator& generator) {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->addGenerator(generator);
  }

  bool ElectricLoadCenterDistribution::removeGenerator(const Generator& generator) {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->removeGenerator(generator);
  }

  void ElectricLoadCenterDistribution::resetGenerators() {
    getImpl<detail::ElectricLoadCenterDistribution_Impl>()->resetGenerators();
  }

  std::string ElectricLoadCenterDistribution::generatorOperationSchemeType() const {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->generatorOperationSchemeType();
  }

  bool ElectricLoadCenterDistribution::isGeneratorOperationSchemeTypeDefaulted() const {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->isGeneratorOperationSchemeTypeDefaulted();
  }

  bool ElectricLoadCenterDistribution::setGeneratorOperationSchemeType(const std::string& generatorOperationSchemeType) {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->setGeneratorOperationSchemeType(generatorOperationSchemeType);
  }

  void ElectricLoadCenterDistribution::resetGeneratorOperationSchemeType() {
    getImpl<detail::ElectricLoadCenterDistribution_Impl>()->resetGeneratorOperationSchemeType();
  }

  boost::optional<double> ElectricLoadCenterDistribution::demandLimitSchemePurchasedElectricDemandLimit() const {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->demandLimitSchemePurchasedElectricDemandLimit();
  }

  bool ElectricLoadCenterDistribution::setDemandLimitSchemePurchasedElectricDemandLimit(double demandLimitSchemePurchasedElectricDemandLimit) {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->setDemandLimitSchemePurchasedElectricDemandLimit(
      demandLimitSchemePurchasedElectricDemandLimit);
  }

  void ElectricLoadCenterDistribution::resetDemandLimitSchemePurchasedElectricDemandLimit() {
    getImpl<detail::ElectricLoadCenterDistribution_Impl>()->resetDemandLimitSchemePurchasedElectricDemandLimit();
  }

  boost::optional<Schedule> ElectricLoadCenterDistribution::trackScheduleSchemeSchedule() const {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->trackScheduleSchemeSchedule();
  }

  bool ElectricLoadCenterDistribution::setTrackScheduleSchemeSchedule(Schedule& schedule) {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->setTrackScheduleSchemeSchedule(schedule);
  }

  void ElectricLoadCenterDistribution::resetTrackScheduleSchemeSchedule() {
    getImpl<detail::ElectricLoadCenterDistribution_Impl>()->resetTrackScheduleSchemeSchedule();
  }

  boost::optional<std::string> ElectricLoadCenterDistribution::trackMeterSchemeMeterName() const {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->trackMeterSchemeMeterName();
  }

  bool ElectricLoadCenterDistribution::setTrackMeterSchemeMeterName(const std::string& trackMeterSchemeMeterName) {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->setTrackMeterSchemeMeterName(trackMeterSchemeMeterName);
  }

  void ElectricLoadCenterDistribution::resetTrackMeterSchemeMeterName() {
    getImpl<detail::ElectricLoadCenterDistribution_Impl>()->resetTrackMeterSchemeMeterName();
  }

  std::string ElectricLoadCenterDistribution::electricalBussType() const {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->electricalBussType();
  }

  bool ElectricLoadCenterDistribution::isElectricalBussTypeDefaulted() const {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->isElectricalBussTypeDefaulted();
  }

  bool ElectricLoadCenterDistribution::setElectricalBussType(const std::string& electricalBussType) {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->setElectricalBussType(electricalBussType);
  }

  void ElectricLoadCenterDistribution::resetElectricalBussType() {
    getImpl<detail::ElectricLoadCenterDistribution_Impl>()->resetElectricalBussType();
  }

  boost::optional<Inverter> ElectricLoadCenterDistribution::inverter() const {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->inverter();
  }

  bool ElectricLoadCenterDistribution::setInverter(const Inverter& inverter) {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->setInverter(inverter);
  }

  void ElectricLoadCenterDistribution::resetInverter() {
    getImpl<detail::ElectricLoadCenterDistribution_Impl>()->resetInverter();
  }

  boost::optional<ElectricalStorage> ElectricLoadCenterDistribution::electricalStorage() const {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->electricalStorage();
  }

  bool ElectricLoadCenterDistribution::setElectricalStorage(const ElectricalStorage& electricalStorage) {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->setElectricalStorage(electricalStorage);
  }

  void ElectricLoadCenterDistribution::resetElectricalStorage() {
    getImpl<detail::ElectricLoadCenterDistribution_Impl>()->resetElectricalStorage();
  }

  boost::optional<ElectricLoadCenterTransformer> ElectricLoadCenterDistribution::transformer() const {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->transformer();
  }

  bool ElectricLoadCenterDistribution::setTransformer(const ElectricLoadCenterTransformer& transformer) {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->setTransformer(transformer);
  }

  void ElectricLoadCenterDistribution::resetTransformer() {
    getImpl<detail::ElectricLoadCenterDistribution_Impl>()->resetTransformer();
  }

  std::string ElectricLoadCenterDistribution::storageOperationScheme() const {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->storageOperationScheme();
  }

  bool ElectricLoadCenterDistribution::isStorageOperationSchemeDefaulted() const {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->isStorageOperationSchemeDefaulted();
  }

  bool ElectricLoadCenterDistribution::setStorageOperationScheme(const std::string& operationScheme) {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->setStorageOperationScheme(operationScheme);
  }

  void ElectricLoadCenterDistribution::resetStorageOperationScheme() {
    getImpl<detail::ElectricLoadCenterDistribution_Impl>()->resetStorageOperationScheme();
  }

  boost::optional<std::string> ElectricLoadCenterDistribution::storageControlTrackMeterName() const {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->storageControlTrackMeterName();
  }

  bool ElectricLoadCenterDistribution::setStorageControlTrackMeterName(const std::string& meterName) {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->setStorageControlTrackMeterName(meterName);
  }

  void ElectricLoadCenterDistribution::resetStorageControlTrackMeterName() {
    getImpl<detail::ElectricLoadCenterDistribution_Impl>()->resetStorageControlTrackMeterName();
  }

  boost::optional<ElectricLoadCenterStorageConverter> ElectricLoadCenterDistribution::storageConverter() const {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->storageConverter();
  }

  bool ElectricLoadCenterDistribution::setStorageConverter(const ElectricLoadCenterStorageConverter& converter) {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->setStorageConverter(converter);
  }

  void ElectricLoadCenterDistribution::resetStorageConverter() {
    getImpl<detail::ElectricLoadCenterDistribution_Impl>()->resetStorageConverter();
  }

  double ElectricLoadCenterDistribution::maximumStorageStateofChargeFraction() const {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->maximumStorageStateofChargeFraction();
  }

  bool ElectricLoadCenterDistribution::isMaximumStorageStateofChargeFractionDefaulted() const {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->isMaximumStorageStateofChargeFractionDefaulted();
  }

  bool ElectricLoadCenterDistribution::setMaximumStorageStateofChargeFraction(double maxStateofCharge) {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->setMaximumStorageStateofChargeFraction(maxStateofCharge);
  }

  void ElectricLoadCenterDistribution::resetMaximumStorageStateofChargeFraction() {
    getImpl<detail::ElectricLoadCenterDistribution_Impl>()->resetMaximumStorageStateofChargeFraction();
  }

  double ElectricLoadCenterDistribution::minimumStorageStateofChargeFraction() const {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->minimumStorageStateofChargeFraction();
  }

  bool ElectricLoadCenterDistribution::isMinimumStorageStateofChargeFractionDefaulted() const {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->isMinimumStorageStateofChargeFractionDefaulted();
  }

  bool ElectricLoadCenterDistribution::setMinimumStorageStateofChargeFraction(double minStateofCharge) {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->setMinimumStorageStateofChargeFraction(minStateofCharge);
  }

  void ElectricLoadCenterDistribution::resetMinimumStorageStateofChargeFraction() {
    getImpl<detail::ElectricLoadCenterDistribution_Impl>()->resetMinimumStorageStateofChargeFraction();
  }

  boost::optional<double> ElectricLoadCenterDistribution::designStorageControlChargePower() const {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->designStorageControlChargePower();
  }

  bool ElectricLoadCenterDistribution::setDesignStorageControlChargePower(double designStorageControlChargePower) {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->setDesignStorageControlChargePower(designStorageControlChargePower);
  }

  void ElectricLoadCenterDistribution::resetDesignStorageControlChargePower() {
    getImpl<detail::ElectricLoadCenterDistribution_Impl>()->resetDesignStorageControlChargePower();
  }

  boost::optional<Schedule> ElectricLoadCenterDistribution::storageChargePowerFractionSchedule() const {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->storageChargePowerFractionSchedule();
  }

  bool ElectricLoadCenterDistribution::setStorageChargePowerFractionSchedule(Schedule& schedule) {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->setStorageChargePowerFractionSchedule(schedule);
  }

  void ElectricLoadCenterDistribution::resetStorageChargePowerFractionSchedule() {
    getImpl<detail::ElectricLoadCenterDistribution_Impl>()->resetStorageChargePowerFractionSchedule();
  }

  boost::optional<double> ElectricLoadCenterDistribution::designStorageControlDischargePower() const {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->designStorageControlDischargePower();
  }

  bool ElectricLoadCenterDistribution::setDesignStorageControlDischargePower(double designStorageControlDischargePower) {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->setDesignStorageControlDischargePower(designStorageControlDischargePower);
  }

  void ElectricLoadCenterDistribution::resetDesignStorageControlDischargePower() {
    getImpl<detail::ElectricLoadCenterDistribution_Impl>()->resetDesignStorageControlDischargePower();
  }

  boost::optional<Schedule> ElectricLoadCenterDistribution::storageDischargePowerFractionSchedule() const {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->storageDischargePowerFractionSchedule();
  }

  bool ElectricLoadCenterDistribution::setStorageDischargePowerFractionSchedule(Schedule& schedule) {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->setStorageDischargePowerFractionSchedule(schedule);
  }

  void ElectricLoadCenterDistribution::resetStorageDischargePowerFractionSchedule() {
    getImpl<detail::ElectricLoadCenterDistribution_Impl>()->resetStorageDischargePowerFractionSchedule();
  }

  boost::optional<double> ElectricLoadCenterDistribution::storageControlUtilityDemandTarget() const {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->storageControlUtilityDemandTarget();
  }

  bool ElectricLoadCenterDistribution::setStorageControlUtilityDemandTarget(double storageControlUtilityDemandTarget) {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->setStorageControlUtilityDemandTarget(storageControlUtilityDemandTarget);
  }

  void ElectricLoadCenterDistribution::resetStorageControlUtilityDemandTarget() {
    getImpl<detail::ElectricLoadCenterDistribution_Impl>()->resetStorageControlUtilityDemandTarget();
  }

  Schedule ElectricLoadCenterDistribution::storageControlUtilityDemandTargetFractionSchedule() const {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->storageControlUtilityDemandTargetFractionSchedule();
  }

  bool ElectricLoadCenterDistribution::isStorageControlUtilityDemandTargetFractionScheduleDefaulted() const {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->isStorageControlUtilityDemandTargetFractionScheduleDefaulted();
  }

  bool ElectricLoadCenterDistribution::setStorageControlUtilityDemandTargetFractionSchedule(Schedule& schedule) {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->setStorageControlUtilityDemandTargetFractionSchedule(schedule);
  }

  void ElectricLoadCenterDistribution::resetStorageControlUtilityDemandTargetFractionSchedule() {
    getImpl<detail::ElectricLoadCenterDistribution_Impl>()->resetStorageControlUtilityDemandTargetFractionSchedule();
  }

  bool ElectricLoadCenterDistribution::validityCheck() const {
    return getImpl<detail::ElectricLoadCenterDistribution_Impl>()->validityCheck();
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    std::vector<IdfObject> ElectricLoadCenterDistribution_Impl::remove() {
      auto list = generatorList();
      auto result = ParentObject_Impl::remove();
      // Keep a list that another load center still references
      if (list && list->getSources(ElectricLoadCenterDistribution::iddObjectType()).empty()) {
        auto removedList = list->remove();
        result.insert(result.end(), removedList.begin(), removedList.end());
      }
      return result;
    }

    boost::optional<ModelObject> ElectricLoadCenterDistribution_Impl::generatorList() const {
      return getObject<ModelObject>().getModelObjectTarget<ModelObject>(openstudio::ElectricLoadCenter_DistributionFields::GeneratorListName);
    }

    std::vector<Generator> ElectricLoadCenterDistribution_Impl::generators() const {
      std::vector<Generator> result;
      auto list = generatorList();
      if (!list) {
        return result;
      }
      for (const auto& group : list->extensibleGroups()) {
        auto target = group.cast<WorkspaceExtensibleGroup>().getTarget(openstudio::ElectricLoadCenter_GeneratorsExtensibleFields::GeneratorName);
        if (!target) {
          continue;
        }
        // Rows can also name generator types that EPModel does not derive from Generator
        if (auto generator = target->optionalCast<Generator>()) {
          result.push_back(*generator);
        }
      }
      return result;
    }

    bool ElectricLoadCenterDistribution_Impl::addGenerator(const Generator& generator) {
      if (generator.model() != model()) {
        LOG(Warn, "Cannot add " << generator.briefDescription() << " to " << briefDescription() << " because it belongs to a different model.");
        return false;
      }
      for (const auto& existing : generators()) {
        if (existing == generator) {
          LOG(Warn, "Cannot add " << generator.briefDescription() << " to " << briefDescription() << " because it is already in its generator list.");
          return false;
        }
      }

      // A generator belongs to one load center, as in Model: move it once it is in this one's list
      auto previous = generator.electricLoadCenterDistribution();

      auto list = generatorList();
      const bool createdList = !list;
      if (createdList) {
        // Like the Model ForwardTranslator, name the list after the load center
        if (nameString().empty()) {
          createName(false);
        }
        IdfObject listIdfObject(openstudio::IddObjectType::ElectricLoadCenter_Generators);
        listIdfObject.setName(nameString() + " Generators");
        auto addedObject = model().addObject(listIdfObject);
        if (!addedObject) {
          LOG(Error, "Cannot add " << generator.briefDescription() << " to " << briefDescription() << " because its generator list could not be created.");
          return false;
        }
        list = addedObject->cast<ModelObject>();
        if (!setPointer(openstudio::ElectricLoadCenter_DistributionFields::GeneratorListName, list->handle())) {
          list->remove();
          LOG(Error, "Cannot add " << generator.briefDescription() << " to " << briefDescription() << " because its generator list could not be attached.");
          return false;
        }
      }

      // A new IdfObject has no extensible groups even when its \min-fields covers one, so every generator pushes its row
      auto idfGroup = list->pushExtensibleGroup();
      bool ok = !idfGroup.empty();
      if (ok) {
        auto group = idfGroup.cast<WorkspaceExtensibleGroup>();
        ok = setGeneratorRowValues(group, generator);
      }
      if (!ok) {
        if (createdList) {
          list->remove();
        } else if (!idfGroup.empty()) {
          list->eraseExtensibleGroup(idfGroup.groupIndex());
        }
        LOG(Error, "Cannot add " << generator.briefDescription() << " to " << briefDescription() << " because its generator list row could not be written.");
        return false;
      }

      // Model defaults the scheme to Baseload, and EnergyPlus requires one once there is a generator list
      if (isGeneratorOperationSchemeTypeDefaulted()) {
        const bool result = setGeneratorOperationSchemeType("Baseload");
        OS_ASSERT(result);
      }

      if (previous) {
        previous->removeGenerator(generator);
      }
      return true;
    }

    bool ElectricLoadCenterDistribution_Impl::removeGenerator(const Generator& generator) {
      auto list = generatorList();
      if (!list) {
        return false;
      }
      const auto groups = list->extensibleGroups();
      std::vector<unsigned> generatorRows;
      for (const auto& group : groups) {
        auto target = group.cast<WorkspaceExtensibleGroup>().getTarget(openstudio::ElectricLoadCenter_GeneratorsExtensibleFields::GeneratorName);
        if (target && (*target == generator)) {
          generatorRows.push_back(group.groupIndex());
        }
      }
      if (generatorRows.empty()) {
        return false;
      }
      // EnergyPlus requires at least one generator in the list
      if (generatorRows.size() == groups.size()) {
        list->remove();
        return true;
      }
      for (auto row = generatorRows.rbegin(); row != generatorRows.rend(); ++row) {
        list->eraseExtensibleGroup(*row);
      }
      return true;
    }

    void ElectricLoadCenterDistribution_Impl::resetGenerators() {
      if (auto list = generatorList()) {
        list->remove();
      }
    }

    bool ElectricLoadCenterDistribution_Impl::updateGeneratorRows(const Generator& generator) {
      auto list = generatorList();
      if (!list) {
        return true;
      }
      bool result = true;
      for (const auto& idfGroup : list->extensibleGroups()) {
        auto group = idfGroup.cast<WorkspaceExtensibleGroup>();
        auto target = group.getTarget(openstudio::ElectricLoadCenter_GeneratorsExtensibleFields::GeneratorName);
        if (target && (*target == generator) && !setGeneratorRowValues(group, generator)) {
          LOG(Error, "Cannot update the row of " << generator.briefDescription() << " in the generator list of " << briefDescription() << ".");
          result = false;
        }
      }
      return result;
    }

    bool ElectricLoadCenterDistribution_Impl::setGeneratorRowValues(WorkspaceExtensibleGroup& group, const Generator& generator) {
      using Fields = openstudio::ElectricLoadCenter_GeneratorsExtensibleFields;
      if (!group.setPointer(Fields::GeneratorName, generator.handle())
          || !group.setString(Fields::GeneratorObjectType, generator.generatorObjectType())) {
        return false;
      }
      // Blank values clear the field, so an updated row does not keep an old value
      const auto power = generator.ratedElectricPowerOutput();
      const auto schedule = generator.availabilitySchedule();
      const auto ratio = generator.ratedThermaltoElectricalPowerRatio();
      return (power ? group.setDouble(Fields::GeneratorRatedElectricPowerOutput, *power) : group.setString(Fields::GeneratorRatedElectricPowerOutput, ""))
             && group.setPointer(Fields::GeneratorAvailabilityScheduleName, schedule ? schedule->handle() : Handle())
             && (ratio ? group.setDouble(Fields::GeneratorRatedThermaltoElectricalPowerRatio, *ratio)
                       : group.setString(Fields::GeneratorRatedThermaltoElectricalPowerRatio, ""));
    }

    std::string ElectricLoadCenterDistribution_Impl::generatorOperationSchemeType() const {
      // The EnergyPlus IDD has no default for this field, so report Model's IDD default
      if (auto value = getString(openstudio::ElectricLoadCenter_DistributionFields::GeneratorOperationSchemeType, true, true)) {
        return *value;
      }
      return "Baseload";
    }

    bool ElectricLoadCenterDistribution_Impl::isGeneratorOperationSchemeTypeDefaulted() const {
      return isEmpty(openstudio::ElectricLoadCenter_DistributionFields::GeneratorOperationSchemeType);
    }

    bool ElectricLoadCenterDistribution_Impl::setGeneratorOperationSchemeType(const std::string& generatorOperationSchemeType) {
      return setString(openstudio::ElectricLoadCenter_DistributionFields::GeneratorOperationSchemeType, generatorOperationSchemeType);
    }

    void ElectricLoadCenterDistribution_Impl::resetGeneratorOperationSchemeType() {
      OS_ASSERT(setString(openstudio::ElectricLoadCenter_DistributionFields::GeneratorOperationSchemeType, ""));
    }

    boost::optional<double> ElectricLoadCenterDistribution_Impl::demandLimitSchemePurchasedElectricDemandLimit() const {
      return getDouble(openstudio::ElectricLoadCenter_DistributionFields::GeneratorDemandLimitSchemePurchasedElectricDemandLimit, true);
    }

    bool ElectricLoadCenterDistribution_Impl::setDemandLimitSchemePurchasedElectricDemandLimit(double demandLimitSchemePurchasedElectricDemandLimit) {
      const bool result = setDouble(openstudio::ElectricLoadCenter_DistributionFields::GeneratorDemandLimitSchemePurchasedElectricDemandLimit,
                                    demandLimitSchemePurchasedElectricDemandLimit);
      OS_ASSERT(result);
      return result;
    }

    void ElectricLoadCenterDistribution_Impl::resetDemandLimitSchemePurchasedElectricDemandLimit() {
      OS_ASSERT(setString(openstudio::ElectricLoadCenter_DistributionFields::GeneratorDemandLimitSchemePurchasedElectricDemandLimit, ""));
    }

    boost::optional<Schedule> ElectricLoadCenterDistribution_Impl::trackScheduleSchemeSchedule() const {
      return getObject<ModelObject>().getModelObjectTarget<Schedule>(openstudio::ElectricLoadCenter_DistributionFields::GeneratorTrackScheduleNameSchemeScheduleName);
    }

    bool ElectricLoadCenterDistribution_Impl::setTrackScheduleSchemeSchedule(Schedule& schedule) {
      // Model's display name has two spaces
      return setSchedule(openstudio::ElectricLoadCenter_DistributionFields::GeneratorTrackScheduleNameSchemeScheduleName, "ElectricLoadCenterDistribution", "Track  Scheme", schedule);
    }

    void ElectricLoadCenterDistribution_Impl::resetTrackScheduleSchemeSchedule() {
      const bool result = setPointer(openstudio::ElectricLoadCenter_DistributionFields::GeneratorTrackScheduleNameSchemeScheduleName, Handle());
      OS_ASSERT(result);
    }

    boost::optional<std::string> ElectricLoadCenterDistribution_Impl::trackMeterSchemeMeterName() const {
      return getString(openstudio::ElectricLoadCenter_DistributionFields::GeneratorTrackMeterSchemeMeterName, true, true);
    }

    bool ElectricLoadCenterDistribution_Impl::setTrackMeterSchemeMeterName(const std::string& trackMeterSchemeMeterName) {
      return setString(openstudio::ElectricLoadCenter_DistributionFields::GeneratorTrackMeterSchemeMeterName, trackMeterSchemeMeterName);
    }

    void ElectricLoadCenterDistribution_Impl::resetTrackMeterSchemeMeterName() {
      OS_ASSERT(setString(openstudio::ElectricLoadCenter_DistributionFields::GeneratorTrackMeterSchemeMeterName, ""));
    }

    std::string ElectricLoadCenterDistribution_Impl::electricalBussType() const {
      const auto value = getString(openstudio::ElectricLoadCenter_DistributionFields::ElectricalBussType, true);
      OS_ASSERT(value);
      return *value;
    }

    bool ElectricLoadCenterDistribution_Impl::isElectricalBussTypeDefaulted() const {
      return isEmpty(openstudio::ElectricLoadCenter_DistributionFields::ElectricalBussType);
    }

    bool ElectricLoadCenterDistribution_Impl::setElectricalBussType(const std::string& electricalBussType) {
      return setString(openstudio::ElectricLoadCenter_DistributionFields::ElectricalBussType, electricalBussType);
    }

    void ElectricLoadCenterDistribution_Impl::resetElectricalBussType() {
      OS_ASSERT(setString(openstudio::ElectricLoadCenter_DistributionFields::ElectricalBussType, ""));
    }

    boost::optional<Inverter> ElectricLoadCenterDistribution_Impl::inverter() const {
      return getObject<ModelObject>().getModelObjectTarget<Inverter>(openstudio::ElectricLoadCenter_DistributionFields::InverterName);
    }

    bool ElectricLoadCenterDistribution_Impl::setInverter(const Inverter& inverter) {
      if (inverter.model() != model()) {
        LOG(Warn, "Cannot set " << inverter.briefDescription() << " on " << briefDescription() << " because it belongs to a different model.");
        return false;
      }

      // An inverter belongs to one load center, as in Model
      auto previous = inverter.electricLoadCenterDistribution();

      if (!setPointer(openstudio::ElectricLoadCenter_DistributionFields::InverterName, inverter.handle())) {
        LOG(Error, "Cannot set " << inverter.briefDescription() << " on " << briefDescription() << ".");
        return false;
      }

      // Model defaults the bus type to DirectCurrentWithInverter, and EnergyPlus ignores the inverter on its default
      // AlternatingCurrent bus
      if (isElectricalBussTypeDefaulted()) {
        const bool result = setElectricalBussType("DirectCurrentWithInverter");
        OS_ASSERT(result);
      }

      if (previous && (*previous != getObject<ElectricLoadCenterDistribution>())) {
        previous->resetInverter();
      }
      return true;
    }

    void ElectricLoadCenterDistribution_Impl::resetInverter() {
      const bool result = setPointer(openstudio::ElectricLoadCenter_DistributionFields::InverterName, Handle());
      OS_ASSERT(result);
    }

    boost::optional<ElectricalStorage> ElectricLoadCenterDistribution_Impl::electricalStorage() const {
      return getObject<ModelObject>().getModelObjectTarget<ElectricalStorage>(
        openstudio::ElectricLoadCenter_DistributionFields::ElectricalStorageObjectName);
    }

    bool ElectricLoadCenterDistribution_Impl::setElectricalStorage(const ElectricalStorage& electricalStorage) {
      if (electricalStorage.model() != model()) {
        LOG(Warn, "Cannot set " << electricalStorage.briefDescription() << " on " << briefDescription()
                                << " because it belongs to a different model.");
        return false;
      }
      return setPointer(openstudio::ElectricLoadCenter_DistributionFields::ElectricalStorageObjectName, electricalStorage.handle());
    }

    void ElectricLoadCenterDistribution_Impl::resetElectricalStorage() {
      const bool result = setPointer(openstudio::ElectricLoadCenter_DistributionFields::ElectricalStorageObjectName, Handle());
      OS_ASSERT(result);
    }

    boost::optional<ElectricLoadCenterTransformer> ElectricLoadCenterDistribution_Impl::transformer() const {
      return getObject<ModelObject>().getModelObjectTarget<ElectricLoadCenterTransformer>(openstudio::ElectricLoadCenter_DistributionFields::TransformerObjectName);
    }

    bool ElectricLoadCenterDistribution_Impl::setTransformer(const ElectricLoadCenterTransformer& transformer) {
      if (transformer.model() != model()) {
        LOG(Warn, "Cannot set " << transformer.briefDescription() << " on " << briefDescription() << " because it belongs to a different model.");
        return false;
      }
      return setPointer(openstudio::ElectricLoadCenter_DistributionFields::TransformerObjectName, transformer.handle());
    }

    void ElectricLoadCenterDistribution_Impl::resetTransformer() {
      const bool result = setPointer(openstudio::ElectricLoadCenter_DistributionFields::TransformerObjectName, Handle());
      OS_ASSERT(result);
    }

    std::string ElectricLoadCenterDistribution_Impl::storageOperationScheme() const {
      const auto value = getString(openstudio::ElectricLoadCenter_DistributionFields::StorageOperationScheme, true);
      OS_ASSERT(value);
      return *value;
    }

    bool ElectricLoadCenterDistribution_Impl::isStorageOperationSchemeDefaulted() const {
      return isEmpty(openstudio::ElectricLoadCenter_DistributionFields::StorageOperationScheme);
    }

    bool ElectricLoadCenterDistribution_Impl::setStorageOperationScheme(const std::string& operationScheme) {
      return setString(openstudio::ElectricLoadCenter_DistributionFields::StorageOperationScheme, operationScheme);
    }

    void ElectricLoadCenterDistribution_Impl::resetStorageOperationScheme() {
      OS_ASSERT(setString(openstudio::ElectricLoadCenter_DistributionFields::StorageOperationScheme, ""));
    }

    boost::optional<std::string> ElectricLoadCenterDistribution_Impl::storageControlTrackMeterName() const {
      return getString(openstudio::ElectricLoadCenter_DistributionFields::StorageControlTrackMeterName, true, true);
    }

    bool ElectricLoadCenterDistribution_Impl::setStorageControlTrackMeterName(const std::string& meterName) {
      return setString(openstudio::ElectricLoadCenter_DistributionFields::StorageControlTrackMeterName, meterName);
    }

    void ElectricLoadCenterDistribution_Impl::resetStorageControlTrackMeterName() {
      OS_ASSERT(setString(openstudio::ElectricLoadCenter_DistributionFields::StorageControlTrackMeterName, ""));
    }

    boost::optional<ElectricLoadCenterStorageConverter> ElectricLoadCenterDistribution_Impl::storageConverter() const {
      return getObject<ModelObject>().getModelObjectTarget<ElectricLoadCenterStorageConverter>(
        openstudio::ElectricLoadCenter_DistributionFields::StorageConverterObjectName);
    }

    bool ElectricLoadCenterDistribution_Impl::setStorageConverter(const ElectricLoadCenterStorageConverter& converter) {
      if (converter.model() != model()) {
        LOG(Warn, "Cannot set " << converter.briefDescription() << " on " << briefDescription() << " because it belongs to a different model.");
        return false;
      }
      return setPointer(openstudio::ElectricLoadCenter_DistributionFields::StorageConverterObjectName, converter.handle());
    }

    void ElectricLoadCenterDistribution_Impl::resetStorageConverter() {
      const bool result = setPointer(openstudio::ElectricLoadCenter_DistributionFields::StorageConverterObjectName, Handle());
      OS_ASSERT(result);
    }

    double ElectricLoadCenterDistribution_Impl::maximumStorageStateofChargeFraction() const {
      const auto value = getDouble(openstudio::ElectricLoadCenter_DistributionFields::MaximumStorageStateofChargeFraction, true);
      OS_ASSERT(value);
      return *value;
    }

    bool ElectricLoadCenterDistribution_Impl::isMaximumStorageStateofChargeFractionDefaulted() const {
      return isEmpty(openstudio::ElectricLoadCenter_DistributionFields::MaximumStorageStateofChargeFraction);
    }

    bool ElectricLoadCenterDistribution_Impl::setMaximumStorageStateofChargeFraction(double maxStateofCharge) {
      const bool result = setDouble(openstudio::ElectricLoadCenter_DistributionFields::MaximumStorageStateofChargeFraction, maxStateofCharge);
      OS_ASSERT(result);
      return result;
    }

    void ElectricLoadCenterDistribution_Impl::resetMaximumStorageStateofChargeFraction() {
      OS_ASSERT(setString(openstudio::ElectricLoadCenter_DistributionFields::MaximumStorageStateofChargeFraction, ""));
    }

    double ElectricLoadCenterDistribution_Impl::minimumStorageStateofChargeFraction() const {
      const auto value = getDouble(openstudio::ElectricLoadCenter_DistributionFields::MinimumStorageStateofChargeFraction, true);
      OS_ASSERT(value);
      return *value;
    }

    bool ElectricLoadCenterDistribution_Impl::isMinimumStorageStateofChargeFractionDefaulted() const {
      return isEmpty(openstudio::ElectricLoadCenter_DistributionFields::MinimumStorageStateofChargeFraction);
    }

    bool ElectricLoadCenterDistribution_Impl::setMinimumStorageStateofChargeFraction(double minStateofCharge) {
      const bool result = setDouble(openstudio::ElectricLoadCenter_DistributionFields::MinimumStorageStateofChargeFraction, minStateofCharge);
      OS_ASSERT(result);
      return result;
    }

    void ElectricLoadCenterDistribution_Impl::resetMinimumStorageStateofChargeFraction() {
      OS_ASSERT(setString(openstudio::ElectricLoadCenter_DistributionFields::MinimumStorageStateofChargeFraction, ""));
    }

    boost::optional<double> ElectricLoadCenterDistribution_Impl::designStorageControlChargePower() const {
      return getDouble(openstudio::ElectricLoadCenter_DistributionFields::DesignStorageControlChargePower, true);
    }

    bool ElectricLoadCenterDistribution_Impl::setDesignStorageControlChargePower(double designStorageControlChargePower) {
      const bool result =
        setDouble(openstudio::ElectricLoadCenter_DistributionFields::DesignStorageControlChargePower, designStorageControlChargePower);
      OS_ASSERT(result);
      return result;
    }

    void ElectricLoadCenterDistribution_Impl::resetDesignStorageControlChargePower() {
      OS_ASSERT(setString(openstudio::ElectricLoadCenter_DistributionFields::DesignStorageControlChargePower, ""));
    }

    boost::optional<Schedule> ElectricLoadCenterDistribution_Impl::storageChargePowerFractionSchedule() const {
      return getObject<ModelObject>().getModelObjectTarget<Schedule>(
        openstudio::ElectricLoadCenter_DistributionFields::StorageChargePowerFractionScheduleName);
    }

    bool ElectricLoadCenterDistribution_Impl::setStorageChargePowerFractionSchedule(Schedule& schedule) {
      return setSchedule(openstudio::ElectricLoadCenter_DistributionFields::StorageChargePowerFractionScheduleName,
                         "ElectricLoadCenterDistribution", "Storage Charge Power Fraction", schedule);
    }

    void ElectricLoadCenterDistribution_Impl::resetStorageChargePowerFractionSchedule() {
      const bool result = setPointer(openstudio::ElectricLoadCenter_DistributionFields::StorageChargePowerFractionScheduleName, Handle());
      OS_ASSERT(result);
    }

    boost::optional<double> ElectricLoadCenterDistribution_Impl::designStorageControlDischargePower() const {
      return getDouble(openstudio::ElectricLoadCenter_DistributionFields::DesignStorageControlDischargePower, true);
    }

    bool ElectricLoadCenterDistribution_Impl::setDesignStorageControlDischargePower(double designStorageControlDischargePower) {
      const bool result =
        setDouble(openstudio::ElectricLoadCenter_DistributionFields::DesignStorageControlDischargePower, designStorageControlDischargePower);
      OS_ASSERT(result);
      return result;
    }

    void ElectricLoadCenterDistribution_Impl::resetDesignStorageControlDischargePower() {
      OS_ASSERT(setString(openstudio::ElectricLoadCenter_DistributionFields::DesignStorageControlDischargePower, ""));
    }

    boost::optional<Schedule> ElectricLoadCenterDistribution_Impl::storageDischargePowerFractionSchedule() const {
      return getObject<ModelObject>().getModelObjectTarget<Schedule>(
        openstudio::ElectricLoadCenter_DistributionFields::StorageDischargePowerFractionScheduleName);
    }

    bool ElectricLoadCenterDistribution_Impl::setStorageDischargePowerFractionSchedule(Schedule& schedule) {
      return setSchedule(openstudio::ElectricLoadCenter_DistributionFields::StorageDischargePowerFractionScheduleName,
                         "ElectricLoadCenterDistribution", "Storage Discharge Power Fraction", schedule);
    }

    void ElectricLoadCenterDistribution_Impl::resetStorageDischargePowerFractionSchedule() {
      const bool result = setPointer(openstudio::ElectricLoadCenter_DistributionFields::StorageDischargePowerFractionScheduleName, Handle());
      OS_ASSERT(result);
    }

    boost::optional<double> ElectricLoadCenterDistribution_Impl::storageControlUtilityDemandTarget() const {
      return getDouble(openstudio::ElectricLoadCenter_DistributionFields::StorageControlUtilityDemandTarget, true);
    }

    bool ElectricLoadCenterDistribution_Impl::setStorageControlUtilityDemandTarget(double storageControlUtilityDemandTarget) {
      const bool result =
        setDouble(openstudio::ElectricLoadCenter_DistributionFields::StorageControlUtilityDemandTarget, storageControlUtilityDemandTarget);
      OS_ASSERT(result);
      return result;
    }

    void ElectricLoadCenterDistribution_Impl::resetStorageControlUtilityDemandTarget() {
      OS_ASSERT(setString(openstudio::ElectricLoadCenter_DistributionFields::StorageControlUtilityDemandTarget, ""));
    }

    Schedule ElectricLoadCenterDistribution_Impl::storageControlUtilityDemandTargetFractionSchedule() const {
      if (auto schedule = getObject<ModelObject>().getModelObjectTarget<Schedule>(openstudio::ElectricLoadCenter_DistributionFields::StorageControlUtilityDemandTargetFractionScheduleName)) {
        return *schedule;
      }
      return model().alwaysOnDiscreteSchedule();
    }

    bool ElectricLoadCenterDistribution_Impl::isStorageControlUtilityDemandTargetFractionScheduleDefaulted() const {
      return isEmpty(openstudio::ElectricLoadCenter_DistributionFields::StorageControlUtilityDemandTargetFractionScheduleName);
    }

    bool ElectricLoadCenterDistribution_Impl::setStorageControlUtilityDemandTargetFractionSchedule(Schedule& schedule) {
      return setSchedule(openstudio::ElectricLoadCenter_DistributionFields::StorageControlUtilityDemandTargetFractionScheduleName, "ElectricLoadCenterDistribution",
                         "Storage Control Utility Demand Target Fraction", schedule);
    }

    void ElectricLoadCenterDistribution_Impl::resetStorageControlUtilityDemandTargetFractionSchedule() {
      const bool result = setPointer(openstudio::ElectricLoadCenter_DistributionFields::StorageControlUtilityDemandTargetFractionScheduleName, Handle());
      OS_ASSERT(result);
    }

    bool ElectricLoadCenterDistribution_Impl::validityCheck() const {
      // Ported from Model. A missing input logs an error and fails the check; an object that EnergyPlus ignores logs a
      // warning only.
      bool result = true;
      const std::string bussType = electricalBussType();

      const auto inverter = this->inverter();
      const bool bussWithInverter = (bussType == "DirectCurrentWithInverter") || (bussType == "DirectCurrentWithInverterDCStorage")
                                    || (bussType == "DirectCurrentWithInverterACStorage");
      if (inverter && !bussWithInverter) {
        LOG(Warn, briefDescription() << ": EnergyPlus ignores " << inverter->briefDescription() << " on electrical bus type '" << bussType << "'.");
      } else if (!inverter && bussWithInverter) {
        result = false;
        LOG(Error, briefDescription() << ": Electrical bus type '" << bussType << "' requires an inverter, but none is set.");
      }

      const auto storage = electricalStorage();
      const bool bussWithStorage = (bussType == "AlternatingCurrentWithStorage") || (bussType == "DirectCurrentWithInverterDCStorage")
                                   || (bussType == "DirectCurrentWithInverterACStorage");
      if (storage && !bussWithStorage) {
        LOG(Warn, briefDescription() << ": EnergyPlus ignores " << storage->briefDescription() << " on electrical bus type '" << bussType << "'.");
      } else if (!storage && bussWithStorage) {
        // Model only logs this
        result = false;
        LOG(Error, briefDescription() << ": Electrical bus type '" << bussType << "' requires electrical storage, but none is set.");
      } else if (storage) {
        const std::string scheme = storageOperationScheme();
        std::vector<std::string> missing;
        if (scheme == "TrackMeterDemandStoreExcessOnSite") {
          if (!storageControlTrackMeterName()) {
            missing.emplace_back("Storage Control Track Meter Name");
          }
        } else if ((scheme == "TrackChargeDischargeSchedules") || (scheme == "FacilityDemandLeveling")) {
          if (!storageConverter()) {
            missing.emplace_back("Storage Converter Object Name");
          }
          if (!designStorageControlChargePower()) {
            missing.emplace_back("Design Storage Control Charge Power");
          }
          if (!designStorageControlDischargePower()) {
            missing.emplace_back("Design Storage Control Discharge Power");
          }
          if (scheme == "TrackChargeDischargeSchedules") {
            if (!storageChargePowerFractionSchedule()) {
              missing.emplace_back("Storage Charge Power Fraction Schedule Name");
            }
            if (!storageDischargePowerFractionSchedule()) {
              missing.emplace_back("Storage Discharge Power Fraction Schedule Name");
            }
          } else if (!storageControlUtilityDemandTarget()) {
            missing.emplace_back("Storage Control Utility Demand Target");
          }
        }
        for (const auto& field : missing) {
          result = false;
          LOG(Error, briefDescription() << ": Storage operation scheme '" << scheme << "' requires '" << field << "', but it is blank.");
        }
      }

      return result;
    }

    std::vector<std::string> ElectricLoadCenterDistribution_Impl::generatorOperationSchemeTypeValues() const {
      return openstudio::epmodel::ElectricLoadCenterDistribution::generatorOperationSchemeTypeValues();
    }

    std::vector<std::string> ElectricLoadCenterDistribution_Impl::electricalBussTypeValues() const {
      return openstudio::epmodel::ElectricLoadCenterDistribution::electricalBussTypeValues();
    }

    std::vector<std::string> ElectricLoadCenterDistribution_Impl::storageOperationSchemeValues() const {
      return openstudio::epmodel::ElectricLoadCenterDistribution::storageOperationSchemeValues();
    }

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio
