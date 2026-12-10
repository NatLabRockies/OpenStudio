/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_ELECTRICLOADCENTERSTORAGESIMPLE_HPP
#define EPMODEL_ELECTRICLOADCENTERSTORAGESIMPLE_HPP

#include "EPModelAPI.hpp"
#include "ElectricalStorage/ElectricalStorage.hpp"

#include <utilities/idd/IddEnums.hxx>

#include <memory>

namespace openstudio {
namespace epmodel {

  class Model;
  class Schedule;

  namespace detail {
    class ElectricLoadCenterStorageSimple_Impl;
  }

  /** \brief Represents a simple electrical storage device.
   *
   * \par EnergyPlus object
   * \epobject{group-electric-load-center-generator.html#electricloadcenterstoragesimple,ElectricLoadCenter:Storage:Simple}
   *
   * \par OpenStudio Model API
   * The corresponding OpenStudio Model class is
   * <code>openstudio::model::ElectricLoadCenterStorageSimple</code>.
   *
   * No known public API differences.
   *
   * \par Known limitations
   * No known EPModel-specific limitations.
   */
  class EPMODEL_API ElectricLoadCenterStorageSimple : public ElectricalStorage
  {
   public:
    explicit ElectricLoadCenterStorageSimple(const Model& model);

    virtual ~ElectricLoadCenterStorageSimple() override = default;
    ElectricLoadCenterStorageSimple(const ElectricLoadCenterStorageSimple& other) = default;
    ElectricLoadCenterStorageSimple(ElectricLoadCenterStorageSimple&& other) = default;
    ElectricLoadCenterStorageSimple& operator=(const ElectricLoadCenterStorageSimple&) = default;
    ElectricLoadCenterStorageSimple& operator=(ElectricLoadCenterStorageSimple&&) = default;

    static IddObjectType iddObjectType();

    Schedule availabilitySchedule() const;
    bool isAvailabilityScheduleDefaulted() const;
    bool setAvailabilitySchedule(Schedule& schedule);
    void resetAvailabilitySchedule();

    double radiativeFractionforZoneHeatGains() const;
    bool isRadiativeFractionforZoneHeatGainsDefaulted() const;
    bool setRadiativeFractionforZoneHeatGains(double radiativeFractionforZoneHeatGains);
    void resetRadiativeFractionforZoneHeatGains();

    double nominalEnergeticEfficiencyforCharging() const;
    bool isNominalEnergeticEfficiencyforChargingDefaulted() const;
    bool setNominalEnergeticEfficiencyforCharging(double nominalEnergeticEfficiencyforCharging);
    void resetNominalEnergeticEfficiencyforCharging();

    double nominalDischargingEnergeticEfficiency() const;
    bool isNominalDischargingEnergeticEfficiencyDefaulted() const;
    bool setNominalDischargingEnergeticEfficiency(double nominalDischargingEnergeticEfficiency);
    void resetNominalDischargingEnergeticEfficiency();

    double maximumStorageCapacity() const;
    bool setMaximumStorageCapacity(double maximumStorageCapacity);

    double maximumPowerforDischarging() const;
    bool setMaximumPowerforDischarging(double maximumPowerforDischarging);

    double maximumPowerforCharging() const;
    bool setMaximumPowerforCharging(double maximumPowerforCharging);

    double initialStateofCharge() const;
    bool isInitialStateofChargeDefaulted() const;
    bool setInitialStateofCharge(double initialStateofCharge);
    void resetInitialStateofCharge();

   protected:
    using ImplType = detail::ElectricLoadCenterStorageSimple_Impl;

    friend class Model;
    friend class openstudio::IdfObject;
    friend class openstudio::detail::IdfObject_Impl;

    explicit ElectricLoadCenterStorageSimple(std::shared_ptr<detail::ElectricLoadCenterStorageSimple_Impl> impl);
  };

}  // namespace epmodel
}  // namespace openstudio

#endif
