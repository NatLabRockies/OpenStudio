/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_ENERGYMANAGEMENTSYSTEMSENSOR_HPP
#define EPMODEL_ENERGYMANAGEMENTSYSTEMSENSOR_HPP

#include "EPModelAPI.hpp"
#include "ModelObject.hpp"

#include <utilities/idd/IddEnums.hxx>

#include <memory>

namespace openstudio {
namespace epmodel {

  class Model;
  class OutputMeter;
  class OutputVariable;

  namespace detail {
    class EnergyManagementSystemSensor_Impl;
  }

  /** \brief Represents <code>EnergyManagementSystem:Sensor</code>.
   *
   * \par EnergyPlus object
   * \epobject{group-energy-management-system-ems.html#energymanagementsystemsensor,EnergyManagementSystem:Sensor}
   *
   * \par OpenStudio Model API
   * The corresponding OpenStudio Model class is <code>openstudio::model::EnergyManagementSystemSensor</code>.
   * **Not yet available:** <code>outputVariable()</code> and <code>outputMeter()</code>. EnergyPlus matches a sensor
   * to output by variable or meter name and key, and several <code>Output:Variable</code> objects can match, so there
   * is no single object to return.
   * **Changed:** the <code>OutputVariable</code> and <code>OutputMeter</code> constructors, <code>setOutputVariable()</code>
   * and <code>setOutputMeter()</code> copy the variable or meter name (and, in the <code>OutputVariable</code> constructor,
   * a non-default key value) into the sensor instead of keeping a reference to the output object.
   * **Added:** the public <code>EnergyManagementSystemSensor(model)</code> constructor, which leaves the output
   * variable or meter name empty, and <code>resetKeyName()</code>.
   *
   * \par Known limitations
   * The sensor stores the output variable or meter name and key name as text, so it does not follow later changes to
   * an output object.
   */
  class EPMODEL_API EnergyManagementSystemSensor : public ModelObject
  {
   public:
    explicit EnergyManagementSystemSensor(const Model& model);

    /** Creates a sensor that reads the output variable or meter named outputVariableOrMeterName. */
    explicit EnergyManagementSystemSensor(const Model& model, const std::string& outputVariableOrMeterName);

    /** Creates a sensor that reads outvar's variable name, with outvar's key value if it is not the default. */
    explicit EnergyManagementSystemSensor(const Model& model, const OutputVariable& outvar);

    /** Creates a sensor that reads the meter outvar reports. */
    explicit EnergyManagementSystemSensor(const Model& model, const OutputMeter& outvar);

    virtual ~EnergyManagementSystemSensor() override = default;
    EnergyManagementSystemSensor(const EnergyManagementSystemSensor& other) = default;
    EnergyManagementSystemSensor(EnergyManagementSystemSensor&& other) = default;
    EnergyManagementSystemSensor& operator=(const EnergyManagementSystemSensor&) = default;
    EnergyManagementSystemSensor& operator=(EnergyManagementSystemSensor&&) = default;

    static IddObjectType iddObjectType();
    /** @name Key name accessors */
    //@{
    /** Returns the key name, or an empty string if none is set. */
    std::string keyName() const;
    bool setKeyName(const std::string& keyName);
    void resetKeyName();
    //@}

    /** @name Output variable or meter name accessors */
    //@{
    std::string outputVariableOrMeterName() const;
    bool setOutputVariableOrMeterName(const std::string& outputVariableOrMeterName);
    /** Sets the output variable or meter name to outputVariable's variable name. The key name is unchanged. */
    bool setOutputVariable(const OutputVariable& outputVariable);
    /** Sets the output variable or meter name to the meter outputMeter reports. The key name is unchanged. */
    bool setOutputMeter(const OutputMeter& outputMeter);
    //@}

   protected:
    using ImplType = detail::EnergyManagementSystemSensor_Impl;

    friend class Model;
    friend class openstudio::IdfObject;
    friend class openstudio::detail::IdfObject_Impl;

    explicit EnergyManagementSystemSensor(std::shared_ptr<detail::EnergyManagementSystemSensor_Impl> impl);
  };

}  // namespace epmodel
}  // namespace openstudio

#endif
