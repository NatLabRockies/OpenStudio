/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "SpaceList.hpp"
#include "SpaceList_Impl.hpp"
#include "BuildingStory.hpp"

#include "PlanarSurfaceGroup/Space.hpp"
#include "PlanarSurfaceGroup/Space_Impl.hpp"

#include <utilities/idd/IddEnums.hxx>
#include <utilities/idd/SpaceList_FieldEnums.hxx>
#include <utilities/idf/IdfExtensibleGroup.hpp>
#include <utilities/idf/WorkspaceExtensibleGroup.hpp>

namespace openstudio {
namespace epmodel {

  SpaceList::SpaceList(const Model& model) : ModelObject(SpaceList::iddObjectType(), model) {}

  SpaceList::SpaceList(std::shared_ptr<detail::SpaceList_Impl> impl) : ModelObject(std::move(impl)) {}

  IddObjectType SpaceList::iddObjectType() {
    return IddObjectType::SpaceList;
  }

  bool SpaceList::addSpace(const Space& space) {
    return getImpl<detail::SpaceList_Impl>()->addSpace(space);
  }

  std::vector<Space> SpaceList::spaces() const {
    return getImpl<detail::SpaceList_Impl>()->spaces();
  }

  bool SpaceList::removeSpace(const Space& space) {
    return getImpl<detail::SpaceList_Impl>()->removeSpace(space);
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    bool SpaceList_Impl::addSpace(const Space& space) {
      auto group = getObject<SpaceList>().pushExtensibleGroup().cast<WorkspaceExtensibleGroup>();
      return group.setPointer(openstudio::SpaceListExtensibleFields::SpaceName, space.handle());
    }

    std::vector<Space> SpaceList_Impl::spaces() const {
      std::vector<Space> result;
      for (const auto& eg : extensibleGroups()) {
        auto group = eg.cast<WorkspaceExtensibleGroup>();
        if (auto wo = group.getTarget(openstudio::SpaceListExtensibleFields::SpaceName)) {
          result.push_back(wo->cast<Space>());
        }
      }
      return result;
    }

    bool SpaceList_Impl::removeSpace(const Space& space) {
      bool removed = false;
      const auto groups = extensibleGroups();
      // Erase from the back so the remaining indices stay valid.
      for (auto i = static_cast<int>(groups.size()) - 1; i >= 0; --i) {
        auto group = groups[i].cast<WorkspaceExtensibleGroup>();
        auto target = group.getTarget(openstudio::SpaceListExtensibleFields::SpaceName);
        if (target && (target->handle() == space.handle()) && !eraseExtensibleGroup(static_cast<unsigned>(i)).empty()) {
          removed = true;
        }
      }
      return removed;
    }

    void SpaceList_Impl::doCanonicalize(LoadContext& /*context*/) {
      auto thisList = getObject<SpaceList>();
      BuildingStory::fromSpaceList(thisList);
    }

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio
