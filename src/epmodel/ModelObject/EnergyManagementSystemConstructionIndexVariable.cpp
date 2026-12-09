/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "EnergyManagementSystemConstructionIndexVariable.hpp"
#include "EnergyManagementSystemConstructionIndexVariable_Impl.hpp"

#include "LayeredConstruction/Construction.hpp"
#include "Model.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/idd/EnergyManagementSystem_ConstructionIndexVariable_FieldEnums.hxx>
#include <utilities/idd/IddEnums.hxx>

#include <stdexcept>

namespace openstudio {
namespace epmodel {

  EnergyManagementSystemConstructionIndexVariable::EnergyManagementSystemConstructionIndexVariable(const Model& model,
                                                                                                   const Construction& construction)
    : ModelObject(EnergyManagementSystemConstructionIndexVariable::iddObjectType(), model) {
    OS_ASSERT(getImpl<detail::EnergyManagementSystemConstructionIndexVariable_Impl>());
    if (!setConstructionObject(construction)) {
      remove();
      throw std::runtime_error("Unable to set EnergyManagementSystemConstructionIndexVariable Construction Object Name to "
                               + construction.briefDescription() + ".");
    }
  }

  EnergyManagementSystemConstructionIndexVariable::EnergyManagementSystemConstructionIndexVariable(const Model& model)
    : ModelObject(EnergyManagementSystemConstructionIndexVariable::iddObjectType(), model) {
    OS_ASSERT(getImpl<detail::EnergyManagementSystemConstructionIndexVariable_Impl>());
    // Like OpenStudio Model, refer to a new construction so that constructionObject() has a target.
    const Construction construction(model);
    const bool ok = setConstructionObject(construction);
    OS_ASSERT(ok);
  }

  EnergyManagementSystemConstructionIndexVariable::EnergyManagementSystemConstructionIndexVariable(
    std::shared_ptr<detail::EnergyManagementSystemConstructionIndexVariable_Impl> impl)
    : ModelObject(std::move(impl)) {}

  IddObjectType EnergyManagementSystemConstructionIndexVariable::iddObjectType() {
    return IddObjectType::EnergyManagementSystem_ConstructionIndexVariable;
  }

  ModelObject EnergyManagementSystemConstructionIndexVariable::constructionObject() const {
    return getImpl<detail::EnergyManagementSystemConstructionIndexVariable_Impl>()->constructionObject();
  }

  bool EnergyManagementSystemConstructionIndexVariable::setConstructionObject(const ModelObject& construction) {
    return getImpl<detail::EnergyManagementSystemConstructionIndexVariable_Impl>()->setConstructionObject(construction);
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    ModelObject EnergyManagementSystemConstructionIndexVariable_Impl::constructionObject() const {
      auto construction = getObject<ModelObject>().getModelObjectTarget<ModelObject>(
        openstudio::EnergyManagementSystem_ConstructionIndexVariableFields::ConstructionObjectName);
      if (!construction) {
        throw std::runtime_error(briefDescription() + " does not refer to a construction.");
      }
      return *construction;
    }

    bool EnergyManagementSystemConstructionIndexVariable_Impl::setConstructionObject(const ModelObject& construction) {
      return setPointer(openstudio::EnergyManagementSystem_ConstructionIndexVariableFields::ConstructionObjectName, construction.handle());
    }

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio
