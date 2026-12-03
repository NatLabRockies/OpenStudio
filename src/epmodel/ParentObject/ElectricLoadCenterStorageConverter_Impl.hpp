/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_ELECTRICLOADCENTERSTORAGECONVERTER_IMPL_HPP
#define EPMODEL_ELECTRICLOADCENTERSTORAGECONVERTER_IMPL_HPP

#include "ParentObject/ParentObject_Impl.hpp"

namespace openstudio {
namespace epmodel {

  namespace detail {

    class EPMODEL_API ElectricLoadCenterStorageConverter_Impl : public ParentObject_Impl
    {
     public:
      using ParentObject_Impl::ParentObject_Impl;
      virtual ~ElectricLoadCenterStorageConverter_Impl() override = default;

      const std::vector<std::string>& outputVariableNames() const override;

      std::string powerConversionEfficiencyMethod() const;

      // simpleFixedEfficiency field
      boost::optional<double> simpleFixedEfficiency() const;
      bool setSimpleFixedEfficiency(double simpleFixedEfficiency);

      // designMaximumContinuousInputPower field
      boost::optional<double> designMaximumContinuousInputPower() const;
      bool setDesignMaximumContinuousInputPower(double designMaximumContinuousInputPower);

      // ancillaryPowerConsumedInStandby field
      double ancillaryPowerConsumedInStandby() const;
      bool isAncillaryPowerConsumedInStandbyDefaulted() const;
      bool setAncillaryPowerConsumedInStandby(double ancillaryPowerConsumedInStandby);
      void resetAncillaryPowerConsumedInStandby();

      // radiativeFraction field
      double radiativeFraction() const;
      bool isRadiativeFractionDefaulted() const;
      bool setRadiativeFraction(double radiativeFraction);
      void resetRadiativeFraction();
    };

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio

#endif
