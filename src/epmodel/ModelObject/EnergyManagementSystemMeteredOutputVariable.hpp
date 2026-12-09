/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_ENERGYMANAGEMENTSYSTEMMETEREDOUTPUTVARIABLE_HPP
#define EPMODEL_ENERGYMANAGEMENTSYSTEMMETEREDOUTPUTVARIABLE_HPP

#include "EPModelAPI.hpp"
#include "ModelObject.hpp"

#include <utilities/data/DataEnums.hpp>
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
    class EnergyManagementSystemMeteredOutputVariable_Impl;
  }

  /** \brief Represents <code>EnergyManagementSystem:MeteredOutputVariable</code>.
   *
   * \par EnergyPlus object
   * \epobject{group-energy-management-system-ems.html#energymanagementsystemmeteredoutputvariable,EnergyManagementSystem:MeteredOutputVariable}
   *
   * \par OpenStudio Model API
   * The corresponding OpenStudio Model class is <code>openstudio::model::EnergyManagementSystemMeteredOutputVariable</code>.
   * No known public API differences.
   *
   * \par Known limitations
   * The EMS variable is stored by its Erl name, as EnergyPlus requires, so it does not follow renames of the EMS
   * object. <code>emsVariableObject()</code> and the typed getters such as <code>emsSensor()</code> find the EMS object
   * that currently has that name.
   * The EMS program or subroutine is also stored by name, so <code>emsProgram()</code> and <code>emsSubroutine()</code>
   * find the program or subroutine that currently has that name.
   */
  class EPMODEL_API EnergyManagementSystemMeteredOutputVariable : public ModelObject
  {
   public:
    explicit EnergyManagementSystemMeteredOutputVariable(const Model& model, const std::string& eMSVariableName);

    /** Creates a MeteredOutputVariable that reads the Erl variable named by object. */
    explicit EnergyManagementSystemMeteredOutputVariable(const Model& model, const EnergyManagementSystemActuator& object);

    /** Creates a MeteredOutputVariable that reads the Erl variable named by object. */
    explicit EnergyManagementSystemMeteredOutputVariable(const Model& model, const EnergyManagementSystemSensor& object);

    /** Creates a MeteredOutputVariable that reads the Erl variable named by object. */
    explicit EnergyManagementSystemMeteredOutputVariable(const Model& model, const EnergyManagementSystemGlobalVariable& object);

    /** Creates a MeteredOutputVariable that reads the Erl variable named by object. */
    explicit EnergyManagementSystemMeteredOutputVariable(const Model& model, const EnergyManagementSystemTrendVariable& object);

    /** Creates a MeteredOutputVariable that reads the Erl variable named by object. */
    explicit EnergyManagementSystemMeteredOutputVariable(const Model& model, const EnergyManagementSystemInternalVariable& object);

    /** Creates a MeteredOutputVariable that reads the Erl variable named by object. */
    explicit EnergyManagementSystemMeteredOutputVariable(const Model& model, const EnergyManagementSystemCurveOrTableIndexVariable& object);

    /** Creates a MeteredOutputVariable that reads the Erl variable named by object. */
    explicit EnergyManagementSystemMeteredOutputVariable(const Model& model, const EnergyManagementSystemConstructionIndexVariable& object);

    virtual ~EnergyManagementSystemMeteredOutputVariable() override = default;
    EnergyManagementSystemMeteredOutputVariable(const EnergyManagementSystemMeteredOutputVariable& other) = default;
    EnergyManagementSystemMeteredOutputVariable(EnergyManagementSystemMeteredOutputVariable&& other) = default;
    EnergyManagementSystemMeteredOutputVariable& operator=(const EnergyManagementSystemMeteredOutputVariable&) = default;
    EnergyManagementSystemMeteredOutputVariable& operator=(EnergyManagementSystemMeteredOutputVariable&&) = default;

    static IddObjectType iddObjectType();

    static std::vector<std::string> updateFrequencyValues();
    static std::vector<std::string> resourceTypeValues();
    static std::vector<std::string> groupTypeValues();
    static std::vector<std::string> endUseCategoryValues();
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

    std::string updateFrequency() const;
    bool setUpdateFrequency(const std::string& updateFrequency);

    std::string resourceType() const;
    bool setResourceType(const std::string& resourceType);

    std::string groupType() const;
    bool setGroupType(const std::string& groupType);

    std::string endUseCategory() const;
    bool setEndUseCategory(const std::string& endUseCategory);

    std::string endUseSubcategory() const;
    bool setEndUseSubcategory(const std::string& endUseSubcategory);
    void resetEndUseSubcategory();

    std::string units() const;
    bool setUnits(const std::string& units);
    void resetUnits();

    /** @name Classification derived from End Use Category and Resource Type */
    //@{
    ComponentType componentType() const;
    std::vector<FuelType> coolingFuelTypes() const;
    std::vector<FuelType> heatingFuelTypes() const;
    std::vector<AppGFuelType> appGHeatingFuelTypes() const;
    //@}

   protected:
    using ImplType = detail::EnergyManagementSystemMeteredOutputVariable_Impl;

    friend class Model;
    friend class openstudio::IdfObject;
    friend class openstudio::detail::IdfObject_Impl;

    explicit EnergyManagementSystemMeteredOutputVariable(std::shared_ptr<detail::EnergyManagementSystemMeteredOutputVariable_Impl> impl);
  };

}  // namespace epmodel
}  // namespace openstudio

#endif
