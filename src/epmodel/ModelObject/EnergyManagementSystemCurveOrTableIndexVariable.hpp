/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_ENERGYMANAGEMENTSYSTEMCURVEORTABLEINDEXVARIABLE_HPP
#define EPMODEL_ENERGYMANAGEMENTSYSTEMCURVEORTABLEINDEXVARIABLE_HPP

#include "EPModelAPI.hpp"
#include "ModelObject.hpp"

#include <utilities/idd/IddEnums.hxx>

#include <memory>

namespace openstudio {
namespace epmodel {

  class Model;
  class Curve;

  namespace detail {
    class EnergyManagementSystemCurveOrTableIndexVariable_Impl;
  }

  /** \brief Represents <code>EnergyManagementSystem:CurveOrTableIndexVariable</code>.
   *
   * \par EnergyPlus object
   * \epobject{group-energy-management-system-ems.html#energymanagementsystemcurveortableindexvariable,EnergyManagementSystem:CurveOrTableIndexVariable}
   *
   * \par Important behavior
   * The curve or table is an object reference, so it follows renames of the curve. Like OpenStudio Model, the
   * constructor that takes only a model also creates a new <code>CurveLinear</code> to refer to.
   *
   * \par OpenStudio Model API
   * The corresponding OpenStudio Model class is <code>openstudio::model::EnergyManagementSystemCurveOrTableIndexVariable</code>.
   * No known public API differences.
   *
   * \par Known limitations
   * Like OpenStudio Model, <code>curveOrTableObject()</code> throws if the field does not name a curve or table in the
   * model, as can happen in an imported IDF file.
   */
  class EPMODEL_API EnergyManagementSystemCurveOrTableIndexVariable : public ModelObject
  {
   public:
    explicit EnergyManagementSystemCurveOrTableIndexVariable(const Model& model, const Curve& curve);

    explicit EnergyManagementSystemCurveOrTableIndexVariable(const Model& model);

    virtual ~EnergyManagementSystemCurveOrTableIndexVariable() override = default;
    EnergyManagementSystemCurveOrTableIndexVariable(const EnergyManagementSystemCurveOrTableIndexVariable& other) = default;
    EnergyManagementSystemCurveOrTableIndexVariable(EnergyManagementSystemCurveOrTableIndexVariable&& other) = default;
    EnergyManagementSystemCurveOrTableIndexVariable& operator=(const EnergyManagementSystemCurveOrTableIndexVariable&) = default;
    EnergyManagementSystemCurveOrTableIndexVariable& operator=(EnergyManagementSystemCurveOrTableIndexVariable&&) = default;

    static IddObjectType iddObjectType();

    /** @name Curve or table object accessors */
    //@{
    ModelObject curveOrTableObject() const;
    bool setCurveOrTableObject(const Curve& allCurves);
    //@}

   protected:
    using ImplType = detail::EnergyManagementSystemCurveOrTableIndexVariable_Impl;

    friend class Model;
    friend class openstudio::IdfObject;
    friend class openstudio::detail::IdfObject_Impl;

    explicit EnergyManagementSystemCurveOrTableIndexVariable(std::shared_ptr<detail::EnergyManagementSystemCurveOrTableIndexVariable_Impl> impl);
  };

}  // namespace epmodel
}  // namespace openstudio

#endif
