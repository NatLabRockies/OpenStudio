/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_SPACETYPE_IMPL_HPP
#define EPMODEL_SPACETYPE_IMPL_HPP

#include "SpaceList_Impl.hpp"

namespace openstudio {
namespace epmodel {
  namespace detail {

    /** Registered Impl for every EnergyPlus SpaceList, so that each one casts to both SpaceList and SpaceType. */
    class EPMODEL_API SpaceType_Impl : public SpaceList_Impl
    {
     public:
      using SpaceList_Impl::SpaceList_Impl;
      virtual ~SpaceType_Impl() override = default;
    };

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio

#endif
