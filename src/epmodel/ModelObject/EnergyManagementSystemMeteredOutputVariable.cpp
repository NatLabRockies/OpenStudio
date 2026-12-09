/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "EnergyManagementSystemMeteredOutputVariable.hpp"
#include "EnergyManagementSystemMeteredOutputVariable_Impl.hpp"

#include "EnergyManagementSystemActuator.hpp"
#include "EnergyManagementSystemActuator_Impl.hpp"
#include "EnergyManagementSystemSensor.hpp"
#include "EnergyManagementSystemSensor_Impl.hpp"
#include "EnergyManagementSystemGlobalVariable.hpp"
#include "EnergyManagementSystemGlobalVariable_Impl.hpp"
#include "EnergyManagementSystemTrendVariable.hpp"
#include "EnergyManagementSystemTrendVariable_Impl.hpp"
#include "EnergyManagementSystemInternalVariable.hpp"
#include "EnergyManagementSystemInternalVariable_Impl.hpp"
#include "EnergyManagementSystemCurveOrTableIndexVariable.hpp"
#include "EnergyManagementSystemCurveOrTableIndexVariable_Impl.hpp"
#include "EnergyManagementSystemConstructionIndexVariable.hpp"
#include "EnergyManagementSystemConstructionIndexVariable_Impl.hpp"
#include "EnergyManagementSystemProgram.hpp"
#include "EnergyManagementSystemProgram_Impl.hpp"
#include "EnergyManagementSystemSubroutine.hpp"
#include "EnergyManagementSystemSubroutine_Impl.hpp"

#include "Model.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/core/Compare.hpp>
#include <utilities/idd/EnergyManagementSystem_MeteredOutputVariable_FieldEnums.hxx>
#include <utilities/idd/IddEnums.hxx>
#include <utilities/idd/IddFactory.hxx>
#include <utilities/idd/IddObject.hpp>

#include <algorithm>
#include <stdexcept>

namespace openstudio {
namespace epmodel {

  EnergyManagementSystemMeteredOutputVariable::EnergyManagementSystemMeteredOutputVariable(const Model& model, const std::string& eMSVariableName)
    : ModelObject(EnergyManagementSystemMeteredOutputVariable::iddObjectType(), model) {
    OS_ASSERT(getImpl<detail::EnergyManagementSystemMeteredOutputVariable_Impl>());
    const bool ok = setEMSVariableName(eMSVariableName);
    if (!ok) {
      remove();
      throw std::runtime_error("Unable to set EnergyManagementSystemMeteredOutputVariable EMS Variable Name to '" + eMSVariableName + "'.");
    }

    // Mirror model-side constructor defaults.
    setUpdateFrequency("SystemTimestep");
    setResourceType("Electricity");
    setGroupType("Building");
    setEndUseCategory("Fans");
  }

  EnergyManagementSystemMeteredOutputVariable::EnergyManagementSystemMeteredOutputVariable(const Model& model, const EnergyManagementSystemActuator& object) : EnergyManagementSystemMeteredOutputVariable(model, object.nameString()) {
    if (object.model() != model) {
      remove();
      throw std::runtime_error("Unable to create EnergyManagementSystemMeteredOutputVariable: " + object.briefDescription() + " is in another model.");
    }
  }

  EnergyManagementSystemMeteredOutputVariable::EnergyManagementSystemMeteredOutputVariable(const Model& model, const EnergyManagementSystemSensor& object) : EnergyManagementSystemMeteredOutputVariable(model, object.nameString()) {
    if (object.model() != model) {
      remove();
      throw std::runtime_error("Unable to create EnergyManagementSystemMeteredOutputVariable: " + object.briefDescription() + " is in another model.");
    }
  }

  EnergyManagementSystemMeteredOutputVariable::EnergyManagementSystemMeteredOutputVariable(const Model& model, const EnergyManagementSystemGlobalVariable& object) : EnergyManagementSystemMeteredOutputVariable(model, object.nameString()) {
    if (object.model() != model) {
      remove();
      throw std::runtime_error("Unable to create EnergyManagementSystemMeteredOutputVariable: " + object.briefDescription() + " is in another model.");
    }
  }

  EnergyManagementSystemMeteredOutputVariable::EnergyManagementSystemMeteredOutputVariable(const Model& model, const EnergyManagementSystemTrendVariable& object) : EnergyManagementSystemMeteredOutputVariable(model, object.nameString()) {
    if (object.model() != model) {
      remove();
      throw std::runtime_error("Unable to create EnergyManagementSystemMeteredOutputVariable: " + object.briefDescription() + " is in another model.");
    }
  }

  EnergyManagementSystemMeteredOutputVariable::EnergyManagementSystemMeteredOutputVariable(const Model& model, const EnergyManagementSystemInternalVariable& object) : EnergyManagementSystemMeteredOutputVariable(model, object.nameString()) {
    if (object.model() != model) {
      remove();
      throw std::runtime_error("Unable to create EnergyManagementSystemMeteredOutputVariable: " + object.briefDescription() + " is in another model.");
    }
  }

  EnergyManagementSystemMeteredOutputVariable::EnergyManagementSystemMeteredOutputVariable(const Model& model, const EnergyManagementSystemCurveOrTableIndexVariable& object) : EnergyManagementSystemMeteredOutputVariable(model, object.nameString()) {
    if (object.model() != model) {
      remove();
      throw std::runtime_error("Unable to create EnergyManagementSystemMeteredOutputVariable: " + object.briefDescription() + " is in another model.");
    }
  }

  EnergyManagementSystemMeteredOutputVariable::EnergyManagementSystemMeteredOutputVariable(const Model& model, const EnergyManagementSystemConstructionIndexVariable& object) : EnergyManagementSystemMeteredOutputVariable(model, object.nameString()) {
    if (object.model() != model) {
      remove();
      throw std::runtime_error("Unable to create EnergyManagementSystemMeteredOutputVariable: " + object.briefDescription() + " is in another model.");
    }
  }

  EnergyManagementSystemMeteredOutputVariable::EnergyManagementSystemMeteredOutputVariable(std::shared_ptr<detail::EnergyManagementSystemMeteredOutputVariable_Impl> impl)
    : ModelObject(std::move(impl)) {}

  IddObjectType EnergyManagementSystemMeteredOutputVariable::iddObjectType() {
    return IddObjectType::EnergyManagementSystem_MeteredOutputVariable;
  }

  std::vector<std::string> EnergyManagementSystemMeteredOutputVariable::updateFrequencyValues() {
    return getIddKeyNames(IddFactory::instance().getObject(iddObjectType()).get(),
                          openstudio::EnergyManagementSystem_MeteredOutputVariableFields::UpdateFrequency);
  }

  std::vector<std::string> EnergyManagementSystemMeteredOutputVariable::resourceTypeValues() {
    return getIddKeyNames(IddFactory::instance().getObject(iddObjectType()).get(),
                          openstudio::EnergyManagementSystem_MeteredOutputVariableFields::ResourceType);
  }

  std::vector<std::string> EnergyManagementSystemMeteredOutputVariable::groupTypeValues() {
    return getIddKeyNames(IddFactory::instance().getObject(iddObjectType()).get(),
                          openstudio::EnergyManagementSystem_MeteredOutputVariableFields::GroupType);
  }

  std::vector<std::string> EnergyManagementSystemMeteredOutputVariable::endUseCategoryValues() {
    return getIddKeyNames(IddFactory::instance().getObject(iddObjectType()).get(),
                          openstudio::EnergyManagementSystem_MeteredOutputVariableFields::EndUseCategory);
  }

  std::string EnergyManagementSystemMeteredOutputVariable::emsVariableName() const {
    return getImpl<detail::EnergyManagementSystemMeteredOutputVariable_Impl>()->emsVariableName();
  }

  boost::optional<ModelObject> EnergyManagementSystemMeteredOutputVariable::emsVariableObject() const {
    return getImpl<detail::EnergyManagementSystemMeteredOutputVariable_Impl>()->emsVariableObject();
  }

  boost::optional<EnergyManagementSystemActuator> EnergyManagementSystemMeteredOutputVariable::emsActuator() const {
    return getImpl<detail::EnergyManagementSystemMeteredOutputVariable_Impl>()->emsActuator();
  }

  boost::optional<EnergyManagementSystemSensor> EnergyManagementSystemMeteredOutputVariable::emsSensor() const {
    return getImpl<detail::EnergyManagementSystemMeteredOutputVariable_Impl>()->emsSensor();
  }

  boost::optional<EnergyManagementSystemGlobalVariable> EnergyManagementSystemMeteredOutputVariable::emsGlobalVariable() const {
    return getImpl<detail::EnergyManagementSystemMeteredOutputVariable_Impl>()->emsGlobalVariable();
  }

  boost::optional<EnergyManagementSystemTrendVariable> EnergyManagementSystemMeteredOutputVariable::emsTrendVariable() const {
    return getImpl<detail::EnergyManagementSystemMeteredOutputVariable_Impl>()->emsTrendVariable();
  }

  boost::optional<EnergyManagementSystemInternalVariable> EnergyManagementSystemMeteredOutputVariable::emsInternalVariable() const {
    return getImpl<detail::EnergyManagementSystemMeteredOutputVariable_Impl>()->emsInternalVariable();
  }

  boost::optional<EnergyManagementSystemCurveOrTableIndexVariable> EnergyManagementSystemMeteredOutputVariable::emsCurveOrTableIndexVariable() const {
    return getImpl<detail::EnergyManagementSystemMeteredOutputVariable_Impl>()->emsCurveOrTableIndexVariable();
  }

  boost::optional<EnergyManagementSystemConstructionIndexVariable> EnergyManagementSystemMeteredOutputVariable::emsConstructionIndexVariable() const {
    return getImpl<detail::EnergyManagementSystemMeteredOutputVariable_Impl>()->emsConstructionIndexVariable();
  }

  bool EnergyManagementSystemMeteredOutputVariable::setEMSVariableName(const EnergyManagementSystemActuator& object) {
    return getImpl<detail::EnergyManagementSystemMeteredOutputVariable_Impl>()->setEMSVariableName(object);
  }

  bool EnergyManagementSystemMeteredOutputVariable::setEMSVariableName(const EnergyManagementSystemSensor& object) {
    return getImpl<detail::EnergyManagementSystemMeteredOutputVariable_Impl>()->setEMSVariableName(object);
  }

  bool EnergyManagementSystemMeteredOutputVariable::setEMSVariableName(const EnergyManagementSystemGlobalVariable& object) {
    return getImpl<detail::EnergyManagementSystemMeteredOutputVariable_Impl>()->setEMSVariableName(object);
  }

  bool EnergyManagementSystemMeteredOutputVariable::setEMSVariableName(const EnergyManagementSystemTrendVariable& object) {
    return getImpl<detail::EnergyManagementSystemMeteredOutputVariable_Impl>()->setEMSVariableName(object);
  }

  bool EnergyManagementSystemMeteredOutputVariable::setEMSVariableName(const EnergyManagementSystemInternalVariable& object) {
    return getImpl<detail::EnergyManagementSystemMeteredOutputVariable_Impl>()->setEMSVariableName(object);
  }

  bool EnergyManagementSystemMeteredOutputVariable::setEMSVariableName(const EnergyManagementSystemCurveOrTableIndexVariable& object) {
    return getImpl<detail::EnergyManagementSystemMeteredOutputVariable_Impl>()->setEMSVariableName(object);
  }

  bool EnergyManagementSystemMeteredOutputVariable::setEMSVariableName(const EnergyManagementSystemConstructionIndexVariable& object) {
    return getImpl<detail::EnergyManagementSystemMeteredOutputVariable_Impl>()->setEMSVariableName(object);
  }

  std::string EnergyManagementSystemMeteredOutputVariable::emsProgramOrSubroutineName() const {
    return getImpl<detail::EnergyManagementSystemMeteredOutputVariable_Impl>()->emsProgramOrSubroutineName();
  }

  boost::optional<EnergyManagementSystemProgram> EnergyManagementSystemMeteredOutputVariable::emsProgram() const {
    return getImpl<detail::EnergyManagementSystemMeteredOutputVariable_Impl>()->emsProgram();
  }

  boost::optional<EnergyManagementSystemSubroutine> EnergyManagementSystemMeteredOutputVariable::emsSubroutine() const {
    return getImpl<detail::EnergyManagementSystemMeteredOutputVariable_Impl>()->emsSubroutine();
  }

  bool EnergyManagementSystemMeteredOutputVariable::setEMSProgramOrSubroutineName(const EnergyManagementSystemProgram& program) {
    return getImpl<detail::EnergyManagementSystemMeteredOutputVariable_Impl>()->setEMSProgramOrSubroutineName(program);
  }

  bool EnergyManagementSystemMeteredOutputVariable::setEMSProgramOrSubroutineName(const EnergyManagementSystemSubroutine& subroutine) {
    return getImpl<detail::EnergyManagementSystemMeteredOutputVariable_Impl>()->setEMSProgramOrSubroutineName(subroutine);
  }

  void EnergyManagementSystemMeteredOutputVariable::resetEMSProgramOrSubroutineName() {
    getImpl<detail::EnergyManagementSystemMeteredOutputVariable_Impl>()->resetEMSProgramOrSubroutineName();
  }

  bool EnergyManagementSystemMeteredOutputVariable::setEMSVariableName(const std::string& eMSVariableName) {
    return getImpl<detail::EnergyManagementSystemMeteredOutputVariable_Impl>()->setEMSVariableName(eMSVariableName);
  }

  std::string EnergyManagementSystemMeteredOutputVariable::updateFrequency() const {
    return getImpl<detail::EnergyManagementSystemMeteredOutputVariable_Impl>()->updateFrequency();
  }

  bool EnergyManagementSystemMeteredOutputVariable::setUpdateFrequency(const std::string& updateFrequency) {
    return getImpl<detail::EnergyManagementSystemMeteredOutputVariable_Impl>()->setUpdateFrequency(updateFrequency);
  }

  std::string EnergyManagementSystemMeteredOutputVariable::resourceType() const {
    return getImpl<detail::EnergyManagementSystemMeteredOutputVariable_Impl>()->resourceType();
  }

  bool EnergyManagementSystemMeteredOutputVariable::setResourceType(const std::string& resourceType) {
    return getImpl<detail::EnergyManagementSystemMeteredOutputVariable_Impl>()->setResourceType(resourceType);
  }

  std::string EnergyManagementSystemMeteredOutputVariable::groupType() const {
    return getImpl<detail::EnergyManagementSystemMeteredOutputVariable_Impl>()->groupType();
  }

  bool EnergyManagementSystemMeteredOutputVariable::setGroupType(const std::string& groupType) {
    return getImpl<detail::EnergyManagementSystemMeteredOutputVariable_Impl>()->setGroupType(groupType);
  }

  std::string EnergyManagementSystemMeteredOutputVariable::endUseCategory() const {
    return getImpl<detail::EnergyManagementSystemMeteredOutputVariable_Impl>()->endUseCategory();
  }

  bool EnergyManagementSystemMeteredOutputVariable::setEndUseCategory(const std::string& endUseCategory) {
    return getImpl<detail::EnergyManagementSystemMeteredOutputVariable_Impl>()->setEndUseCategory(endUseCategory);
  }

  std::string EnergyManagementSystemMeteredOutputVariable::endUseSubcategory() const {
    return getImpl<detail::EnergyManagementSystemMeteredOutputVariable_Impl>()->endUseSubcategory();
  }

  bool EnergyManagementSystemMeteredOutputVariable::setEndUseSubcategory(const std::string& endUseSubcategory) {
    return getImpl<detail::EnergyManagementSystemMeteredOutputVariable_Impl>()->setEndUseSubcategory(endUseSubcategory);
  }

  void EnergyManagementSystemMeteredOutputVariable::resetEndUseSubcategory() {
    getImpl<detail::EnergyManagementSystemMeteredOutputVariable_Impl>()->resetEndUseSubcategory();
  }

  std::string EnergyManagementSystemMeteredOutputVariable::units() const {
    return getImpl<detail::EnergyManagementSystemMeteredOutputVariable_Impl>()->units();
  }

  bool EnergyManagementSystemMeteredOutputVariable::setUnits(const std::string& units) {
    return getImpl<detail::EnergyManagementSystemMeteredOutputVariable_Impl>()->setUnits(units);
  }

  void EnergyManagementSystemMeteredOutputVariable::resetUnits() {
    getImpl<detail::EnergyManagementSystemMeteredOutputVariable_Impl>()->resetUnits();
  }

  ComponentType EnergyManagementSystemMeteredOutputVariable::componentType() const {
    return getImpl<detail::EnergyManagementSystemMeteredOutputVariable_Impl>()->componentType();
  }

  std::vector<FuelType> EnergyManagementSystemMeteredOutputVariable::coolingFuelTypes() const {
    return getImpl<detail::EnergyManagementSystemMeteredOutputVariable_Impl>()->coolingFuelTypes();
  }

  std::vector<FuelType> EnergyManagementSystemMeteredOutputVariable::heatingFuelTypes() const {
    return getImpl<detail::EnergyManagementSystemMeteredOutputVariable_Impl>()->heatingFuelTypes();
  }

  std::vector<AppGFuelType> EnergyManagementSystemMeteredOutputVariable::appGHeatingFuelTypes() const {
    return getImpl<detail::EnergyManagementSystemMeteredOutputVariable_Impl>()->appGHeatingFuelTypes();
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    boost::optional<ModelObject> EnergyManagementSystemMeteredOutputVariable_Impl::emsVariableObject() const {
      // EnergyPlus finds the EMS variable by its Erl name, which must be unique among EMS variables.
      if (auto object = emsActuator()) {
        return object->cast<ModelObject>();
      }
      if (auto object = emsSensor()) {
        return object->cast<ModelObject>();
      }
      if (auto object = emsGlobalVariable()) {
        return object->cast<ModelObject>();
      }
      if (auto object = emsTrendVariable()) {
        return object->cast<ModelObject>();
      }
      if (auto object = emsInternalVariable()) {
        return object->cast<ModelObject>();
      }
      if (auto object = emsCurveOrTableIndexVariable()) {
        return object->cast<ModelObject>();
      }
      if (auto object = emsConstructionIndexVariable()) {
        return object->cast<ModelObject>();
      }
      return boost::none;
    }

    boost::optional<EnergyManagementSystemActuator> EnergyManagementSystemMeteredOutputVariable_Impl::emsActuator() const {
      return model().getConcreteModelObjectByName<EnergyManagementSystemActuator>(emsVariableName());
    }

    boost::optional<EnergyManagementSystemSensor> EnergyManagementSystemMeteredOutputVariable_Impl::emsSensor() const {
      return model().getConcreteModelObjectByName<EnergyManagementSystemSensor>(emsVariableName());
    }

    boost::optional<EnergyManagementSystemGlobalVariable> EnergyManagementSystemMeteredOutputVariable_Impl::emsGlobalVariable() const {
      // A global variable has no Name field, so the workspace name lookup cannot find it.
      const std::string variableName = emsVariableName();
      for (const auto& globalVariable : model().getConcreteModelObjects<EnergyManagementSystemGlobalVariable>()) {
        if (openstudio::istringEqual(globalVariable.nameString(), variableName)) {
          return globalVariable;
        }
      }
      return boost::none;
    }

    boost::optional<EnergyManagementSystemTrendVariable> EnergyManagementSystemMeteredOutputVariable_Impl::emsTrendVariable() const {
      return model().getConcreteModelObjectByName<EnergyManagementSystemTrendVariable>(emsVariableName());
    }

    boost::optional<EnergyManagementSystemInternalVariable> EnergyManagementSystemMeteredOutputVariable_Impl::emsInternalVariable() const {
      return model().getConcreteModelObjectByName<EnergyManagementSystemInternalVariable>(emsVariableName());
    }

    boost::optional<EnergyManagementSystemCurveOrTableIndexVariable> EnergyManagementSystemMeteredOutputVariable_Impl::emsCurveOrTableIndexVariable() const {
      return model().getConcreteModelObjectByName<EnergyManagementSystemCurveOrTableIndexVariable>(emsVariableName());
    }

    boost::optional<EnergyManagementSystemConstructionIndexVariable> EnergyManagementSystemMeteredOutputVariable_Impl::emsConstructionIndexVariable() const {
      return model().getConcreteModelObjectByName<EnergyManagementSystemConstructionIndexVariable>(emsVariableName());
    }

    bool EnergyManagementSystemMeteredOutputVariable_Impl::setEMSVariableName(const EnergyManagementSystemActuator& object) {
      if (object.model() != model()) {
        return false;
      }
      return setEMSVariableName(object.nameString());
    }

    bool EnergyManagementSystemMeteredOutputVariable_Impl::setEMSVariableName(const EnergyManagementSystemSensor& object) {
      if (object.model() != model()) {
        return false;
      }
      return setEMSVariableName(object.nameString());
    }

    bool EnergyManagementSystemMeteredOutputVariable_Impl::setEMSVariableName(const EnergyManagementSystemGlobalVariable& object) {
      if (object.model() != model()) {
        return false;
      }
      return setEMSVariableName(object.nameString());
    }

    bool EnergyManagementSystemMeteredOutputVariable_Impl::setEMSVariableName(const EnergyManagementSystemTrendVariable& object) {
      if (object.model() != model()) {
        return false;
      }
      return setEMSVariableName(object.nameString());
    }

    bool EnergyManagementSystemMeteredOutputVariable_Impl::setEMSVariableName(const EnergyManagementSystemInternalVariable& object) {
      if (object.model() != model()) {
        return false;
      }
      return setEMSVariableName(object.nameString());
    }

    bool EnergyManagementSystemMeteredOutputVariable_Impl::setEMSVariableName(const EnergyManagementSystemCurveOrTableIndexVariable& object) {
      if (object.model() != model()) {
        return false;
      }
      return setEMSVariableName(object.nameString());
    }

    bool EnergyManagementSystemMeteredOutputVariable_Impl::setEMSVariableName(const EnergyManagementSystemConstructionIndexVariable& object) {
      if (object.model() != model()) {
        return false;
      }
      return setEMSVariableName(object.nameString());
    }

    std::string EnergyManagementSystemMeteredOutputVariable_Impl::emsProgramOrSubroutineName() const {
      return getString(openstudio::EnergyManagementSystem_MeteredOutputVariableFields::EMSProgramorSubroutineName, true).value_or("");
    }

    boost::optional<EnergyManagementSystemProgram> EnergyManagementSystemMeteredOutputVariable_Impl::emsProgram() const {
      const std::string name = emsProgramOrSubroutineName();
      if (name.empty()) {
        return boost::none;
      }
      return model().getConcreteModelObjectByName<EnergyManagementSystemProgram>(name);
    }

    bool EnergyManagementSystemMeteredOutputVariable_Impl::setEMSProgramOrSubroutineName(const EnergyManagementSystemProgram& program) {
      if (program.model() != model()) {
        return false;
      }
      return setString(openstudio::EnergyManagementSystem_MeteredOutputVariableFields::EMSProgramorSubroutineName, program.nameString());
    }

    boost::optional<EnergyManagementSystemSubroutine> EnergyManagementSystemMeteredOutputVariable_Impl::emsSubroutine() const {
      const std::string name = emsProgramOrSubroutineName();
      if (name.empty()) {
        return boost::none;
      }
      return model().getConcreteModelObjectByName<EnergyManagementSystemSubroutine>(name);
    }

    bool EnergyManagementSystemMeteredOutputVariable_Impl::setEMSProgramOrSubroutineName(const EnergyManagementSystemSubroutine& subroutine) {
      if (subroutine.model() != model()) {
        return false;
      }
      return setString(openstudio::EnergyManagementSystem_MeteredOutputVariableFields::EMSProgramorSubroutineName, subroutine.nameString());
    }

    void EnergyManagementSystemMeteredOutputVariable_Impl::resetEMSProgramOrSubroutineName() {
      const bool result = setString(openstudio::EnergyManagementSystem_MeteredOutputVariableFields::EMSProgramorSubroutineName, "");
      OS_ASSERT(result);
    }

    std::string EnergyManagementSystemMeteredOutputVariable_Impl::emsVariableName() const {
      const auto value = getString(openstudio::EnergyManagementSystem_MeteredOutputVariableFields::EMSVariableName, true);
      OS_ASSERT(value);
      return *value;
    }

    bool EnergyManagementSystemMeteredOutputVariable_Impl::setEMSVariableName(const std::string& eMSVariableName) {
      return setString(openstudio::EnergyManagementSystem_MeteredOutputVariableFields::EMSVariableName, eMSVariableName);
    }

    std::string EnergyManagementSystemMeteredOutputVariable_Impl::updateFrequency() const {
      const auto value = getString(openstudio::EnergyManagementSystem_MeteredOutputVariableFields::UpdateFrequency, true);
      OS_ASSERT(value);
      return *value;
    }

    bool EnergyManagementSystemMeteredOutputVariable_Impl::setUpdateFrequency(const std::string& updateFrequency) {
      return setString(openstudio::EnergyManagementSystem_MeteredOutputVariableFields::UpdateFrequency, updateFrequency);
    }

    std::string EnergyManagementSystemMeteredOutputVariable_Impl::resourceType() const {
      const auto value = getString(openstudio::EnergyManagementSystem_MeteredOutputVariableFields::ResourceType, true);
      OS_ASSERT(value);
      return *value;
    }

    bool EnergyManagementSystemMeteredOutputVariable_Impl::setResourceType(const std::string& resourceType) {
      return setString(openstudio::EnergyManagementSystem_MeteredOutputVariableFields::ResourceType, resourceType);
    }

    std::string EnergyManagementSystemMeteredOutputVariable_Impl::groupType() const {
      const auto value = getString(openstudio::EnergyManagementSystem_MeteredOutputVariableFields::GroupType, true);
      OS_ASSERT(value);
      return *value;
    }

    bool EnergyManagementSystemMeteredOutputVariable_Impl::setGroupType(const std::string& groupType) {
      return setString(openstudio::EnergyManagementSystem_MeteredOutputVariableFields::GroupType, groupType);
    }

    std::string EnergyManagementSystemMeteredOutputVariable_Impl::endUseCategory() const {
      const auto value = getString(openstudio::EnergyManagementSystem_MeteredOutputVariableFields::EndUseCategory, true);
      OS_ASSERT(value);
      return *value;
    }

    bool EnergyManagementSystemMeteredOutputVariable_Impl::setEndUseCategory(const std::string& endUseCategory) {
      return setString(openstudio::EnergyManagementSystem_MeteredOutputVariableFields::EndUseCategory, endUseCategory);
    }

    std::string EnergyManagementSystemMeteredOutputVariable_Impl::endUseSubcategory() const {
      const auto value = getString(openstudio::EnergyManagementSystem_MeteredOutputVariableFields::EndUseSubcategory, true);
      if (value) {
        return *value;
      }
      return "";
    }

    bool EnergyManagementSystemMeteredOutputVariable_Impl::setEndUseSubcategory(const std::string& endUseSubcategory) {
      return setString(openstudio::EnergyManagementSystem_MeteredOutputVariableFields::EndUseSubcategory, endUseSubcategory);
    }

    void EnergyManagementSystemMeteredOutputVariable_Impl::resetEndUseSubcategory() {
      const bool result = setString(openstudio::EnergyManagementSystem_MeteredOutputVariableFields::EndUseSubcategory, "");
      OS_ASSERT(result);
    }

    std::string EnergyManagementSystemMeteredOutputVariable_Impl::units() const {
      const auto value = getString(openstudio::EnergyManagementSystem_MeteredOutputVariableFields::Units, true);
      if (value) {
        return *value;
      }
      return "";
    }

    bool EnergyManagementSystemMeteredOutputVariable_Impl::setUnits(const std::string& units) {
      return setString(openstudio::EnergyManagementSystem_MeteredOutputVariableFields::Units, units);
    }

    void EnergyManagementSystemMeteredOutputVariable_Impl::resetUnits() {
      const bool result = setString(openstudio::EnergyManagementSystem_MeteredOutputVariableFields::Units, "");
      OS_ASSERT(result);
    }

    ComponentType EnergyManagementSystemMeteredOutputVariable_Impl::componentType() const {
      // End Use Category has every EndUseType key plus "OnSiteGeneration", which OpenStudio Model counts as Cogeneration.
      const std::string endUseCategoryString = endUseCategory();
      EndUseType endUseType;
      try {
        endUseType = EndUseType(endUseCategoryString);
      } catch (...) {
        if (!openstudio::istringEqual(endUseCategoryString, "OnSiteGeneration")) {
          return ComponentType::None;
        }
        endUseType = EndUseType::Cogeneration;
      }

      const std::vector<EndUseType> heatingTypes{
        EndUseType::Heating,   EndUseType::HeatingCoils,           EndUseType::Boilers,
        EndUseType::Baseboard, EndUseType::HeatRecoveryForHeating, EndUseType::Cogeneration,
      };
      if (std::find(heatingTypes.cbegin(), heatingTypes.cend(), endUseType) != heatingTypes.cend()) {
        return ComponentType::Heating;
      }

      const std::vector<EndUseType> coolingTypes{
        EndUseType::Cooling, EndUseType::Refrigeration, EndUseType::HeatRecoveryForCooling, EndUseType::Chillers, EndUseType::CoolingCoils,
      };
      if (std::find(coolingTypes.cbegin(), coolingTypes.cend(), endUseType) != coolingTypes.cend()) {
        return ComponentType::Cooling;
      }

      return ComponentType::None;
    }

    boost::optional<FuelType> EnergyManagementSystemMeteredOutputVariable_Impl::fuelTypeFromResourceType() const {
      // Resource Type has every FuelType key plus water and on-site production keys. Like OpenStudio Model, the solar and
      // on-site electricity keys count as Solar and the water keys have no fuel type.
      const std::string resourceTypeString = resourceType();
      try {
        return FuelType(resourceTypeString);
      } catch (...) {
        if (openstudio::istringEqual(resourceTypeString, "SolarWaterHeating") || openstudio::istringEqual(resourceTypeString, "SolarAirHeating")
            || openstudio::istringEqual(resourceTypeString, "ElectricityProducedOnSite")) {
          return FuelType(FuelType::Solar);
        }
      }
      return boost::none;
    }

    std::vector<FuelType> EnergyManagementSystemMeteredOutputVariable_Impl::coolingFuelTypes() const {
      std::vector<FuelType> result;
      if (componentType() == ComponentType::Cooling) {
        if (auto fuelType = fuelTypeFromResourceType()) {
          result.push_back(*fuelType);
        }
      }
      return result;
    }

    std::vector<FuelType> EnergyManagementSystemMeteredOutputVariable_Impl::heatingFuelTypes() const {
      std::vector<FuelType> result;
      if (componentType() == ComponentType::Heating) {
        if (auto fuelType = fuelTypeFromResourceType()) {
          result.push_back(*fuelType);
        }
      }
      return result;
    }

    std::vector<AppGFuelType> EnergyManagementSystemMeteredOutputVariable_Impl::appGHeatingFuelTypes() const {
      std::vector<AppGFuelType> result;
      if (componentType() == ComponentType::Heating) {
        if (auto fuelType = fuelTypeFromResourceType()) {
          result.push_back(convertFuelTypeToAppG(*fuelType));
        }
      }
      return result;
    }

    std::vector<std::string> EnergyManagementSystemMeteredOutputVariable_Impl::updateFrequencyValues() const {
      return openstudio::epmodel::EnergyManagementSystemMeteredOutputVariable::updateFrequencyValues();
    }

    std::vector<std::string> EnergyManagementSystemMeteredOutputVariable_Impl::resourceTypeValues() const {
      return openstudio::epmodel::EnergyManagementSystemMeteredOutputVariable::resourceTypeValues();
    }

    std::vector<std::string> EnergyManagementSystemMeteredOutputVariable_Impl::groupTypeValues() const {
      return openstudio::epmodel::EnergyManagementSystemMeteredOutputVariable::groupTypeValues();
    }

    std::vector<std::string> EnergyManagementSystemMeteredOutputVariable_Impl::endUseCategoryValues() const {
      return openstudio::epmodel::EnergyManagementSystemMeteredOutputVariable::endUseCategoryValues();
    }

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio
