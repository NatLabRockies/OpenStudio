/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "EnergyManagementSystemTrendVariable.hpp"
#include "EnergyManagementSystemTrendVariable_Impl.hpp"

#include "EnergyManagementSystemActuator.hpp"
#include "EnergyManagementSystemActuator_Impl.hpp"
#include "EnergyManagementSystemSensor.hpp"
#include "EnergyManagementSystemSensor_Impl.hpp"
#include "EnergyManagementSystemGlobalVariable.hpp"
#include "EnergyManagementSystemGlobalVariable_Impl.hpp"
#include "EnergyManagementSystemInternalVariable.hpp"
#include "EnergyManagementSystemInternalVariable_Impl.hpp"
#include "EnergyManagementSystemCurveOrTableIndexVariable.hpp"
#include "EnergyManagementSystemCurveOrTableIndexVariable_Impl.hpp"
#include "EnergyManagementSystemConstructionIndexVariable.hpp"
#include "EnergyManagementSystemConstructionIndexVariable_Impl.hpp"

#include "Model.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/core/Compare.hpp>
#include <utilities/idd/EnergyManagementSystem_TrendVariable_FieldEnums.hxx>
#include <utilities/idd/IddEnums.hxx>

#include <stdexcept>

namespace openstudio {
namespace epmodel {

  EnergyManagementSystemTrendVariable::EnergyManagementSystemTrendVariable(const Model& model, const std::string& eMSVariableName)
    : ModelObject(EnergyManagementSystemTrendVariable::iddObjectType(), model) {
    OS_ASSERT(getImpl<detail::EnergyManagementSystemTrendVariable_Impl>());
    const bool ok = setEMSVariableName(eMSVariableName);
    if (!ok) {
      remove();
      throw std::runtime_error("Unable to set EnergyManagementSystemTrendVariable EMS Variable Name to '" + eMSVariableName + "'.");
    }

    // Mirror model-side constructor defaults.
    setNumberOfTimestepsToBeLogged(1);
  }

  EnergyManagementSystemTrendVariable::EnergyManagementSystemTrendVariable(const Model& model, const EnergyManagementSystemActuator& object) : EnergyManagementSystemTrendVariable(model, object.nameString()) {
    if (object.model() != model) {
      remove();
      throw std::runtime_error("Unable to create EnergyManagementSystemTrendVariable: " + object.briefDescription() + " is in another model.");
    }
  }

  EnergyManagementSystemTrendVariable::EnergyManagementSystemTrendVariable(const Model& model, const EnergyManagementSystemSensor& object) : EnergyManagementSystemTrendVariable(model, object.nameString()) {
    if (object.model() != model) {
      remove();
      throw std::runtime_error("Unable to create EnergyManagementSystemTrendVariable: " + object.briefDescription() + " is in another model.");
    }
  }

  EnergyManagementSystemTrendVariable::EnergyManagementSystemTrendVariable(const Model& model, const EnergyManagementSystemGlobalVariable& object) : EnergyManagementSystemTrendVariable(model, object.nameString()) {
    if (object.model() != model) {
      remove();
      throw std::runtime_error("Unable to create EnergyManagementSystemTrendVariable: " + object.briefDescription() + " is in another model.");
    }
  }

  EnergyManagementSystemTrendVariable::EnergyManagementSystemTrendVariable(const Model& model, const EnergyManagementSystemTrendVariable& object) : EnergyManagementSystemTrendVariable(model, object.nameString()) {
    if (object.model() != model) {
      remove();
      throw std::runtime_error("Unable to create EnergyManagementSystemTrendVariable: " + object.briefDescription() + " is in another model.");
    }
  }

  EnergyManagementSystemTrendVariable::EnergyManagementSystemTrendVariable(const Model& model, const EnergyManagementSystemInternalVariable& object) : EnergyManagementSystemTrendVariable(model, object.nameString()) {
    if (object.model() != model) {
      remove();
      throw std::runtime_error("Unable to create EnergyManagementSystemTrendVariable: " + object.briefDescription() + " is in another model.");
    }
  }

  EnergyManagementSystemTrendVariable::EnergyManagementSystemTrendVariable(const Model& model, const EnergyManagementSystemCurveOrTableIndexVariable& object) : EnergyManagementSystemTrendVariable(model, object.nameString()) {
    if (object.model() != model) {
      remove();
      throw std::runtime_error("Unable to create EnergyManagementSystemTrendVariable: " + object.briefDescription() + " is in another model.");
    }
  }

  EnergyManagementSystemTrendVariable::EnergyManagementSystemTrendVariable(const Model& model, const EnergyManagementSystemConstructionIndexVariable& object) : EnergyManagementSystemTrendVariable(model, object.nameString()) {
    if (object.model() != model) {
      remove();
      throw std::runtime_error("Unable to create EnergyManagementSystemTrendVariable: " + object.briefDescription() + " is in another model.");
    }
  }

  EnergyManagementSystemTrendVariable::EnergyManagementSystemTrendVariable(std::shared_ptr<detail::EnergyManagementSystemTrendVariable_Impl> impl)
    : ModelObject(std::move(impl)) {}

  IddObjectType EnergyManagementSystemTrendVariable::iddObjectType() {
    return IddObjectType::EnergyManagementSystem_TrendVariable;
  }

  std::string EnergyManagementSystemTrendVariable::emsVariableName() const {
    return getImpl<detail::EnergyManagementSystemTrendVariable_Impl>()->emsVariableName();
  }

  boost::optional<ModelObject> EnergyManagementSystemTrendVariable::emsVariableObject() const {
    return getImpl<detail::EnergyManagementSystemTrendVariable_Impl>()->emsVariableObject();
  }

  boost::optional<EnergyManagementSystemActuator> EnergyManagementSystemTrendVariable::emsActuator() const {
    return getImpl<detail::EnergyManagementSystemTrendVariable_Impl>()->emsActuator();
  }

  boost::optional<EnergyManagementSystemSensor> EnergyManagementSystemTrendVariable::emsSensor() const {
    return getImpl<detail::EnergyManagementSystemTrendVariable_Impl>()->emsSensor();
  }

  boost::optional<EnergyManagementSystemGlobalVariable> EnergyManagementSystemTrendVariable::emsGlobalVariable() const {
    return getImpl<detail::EnergyManagementSystemTrendVariable_Impl>()->emsGlobalVariable();
  }

  boost::optional<EnergyManagementSystemTrendVariable> EnergyManagementSystemTrendVariable::emsTrendVariable() const {
    return getImpl<detail::EnergyManagementSystemTrendVariable_Impl>()->emsTrendVariable();
  }

  boost::optional<EnergyManagementSystemInternalVariable> EnergyManagementSystemTrendVariable::emsInternalVariable() const {
    return getImpl<detail::EnergyManagementSystemTrendVariable_Impl>()->emsInternalVariable();
  }

  boost::optional<EnergyManagementSystemCurveOrTableIndexVariable> EnergyManagementSystemTrendVariable::emsCurveOrTableIndexVariable() const {
    return getImpl<detail::EnergyManagementSystemTrendVariable_Impl>()->emsCurveOrTableIndexVariable();
  }

  boost::optional<EnergyManagementSystemConstructionIndexVariable> EnergyManagementSystemTrendVariable::emsConstructionIndexVariable() const {
    return getImpl<detail::EnergyManagementSystemTrendVariable_Impl>()->emsConstructionIndexVariable();
  }

  bool EnergyManagementSystemTrendVariable::setEMSVariableName(const EnergyManagementSystemActuator& object) {
    return getImpl<detail::EnergyManagementSystemTrendVariable_Impl>()->setEMSVariableName(object);
  }

  bool EnergyManagementSystemTrendVariable::setEMSVariableName(const EnergyManagementSystemSensor& object) {
    return getImpl<detail::EnergyManagementSystemTrendVariable_Impl>()->setEMSVariableName(object);
  }

  bool EnergyManagementSystemTrendVariable::setEMSVariableName(const EnergyManagementSystemGlobalVariable& object) {
    return getImpl<detail::EnergyManagementSystemTrendVariable_Impl>()->setEMSVariableName(object);
  }

  bool EnergyManagementSystemTrendVariable::setEMSVariableName(const EnergyManagementSystemTrendVariable& object) {
    return getImpl<detail::EnergyManagementSystemTrendVariable_Impl>()->setEMSVariableName(object);
  }

  bool EnergyManagementSystemTrendVariable::setEMSVariableName(const EnergyManagementSystemInternalVariable& object) {
    return getImpl<detail::EnergyManagementSystemTrendVariable_Impl>()->setEMSVariableName(object);
  }

  bool EnergyManagementSystemTrendVariable::setEMSVariableName(const EnergyManagementSystemCurveOrTableIndexVariable& object) {
    return getImpl<detail::EnergyManagementSystemTrendVariable_Impl>()->setEMSVariableName(object);
  }

  bool EnergyManagementSystemTrendVariable::setEMSVariableName(const EnergyManagementSystemConstructionIndexVariable& object) {
    return getImpl<detail::EnergyManagementSystemTrendVariable_Impl>()->setEMSVariableName(object);
  }

  bool EnergyManagementSystemTrendVariable::setEMSVariableName(const std::string& eMSVariableName) {
    return getImpl<detail::EnergyManagementSystemTrendVariable_Impl>()->setEMSVariableName(eMSVariableName);
  }

  int EnergyManagementSystemTrendVariable::numberOfTimestepsToBeLogged() const {
    return getImpl<detail::EnergyManagementSystemTrendVariable_Impl>()->numberOfTimestepsToBeLogged();
  }

  bool EnergyManagementSystemTrendVariable::setNumberOfTimestepsToBeLogged(int numberofTimestepstobeLogged) {
    return getImpl<detail::EnergyManagementSystemTrendVariable_Impl>()->setNumberOfTimestepsToBeLogged(numberofTimestepstobeLogged);
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    boost::optional<ModelObject> EnergyManagementSystemTrendVariable_Impl::emsVariableObject() const {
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

    boost::optional<EnergyManagementSystemActuator> EnergyManagementSystemTrendVariable_Impl::emsActuator() const {
      return model().getConcreteModelObjectByName<EnergyManagementSystemActuator>(emsVariableName());
    }

    boost::optional<EnergyManagementSystemSensor> EnergyManagementSystemTrendVariable_Impl::emsSensor() const {
      return model().getConcreteModelObjectByName<EnergyManagementSystemSensor>(emsVariableName());
    }

    boost::optional<EnergyManagementSystemGlobalVariable> EnergyManagementSystemTrendVariable_Impl::emsGlobalVariable() const {
      // A global variable has no Name field, so the workspace name lookup cannot find it.
      const std::string variableName = emsVariableName();
      for (const auto& globalVariable : model().getConcreteModelObjects<EnergyManagementSystemGlobalVariable>()) {
        if (openstudio::istringEqual(globalVariable.nameString(), variableName)) {
          return globalVariable;
        }
      }
      return boost::none;
    }

    boost::optional<EnergyManagementSystemTrendVariable> EnergyManagementSystemTrendVariable_Impl::emsTrendVariable() const {
      return model().getConcreteModelObjectByName<EnergyManagementSystemTrendVariable>(emsVariableName());
    }

    boost::optional<EnergyManagementSystemInternalVariable> EnergyManagementSystemTrendVariable_Impl::emsInternalVariable() const {
      return model().getConcreteModelObjectByName<EnergyManagementSystemInternalVariable>(emsVariableName());
    }

    boost::optional<EnergyManagementSystemCurveOrTableIndexVariable> EnergyManagementSystemTrendVariable_Impl::emsCurveOrTableIndexVariable() const {
      return model().getConcreteModelObjectByName<EnergyManagementSystemCurveOrTableIndexVariable>(emsVariableName());
    }

    boost::optional<EnergyManagementSystemConstructionIndexVariable> EnergyManagementSystemTrendVariable_Impl::emsConstructionIndexVariable() const {
      return model().getConcreteModelObjectByName<EnergyManagementSystemConstructionIndexVariable>(emsVariableName());
    }

    bool EnergyManagementSystemTrendVariable_Impl::setEMSVariableName(const EnergyManagementSystemActuator& object) {
      if (object.model() != model()) {
        return false;
      }
      return setEMSVariableName(object.nameString());
    }

    bool EnergyManagementSystemTrendVariable_Impl::setEMSVariableName(const EnergyManagementSystemSensor& object) {
      if (object.model() != model()) {
        return false;
      }
      return setEMSVariableName(object.nameString());
    }

    bool EnergyManagementSystemTrendVariable_Impl::setEMSVariableName(const EnergyManagementSystemGlobalVariable& object) {
      if (object.model() != model()) {
        return false;
      }
      return setEMSVariableName(object.nameString());
    }

    bool EnergyManagementSystemTrendVariable_Impl::setEMSVariableName(const EnergyManagementSystemTrendVariable& object) {
      if (object.model() != model()) {
        return false;
      }
      return setEMSVariableName(object.nameString());
    }

    bool EnergyManagementSystemTrendVariable_Impl::setEMSVariableName(const EnergyManagementSystemInternalVariable& object) {
      if (object.model() != model()) {
        return false;
      }
      return setEMSVariableName(object.nameString());
    }

    bool EnergyManagementSystemTrendVariable_Impl::setEMSVariableName(const EnergyManagementSystemCurveOrTableIndexVariable& object) {
      if (object.model() != model()) {
        return false;
      }
      return setEMSVariableName(object.nameString());
    }

    bool EnergyManagementSystemTrendVariable_Impl::setEMSVariableName(const EnergyManagementSystemConstructionIndexVariable& object) {
      if (object.model() != model()) {
        return false;
      }
      return setEMSVariableName(object.nameString());
    }

    std::string EnergyManagementSystemTrendVariable_Impl::emsVariableName() const {
      const auto value = getString(openstudio::EnergyManagementSystem_TrendVariableFields::EMSVariableName, true);
      OS_ASSERT(value);
      return *value;
    }

    bool EnergyManagementSystemTrendVariable_Impl::setEMSVariableName(const std::string& eMSVariableName) {
      return setString(openstudio::EnergyManagementSystem_TrendVariableFields::EMSVariableName, eMSVariableName);
    }

    int EnergyManagementSystemTrendVariable_Impl::numberOfTimestepsToBeLogged() const {
      const auto value = getInt(openstudio::EnergyManagementSystem_TrendVariableFields::NumberofTimestepstobeLogged, true);
      OS_ASSERT(value);
      return *value;
    }

    bool EnergyManagementSystemTrendVariable_Impl::setNumberOfTimestepsToBeLogged(int numberofTimestepstobeLogged) {
      return setInt(openstudio::EnergyManagementSystem_TrendVariableFields::NumberofTimestepstobeLogged, numberofTimestepstobeLogged);
    }

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio
