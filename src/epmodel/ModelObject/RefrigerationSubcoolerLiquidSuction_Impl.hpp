/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_REFRIGERATIONSUBCOOLERLIQUIDSUCTION_IMPL_HPP
#define EPMODEL_REFRIGERATIONSUBCOOLERLIQUIDSUCTION_IMPL_HPP

#include "RefrigerationSubcooler_Impl.hpp"

namespace openstudio {
namespace epmodel {

  namespace detail {

    class EPMODEL_API RefrigerationSubcoolerLiquidSuction_Impl : public RefrigerationSubcooler_Impl
    {
     public:
      using RefrigerationSubcooler_Impl::RefrigerationSubcooler_Impl;
      virtual ~RefrigerationSubcoolerLiquidSuction_Impl() override = default;

      const std::vector<std::string>& outputVariableNames() const override;
    };

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio

#endif
