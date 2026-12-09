/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_ENERGYMANAGEMENTSYSTEMCONSTRUCTIONINDEXVARIABLE_HPP
#define EPMODEL_ENERGYMANAGEMENTSYSTEMCONSTRUCTIONINDEXVARIABLE_HPP

#include "EPModelAPI.hpp"
#include "ModelObject.hpp"

#include <utilities/idd/IddEnums.hxx>

#include <memory>

namespace openstudio {
namespace epmodel {

  class Model;
  class Construction;

  namespace detail {
    class EnergyManagementSystemConstructionIndexVariable_Impl;
  }

  /** \brief Represents <code>EnergyManagementSystem:ConstructionIndexVariable</code>.
   *
   * \par EnergyPlus object
   * \epobject{group-energy-management-system-ems.html#energymanagementsystemconstructionindexvariable,EnergyManagementSystem:ConstructionIndexVariable}
   *
   * \par Important behavior
   * The construction is an object reference, so it follows renames of the construction. Like OpenStudio Model, the
   * constructor that takes only a model also creates a new <code>Construction</code> to refer to.
   *
   * \par OpenStudio Model API
   * The corresponding OpenStudio Model class is <code>openstudio::model::EnergyManagementSystemConstructionIndexVariable</code>.
   * No known public API differences.
   *
   * \par Known limitations
   * Like OpenStudio Model, <code>constructionObject()</code> throws if the field does not name a construction in the
   * model, as can happen in an imported IDF file.
   */
  class EPMODEL_API EnergyManagementSystemConstructionIndexVariable : public ModelObject
  {
   public:
    explicit EnergyManagementSystemConstructionIndexVariable(const Model& model, const Construction& construction);

    explicit EnergyManagementSystemConstructionIndexVariable(const Model& model);

    virtual ~EnergyManagementSystemConstructionIndexVariable() override = default;
    EnergyManagementSystemConstructionIndexVariable(const EnergyManagementSystemConstructionIndexVariable& other) = default;
    EnergyManagementSystemConstructionIndexVariable(EnergyManagementSystemConstructionIndexVariable&& other) = default;
    EnergyManagementSystemConstructionIndexVariable& operator=(const EnergyManagementSystemConstructionIndexVariable&) = default;
    EnergyManagementSystemConstructionIndexVariable& operator=(EnergyManagementSystemConstructionIndexVariable&&) = default;

    static IddObjectType iddObjectType();

    /** @name Construction object accessors */
    //@{
    ModelObject constructionObject() const;
    bool setConstructionObject(const ModelObject& construction);
    //@}

   protected:
    using ImplType = detail::EnergyManagementSystemConstructionIndexVariable_Impl;

    friend class Model;
    friend class openstudio::IdfObject;
    friend class openstudio::detail::IdfObject_Impl;

    explicit EnergyManagementSystemConstructionIndexVariable(std::shared_ptr<detail::EnergyManagementSystemConstructionIndexVariable_Impl> impl);
  };

}  // namespace epmodel
}  // namespace openstudio

#endif
