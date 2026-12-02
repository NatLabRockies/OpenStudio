/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "SpaceLoadInstance/SpaceLoadInstance.hpp"
#include "SpaceLoadInstance/SpaceLoadInstance_Impl.hpp"
#include "SpaceLoadDefinition/SpaceLoadDefinition.hpp"
#include "SpaceLoadDefinition/SpaceLoadDefinition_Impl.hpp"

#include "Model.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/core/StringHelpers.hpp>
#include <utilities/idd/IddObject.hpp>

#include <string_view>

namespace openstudio {
namespace epmodel {

  SpaceLoadInstance::SpaceLoadInstance(IddObjectType type, const SpaceLoadDefinition& definition) : SpaceLoad(type, definition.model()) {
    OS_ASSERT(setPointer(getImpl<detail::SpaceLoadInstance_Impl>()->definitionIndex(), definition.handle()));
    // Name it like Model's instance, without the IDD ":Instance" suffix: "Lights 1" rather than "Lights Instance 1"
    constexpr std::string_view instanceSuffix = ":Instance";
    std::string baseName = iddObject().name();
    OS_ASSERT(baseName.ends_with(instanceSuffix));
    baseName.resize(baseName.size() - instanceSuffix.size());
    setName(definition.model().nextName(iddObjectNameToIdfObjectName(baseName), true));
  }

  SpaceLoadInstance::SpaceLoadInstance(std::shared_ptr<ImplType> impl)
    : SpaceLoad(std::static_pointer_cast<detail::SpaceLoad_Impl>(std::move(impl))) {}

  SpaceLoadDefinition SpaceLoadInstance::definition() const {
    return getImpl<detail::SpaceLoadInstance_Impl>()->definition();
  }

  bool SpaceLoadInstance::setDefinition(const SpaceLoadDefinition& definition) {
    return getImpl<detail::SpaceLoadInstance_Impl>()->setDefinition(definition);
  }

  void SpaceLoadInstance::makeUnique() {
    getImpl<detail::SpaceLoadInstance_Impl>()->makeUnique();
  }

  double SpaceLoadInstance::multiplier() const {
    return getImpl<detail::SpaceLoadInstance_Impl>()->multiplier();
  }

  bool SpaceLoadInstance::isMultiplierDefaulted() const {
    return getImpl<detail::SpaceLoadInstance_Impl>()->isMultiplierDefaulted();
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    SpaceLoadDefinition SpaceLoadInstance_Impl::definition() const {
      auto result = getObject<ModelObject>().getModelObjectTarget<SpaceLoadDefinition>(definitionIndex());
      OS_ASSERT(result);
      return *result;
    }

    void SpaceLoadInstance_Impl::makeUnique() {
      auto currentDefinition = definition();
      if (currentDefinition.instances().size() < 2u) {
        return;
      }
      auto cloneObject = model().addObject(currentDefinition.idfObject());
      OS_ASSERT(cloneObject);
      OS_ASSERT(setDefinition(cloneObject->cast<SpaceLoadDefinition>()));
    }

    double SpaceLoadInstance_Impl::multiplier() const {
      auto value = getDouble(multiplierIndex(), true);
      OS_ASSERT(value);
      return *value;
    }

    bool SpaceLoadInstance_Impl::isMultiplierDefaulted() const {
      return isEmpty(multiplierIndex());
    }

    void SpaceLoadInstance_Impl::doCanonicalize(LoadContext& context) {
      // The definition carries the design level: an instance without one has no meaning, and definition() relies on it.
      if (!getObject<ModelObject>().getModelObjectTarget<SpaceLoadDefinition>(definitionIndex())) {
        const std::string description = iddObject().name() + " '" + nameString() + "'";
        const auto rawName = getString(definitionIndex(), false, true).value_or("");
        const std::string reason = rawName.empty() ? "a blank definition" : "an unresolved definition '" + rawName + "'";
        if (!context.repairEnabled()) {
          addLoadWarning(context, description + " has " + reason + ".");
        } else {
          addLoadWarning(context, "Removed " + description + " because it has " + reason + ".");
          remove();
          return;
        }
      }

      SpaceLoad_Impl::doCanonicalize(context);
    }

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio
