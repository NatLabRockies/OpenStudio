/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_ELECTRICLOADCENTERINVERTERPVWATTS_IMPL_HPP
#define EPMODEL_ELECTRICLOADCENTERINVERTERPVWATTS_IMPL_HPP

#include "Inverter/Inverter_Impl.hpp"

namespace openstudio {
namespace epmodel {

  namespace detail {

    class EPMODEL_API ElectricLoadCenterInverterPVWatts_Impl : public Inverter_Impl
    {
     public:
      using Inverter_Impl::Inverter_Impl;
      virtual ~ElectricLoadCenterInverterPVWatts_Impl() override = default;

      double dcToACSizeRatio() const;
      bool setDCToACSizeRatio(double dcToACSizeRatio);
      bool isDCToACSizeRatioDefaulted() const;
      void resetDCToACSizeRatio();

      double inverterEfficiency() const;
      bool setInverterEfficiency(double inverterEfficiency);
      bool isInverterEfficiencyDefaulted() const;
      void resetInverterEfficiency();
    };

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio

#endif
