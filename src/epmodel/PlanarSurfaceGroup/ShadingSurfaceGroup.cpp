/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "PlanarSurfaceGroup/ShadingSurfaceGroup.hpp"
#include "PlanarSurfaceGroup/ShadingSurfaceGroup_Impl.hpp"

#include "Model.hpp"
#include "PlanarSurface/ShadingSurface.hpp"
#include "PlanarSurface/ShadingSurface_Impl.hpp"
#include "PlanarSurfaceGroup/Space.hpp"
#include "PlanarSurfaceGroup/Space_Impl.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/core/Logger.hpp>
#include <utilities/core/String.hpp>
#include <utilities/geometry/BoundingBox.hpp>
#include <utilities/geometry/Transformation.hpp>
#include <utilities/idd/IddEnums.hxx>
#include <utilities/idd/IddFactory.hxx>
#include <utilities/idd/OS_ShadingSurfaceGroup_FieldEnums.hxx>

namespace openstudio {
namespace epmodel {

  ShadingSurfaceGroup::ShadingSurfaceGroup(const Model& model) : PlanarSurfaceGroup(ShadingSurfaceGroup::iddObjectType(), model, false, true) {
    setName(model.nextName("Shading Surface Group", true));
    OS_ASSERT(setString(openstudio::OS_ShadingSurfaceGroupFields::ShadingSurfaceType, "Building"));
  }

  ShadingSurfaceGroup::ShadingSurfaceGroup(std::shared_ptr<detail::ShadingSurfaceGroup_Impl> impl) : PlanarSurfaceGroup(std::move(impl)) {}

  IddObjectType ShadingSurfaceGroup::iddObjectType() {
    return IddObjectType::OS_ShadingSurfaceGroup;
  }

  std::vector<std::string> ShadingSurfaceGroup::validShadingSurfaceTypeValues() {
    return getIddKeyNames(IddFactory::instance().getObject(iddObjectType()).get(), openstudio::OS_ShadingSurfaceGroupFields::ShadingSurfaceType);
  }

  std::string ShadingSurfaceGroup::shadingSurfaceType() const {
    return getImpl<detail::ShadingSurfaceGroup_Impl>()->shadingSurfaceType();
  }

  bool ShadingSurfaceGroup::setShadingSurfaceType(const std::string& shadingSurfaceType) {
    return getImpl<detail::ShadingSurfaceGroup_Impl>()->setShadingSurfaceType(shadingSurfaceType);
  }

  boost::optional<Space> ShadingSurfaceGroup::space() const {
    return getImpl<detail::ShadingSurfaceGroup_Impl>()->space();
  }

  bool ShadingSurfaceGroup::setSpace(const Space& space) {
    return getImpl<detail::ShadingSurfaceGroup_Impl>()->setSpace(space);
  }

  void ShadingSurfaceGroup::resetSpace() {
    getImpl<detail::ShadingSurfaceGroup_Impl>()->resetSpace();
  }

  std::vector<ShadingSurface> ShadingSurfaceGroup::shadingSurfaces() const {
    return getImpl<detail::ShadingSurfaceGroup_Impl>()->shadingSurfaces();
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    Transformation ShadingSurfaceGroup_Impl::transformation() const {
      return {};
    }

    Transformation ShadingSurfaceGroup_Impl::buildingTransformation() const {
      return transformation();
    }

    bool ShadingSurfaceGroup_Impl::setTransformation(const Transformation& transformation) {
      // The shading surfaces are stored in the coordinates EnergyPlus expects, there is nowhere to keep an origin or rotation
      return transformation.matrix() == Transformation().matrix();
    }

    bool ShadingSurfaceGroup_Impl::changeTransformation(const Transformation& transformation) {
      return setTransformation(transformation);
    }

    BoundingBox ShadingSurfaceGroup_Impl::boundingBox() const {
      BoundingBox result;
      for (const ShadingSurface& shadingSurface : shadingSurfaces()) {
        result.addPoints(shadingSurface.vertices());
      }
      return result;
    }

    std::string ShadingSurfaceGroup_Impl::shadingSurfaceType() const {
      auto value = getString(openstudio::OS_ShadingSurfaceGroupFields::ShadingSurfaceType, true);
      OS_ASSERT(value);
      return *value;
    }

    bool ShadingSurfaceGroup_Impl::setShadingSurfaceType(const std::string& shadingSurfaceType) {
      if (istringEqual("Site", shadingSurfaceType) || istringEqual("Building", shadingSurfaceType)) {
        resetSpace();
        return setString(openstudio::OS_ShadingSurfaceGroupFields::ShadingSurfaceType, shadingSurfaceType);
      }
      if (istringEqual("Space", shadingSurfaceType)) {
        return space().has_value() && setString(openstudio::OS_ShadingSurfaceGroupFields::ShadingSurfaceType, shadingSurfaceType);
      }
      return false;
    }

    boost::optional<Space> ShadingSurfaceGroup_Impl::space() const {
      return getObject<ShadingSurfaceGroup>().getModelObjectTarget<Space>(openstudio::OS_ShadingSurfaceGroupFields::SpaceName);
    }

    bool ShadingSurfaceGroup_Impl::setSpace(const Space& space) {
      if (space.model() != model()) {
        return false;
      }
      if (!setPointer(openstudio::OS_ShadingSurfaceGroupFields::SpaceName, space.handle())) {
        return false;
      }
      OS_ASSERT(setString(openstudio::OS_ShadingSurfaceGroupFields::ShadingSurfaceType, "Space"));
      return true;
    }

    void ShadingSurfaceGroup_Impl::resetSpace() {
      if (space()) {
        OS_ASSERT(setPointer(openstudio::OS_ShadingSurfaceGroupFields::SpaceName, Handle(), false));
        OS_ASSERT(setString(openstudio::OS_ShadingSurfaceGroupFields::ShadingSurfaceType, "Building"));
      }
    }

    std::vector<ShadingSurface> ShadingSurfaceGroup_Impl::shadingSurfaces() const {
      std::vector<ShadingSurface> result;
      const auto type = shadingSurfaceType();
      const auto iddType = [&type]() {
        if (openstudio::istringEqual(type, "Site")) {
          return IddObjectType(IddObjectType::Shading_Site_Detailed);
        } else if (openstudio::istringEqual(type, "Space")) {
          return IddObjectType(IddObjectType::Shading_Zone_Detailed);
        } else {
          return IddObjectType(IddObjectType::Shading_Building_Detailed);
        }
      }();
      const auto space_ = space();
      for (const auto& wo : model().getObjectsByType(iddType)) {
        auto shadingSurface = wo.cast<ShadingSurface>();
        if (iddType == IddObjectType::Shading_Zone_Detailed) {
          const auto surfaceSpace = shadingSurface.space();
          if (!space_ || !surfaceSpace || (surfaceSpace->handle() != space_->handle())) {
            continue;
          }
        }
        result.push_back(shadingSurface);
      }
      return result;
    }

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio
