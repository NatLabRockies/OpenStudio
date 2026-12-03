/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "SurfacePropertyGroundSurfaces.hpp"
#include "SurfacePropertyGroundSurfaces_Impl.hpp"

#include "Model.hpp"

#include <utilities/idd/IddEnums.hxx>

namespace openstudio {
namespace epmodel {

  namespace detail {

    const std::vector<std::string>& SurfacePropertyGroundSurfaces_Impl::outputVariableNames() const {
      static const std::vector<std::string> result{"Surfaces Property Ground Surfaces Average Temperature",
                                                   "Surfaces Property Ground Surfaces Average Reflectance"};
      return result;
    }

  }  // namespace detail

  SurfacePropertyGroundSurfaces::SurfacePropertyGroundSurfaces(const Model& model)
    : ModelObject(SurfacePropertyGroundSurfaces::iddObjectType(), model) {}

  SurfacePropertyGroundSurfaces::SurfacePropertyGroundSurfaces(std::shared_ptr<detail::SurfacePropertyGroundSurfaces_Impl> impl)
    : ModelObject(std::move(impl)) {}

  IddObjectType SurfacePropertyGroundSurfaces::iddObjectType() {
    return IddObjectType::SurfaceProperty_GroundSurfaces;
  }

}  // namespace epmodel
}  // namespace openstudio
