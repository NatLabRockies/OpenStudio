/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "EnergyManagementSystemSensor.hpp"
#include "EnergyManagementSystemSensor_Impl.hpp"

#include "Model.hpp"
#include "OutputMeter.hpp"
#include "OutputVariable.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/idd/EnergyManagementSystem_Sensor_FieldEnums.hxx>
#include <utilities/idd/IddEnums.hxx>

#include <stdexcept>

namespace openstudio {
namespace epmodel {

  EnergyManagementSystemSensor::EnergyManagementSystemSensor(const Model& model)
    : ModelObject(EnergyManagementSystemSensor::iddObjectType(), model) {}

  EnergyManagementSystemSensor::EnergyManagementSystemSensor(const Model& model, const std::string& outputVariableOrMeterName)
    : ModelObject(EnergyManagementSystemSensor::iddObjectType(), model) {
    OS_ASSERT(getImpl<detail::EnergyManagementSystemSensor_Impl>());
    if (!setString(openstudio::EnergyManagementSystem_SensorFields::Output_VariableorOutput_MeterName, outputVariableOrMeterName)) {
      remove();
      throw std::runtime_error("Unable to set EnergyManagementSystemSensor Output Variable or Output Meter Name to '" + outputVariableOrMeterName
                               + "'.");
    }
  }

  EnergyManagementSystemSensor::EnergyManagementSystemSensor(const Model& model, const OutputVariable& outvar)
    : ModelObject(EnergyManagementSystemSensor::iddObjectType(), model) {
    OS_ASSERT(getImpl<detail::EnergyManagementSystemSensor_Impl>());
    if (!setOutputVariable(outvar)) {
      remove();
      throw std::runtime_error("Unable to set EnergyManagementSystemSensor output variable to " + outvar.briefDescription() + ".");
    }
    // Like OpenStudio Model, only a key value the user set narrows the sensor.
    if (!outvar.isKeyValueDefaulted()) {
      setKeyName(outvar.keyValue());
    }
  }

  EnergyManagementSystemSensor::EnergyManagementSystemSensor(const Model& model, const OutputMeter& outvar)
    : ModelObject(EnergyManagementSystemSensor::iddObjectType(), model) {
    OS_ASSERT(getImpl<detail::EnergyManagementSystemSensor_Impl>());
    if (!setOutputMeter(outvar)) {
      remove();
      throw std::runtime_error("Unable to set EnergyManagementSystemSensor output meter to " + outvar.briefDescription() + ".");
    }
  }

  EnergyManagementSystemSensor::EnergyManagementSystemSensor(std::shared_ptr<detail::EnergyManagementSystemSensor_Impl> impl)
    : ModelObject(std::move(impl)) {}

  IddObjectType EnergyManagementSystemSensor::iddObjectType() {
    return IddObjectType::EnergyManagementSystem_Sensor;
  }

  std::string EnergyManagementSystemSensor::keyName() const {
    return getImpl<detail::EnergyManagementSystemSensor_Impl>()->keyName();
  }

  bool EnergyManagementSystemSensor::setKeyName(const std::string& keyName) {
    return getImpl<detail::EnergyManagementSystemSensor_Impl>()->setKeyName(keyName);
  }

  void EnergyManagementSystemSensor::resetKeyName() {
    getImpl<detail::EnergyManagementSystemSensor_Impl>()->resetKeyName();
  }

  std::string EnergyManagementSystemSensor::outputVariableOrMeterName() const {
    return getImpl<detail::EnergyManagementSystemSensor_Impl>()->outputVariableOrMeterName();
  }

  bool EnergyManagementSystemSensor::setOutputVariableOrMeterName(const std::string& outputVariableOrMeterName) {
    return getImpl<detail::EnergyManagementSystemSensor_Impl>()->setOutputVariableOrMeterName(outputVariableOrMeterName);
  }

  bool EnergyManagementSystemSensor::setOutputVariable(const OutputVariable& outputVariable) {
    return getImpl<detail::EnergyManagementSystemSensor_Impl>()->setOutputVariable(outputVariable);
  }

  bool EnergyManagementSystemSensor::setOutputMeter(const OutputMeter& outputMeter) {
    return getImpl<detail::EnergyManagementSystemSensor_Impl>()->setOutputMeter(outputMeter);
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    std::string EnergyManagementSystemSensor_Impl::keyName() const {
      return getString(openstudio::EnergyManagementSystem_SensorFields::Output_VariableorOutput_MeterIndexKeyName, true).value_or("");
    }

    bool EnergyManagementSystemSensor_Impl::setKeyName(const std::string& keyName) {
      const bool result = setString(openstudio::EnergyManagementSystem_SensorFields::Output_VariableorOutput_MeterIndexKeyName, keyName);
      OS_ASSERT(result);
      return result;
    }

    void EnergyManagementSystemSensor_Impl::resetKeyName() {
      OS_ASSERT(setString(openstudio::EnergyManagementSystem_SensorFields::Output_VariableorOutput_MeterIndexKeyName, ""));
    }

    std::string EnergyManagementSystemSensor_Impl::outputVariableOrMeterName() const {
      const auto value = getString(openstudio::EnergyManagementSystem_SensorFields::Output_VariableorOutput_MeterName, true);
      OS_ASSERT(value);
      return *value;
    }

    bool EnergyManagementSystemSensor_Impl::setOutputVariableOrMeterName(const std::string& outputVariableOrMeterName) {
      const bool result = setString(openstudio::EnergyManagementSystem_SensorFields::Output_VariableorOutput_MeterName, outputVariableOrMeterName);
      OS_ASSERT(result);
      return result;
    }

    bool EnergyManagementSystemSensor_Impl::setOutputVariable(const OutputVariable& outputVariable) {
      if (outputVariable.model() != model()) {
        return false;
      }
      return setOutputVariableOrMeterName(outputVariable.variableName());
    }

    bool EnergyManagementSystemSensor_Impl::setOutputMeter(const OutputMeter& outputMeter) {
      if (outputMeter.model() != model()) {
        return false;
      }
      // The Key Name field of Output:Meter is the name of the meter it reports.
      return setOutputVariableOrMeterName(outputMeter.keyName());
    }

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio
