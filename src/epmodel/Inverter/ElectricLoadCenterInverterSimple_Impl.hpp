/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_ELECTRICLOADCENTERINVERTERSIMPLE_IMPL_HPP
#define EPMODEL_ELECTRICLOADCENTERINVERTERSIMPLE_IMPL_HPP

#include "Inverter/Inverter_Impl.hpp"

namespace openstudio {
namespace epmodel {

  namespace detail {

    class EPMODEL_API ElectricLoadCenterInverterSimple_Impl : public Inverter_Impl
    {
     public:
      using Inverter_Impl::Inverter_Impl;
      virtual ~ElectricLoadCenterInverterSimple_Impl() override = default;

      virtual boost::optional<ThermalZone> thermalZone() const override;
      virtual bool setThermalZone(const ThermalZone& thermalZone) override;
      virtual void resetThermalZone() override;

      boost::optional<Schedule> availabilitySchedule() const;
      bool setAvailabilitySchedule(Schedule& schedule);
      void resetAvailabilitySchedule();

      boost::optional<double> radiativeFraction() const;
      bool setRadiativeFraction(double radiativeFraction);
      void resetRadiativeFraction();

      boost::optional<double> inverterEfficiency() const;
      bool setInverterEfficiency(double inverterEfficiency);
      void resetInverterEfficiency();
    };

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio

#endif
