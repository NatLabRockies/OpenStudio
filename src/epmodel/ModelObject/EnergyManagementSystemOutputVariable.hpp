/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_ENERGYMANAGEMENTSYSTEMOUTPUTVARIABLE_HPP
#define EPMODEL_ENERGYMANAGEMENTSYSTEMOUTPUTVARIABLE_HPP

#include "EPModelAPI.hpp"
#include "ModelObject.hpp"

#include <utilities/idd/IddEnums.hxx>

#include <boost/optional.hpp>

#include <memory>
#include <string>
#include <vector>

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
  class EnergyManagementSystemProgram;
  class EnergyManagementSystemSubroutine;

  namespace detail {
    class EnergyManagementSystemOutputVariable_Impl;
  }

  /** \brief Represents <code>EnergyManagementSystem:OutputVariable</code>.
   *
   * \par EnergyPlus object
   * \epobject{group-energy-management-system-ems.html#energymanagementsystemoutputvariable,EnergyManagementSystem:OutputVariable}
   *
   * \par OpenStudio Model API
   * The corresponding OpenStudio Model class is <code>openstudio::model::EnergyManagementSystemOutputVariable</code>.
   * **Not yet available:** <code>exportToBCVTB()</code>, <code>isExportToBCVTBDefaulted()</code>,
   * <code>setExportToBCVTB()</code> and <code>resetExportToBCVTB()</code>; the EnergyPlus object has no such field.
   *
   * \par Known limitations
   * The EMS variable is stored by its Erl name, as EnergyPlus requires, so it does not follow renames of the EMS
   * object. <code>emsVariableObject()</code> and the typed getters such as <code>emsSensor()</code> find the EMS object
   * that currently has that name.
   * The EMS program or subroutine is also stored by name, so <code>emsProgram()</code> and <code>emsSubroutine()</code>
   * find the program or subroutine that currently has that name.
   */
  class EPMODEL_API EnergyManagementSystemOutputVariable : public ModelObject
  {
   public:
    explicit EnergyManagementSystemOutputVariable(const Model& model, const std::string& eMSVariableName);

    /** Creates a OutputVariable that reads the Erl variable named by object. */
    explicit EnergyManagementSystemOutputVariable(const Model& model, const EnergyManagementSystemActuator& object);

    /** Creates a OutputVariable that reads the Erl variable named by object. */
    explicit EnergyManagementSystemOutputVariable(const Model& model, const EnergyManagementSystemSensor& object);

    /** Creates a OutputVariable that reads the Erl variable named by object. */
    explicit EnergyManagementSystemOutputVariable(const Model& model, const EnergyManagementSystemGlobalVariable& object);

    /** Creates a OutputVariable that reads the Erl variable named by object. */
    explicit EnergyManagementSystemOutputVariable(const Model& model, const EnergyManagementSystemTrendVariable& object);

    /** Creates a OutputVariable that reads the Erl variable named by object. */
    explicit EnergyManagementSystemOutputVariable(const Model& model, const EnergyManagementSystemInternalVariable& object);

    /** Creates a OutputVariable that reads the Erl variable named by object. */
    explicit EnergyManagementSystemOutputVariable(const Model& model, const EnergyManagementSystemCurveOrTableIndexVariable& object);

    /** Creates a OutputVariable that reads the Erl variable named by object. */
    explicit EnergyManagementSystemOutputVariable(const Model& model, const EnergyManagementSystemConstructionIndexVariable& object);

    virtual ~EnergyManagementSystemOutputVariable() override = default;
    EnergyManagementSystemOutputVariable(const EnergyManagementSystemOutputVariable& other) = default;
    EnergyManagementSystemOutputVariable(EnergyManagementSystemOutputVariable&& other) = default;
    EnergyManagementSystemOutputVariable& operator=(const EnergyManagementSystemOutputVariable&) = default;
    EnergyManagementSystemOutputVariable& operator=(EnergyManagementSystemOutputVariable&&) = default;

    static IddObjectType iddObjectType();

    static std::vector<std::string> typeOfDataInVariableValues();
    static std::vector<std::string> updateFrequencyValues();
    /** EMS Variable Name */
    //@{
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

    std::string emsProgramOrSubroutineName() const;
    boost::optional<EnergyManagementSystemProgram> emsProgram() const;
    boost::optional<EnergyManagementSystemSubroutine> emsSubroutine() const;
    bool setEMSProgramOrSubroutineName(const EnergyManagementSystemProgram& program);
    bool setEMSProgramOrSubroutineName(const EnergyManagementSystemSubroutine& subroutine);
    void resetEMSProgramOrSubroutineName();
    //@}

    /** Type of Data In Variable */
    //@{
    std::string typeOfDataInVariable() const;
    bool setTypeOfDataInVariable(const std::string& typeofDatainVariable);
    //@}

    /** Update Frequency */
    //@{
    std::string updateFrequency() const;
    bool setUpdateFrequency(const std::string& updateFrequency);
    //@}

    /** Units */
    //@{
    std::string units() const;
    bool setUnits(const std::string& units);
    void resetUnits();
    //@}

   protected:
    using ImplType = detail::EnergyManagementSystemOutputVariable_Impl;

    friend class Model;
    friend class openstudio::IdfObject;
    friend class openstudio::detail::IdfObject_Impl;

    explicit EnergyManagementSystemOutputVariable(std::shared_ptr<detail::EnergyManagementSystemOutputVariable_Impl> impl);
  };

}  // namespace epmodel
}  // namespace openstudio

#endif
