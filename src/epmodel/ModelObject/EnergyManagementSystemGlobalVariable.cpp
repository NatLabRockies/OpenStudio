/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "EnergyManagementSystemGlobalVariable.hpp"
#include "EnergyManagementSystemGlobalVariable_Impl.hpp"

#include "Model.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/idd/EnergyManagementSystem_GlobalVariable_FieldEnums.hxx>
#include <utilities/idd/IddEnums.hxx>
#include <utilities/idf/IdfExtensibleGroup.hpp>

#include <algorithm>
#include <stdexcept>

namespace openstudio {
namespace epmodel {

  EnergyManagementSystemGlobalVariable::EnergyManagementSystemGlobalVariable(const Model& model, const std::string& variableName)
    : ModelObject(EnergyManagementSystemGlobalVariable::iddObjectType(), model) {
    OS_ASSERT(getImpl<detail::EnergyManagementSystemGlobalVariable_Impl>());

    // Like OpenStudio Model, refuse a name that setName would have to change (it replaces spaces with underscores).
    const bool ok = setName(variableName).has_value();
    if ((!ok) || (nameString() != variableName)) {
      remove();
      throw std::runtime_error("Unable to set EnergyManagementSystemGlobalVariable Erl Variable Name to '" + variableName + "'.");
    }
  }

  EnergyManagementSystemGlobalVariable::EnergyManagementSystemGlobalVariable(std::shared_ptr<detail::EnergyManagementSystemGlobalVariable_Impl> impl)
    : ModelObject(std::move(impl)) {}

  IddObjectType EnergyManagementSystemGlobalVariable::iddObjectType() {
    return IddObjectType::EnergyManagementSystem_GlobalVariable;
  }

  boost::optional<std::string> EnergyManagementSystemGlobalVariable::name(bool /*returnDefault*/) const {
    return getImpl<detail::EnergyManagementSystemGlobalVariable_Impl>()->name();
  }

  std::string EnergyManagementSystemGlobalVariable::nameString(bool /*returnDefault*/) const {
    return getImpl<detail::EnergyManagementSystemGlobalVariable_Impl>()->name().value_or("");
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    boost::optional<std::string> EnergyManagementSystemGlobalVariable_Impl::name() const {
      if (numExtensibleGroups() == 0) {
        return boost::none;
      }
      return extensibleGroups().front().getString(openstudio::EnergyManagementSystem_GlobalVariableExtensibleFields::ErlVariableName);
    }

    boost::optional<std::string> EnergyManagementSystemGlobalVariable_Impl::setName(const std::string& newName, bool checkValidity) {
      // The Erl Variable Name is a required field.
      if (checkValidity && newName.empty()) {
        return boost::none;
      }

      // Erl variable names cannot contain spaces; replace them as IdfObject_Impl::setName does for every EMS object.
      std::string erlName = newName;
      std::replace(erlName.begin(), erlName.end(), ' ', '_');

      if (numExtensibleGroups() == 0) {
        OS_ASSERT(!getObject<ModelObject>().pushExtensibleGroup().empty());
      }
      auto variableGroup = extensibleGroups().front();
      if (!variableGroup.setString(openstudio::EnergyManagementSystem_GlobalVariableExtensibleFields::ErlVariableName, erlName)) {
        return boost::none;
      }
      return name();
    }

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio
