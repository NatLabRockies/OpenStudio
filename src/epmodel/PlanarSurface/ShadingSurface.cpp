/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "PlanarSurface/ShadingSurface.hpp"
#include "PlanarSurface/ShadingSurface_Impl.hpp"
#include "ConstructionBase/ConstructionBase.hpp"

#include "Model.hpp"
#include "PlanarSurface/Surface.hpp"
#include "PlanarSurface/Surface_Impl.hpp"
#include "PlanarSurfaceGroup/PlanarSurfaceGroup.hpp"
#include "PlanarSurfaceGroup/ShadingSurfaceGroup.hpp"
#include "PlanarSurfaceGroup/ShadingSurfaceGroup_Impl.hpp"
#include "PlanarSurfaceGroup/Space.hpp"
#include "Schedule/Schedule.hpp"
#include "Schedule/Schedule_Impl.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/core/Logger.hpp>
#include <utilities/core/String.hpp>
#include <utilities/geometry/Geometry.hpp>
#include <utilities/idd/IddEnums.hxx>
#include <utilities/idd/Shading_Building_Detailed_FieldEnums.hxx>
#include <utilities/idd/Shading_Site_Detailed_FieldEnums.hxx>
#include <utilities/idd/Shading_Zone_Detailed_FieldEnums.hxx>

#include <limits>

namespace openstudio {
namespace epmodel {

  ShadingSurface::ShadingSurface(const std::vector<Point3d>& vertices, const Model& model) : PlanarSurface(ShadingSurface::iddObjectType(), model) {
    setName(model.nextName("Shading Surface", true));
    if (!getImpl<detail::ShadingSurface_Impl>()->setVertices(vertices)) {
      remove();
      LOG_AND_THROW("Cannot create a ShadingSurface from the supplied vertices.");
    }
  }

  ShadingSurface::ShadingSurface(const std::vector<Point3d>& vertices, const ShadingSurfaceGroup& shadingSurfaceGroup)
    : PlanarSurface(istringEqual(shadingSurfaceGroup.shadingSurfaceType(), "Site")
                      ? IddObjectType(IddObjectType::Shading_Site_Detailed)
                      : (istringEqual(shadingSurfaceGroup.shadingSurfaceType(), "Space") ? IddObjectType(IddObjectType::Shading_Zone_Detailed)
                                                                                         : ShadingSurface::iddObjectType()),
                    shadingSurfaceGroup.model()) {
    const Model model_ = shadingSurfaceGroup.model();
    setName(model_.nextName("Shading Surface", true));
    auto impl = getImpl<detail::ShadingSurface_Impl>();
    if (!impl->setVertices(vertices)) {
      remove();
      LOG_AND_THROW("Cannot create a ShadingSurface from the supplied vertices.");
    }
    if (istringEqual(shadingSurfaceGroup.shadingSurfaceType(), "Space")) {
      auto space_ = shadingSurfaceGroup.space();
      OS_ASSERT(space_);
      if (!impl->setBaseSurfaceFromSpace(*space_)) {
        remove();
        LOG_AND_THROW("Cannot create a ShadingSurface in Space '" << space_->nameString() << "', it has no outdoor surface to attach it to.");
      }
    }
  }

  ShadingSurface::ShadingSurface(std::shared_ptr<detail::ShadingSurface_Impl> impl) : PlanarSurface(std::move(impl)) {}

  IddObjectType ShadingSurface::iddObjectType() {
    // What the Model ForwardTranslator writes for a ShadingSurface without a group
    return IddObjectType::Shading_Building_Detailed;
  }

  boost::optional<ShadingSurfaceGroup> ShadingSurface::shadingSurfaceGroup() const {
    return getImpl<detail::ShadingSurface_Impl>()->shadingSurfaceGroup();
  }

  bool ShadingSurface::setShadingSurfaceGroup(const ShadingSurfaceGroup& shadingSurfaceGroup) {
    return getImpl<detail::ShadingSurface_Impl>()->setShadingSurfaceGroup(shadingSurfaceGroup);
  }

  boost::optional<Schedule> ShadingSurface::transmittanceSchedule() const {
    return getImpl<detail::ShadingSurface_Impl>()->transmittanceSchedule();
  }

  bool ShadingSurface::setTransmittanceSchedule(Schedule& schedule) {
    return getImpl<detail::ShadingSurface_Impl>()->setTransmittanceSchedule(schedule);
  }

  void ShadingSurface::resetTransmittanceSchedule() {
    getImpl<detail::ShadingSurface_Impl>()->resetTransmittanceSchedule();
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    boost::optional<PlanarSurfaceGroup> ShadingSurface_Impl::planarSurfaceGroup() const {
      return boost::optional<PlanarSurfaceGroup>(shadingSurfaceGroup());
    }

    boost::optional<Space> ShadingSurface_Impl::space() const {
      if (iddObject().type() != IddObjectType::Shading_Zone_Detailed) {
        return boost::none;
      }
      if (auto baseSurface = getObject<ShadingSurface>().getModelObjectTarget<Surface>(openstudio::Shading_Zone_DetailedFields::BaseSurfaceName)) {
        return baseSurface->space();
      }
      return boost::none;
    }

    bool ShadingSurface_Impl::subtractFromGrossArea() const {
      return false;
    }

    boost::optional<ConstructionWithSearchDistance> ShadingSurface_Impl::constructionWithSearchDistance() const {
      // The EnergyPlus shading objects have no construction field
      return boost::none;
    }

    bool ShadingSurface_Impl::isConstructionDefaulted() const {
      return true;
    }

    bool ShadingSurface_Impl::setConstruction(const ConstructionBase& /*construction*/) {
      LOG(Warn, "Cannot set the construction of '" << nameString() << "', EnergyPlus shading surfaces have no construction.");
      return false;
    }

    void ShadingSurface_Impl::resetConstruction() {}

    boost::optional<ShadingSurfaceGroup> ShadingSurface_Impl::shadingSurfaceGroup() const {
      const auto type = iddObject().type();
      const auto space_ = space();
      for (const auto& group : model().getConcreteModelObjects<ShadingSurfaceGroup>()) {
        if (type == IddObjectType::Shading_Site_Detailed && istringEqual(group.shadingSurfaceType(), "Site")) {
          return group;
        }
        if (type == IddObjectType::Shading_Building_Detailed && istringEqual(group.shadingSurfaceType(), "Building")) {
          return group;
        }
        if (type == IddObjectType::Shading_Zone_Detailed && istringEqual(group.shadingSurfaceType(), "Space") && space_ && group.space()
            && (group.space()->handle() == space_->handle())) {
          return group;
        }
      }
      return boost::none;
    }

    bool ShadingSurface_Impl::setShadingSurfaceGroup(const ShadingSurfaceGroup& shadingSurfaceGroup) {
      if (shadingSurfaceGroup.model() != model()) {
        LOG(Warn, "Cannot set the shading surface group of '" << nameString() << "' because it belongs to a different model.");
        return false;
      }
      // The group type is the EnergyPlus object type, and an object cannot change type
      const auto current = this->shadingSurfaceGroup();
      if (current && (current->handle() == shadingSurfaceGroup.handle())) {
        return true;
      }
      LOG(Warn, "Cannot move '" << nameString() << "' to shading surface group '" << shadingSurfaceGroup.nameString()
                                << "', EPModel cannot change the type of an existing shading surface. Create it with the group instead.");
      return false;
    }

    boost::optional<Schedule> ShadingSurface_Impl::transmittanceSchedule() const {
      const unsigned field = (iddObject().type() == IddObjectType::Shading_Zone_Detailed)
                               ? static_cast<unsigned>(openstudio::Shading_Zone_DetailedFields::TransmittanceScheduleName)
                               : static_cast<unsigned>(openstudio::Shading_Building_DetailedFields::TransmittanceScheduleName);
      return getObject<ShadingSurface>().getModelObjectTarget<Schedule>(field);
    }

    bool ShadingSurface_Impl::setTransmittanceSchedule(Schedule& schedule) {
      if (schedule.model() != model()) {
        LOG(Warn, "Cannot set the transmittance schedule of '" << nameString() << "' because it belongs to a different model.");
        return false;
      }
      const unsigned field = (iddObject().type() == IddObjectType::Shading_Zone_Detailed)
                               ? static_cast<unsigned>(openstudio::Shading_Zone_DetailedFields::TransmittanceScheduleName)
                               : static_cast<unsigned>(openstudio::Shading_Building_DetailedFields::TransmittanceScheduleName);
      if (!setSchedule(field, "ShadingSurface", "Transmittance", schedule)) {
        LOG(Warn, "Cannot set the transmittance schedule of '" << nameString() << "' because its schedule type limits are incompatible.");
        return false;
      }
      return true;
    }

    void ShadingSurface_Impl::resetTransmittanceSchedule() {
      const unsigned field = (iddObject().type() == IddObjectType::Shading_Zone_Detailed)
                               ? static_cast<unsigned>(openstudio::Shading_Zone_DetailedFields::TransmittanceScheduleName)
                               : static_cast<unsigned>(openstudio::Shading_Building_DetailedFields::TransmittanceScheduleName);
      OS_ASSERT(setPointer(field, Handle(), false));
      OS_ASSERT(openstudio::detail::IdfObject_Impl::setString(field, "", false));
    }

    bool ShadingSurface_Impl::setBaseSurfaceFromSpace(const Space& space) {
      boost::optional<Surface> baseSurface;
      double minDistance = std::numeric_limits<double>::max();
      const auto points = vertices();
      // Same choice as the Model ForwardTranslator: the outdoor surface with a vertex closest to the shading surface
      for (const Surface& surface : space.surfaces()) {
        if (istringEqual(surface.outsideBoundaryCondition(), "Outdoors")) {
          for (const Point3d& point : points) {
            for (const Point3d& surfaceVertex : surface.vertices()) {
              const double distance = getDistance(point, surfaceVertex);
              if (distance < minDistance) {
                baseSurface = surface;
                minDistance = distance;
              }
            }
          }
        }
      }
      if (!baseSurface) {
        return false;
      }
      return setPointer(openstudio::Shading_Zone_DetailedFields::BaseSurfaceName, baseSurface->handle());
    }

    void ShadingSurface_Impl::doCanonicalize(LoadContext& context) {
      if (shadingSurfaceGroup()) {
        return;
      }

      const auto type = iddObject().type();
      ShadingSurfaceGroup group(model());
      if (type == IddObjectType::Shading_Site_Detailed) {
        OS_ASSERT(group.setShadingSurfaceType("Site"));
      } else if (type == IddObjectType::Shading_Zone_Detailed) {
        const auto space_ = space();
        if (!space_) {
          // Required base surface missing or not in a Space: there is no group to infer without guessing
          group.remove();
          addLoadWarning(context, "Shading surface '" + nameString() + "' has no base surface in a Space, so it is in no ShadingSurfaceGroup.");
          return;
        }
        OS_ASSERT(group.setSpace(*space_));
      }
      addLoadInfo(context, "Created ShadingSurfaceGroup '" + group.nameString() + "' for shading surface '" + nameString() + "'.");
    }

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio
