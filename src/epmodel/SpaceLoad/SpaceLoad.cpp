/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "SpaceLoad.hpp"
#include "SpaceLoad_Impl.hpp"
#include "PlanarSurfaceGroup/Space.hpp"
#include "PlanarSurfaceGroup/Space_Impl.hpp"
#include "ModelObject/SpaceType.hpp"
#include "ModelObject/SpaceType_Impl.hpp"

#include "Model.hpp"

#include <utilities/core/Assert.hpp>

namespace openstudio {
namespace epmodel {

  SpaceLoad::SpaceLoad(IddObjectType type, const Model& model) : ModelObject(type, model) {}

  SpaceLoad::SpaceLoad(std::shared_ptr<ImplType> impl) : ModelObject(std::static_pointer_cast<detail::ModelObject_Impl>(std::move(impl))) {}

  boost::optional<Space> SpaceLoad::space() const {
    return getImpl<detail::SpaceLoad_Impl>()->space();
  }

  bool SpaceLoad::setSpace(const Space& space) {
    return getImpl<detail::SpaceLoad_Impl>()->setSpace(space);
  }

  void SpaceLoad::resetSpace() {
    getImpl<detail::SpaceLoad_Impl>()->resetSpace();
  }

  boost::optional<SpaceType> SpaceLoad::spaceType() const {
    return getImpl<detail::SpaceLoad_Impl>()->spaceType();
  }

  bool SpaceLoad::setSpaceType(const SpaceType& spaceType) {
    return getImpl<detail::SpaceLoad_Impl>()->setSpaceType(spaceType);
  }

  void SpaceLoad::resetSpaceType() {
    getImpl<detail::SpaceLoad_Impl>()->resetSpaceType();
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    boost::optional<Space> SpaceLoad_Impl::space() const {
      return getObject<ModelObject>().getModelObjectTarget<Space>(parentIndex());
    }

    bool SpaceLoad_Impl::setSpace(const Space& space) {
      if (space.model() != model()) {
        return false;
      }
      return setPointer(parentIndex(), space.handle());
    }

    void SpaceLoad_Impl::resetSpace() {
      OS_ASSERT(setString(parentIndex(), ""));
    }

    boost::optional<SpaceType> SpaceLoad_Impl::spaceType() const {
      return getObject<ModelObject>().getModelObjectTarget<SpaceType>(parentIndex());
    }

    bool SpaceLoad_Impl::setSpaceType(const SpaceType& spaceType) {
      if (spaceType.model() != model()) {
        return false;
      }
      // The IDD object-list rejects a SpaceList where the parent must be a zone or space.
      return setPointer(parentIndex(), spaceType.handle());
    }

    void SpaceLoad_Impl::resetSpaceType() {
      OS_ASSERT(setString(parentIndex(), ""));
    }

    void SpaceLoad_Impl::doCanonicalize(LoadContext& context) {
      // EnergyPlus requires a parent; keep the load so the user can assign one rather than silently dropping it.
      if (getTarget(parentIndex())) {
        return;
      }
      const std::string description = iddObject().name() + " '" + nameString() + "'";
      const auto rawName = getString(parentIndex(), false, true).value_or("");
      if (rawName.empty()) {
        addLoadWarning(context, description + " has a blank parent zone or space.");
      } else {
        addLoadWarning(context, "Preserved unresolved parent reference '" + rawName + "' on " + description + ".");
      }
    }

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio
