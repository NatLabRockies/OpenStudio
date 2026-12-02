/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_ENERGYMANAGEMENTSYSTEMTRENDVARIABLE_HPP
#define EPMODEL_ENERGYMANAGEMENTSYSTEMTRENDVARIABLE_HPP

#include "EPModelAPI.hpp"
#include "ModelObject.hpp"

#include <utilities/idd/IddEnums.hxx>

#include <boost/optional.hpp>

#include <memory>
#include <string>

namespace openstudio {
namespace epmodel {

  class Model;
  class EnergyManagementSystemActuator;
  class EnergyManagementSystemSensor;
  class EnergyManagementSystemGlobalVariable;
  class EnergyManagementSystemTrendVariable;
  class EnergyManagementSystemInternalVariable;
  class EnergyManagementSystemCurveOrTableIndexVariable;
  class EnergyManagementSystemConstructionIndexVariable;

  namespace detail {
    class EnergyManagementSystemTrendVariable_Impl;
  }

  /** \brief Represents <code>EnergyManagementSystem:TrendVariable</code>.
   *
   * \par EnergyPlus object
   * \epobject{group-energy-management-system-ems.html#energymanagementsystemtrendvariable,EnergyManagementSystem:TrendVariable}
   *
   * \par OpenStudio Model API
   * The corresponding OpenStudio Model class is <code>openstudio::model::EnergyManagementSystemTrendVariable</code>.
   * No known public API differences.
   *
   * \par Known limitations
   * The EMS variable is stored by its Erl name, as EnergyPlus requires, so it does not follow renames of the EMS
   * object. <code>emsVariableObject()</code> and the typed getters such as <code>emsSensor()</code> find the EMS object
   * that currently has that name.
   */
  class EPMODEL_API EnergyManagementSystemTrendVariable : public ModelObject
  {
   public:
    explicit EnergyManagementSystemTrendVariable(const Model& model, const std::string& eMSVariableName);

    /** Creates a TrendVariable that reads the Erl variable named by object. */
    explicit EnergyManagementSystemTrendVariable(const Model& model, const EnergyManagementSystemActuator& object);

    /** Creates a TrendVariable that reads the Erl variable named by object. */
    explicit EnergyManagementSystemTrendVariable(const Model& model, const EnergyManagementSystemSensor& object);

    /** Creates a TrendVariable that reads the Erl variable named by object. */
    explicit EnergyManagementSystemTrendVariable(const Model& model, const EnergyManagementSystemGlobalVariable& object);

    /** Creates a TrendVariable that reads the Erl variable named by object. */
    explicit EnergyManagementSystemTrendVariable(const Model& model, const EnergyManagementSystemTrendVariable& object);

    /** Creates a TrendVariable that reads the Erl variable named by object. */
    explicit EnergyManagementSystemTrendVariable(const Model& model, const EnergyManagementSystemInternalVariable& object);

    /** Creates a TrendVariable that reads the Erl variable named by object. */
    explicit EnergyManagementSystemTrendVariable(const Model& model, const EnergyManagementSystemCurveOrTableIndexVariable& object);

    /** Creates a TrendVariable that reads the Erl variable named by object. */
    explicit EnergyManagementSystemTrendVariable(const Model& model, const EnergyManagementSystemConstructionIndexVariable& object);

    virtual ~EnergyManagementSystemTrendVariable() override = default;
    EnergyManagementSystemTrendVariable(const EnergyManagementSystemTrendVariable& other) = default;
    EnergyManagementSystemTrendVariable(EnergyManagementSystemTrendVariable&& other) = default;
    EnergyManagementSystemTrendVariable& operator=(const EnergyManagementSystemTrendVariable&) = default;
    EnergyManagementSystemTrendVariable& operator=(EnergyManagementSystemTrendVariable&&) = default;

    static IddObjectType iddObjectType();
    std::string emsVariableName() const;
    /** Returns the EMS object whose Erl name is emsVariableName(), if any. */
    boost::optional<ModelObject> emsVariableObject() const;
    boost::optional<EnergyManagementSystemActuator> emsActuator() const;
    boost::optional<EnergyManagementSystemSensor> emsSensor() const;
    boost::optional<EnergyManagementSystemGlobalVariable> emsGlobalVariable() const;
    boost::optional<EnergyManagementSystemTrendVariable> emsTrendVariable() const;
    boost::optional<EnergyManagementSystemInternalVariable> emsInternalVariable() const;
    boost::optional<EnergyManagementSystemCurveOrTableIndexVariable> emsCurveOrTableIndexVariable() const;
    boost::optional<EnergyManagementSystemConstructionIndexVariable> emsConstructionIndexVariable() const;
    bool setEMSVariableName(const std::string& eMSVariableName);
    bool setEMSVariableName(const EnergyManagementSystemActuator& object);
    bool setEMSVariableName(const EnergyManagementSystemSensor& object);
    bool setEMSVariableName(const EnergyManagementSystemGlobalVariable& object);
    bool setEMSVariableName(const EnergyManagementSystemTrendVariable& object);
    bool setEMSVariableName(const EnergyManagementSystemInternalVariable& object);
    bool setEMSVariableName(const EnergyManagementSystemCurveOrTableIndexVariable& object);
    bool setEMSVariableName(const EnergyManagementSystemConstructionIndexVariable& object);

    int numberOfTimestepsToBeLogged() const;
    bool setNumberOfTimestepsToBeLogged(int numberofTimestepstobeLogged);

   protected:
    using ImplType = detail::EnergyManagementSystemTrendVariable_Impl;

    friend class Model;
    friend class openstudio::IdfObject;
    friend class openstudio::detail::IdfObject_Impl;

    explicit EnergyManagementSystemTrendVariable(std::shared_ptr<detail::EnergyManagementSystemTrendVariable_Impl> impl);
  };

}  // namespace epmodel
}  // namespace openstudio

#endif
