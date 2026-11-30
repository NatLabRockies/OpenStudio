/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "SpaceLoadDefinition.hpp"
#include "SpaceLoadDefinition_Impl.hpp"
#include "SpaceLoadInstance/SpaceLoadInstance.hpp"
#include "SpaceLoadInstance/SpaceLoadInstance_Impl.hpp"

#include "Model.hpp"

namespace openstudio {
namespace epmodel {

  SpaceLoadDefinition::SpaceLoadDefinition(IddObjectType type, const Model& model) : ResourceObject(type, model) {}

  SpaceLoadDefinition::SpaceLoadDefinition(std::shared_ptr<ImplType> impl)
    : ResourceObject(std::static_pointer_cast<detail::ResourceObject_Impl>(std::move(impl))) {}

  std::vector<SpaceLoadInstance> SpaceLoadDefinition::instances() const {
    return getImpl<detail::SpaceLoadDefinition_Impl>()->instances();
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    std::vector<IdfObject> SpaceLoadDefinition_Impl::remove() {
      // EnergyPlus requires every instance to reference a definition, so instances are removed along with it.
      // Like Model, the definition's removed objects come first in the result, followed by the instances'.
      std::vector<IdfObject> removedInstances;
      for (auto& instance : instances()) {
        auto removed = instance.remove();
        removedInstances.insert(removedInstances.end(), removed.begin(), removed.end());
      }
      auto result = ResourceObject_Impl::remove();
      result.insert(result.end(), removedInstances.begin(), removedInstances.end());
      return result;
    }

    std::vector<SpaceLoadInstance> SpaceLoadDefinition_Impl::instances() const {
      return getObject<ModelObject>().getModelObjectSources<SpaceLoadInstance>();
    }

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio
