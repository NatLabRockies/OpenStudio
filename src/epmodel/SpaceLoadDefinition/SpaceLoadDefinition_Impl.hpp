/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_SPACELOADDEFINITION_IMPL_HPP
#define EPMODEL_SPACELOADDEFINITION_IMPL_HPP

#include "EPModelAPI.hpp"
#include "ResourceObject/ResourceObject_Impl.hpp"

#include <vector>

namespace openstudio {
namespace epmodel {

  class SpaceLoadInstance;

  namespace detail {

    class EPMODEL_API SpaceLoadDefinition_Impl : public ResourceObject_Impl
    {
     public:
      using ResourceObject_Impl::ResourceObject_Impl;
      virtual ~SpaceLoadDefinition_Impl() override = default;

      // Instances cannot exist without their definition, so they are removed along with it.
      std::vector<IdfObject> remove() override;

      std::vector<SpaceLoadInstance> instances() const;
    };

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio

#endif
