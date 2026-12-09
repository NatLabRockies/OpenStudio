/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_ELECTRICALSTORAGE_IMPL_HPP
#define EPMODEL_ELECTRICALSTORAGE_IMPL_HPP

#include "EPModelAPI.hpp"
#include "ParentObject/ParentObject_Impl.hpp"

namespace openstudio {
namespace epmodel {

  class ThermalZone;
  class ElectricLoadCenterDistribution;

  namespace detail {

    class EPMODEL_API ElectricalStorage_Impl : public ParentObject_Impl
    {
     public:
      using ParentObject_Impl::ParentObject_Impl;
      virtual ~ElectricalStorage_Impl() override = default;

      boost::optional<ElectricLoadCenterDistribution> electricLoadCenterDistribution() const;

      // Concrete types with a Zone Name field override these; the others have no zone, as in OpenStudio Model.
      virtual boost::optional<ThermalZone> thermalZone() const;
      virtual bool setThermalZone(const ThermalZone& thermalZone);
      virtual void resetThermalZone();
    };

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio

#endif
