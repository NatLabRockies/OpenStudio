/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_ELECTRICLOADCENTERSTORAGECONVERTER_IMPL_HPP
#define EPMODEL_ELECTRICLOADCENTERSTORAGECONVERTER_IMPL_HPP

#include "ParentObject/ParentObject_Impl.hpp"

namespace openstudio {
namespace epmodel {

  class Curve;
  class ElectricLoadCenterDistribution;
  class ThermalZone;

  namespace detail {

    class EPMODEL_API ElectricLoadCenterStorageConverter_Impl : public ParentObject_Impl
    {
     public:
      using ParentObject_Impl::ParentObject_Impl;
      virtual ~ElectricLoadCenterStorageConverter_Impl() override = default;

      boost::optional<ElectricLoadCenterDistribution> electricLoadCenterDistribution() const;

      // availabilitySchedule field
      Schedule availabilitySchedule() const;
      bool isAvailabilityScheduleDefaulted() const;
      bool setAvailabilitySchedule(Schedule& schedule);
      void resetAvailabilitySchedule();

      std::string powerConversionEfficiencyMethod() const;

      // simpleFixedEfficiency field
      boost::optional<double> simpleFixedEfficiency() const;
      bool setSimpleFixedEfficiency(double simpleFixedEfficiency);

      // designMaximumContinuousInputPower field
      boost::optional<double> designMaximumContinuousInputPower() const;
      bool setDesignMaximumContinuousInputPower(double designMaximumContinuousInputPower);

      // efficiencyFunctionofPowerCurve field
      boost::optional<Curve> efficiencyFunctionofPowerCurve() const;
      bool setEfficiencyFunctionofPowerCurve(const Curve& efficiencyFunctionofPowerCurve);

      // ancillaryPowerConsumedInStandby field
      double ancillaryPowerConsumedInStandby() const;
      bool isAncillaryPowerConsumedInStandbyDefaulted() const;
      bool setAncillaryPowerConsumedInStandby(double ancillaryPowerConsumedInStandby);
      void resetAncillaryPowerConsumedInStandby();

      // thermalZone field
      boost::optional<ThermalZone> thermalZone() const;
      bool setThermalZone(const ThermalZone& thermalZone);
      void resetThermalZone();

      // radiativeFraction field
      double radiativeFraction() const;
      bool isRadiativeFractionDefaulted() const;
      bool setRadiativeFraction(double radiativeFraction);
      void resetRadiativeFraction();

     private:
      REGISTER_LOGGER("openstudio.epmodel.ElectricLoadCenterStorageConverter");
    };

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio

#endif
