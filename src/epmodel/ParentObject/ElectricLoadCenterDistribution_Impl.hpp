/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_ELECTRICLOADCENTERDISTRIBUTION_IMPL_HPP
#define EPMODEL_ELECTRICLOADCENTERDISTRIBUTION_IMPL_HPP

#include "ParentObject/ParentObject_Impl.hpp"

#include <vector>

namespace openstudio {

class WorkspaceExtensibleGroup;

namespace epmodel {

  class ElectricalStorage;
  class ElectricLoadCenterStorageConverter;
  class ElectricLoadCenterTransformer;
  class Generator;
  class Inverter;
  class Schedule;

  namespace detail {

    class EPMODEL_API ElectricLoadCenterDistribution_Impl : public ParentObject_Impl
    {
     public:
      using ParentObject_Impl::ParentObject_Impl;
      virtual ~ElectricLoadCenterDistribution_Impl() override = default;

      // Also removes the ElectricLoadCenter:Generators list, which only this load center uses
      virtual std::vector<IdfObject> remove() override;

      std::vector<std::string> generatorOperationSchemeTypeValues() const;
      std::vector<std::string> electricalBussTypeValues() const;
      std::vector<std::string> storageOperationSchemeValues() const;

      std::vector<Generator> generators() const;
      bool addGenerator(const Generator& generator);
      // On a list that several load centers share (only possible through lower-level edits or an imported IDF), these
      // change the list for all of them
      bool removeGenerator(const Generator& generator);
      void resetGenerators();

      // Rewrites this generator's rows in the ElectricLoadCenter:Generators list from its current values. Generators
      // call this when a value that the rows copy changes.
      bool updateGeneratorRows(const Generator& generator);

      std::string generatorOperationSchemeType() const;
      bool setGeneratorOperationSchemeType(const std::string& generatorOperationSchemeType);
      bool isGeneratorOperationSchemeTypeDefaulted() const;
      void resetGeneratorOperationSchemeType();

      boost::optional<double> demandLimitSchemePurchasedElectricDemandLimit() const;
      bool setDemandLimitSchemePurchasedElectricDemandLimit(double demandLimitSchemePurchasedElectricDemandLimit);
      void resetDemandLimitSchemePurchasedElectricDemandLimit();

      boost::optional<Schedule> trackScheduleSchemeSchedule() const;
      bool setTrackScheduleSchemeSchedule(Schedule& schedule);
      void resetTrackScheduleSchemeSchedule();

      boost::optional<std::string> trackMeterSchemeMeterName() const;
      bool setTrackMeterSchemeMeterName(const std::string& trackMeterSchemeMeterName);
      void resetTrackMeterSchemeMeterName();

      std::string electricalBussType() const;
      bool setElectricalBussType(const std::string& electricalBussType);
      bool isElectricalBussTypeDefaulted() const;
      void resetElectricalBussType();

      boost::optional<Inverter> inverter() const;
      bool setInverter(const Inverter& inverter);
      void resetInverter();

      boost::optional<ElectricalStorage> electricalStorage() const;
      bool setElectricalStorage(const ElectricalStorage& electricalStorage);
      void resetElectricalStorage();

      boost::optional<ElectricLoadCenterTransformer> transformer() const;
      bool setTransformer(const ElectricLoadCenterTransformer& transformer);
      void resetTransformer();

      std::string storageOperationScheme() const;
      bool setStorageOperationScheme(const std::string& operationScheme);
      bool isStorageOperationSchemeDefaulted() const;
      void resetStorageOperationScheme();

      boost::optional<std::string> storageControlTrackMeterName() const;
      bool setStorageControlTrackMeterName(const std::string& meterName);
      void resetStorageControlTrackMeterName();

      boost::optional<ElectricLoadCenterStorageConverter> storageConverter() const;
      bool setStorageConverter(const ElectricLoadCenterStorageConverter& converter);
      void resetStorageConverter();

      double maximumStorageStateofChargeFraction() const;
      bool setMaximumStorageStateofChargeFraction(double maxStateofCharge);
      bool isMaximumStorageStateofChargeFractionDefaulted() const;
      void resetMaximumStorageStateofChargeFraction();

      double minimumStorageStateofChargeFraction() const;
      bool setMinimumStorageStateofChargeFraction(double minStateofCharge);
      bool isMinimumStorageStateofChargeFractionDefaulted() const;
      void resetMinimumStorageStateofChargeFraction();

      boost::optional<double> designStorageControlChargePower() const;
      bool setDesignStorageControlChargePower(double designStorageControlChargePower);
      void resetDesignStorageControlChargePower();

      boost::optional<Schedule> storageChargePowerFractionSchedule() const;
      bool setStorageChargePowerFractionSchedule(Schedule& schedule);
      void resetStorageChargePowerFractionSchedule();

      boost::optional<double> designStorageControlDischargePower() const;
      bool setDesignStorageControlDischargePower(double designStorageControlDischargePower);
      void resetDesignStorageControlDischargePower();

      boost::optional<Schedule> storageDischargePowerFractionSchedule() const;
      bool setStorageDischargePowerFractionSchedule(Schedule& schedule);
      void resetStorageDischargePowerFractionSchedule();

      boost::optional<double> storageControlUtilityDemandTarget() const;
      bool setStorageControlUtilityDemandTarget(double storageControlUtilityDemandTarget);
      void resetStorageControlUtilityDemandTarget();

      // A blank field means always on, so this returns the always-on schedule like Model
      Schedule storageControlUtilityDemandTargetFractionSchedule() const;
      bool isStorageControlUtilityDemandTargetFractionScheduleDefaulted() const;
      bool setStorageControlUtilityDemandTargetFractionSchedule(Schedule& schedule);
      void resetStorageControlUtilityDemandTargetFractionSchedule();

      // Logs and returns false when the inverter, storage, or storage operation scheme inputs that the bus type and
      // scheme require are missing
      bool validityCheck() const;

     private:
      // The ElectricLoadCenter:Generators list in the Generator List Name field, if any. EPModel has no wrapper for
      // that list: this load center creates and edits it.
      boost::optional<ModelObject> generatorList() const;

      // Writes the generator and the values that EnergyPlus reads from its list row: object type, rated electric power
      // output, availability schedule, and rated thermal to electrical power ratio
      bool setGeneratorRowValues(WorkspaceExtensibleGroup& group, const Generator& generator);

      REGISTER_LOGGER("openstudio.epmodel.ElectricLoadCenterDistribution");
    };

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio

#endif
