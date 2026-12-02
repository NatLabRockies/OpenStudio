/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_SPACELOADINSTANCE_IMPL_HPP
#define EPMODEL_SPACELOADINSTANCE_IMPL_HPP

#include "EPModelAPI.hpp"
#include "SpaceLoad/SpaceLoad_Impl.hpp"

namespace openstudio {
namespace epmodel {

  class SpaceLoadDefinition;
  class SpaceLoadInstance;

  namespace detail {

    struct LoadContext;

    class EPMODEL_API SpaceLoadInstance_Impl : public SpaceLoad_Impl
    {
     public:
      using SpaceLoad_Impl::SpaceLoad_Impl;
      virtual ~SpaceLoadInstance_Impl() override = default;

      // Canonical form guarantees a resolved definition, see doCanonicalize.
      SpaceLoadDefinition definition() const;
      virtual bool setDefinition(const SpaceLoadDefinition& definition) = 0;
      void makeUnique();

      double multiplier() const;
      bool isMultiplierDefaulted() const;

     protected:
      friend class openstudio::epmodel::SpaceLoadInstance;

      virtual unsigned definitionIndex() const = 0;
      virtual unsigned multiplierIndex() const = 0;

      void doCanonicalize(LoadContext& context) override;
    };

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio

#endif
