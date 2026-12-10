/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_ELECTRICLOADCENTERDISTRIBUTION_HPP
#define EPMODEL_ELECTRICLOADCENTERDISTRIBUTION_HPP

#include "EPModelAPI.hpp"
#include "ParentObject/ParentObject.hpp"

#include <utilities/idd/IddEnums.hxx>

#include <memory>
#include <vector>

namespace openstudio {
namespace epmodel {

  class ElectricalStorage;
  class ElectricLoadCenterStorageConverter;
  class ElectricLoadCenterTransformer;
  class Generator;
  class Inverter;
  class Model;
  class Schedule;

  namespace detail {
    class ElectricLoadCenterDistribution_Impl;
  }

/** \brief Defines how generators, an inverter, electrical storage, and purchased electricity are distributed and controlled.
 *
 * \par EnergyPlus object
 * \epobject{group-electric-load-center-generator.html#electricloadcenterdistribution,ElectricLoadCenter:Distribution},
 * with an <code>ElectricLoadCenter:Generators</code> list for its generators.
 *
 * \par Important behavior
 * - <code>addGenerator(...)</code> creates the <code>ElectricLoadCenter:Generators</code> list when the load center has
 *   none, naming it after the load center. Each row gets the generator's object type,
 *   <code>ratedElectricPowerOutput()</code>, <code>availabilitySchedule()</code>, and
 *   <code>ratedThermaltoElectricalPowerRatio()</code>. Changing a generator's rated power or availability schedule updates its rows (see
 *   <code>Generator</code>).
 * - A generator and an inverter each belong to one load center: <code>addGenerator(...)</code> and
 *   <code>setInverter(...)</code> take them off the load center that <code>electricLoadCenterDistribution()</code>
 *   returns. A generator list or inverter that several load centers already share, which only an imported IDF or
 *   lower-level edits can produce, has no single load center and stays on the others.
 * - EnergyPlus requires at least one generator in an <code>ElectricLoadCenter:Generators</code> list, so
 *   <code>removeGenerator(...)</code> removes the list along with its last generator, and
 *   <code>resetGenerators()</code> removes the list. Removing a generator takes it off its load centers first.
 * - <code>remove()</code> also removes the load center's <code>ElectricLoadCenter:Generators</code> list, but not the
 *   generators, inverter, electrical storage, storage converter, or transformer.
 * - Objects from another model are rejected.
 *
 * \par OpenStudio Model API
 * The corresponding OpenStudio Model class is <code>openstudio::model::ElectricLoadCenterDistribution</code>.
 *
 * - <b>Changed:</b> OpenStudio Model defaults the generator operation scheme to <code>Baseload</code> and the electrical
 *   bus type to <code>DirectCurrentWithInverter</code>. EnergyPlus has no default scheme and defaults the bus type to
 *   <code>AlternatingCurrent</code>. To match Model's defaults, <code>addGenerator(...)</code> sets a blank scheme to
 *   <code>Baseload</code>, and <code>setInverter(...)</code> sets a blank bus type to
 *   <code>DirectCurrentWithInverter</code>. The scheme stays after the last generator is removed, and a load center
 *   with generators but no inverter keeps the EnergyPlus <code>AlternatingCurrent</code> default.
 * - <b>Changed:</b> <code>removeGenerator(...)</code> and <code>resetGenerators()</code> leave the electrical bus type
 *   unchanged; Model resets it when no generators remain.
 * - <b>Changed:</b> <code>children()</code> returns no objects; Model returns the generator list, inverter, electrical
 *   storage, and transformer.
 * - <b>Changed:</b> <code>remove()</code> removes only the load center and its generator list; Model also removes the
 *   inverter, electrical storage, and transformer.
 * - <b>Changed:</b> <code>validityCheck()</code> returns false when the bus type requires electrical storage and none is
 *   set; Model only logs an error.
 *
 * \par Known limitations
 * Only objects derived from <code>Generator</code>, <code>Inverter</code>, and <code>ElectricalStorage</code> can be
 * attached or returned. <code>generators()</code>, <code>inverter()</code>, and <code>electricalStorage()</code> skip
 * EnergyPlus objects that EPModel wraps without those bases, such as <code>Generator:CombustionTurbine</code>,
 * <code>ElectricLoadCenter:Inverter:FunctionOfPower</code>, and <code>ElectricLoadCenter:Storage:Battery</code>.
 */
  class EPMODEL_API ElectricLoadCenterDistribution : public ParentObject
  {
   public:
    explicit ElectricLoadCenterDistribution(const Model& model);

    virtual ~ElectricLoadCenterDistribution() override = default;
    ElectricLoadCenterDistribution(const ElectricLoadCenterDistribution& other) = default;
    ElectricLoadCenterDistribution(ElectricLoadCenterDistribution&& other) = default;
    ElectricLoadCenterDistribution& operator=(const ElectricLoadCenterDistribution&) = default;
    ElectricLoadCenterDistribution& operator=(ElectricLoadCenterDistribution&&) = default;

    static IddObjectType iddObjectType();

    static std::vector<std::string> generatorOperationSchemeTypeValues();
    static std::vector<std::string> electricalBussTypeValues();
    static std::vector<std::string> storageOperationSchemeValues();

    std::vector<Generator> generators() const;
    bool addGenerator(const Generator& generator);
    bool removeGenerator(const Generator& generator);
    void resetGenerators();

    std::string generatorOperationSchemeType() const;
    bool isGeneratorOperationSchemeTypeDefaulted() const;
    bool setGeneratorOperationSchemeType(const std::string& generatorOperationSchemeType);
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
    bool isElectricalBussTypeDefaulted() const;
    bool setElectricalBussType(const std::string& electricalBussType);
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
    bool isStorageOperationSchemeDefaulted() const;
    bool setStorageOperationScheme(const std::string& operationScheme);
    void resetStorageOperationScheme();

    boost::optional<std::string> storageControlTrackMeterName() const;
    bool setStorageControlTrackMeterName(const std::string& meterName);
    void resetStorageControlTrackMeterName();

    boost::optional<ElectricLoadCenterStorageConverter> storageConverter() const;
    bool setStorageConverter(const ElectricLoadCenterStorageConverter& converter);
    void resetStorageConverter();

    double maximumStorageStateofChargeFraction() const;
    bool isMaximumStorageStateofChargeFractionDefaulted() const;
    bool setMaximumStorageStateofChargeFraction(double maxStateofCharge);
    void resetMaximumStorageStateofChargeFraction();

    double minimumStorageStateofChargeFraction() const;
    bool isMinimumStorageStateofChargeFractionDefaulted() const;
    bool setMinimumStorageStateofChargeFraction(double minStateofCharge);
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

   protected:
    using ImplType = detail::ElectricLoadCenterDistribution_Impl;

    friend class Model;
    friend class openstudio::IdfObject;
    friend class openstudio::detail::IdfObject_Impl;

    explicit ElectricLoadCenterDistribution(std::shared_ptr<detail::ElectricLoadCenterDistribution_Impl> impl);
  };

}  // namespace epmodel
}  // namespace openstudio

#endif
