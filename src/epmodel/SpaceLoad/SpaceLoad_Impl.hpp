/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_SPACELOAD_IMPL_HPP
#define EPMODEL_SPACELOAD_IMPL_HPP

#include "EPModelAPI.hpp"
#include "ModelObject/ModelObject_Impl.hpp"

#include <boost/optional.hpp>

namespace openstudio {
namespace epmodel {

  class Space;
  class SpaceType;

  namespace detail {

    struct LoadContext;

    class EPMODEL_API SpaceLoad_Impl : public ModelObject_Impl
    {
     public:
      using ModelObject_Impl::ModelObject_Impl;
      virtual ~SpaceLoad_Impl() override = default;

      boost::optional<Space> space() const;
      bool setSpace(const Space& space);
      void resetSpace();

      boost::optional<SpaceType> spaceType() const;
      bool setSpaceType(const SpaceType& spaceType);
      void resetSpaceType();

     protected:
      // Index of the "Zone or ZoneList or Space or SpaceList Name" field, which differs between object types.
      virtual unsigned parentIndex() const = 0;

      void doCanonicalize(LoadContext& context) override;
    };

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio

#endif
