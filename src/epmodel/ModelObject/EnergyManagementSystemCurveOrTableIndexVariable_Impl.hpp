/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_ENERGYMANAGEMENTSYSTEMCURVEORTABLEINDEXVARIABLE_IMPL_HPP
#define EPMODEL_ENERGYMANAGEMENTSYSTEMCURVEORTABLEINDEXVARIABLE_IMPL_HPP

#include "ModelObject_Impl.hpp"

namespace openstudio {
namespace epmodel {

  class Curve;

  namespace detail {

    class EPMODEL_API EnergyManagementSystemCurveOrTableIndexVariable_Impl : public ModelObject_Impl
    {
     public:
      using ModelObject_Impl::ModelObject_Impl;
      virtual ~EnergyManagementSystemCurveOrTableIndexVariable_Impl() override = default;

      ModelObject curveOrTableObject() const;
      bool setCurveOrTableObject(const Curve& allCurves);
    };

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio

#endif
