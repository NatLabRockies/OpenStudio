/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_ENERGYMANAGEMENTSYSTEMGLOBALVARIABLE_HPP
#define EPMODEL_ENERGYMANAGEMENTSYSTEMGLOBALVARIABLE_HPP

#include "EPModelAPI.hpp"
#include "ModelObject.hpp"

#include <utilities/idd/IddEnums.hxx>

#include <boost/optional.hpp>

#include <memory>
#include <string>

namespace openstudio {
namespace epmodel {

  class Model;

  namespace detail {
    class EnergyManagementSystemGlobalVariable_Impl;
  }

  /** \brief Represents <code>EnergyManagementSystem:GlobalVariable</code>.
   *
   * \par EnergyPlus object
   * \epobject{group-energy-management-system-ems.html#energymanagementsystemglobalvariable,EnergyManagementSystem:GlobalVariable}
   *
   * \par Important behavior
   * The EnergyPlus object has no Name field. <code>name()</code>, <code>nameString()</code> and <code>setName()</code>
   * read and write the Erl variable name in the first extensible group. <code>setName()</code> replaces spaces with
   * underscores, and the constructor throws if the variable name contains a space or is empty.
   *
   * \par OpenStudio Model API
   * The corresponding OpenStudio Model class is <code>openstudio::model::EnergyManagementSystemGlobalVariable</code>.
   * **Not yet available:** <code>exportToBCVTB()</code>, <code>isExportToBCVTBDefaulted()</code>,
   * <code>setExportToBCVTB()</code> and <code>resetExportToBCVTB()</code>; the EnergyPlus object has no such field.
   * **Changed:** <code>setName()</code> keeps the requested name when another EMS variable already uses it, where
   * OpenStudio Model adds a numeric suffix.
   *
   * \par Known limitations
   * <code>setName()</code> works through any wrapper, but <code>name()</code> and <code>nameString()</code> return the
   * Erl variable name only on an <code>EnergyManagementSystemGlobalVariable</code>. Through a generic
   * <code>WorkspaceObject</code> or <code>ModelObject</code>, for example one returned by <code>Model::objects()</code>,
   * they return an empty name, and workspace lookups by name such as <code>getObjectByTypeAndName()</code> and
   * <code>getModelObjectByName()</code> do not find the object. Cast to <code>EnergyManagementSystemGlobalVariable</code>
   * first. An imported object that declares several Erl variables exposes only the first one as its name.
   */
  class EPMODEL_API EnergyManagementSystemGlobalVariable : public ModelObject
  {
   public:
    explicit EnergyManagementSystemGlobalVariable(const Model& model, const std::string& variableName);

    virtual ~EnergyManagementSystemGlobalVariable() override = default;
    EnergyManagementSystemGlobalVariable(const EnergyManagementSystemGlobalVariable& other) = default;
    EnergyManagementSystemGlobalVariable(EnergyManagementSystemGlobalVariable&& other) = default;
    EnergyManagementSystemGlobalVariable& operator=(const EnergyManagementSystemGlobalVariable&) = default;
    EnergyManagementSystemGlobalVariable& operator=(EnergyManagementSystemGlobalVariable&&) = default;

    static IddObjectType iddObjectType();

    /** @name Name accessors */
    //@{
    /** Returns the Erl variable name. Use these on an EnergyManagementSystemGlobalVariable; see the class notes. */
    boost::optional<std::string> name(bool returnDefault = false) const;
    std::string nameString(bool returnDefault = false) const;
    //@}

   protected:
    using ImplType = detail::EnergyManagementSystemGlobalVariable_Impl;

    friend class Model;
    friend class openstudio::IdfObject;
    friend class openstudio::detail::IdfObject_Impl;

    explicit EnergyManagementSystemGlobalVariable(std::shared_ptr<detail::EnergyManagementSystemGlobalVariable_Impl> impl);
  };

}  // namespace epmodel
}  // namespace openstudio

#endif
