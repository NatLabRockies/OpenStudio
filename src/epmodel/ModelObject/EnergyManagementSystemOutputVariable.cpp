/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "EnergyManagementSystemOutputVariable.hpp"
#include "EnergyManagementSystemOutputVariable_Impl.hpp"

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
#include <utilities/idd/EnergyManagementSystem_OutputVariable_FieldEnums.hxx>
#include <utilities/idd/IddEnums.hxx>
#include <utilities/idd/IddFactory.hxx>
#include <utilities/idd/IddObject.hpp>

#include <stdexcept>

namespace openstudio {
namespace epmodel {

  EnergyManagementSystemOutputVariable::EnergyManagementSystemOutputVariable(const Model& model, const std::string& eMSVariableName)
    : ModelObject(EnergyManagementSystemOutputVariable::iddObjectType(), model) {
    OS_ASSERT(getImpl<detail::EnergyManagementSystemOutputVariable_Impl>());
    const bool ok = setEMSVariableName(eMSVariableName);
    if (!ok) {
      remove();
      throw std::runtime_error("Unable to set EnergyManagementSystemOutputVariable EMS Variable Name to '" + eMSVariableName + "'.");
    }

    // Mirror model-side constructor defaults.
    setUpdateFrequency("ZoneTimestep");
    setTypeOfDataInVariable("Averaged");
  }

  EnergyManagementSystemOutputVariable::EnergyManagementSystemOutputVariable(const Model& model, const EnergyManagementSystemActuator& object) : EnergyManagementSystemOutputVariable(model, object.nameString()) {
    if (object.model() != model) {
      remove();
      throw std::runtime_error("Unable to create EnergyManagementSystemOutputVariable: " + object.briefDescription() + " is in another model.");
    }
  }

  EnergyManagementSystemOutputVariable::EnergyManagementSystemOutputVariable(const Model& model, const EnergyManagementSystemSensor& object) : EnergyManagementSystemOutputVariable(model, object.nameString()) {
    if (object.model() != model) {
      remove();
      throw std::runtime_error("Unable to create EnergyManagementSystemOutputVariable: " + object.briefDescription() + " is in another model.");
    }
  }

  EnergyManagementSystemOutputVariable::EnergyManagementSystemOutputVariable(const Model& model, const EnergyManagementSystemGlobalVariable& object) : EnergyManagementSystemOutputVariable(model, object.nameString()) {
    if (object.model() != model) {
      remove();
      throw std::runtime_error("Unable to create EnergyManagementSystemOutputVariable: " + object.briefDescription() + " is in another model.");
    }
  }

  EnergyManagementSystemOutputVariable::EnergyManagementSystemOutputVariable(const Model& model, const EnergyManagementSystemTrendVariable& object) : EnergyManagementSystemOutputVariable(model, object.nameString()) {
    if (object.model() != model) {
      remove();
      throw std::runtime_error("Unable to create EnergyManagementSystemOutputVariable: " + object.briefDescription() + " is in another model.");
    }
  }

  EnergyManagementSystemOutputVariable::EnergyManagementSystemOutputVariable(const Model& model, const EnergyManagementSystemInternalVariable& object) : EnergyManagementSystemOutputVariable(model, object.nameString()) {
    if (object.model() != model) {
      remove();
      throw std::runtime_error("Unable to create EnergyManagementSystemOutputVariable: " + object.briefDescription() + " is in another model.");
    }
  }

  EnergyManagementSystemOutputVariable::EnergyManagementSystemOutputVariable(const Model& model, const EnergyManagementSystemCurveOrTableIndexVariable& object) : EnergyManagementSystemOutputVariable(model, object.nameString()) {
    if (object.model() != model) {
      remove();
      throw std::runtime_error("Unable to create EnergyManagementSystemOutputVariable: " + object.briefDescription() + " is in another model.");
    }
  }

  EnergyManagementSystemOutputVariable::EnergyManagementSystemOutputVariable(const Model& model, const EnergyManagementSystemConstructionIndexVariable& object) : EnergyManagementSystemOutputVariable(model, object.nameString()) {
    if (object.model() != model) {
      remove();
      throw std::runtime_error("Unable to create EnergyManagementSystemOutputVariable: " + object.briefDescription() + " is in another model.");
    }
  }

  EnergyManagementSystemOutputVariable::EnergyManagementSystemOutputVariable(std::shared_ptr<detail::EnergyManagementSystemOutputVariable_Impl> impl)
    : ModelObject(std::move(impl)) {}

  IddObjectType EnergyManagementSystemOutputVariable::iddObjectType() {
    return IddObjectType::EnergyManagementSystem_OutputVariable;
  }

  std::vector<std::string> EnergyManagementSystemOutputVariable::typeOfDataInVariableValues() {
    return getIddKeyNames(IddFactory::instance().getObject(iddObjectType()).get(),
                          openstudio::EnergyManagementSystem_OutputVariableFields::TypeofDatainVariable);
  }

  std::vector<std::string> EnergyManagementSystemOutputVariable::updateFrequencyValues() {
    return getIddKeyNames(IddFactory::instance().getObject(iddObjectType()).get(),
                          openstudio::EnergyManagementSystem_OutputVariableFields::UpdateFrequency);
  }

  // EMS Variable Name
  std::string EnergyManagementSystemOutputVariable::emsVariableName() const {
    return getImpl<detail::EnergyManagementSystemOutputVariable_Impl>()->emsVariableName();
  }

  boost::optional<ModelObject> EnergyManagementSystemOutputVariable::emsVariableObject() const {
    return getImpl<detail::EnergyManagementSystemOutputVariable_Impl>()->emsVariableObject();
  }

  boost::optional<EnergyManagementSystemActuator> EnergyManagementSystemOutputVariable::emsActuator() const {
    return getImpl<detail::EnergyManagementSystemOutputVariable_Impl>()->emsActuator();
  }

  boost::optional<EnergyManagementSystemSensor> EnergyManagementSystemOutputVariable::emsSensor() const {
    return getImpl<detail::EnergyManagementSystemOutputVariable_Impl>()->emsSensor();
  }

  boost::optional<EnergyManagementSystemGlobalVariable> EnergyManagementSystemOutputVariable::emsGlobalVariable() const {
    return getImpl<detail::EnergyManagementSystemOutputVariable_Impl>()->emsGlobalVariable();
  }

  boost::optional<EnergyManagementSystemTrendVariable> EnergyManagementSystemOutputVariable::emsTrendVariable() const {
    return getImpl<detail::EnergyManagementSystemOutputVariable_Impl>()->emsTrendVariable();
  }

  boost::optional<EnergyManagementSystemInternalVariable> EnergyManagementSystemOutputVariable::emsInternalVariable() const {
    return getImpl<detail::EnergyManagementSystemOutputVariable_Impl>()->emsInternalVariable();
  }

  boost::optional<EnergyManagementSystemCurveOrTableIndexVariable> EnergyManagementSystemOutputVariable::emsCurveOrTableIndexVariable() const {
    return getImpl<detail::EnergyManagementSystemOutputVariable_Impl>()->emsCurveOrTableIndexVariable();
  }

  boost::optional<EnergyManagementSystemConstructionIndexVariable> EnergyManagementSystemOutputVariable::emsConstructionIndexVariable() const {
    return getImpl<detail::EnergyManagementSystemOutputVariable_Impl>()->emsConstructionIndexVariable();
  }

  bool EnergyManagementSystemOutputVariable::setEMSVariableName(const EnergyManagementSystemActuator& object) {
    return getImpl<detail::EnergyManagementSystemOutputVariable_Impl>()->setEMSVariableName(object);
  }

  bool EnergyManagementSystemOutputVariable::setEMSVariableName(const EnergyManagementSystemSensor& object) {
    return getImpl<detail::EnergyManagementSystemOutputVariable_Impl>()->setEMSVariableName(object);
  }

  bool EnergyManagementSystemOutputVariable::setEMSVariableName(const EnergyManagementSystemGlobalVariable& object) {
    return getImpl<detail::EnergyManagementSystemOutputVariable_Impl>()->setEMSVariableName(object);
  }

  bool EnergyManagementSystemOutputVariable::setEMSVariableName(const EnergyManagementSystemTrendVariable& object) {
    return getImpl<detail::EnergyManagementSystemOutputVariable_Impl>()->setEMSVariableName(object);
  }

  bool EnergyManagementSystemOutputVariable::setEMSVariableName(const EnergyManagementSystemInternalVariable& object) {
    return getImpl<detail::EnergyManagementSystemOutputVariable_Impl>()->setEMSVariableName(object);
  }

  bool EnergyManagementSystemOutputVariable::setEMSVariableName(const EnergyManagementSystemCurveOrTableIndexVariable& object) {
    return getImpl<detail::EnergyManagementSystemOutputVariable_Impl>()->setEMSVariableName(object);
  }

  bool EnergyManagementSystemOutputVariable::setEMSVariableName(const EnergyManagementSystemConstructionIndexVariable& object) {
    return getImpl<detail::EnergyManagementSystemOutputVariable_Impl>()->setEMSVariableName(object);
  }

  std::string EnergyManagementSystemOutputVariable::emsProgramOrSubroutineName() const {
    return getImpl<detail::EnergyManagementSystemOutputVariable_Impl>()->emsProgramOrSubroutineName();
  }

  boost::optional<EnergyManagementSystemProgram> EnergyManagementSystemOutputVariable::emsProgram() const {
    return getImpl<detail::EnergyManagementSystemOutputVariable_Impl>()->emsProgram();
  }

  boost::optional<EnergyManagementSystemSubroutine> EnergyManagementSystemOutputVariable::emsSubroutine() const {
    return getImpl<detail::EnergyManagementSystemOutputVariable_Impl>()->emsSubroutine();
  }

  bool EnergyManagementSystemOutputVariable::setEMSProgramOrSubroutineName(const EnergyManagementSystemProgram& program) {
    return getImpl<detail::EnergyManagementSystemOutputVariable_Impl>()->setEMSProgramOrSubroutineName(program);
  }

  bool EnergyManagementSystemOutputVariable::setEMSProgramOrSubroutineName(const EnergyManagementSystemSubroutine& subroutine) {
    return getImpl<detail::EnergyManagementSystemOutputVariable_Impl>()->setEMSProgramOrSubroutineName(subroutine);
  }

  void EnergyManagementSystemOutputVariable::resetEMSProgramOrSubroutineName() {
    getImpl<detail::EnergyManagementSystemOutputVariable_Impl>()->resetEMSProgramOrSubroutineName();
  }

  bool EnergyManagementSystemOutputVariable::setEMSVariableName(const std::string& eMSVariableName) {
    return getImpl<detail::EnergyManagementSystemOutputVariable_Impl>()->setEMSVariableName(eMSVariableName);
  }

  // Type of Data In Variable
  std::string EnergyManagementSystemOutputVariable::typeOfDataInVariable() const {
    return getImpl<detail::EnergyManagementSystemOutputVariable_Impl>()->typeOfDataInVariable();
  }

  bool EnergyManagementSystemOutputVariable::setTypeOfDataInVariable(const std::string& typeofDatainVariable) {
    return getImpl<detail::EnergyManagementSystemOutputVariable_Impl>()->setTypeOfDataInVariable(typeofDatainVariable);
  }

  // Update Frequency
  std::string EnergyManagementSystemOutputVariable::updateFrequency() const {
    return getImpl<detail::EnergyManagementSystemOutputVariable_Impl>()->updateFrequency();
  }

  bool EnergyManagementSystemOutputVariable::setUpdateFrequency(const std::string& updateFrequency) {
    return getImpl<detail::EnergyManagementSystemOutputVariable_Impl>()->setUpdateFrequency(updateFrequency);
  }

  // Units
  std::string EnergyManagementSystemOutputVariable::units() const {
    return getImpl<detail::EnergyManagementSystemOutputVariable_Impl>()->units();
  }

  bool EnergyManagementSystemOutputVariable::setUnits(const std::string& units) {
    return getImpl<detail::EnergyManagementSystemOutputVariable_Impl>()->setUnits(units);
  }

  void EnergyManagementSystemOutputVariable::resetUnits() {
    getImpl<detail::EnergyManagementSystemOutputVariable_Impl>()->resetUnits();
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    boost::optional<ModelObject> EnergyManagementSystemOutputVariable_Impl::emsVariableObject() const {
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

    boost::optional<EnergyManagementSystemActuator> EnergyManagementSystemOutputVariable_Impl::emsActuator() const {
      return model().getConcreteModelObjectByName<EnergyManagementSystemActuator>(emsVariableName());
    }

    boost::optional<EnergyManagementSystemSensor> EnergyManagementSystemOutputVariable_Impl::emsSensor() const {
      return model().getConcreteModelObjectByName<EnergyManagementSystemSensor>(emsVariableName());
    }

    boost::optional<EnergyManagementSystemGlobalVariable> EnergyManagementSystemOutputVariable_Impl::emsGlobalVariable() const {
      // A global variable has no Name field, so the workspace name lookup cannot find it.
      const std::string variableName = emsVariableName();
      for (const auto& globalVariable : model().getConcreteModelObjects<EnergyManagementSystemGlobalVariable>()) {
        if (openstudio::istringEqual(globalVariable.nameString(), variableName)) {
          return globalVariable;
        }
      }
      return boost::none;
    }

    boost::optional<EnergyManagementSystemTrendVariable> EnergyManagementSystemOutputVariable_Impl::emsTrendVariable() const {
      return model().getConcreteModelObjectByName<EnergyManagementSystemTrendVariable>(emsVariableName());
    }

    boost::optional<EnergyManagementSystemInternalVariable> EnergyManagementSystemOutputVariable_Impl::emsInternalVariable() const {
      return model().getConcreteModelObjectByName<EnergyManagementSystemInternalVariable>(emsVariableName());
    }

    boost::optional<EnergyManagementSystemCurveOrTableIndexVariable> EnergyManagementSystemOutputVariable_Impl::emsCurveOrTableIndexVariable() const {
      return model().getConcreteModelObjectByName<EnergyManagementSystemCurveOrTableIndexVariable>(emsVariableName());
    }

    boost::optional<EnergyManagementSystemConstructionIndexVariable> EnergyManagementSystemOutputVariable_Impl::emsConstructionIndexVariable() const {
      return model().getConcreteModelObjectByName<EnergyManagementSystemConstructionIndexVariable>(emsVariableName());
    }

    bool EnergyManagementSystemOutputVariable_Impl::setEMSVariableName(const EnergyManagementSystemActuator& object) {
      if (object.model() != model()) {
        return false;
      }
      return setEMSVariableName(object.nameString());
    }

    bool EnergyManagementSystemOutputVariable_Impl::setEMSVariableName(const EnergyManagementSystemSensor& object) {
      if (object.model() != model()) {
        return false;
      }
      return setEMSVariableName(object.nameString());
    }

    bool EnergyManagementSystemOutputVariable_Impl::setEMSVariableName(const EnergyManagementSystemGlobalVariable& object) {
      if (object.model() != model()) {
        return false;
      }
      return setEMSVariableName(object.nameString());
    }

    bool EnergyManagementSystemOutputVariable_Impl::setEMSVariableName(const EnergyManagementSystemTrendVariable& object) {
      if (object.model() != model()) {
        return false;
      }
      return setEMSVariableName(object.nameString());
    }

    bool EnergyManagementSystemOutputVariable_Impl::setEMSVariableName(const EnergyManagementSystemInternalVariable& object) {
      if (object.model() != model()) {
        return false;
      }
      return setEMSVariableName(object.nameString());
    }

    bool EnergyManagementSystemOutputVariable_Impl::setEMSVariableName(const EnergyManagementSystemCurveOrTableIndexVariable& object) {
      if (object.model() != model()) {
        return false;
      }
      return setEMSVariableName(object.nameString());
    }

    bool EnergyManagementSystemOutputVariable_Impl::setEMSVariableName(const EnergyManagementSystemConstructionIndexVariable& object) {
      if (object.model() != model()) {
        return false;
      }
      return setEMSVariableName(object.nameString());
    }

    std::string EnergyManagementSystemOutputVariable_Impl::emsProgramOrSubroutineName() const {
      return getString(openstudio::EnergyManagementSystem_OutputVariableFields::EMSProgramorSubroutineName, true).value_or("");
    }

    boost::optional<EnergyManagementSystemProgram> EnergyManagementSystemOutputVariable_Impl::emsProgram() const {
      const std::string name = emsProgramOrSubroutineName();
      if (name.empty()) {
        return boost::none;
      }
      return model().getConcreteModelObjectByName<EnergyManagementSystemProgram>(name);
    }

    bool EnergyManagementSystemOutputVariable_Impl::setEMSProgramOrSubroutineName(const EnergyManagementSystemProgram& program) {
      if (program.model() != model()) {
        return false;
      }
      return setString(openstudio::EnergyManagementSystem_OutputVariableFields::EMSProgramorSubroutineName, program.nameString());
    }

    boost::optional<EnergyManagementSystemSubroutine> EnergyManagementSystemOutputVariable_Impl::emsSubroutine() const {
      const std::string name = emsProgramOrSubroutineName();
      if (name.empty()) {
        return boost::none;
      }
      return model().getConcreteModelObjectByName<EnergyManagementSystemSubroutine>(name);
    }

    bool EnergyManagementSystemOutputVariable_Impl::setEMSProgramOrSubroutineName(const EnergyManagementSystemSubroutine& subroutine) {
      if (subroutine.model() != model()) {
        return false;
      }
      return setString(openstudio::EnergyManagementSystem_OutputVariableFields::EMSProgramorSubroutineName, subroutine.nameString());
    }

    void EnergyManagementSystemOutputVariable_Impl::resetEMSProgramOrSubroutineName() {
      const bool result = setString(openstudio::EnergyManagementSystem_OutputVariableFields::EMSProgramorSubroutineName, "");
      OS_ASSERT(result);
    }

    std::string EnergyManagementSystemOutputVariable_Impl::emsVariableName() const {
      const auto value = getString(openstudio::EnergyManagementSystem_OutputVariableFields::EMSVariableName, true);
      OS_ASSERT(value);
      return *value;
    }

    bool EnergyManagementSystemOutputVariable_Impl::setEMSVariableName(const std::string& eMSVariableName) {
      const bool result = setString(openstudio::EnergyManagementSystem_OutputVariableFields::EMSVariableName, eMSVariableName);
      OS_ASSERT(result);
      return result;
    }

    std::string EnergyManagementSystemOutputVariable_Impl::typeOfDataInVariable() const {
      const auto value = getString(openstudio::EnergyManagementSystem_OutputVariableFields::TypeofDatainVariable, true);
      OS_ASSERT(value);
      return *value;
    }

    bool EnergyManagementSystemOutputVariable_Impl::setTypeOfDataInVariable(const std::string& typeofDatainVariable) {
      return setString(openstudio::EnergyManagementSystem_OutputVariableFields::TypeofDatainVariable, typeofDatainVariable);
    }

    std::string EnergyManagementSystemOutputVariable_Impl::updateFrequency() const {
      const auto value = getString(openstudio::EnergyManagementSystem_OutputVariableFields::UpdateFrequency, true);
      OS_ASSERT(value);
      return *value;
    }

    bool EnergyManagementSystemOutputVariable_Impl::setUpdateFrequency(const std::string& updateFrequency) {
      return setString(openstudio::EnergyManagementSystem_OutputVariableFields::UpdateFrequency, updateFrequency);
    }

    std::string EnergyManagementSystemOutputVariable_Impl::units() const {
      const auto value = getString(openstudio::EnergyManagementSystem_OutputVariableFields::Units, true);
      if (value) {
        return *value;
      }
      return "";
    }

    bool EnergyManagementSystemOutputVariable_Impl::setUnits(const std::string& units) {
      const bool result = setString(openstudio::EnergyManagementSystem_OutputVariableFields::Units, units);
      OS_ASSERT(result);
      return result;
    }

    void EnergyManagementSystemOutputVariable_Impl::resetUnits() {
      const bool result = setString(openstudio::EnergyManagementSystem_OutputVariableFields::Units, "");
      OS_ASSERT(result);
    }

    std::vector<std::string> EnergyManagementSystemOutputVariable_Impl::typeOfDataInVariableValues() const {
      return openstudio::epmodel::EnergyManagementSystemOutputVariable::typeOfDataInVariableValues();
    }

    std::vector<std::string> EnergyManagementSystemOutputVariable_Impl::updateFrequencyValues() const {
      return openstudio::epmodel::EnergyManagementSystemOutputVariable::updateFrequencyValues();
    }

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio
