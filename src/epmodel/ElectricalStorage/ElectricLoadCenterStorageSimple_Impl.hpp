/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_ELECTRICLOADCENTERSTORAGESIMPLE_IMPL_HPP
#define EPMODEL_ELECTRICLOADCENTERSTORAGESIMPLE_IMPL_HPP

#include "ElectricalStorage/ElectricalStorage_Impl.hpp"

namespace openstudio {
namespace epmodel {

  namespace detail {

    class EPMODEL_API ElectricLoadCenterStorageSimple_Impl : public ElectricalStorage_Impl
    {
     public:
      using ElectricalStorage_Impl::ElectricalStorage_Impl;
      virtual ~ElectricLoadCenterStorageSimple_Impl() override = default;

      virtual boost::optional<ThermalZone> thermalZone() const override;
      virtual bool setThermalZone(const ThermalZone& thermalZone) override;
      virtual void resetThermalZone() override;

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
    };

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio

#endif
