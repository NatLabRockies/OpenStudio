/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_GENERATORFUELCELL_IMPL_HPP
#define EPMODEL_GENERATORFUELCELL_IMPL_HPP

#include "Generator/Generator_Impl.hpp"

namespace openstudio {
namespace epmodel {

  namespace detail {

    class EPMODEL_API GeneratorFuelCell_Impl : public Generator_Impl
    {
     public:
      using Generator_Impl::Generator_Impl;
      virtual ~GeneratorFuelCell_Impl() override = default;

      virtual boost::optional<double> ratedElectricPowerOutput() const override;
    };

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio

#endif
