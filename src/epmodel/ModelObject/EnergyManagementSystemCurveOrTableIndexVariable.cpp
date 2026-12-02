/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "EnergyManagementSystemCurveOrTableIndexVariable.hpp"
#include "EnergyManagementSystemCurveOrTableIndexVariable_Impl.hpp"

#include "Curve/Curve.hpp"
#include "Curve/CurveLinear.hpp"
#include "Model.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/idd/EnergyManagementSystem_CurveOrTableIndexVariable_FieldEnums.hxx>
#include <utilities/idd/IddEnums.hxx>

#include <stdexcept>

namespace openstudio {
namespace epmodel {

  EnergyManagementSystemCurveOrTableIndexVariable::EnergyManagementSystemCurveOrTableIndexVariable(const Model& model, const Curve& curve)
    : ModelObject(EnergyManagementSystemCurveOrTableIndexVariable::iddObjectType(), model) {
    OS_ASSERT(getImpl<detail::EnergyManagementSystemCurveOrTableIndexVariable_Impl>());
    if (!setCurveOrTableObject(curve)) {
      remove();
      throw std::runtime_error("Unable to set EnergyManagementSystemCurveOrTableIndexVariable Curve or Table Object Name to "
                               + curve.briefDescription() + ".");
    }
  }

  EnergyManagementSystemCurveOrTableIndexVariable::EnergyManagementSystemCurveOrTableIndexVariable(const Model& model)
    : ModelObject(EnergyManagementSystemCurveOrTableIndexVariable::iddObjectType(), model) {
    OS_ASSERT(getImpl<detail::EnergyManagementSystemCurveOrTableIndexVariable_Impl>());
    // Like OpenStudio Model, refer to a new linear curve so that curveOrTableObject() has a target.
    const CurveLinear curve(model);
    const bool ok = setCurveOrTableObject(curve);
    OS_ASSERT(ok);
  }

  EnergyManagementSystemCurveOrTableIndexVariable::EnergyManagementSystemCurveOrTableIndexVariable(
    std::shared_ptr<detail::EnergyManagementSystemCurveOrTableIndexVariable_Impl> impl)
    : ModelObject(std::move(impl)) {}

  IddObjectType EnergyManagementSystemCurveOrTableIndexVariable::iddObjectType() {
    return IddObjectType::EnergyManagementSystem_CurveOrTableIndexVariable;
  }

  ModelObject EnergyManagementSystemCurveOrTableIndexVariable::curveOrTableObject() const {
    return getImpl<detail::EnergyManagementSystemCurveOrTableIndexVariable_Impl>()->curveOrTableObject();
  }

  bool EnergyManagementSystemCurveOrTableIndexVariable::setCurveOrTableObject(const Curve& allCurves) {
    return getImpl<detail::EnergyManagementSystemCurveOrTableIndexVariable_Impl>()->setCurveOrTableObject(allCurves);
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    ModelObject EnergyManagementSystemCurveOrTableIndexVariable_Impl::curveOrTableObject() const {
      auto curve = getObject<ModelObject>().getModelObjectTarget<ModelObject>(
        openstudio::EnergyManagementSystem_CurveOrTableIndexVariableFields::CurveorTableObjectName);
      if (!curve) {
        throw std::runtime_error(briefDescription() + " does not refer to a curve or table.");
      }
      return *curve;
    }

    bool EnergyManagementSystemCurveOrTableIndexVariable_Impl::setCurveOrTableObject(const Curve& allCurves) {
      return setPointer(openstudio::EnergyManagementSystem_CurveOrTableIndexVariableFields::CurveorTableObjectName, allCurves.handle());
    }

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio
