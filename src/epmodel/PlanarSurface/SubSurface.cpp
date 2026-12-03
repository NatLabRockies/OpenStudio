/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "PlanarSurface/SubSurface.hpp"
#include "PlanarSurface/SubSurface_Impl.hpp"

#include "Model.hpp"
#include "ConstructionBase/ConstructionBase.hpp"
#include "ConstructionBase/ConstructionBase_Impl.hpp"
#include "PlanarSurface/Surface.hpp"
#include "PlanarSurface/Surface_Impl.hpp"
#include "PlanarSurfaceGroup/PlanarSurfaceGroup.hpp"
#include "PlanarSurfaceGroup/Space.hpp"
#include "ResourceObject/WindowPropertyFrameAndDivider.hpp"
#include "ResourceObject/WindowPropertyFrameAndDivider_Impl.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/core/StringHelpers.hpp>
#include <utilities/geometry/BoundingBox.hpp>
#include <utilities/geometry/Geometry.hpp>
#include <utilities/geometry/Intersection.hpp>
#include <utilities/geometry/Transformation.hpp>
#include <utilities/idd/FenestrationSurface_Detailed_FieldEnums.hxx>
#include <utilities/idd/IddEnums.hxx>
#include <utilities/idd/IddFactory.hxx>
#include <utilities/idd/IddObject.hpp>
#include <utilities/idf/WorkspaceObject.hpp>

namespace openstudio {
namespace epmodel {

  SubSurface::SubSurface(const std::vector<Point3d>& vertices, const Model& model) : PlanarSurface(SubSurface::iddObjectType(), model) {
    // Name it like Model's SubSurface instead of the IDD-derived "Fenestration Surface Detailed"
    setName(model.nextName("Sub Surface", true));
    getImpl<detail::SubSurface_Impl>()->setVertices(vertices);
  }

  SubSurface::SubSurface(std::shared_ptr<detail::SubSurface_Impl> impl) : PlanarSurface(std::move(impl)) {}

  IddObjectType SubSurface::iddObjectType() {
    return IddObjectType::FenestrationSurface_Detailed;
  }

  std::vector<std::string> SubSurface::validSubSurfaceTypeValues() {
    // Window is the legacy EnergyPlus key, only accepted on load where it is canonicalized
    auto result =
      getIddKeyNames(IddFactory::instance().getObject(iddObjectType()).get(), openstudio::FenestrationSurface_DetailedFields::SurfaceType);
    std::erase_if(result, [](const std::string& key) { return openstudio::istringEqual(key, "Window"); });
    return result;
  }

  std::string SubSurface::subSurfaceType() const {
    return getImpl<detail::SubSurface_Impl>()->subSurfaceType();
  }

  bool SubSurface::isSubSurfaceTypeDefaulted() const {
    return getImpl<detail::SubSurface_Impl>()->isSubSurfaceTypeDefaulted();
  }

  bool SubSurface::setSubSurfaceType(const std::string& subSurfaceType) {
    return getImpl<detail::SubSurface_Impl>()->setSubSurfaceType(subSurfaceType);
  }

  void SubSurface::resetSubSurfaceType() {
    getImpl<detail::SubSurface_Impl>()->resetSubSurfaceType();
  }

  boost::optional<double> SubSurface::viewFactortoGround() const {
    return getImpl<detail::SubSurface_Impl>()->viewFactortoGround();
  }

  bool SubSurface::isViewFactortoGroundDefaulted() const {
    return getImpl<detail::SubSurface_Impl>()->isViewFactortoGroundDefaulted();
  }

  bool SubSurface::isViewFactortoGroundAutocalculated() const {
    return getImpl<detail::SubSurface_Impl>()->isViewFactortoGroundAutocalculated();
  }

  bool SubSurface::setViewFactortoGround(double viewFactortoGround) {
    return getImpl<detail::SubSurface_Impl>()->setViewFactortoGround(viewFactortoGround);
  }

  void SubSurface::resetViewFactortoGround() {
    getImpl<detail::SubSurface_Impl>()->resetViewFactortoGround();
  }

  void SubSurface::autocalculateViewFactortoGround() {
    getImpl<detail::SubSurface_Impl>()->autocalculateViewFactortoGround();
  }

  double SubSurface::multiplier() const {
    return getImpl<detail::SubSurface_Impl>()->multiplier();
  }

  bool SubSurface::isMultiplierDefaulted() const {
    return getImpl<detail::SubSurface_Impl>()->isMultiplierDefaulted();
  }

  bool SubSurface::setMultiplier(double multiplier) {
    return getImpl<detail::SubSurface_Impl>()->setMultiplier(multiplier);
  }

  void SubSurface::resetMultiplier() {
    getImpl<detail::SubSurface_Impl>()->resetMultiplier();
  }

  unsigned int SubSurface::numberofVertices() const {
    return getImpl<detail::SubSurface_Impl>()->numberofVertices();
  }

  bool SubSurface::isNumberofVerticesDefaulted() const {
    return getImpl<detail::SubSurface_Impl>()->isNumberofVerticesDefaulted();
  }

  bool SubSurface::isNumberofVerticesAutocalculated() const {
    return getImpl<detail::SubSurface_Impl>()->isNumberofVerticesAutocalculated();
  }

  bool SubSurface::setNumberofVertices(unsigned int numberofVertices) {
    return getImpl<detail::SubSurface_Impl>()->setNumberofVertices(numberofVertices);
  }

  void SubSurface::resetNumberofVertices() {
    getImpl<detail::SubSurface_Impl>()->resetNumberofVertices();
  }

  void SubSurface::autocalculateNumberofVertices() {
    getImpl<detail::SubSurface_Impl>()->autocalculateNumberofVertices();
  }

  bool SubSurface::allowWindowPropertyFrameAndDivider() const {
    return getImpl<detail::SubSurface_Impl>()->allowWindowPropertyFrameAndDivider();
  }

  boost::optional<WindowPropertyFrameAndDivider> SubSurface::windowPropertyFrameAndDivider() const {
    return getImpl<detail::SubSurface_Impl>()->windowPropertyFrameAndDivider();
  }

  bool SubSurface::setWindowPropertyFrameAndDivider(const WindowPropertyFrameAndDivider& windowPropertyFrameAndDivider) {
    return getImpl<detail::SubSurface_Impl>()->setWindowPropertyFrameAndDivider(windowPropertyFrameAndDivider);
  }

  void SubSurface::resetWindowPropertyFrameAndDivider() {
    getImpl<detail::SubSurface_Impl>()->resetWindowPropertyFrameAndDivider();
  }

  boost::optional<Surface> SubSurface::surface() const {
    return getImpl<detail::SubSurface_Impl>()->surface();
  }

  bool SubSurface::setSurface(const Surface& surface) {
    return getImpl<detail::SubSurface_Impl>()->setSurface(surface);
  }

  boost::optional<SubSurface> SubSurface::adjacentSubSurface() const {
    return getImpl<detail::SubSurface_Impl>()->adjacentSubSurface();
  }

  bool SubSurface::setAdjacentSubSurface(SubSurface& subSurface) {
    return getImpl<detail::SubSurface_Impl>()->setAdjacentSubSurface(subSurface);
  }

  void SubSurface::resetAdjacentSubSurface() {
    getImpl<detail::SubSurface_Impl>()->resetAdjacentSubSurface();
  }

  /** Assign default sub surface type based on vertices. */
  void SubSurface::assignDefaultSubSurfaceType() {
    getImpl<detail::SubSurface_Impl>()->assignDefaultSubSurfaceType();
  }

  std::string SubSurface::outsideBoundaryCondition() const {
    return getImpl<detail::SubSurface_Impl>()->outsideBoundaryCondition();
  }

  double SubSurface::roughOpeningArea() const {
    return getImpl<detail::SubSurface_Impl>()->roughOpeningArea();
  }

  std::vector<Point3d> SubSurface::roughOpeningVertices() const {
    return getImpl<detail::SubSurface_Impl>()->roughOpeningVertices();
  }

  double SubSurface::frameArea() const {
    return getImpl<detail::SubSurface_Impl>()->frameArea();
  }

  double SubSurface::dividerArea() const {
    return getImpl<detail::SubSurface_Impl>()->dividerArea();
  }

  bool SubSurface::isSkylight() const {
    return getImpl<detail::SubSurface_Impl>()->isSkylight();
  }

  namespace detail {

    const std::vector<std::string>& SubSurface_Impl::outputVariableNames() const {
      static const std::vector<std::string> result{
        // Face temperatures and convection
        "Surface Inside Face Temperature",
        "Surface Inside Face Interior Movable Insulation Temperature",
        "Surface Outside Face Temperature",
        "Surface Inside Face Adjacent Air Temperature",
        "Surface Inside Face Convection Heat Transfer Coefficient",
        "Surface Inside Face Convection Heat Gain Rate",
        "Surface Inside Face Convection Heat Gain Rate per Area",
        "Surface Inside Face Convection Heat Gain Energy",
        "Surface Outside Face Convection Heat Transfer Coefficient",
        "Surface Outside Face Convection Heat Gain Rate",
        "Surface Outside Face Convection Heat Gain Rate per Area",
        "Surface Outside Face Convection Heat Gain Energy",
        // Thermal (longwave) radiation exchange
        "Surface Inside Face Net Surface Thermal Radiation Heat Gain Rate",
        "Surface Inside Face Net Surface Thermal Radiation Heat Gain Rate per Area",
        "Surface Inside Face Net Surface Thermal Radiation Heat Gain Energy",
        "Surface Outside Face Net Thermal Radiation Heat Gain Rate",
        "Surface Outside Face Net Thermal Radiation Heat Gain Rate per Area",
        "Surface Outside Face Net Thermal Radiation Heat Gain Energy",
        "Surface Outside Face Thermal Radiation to Air Heat Transfer Coefficient",
        "Surface Outside Face Thermal Radiation to Air Heat Transfer Rate",
        "Surface Outside Face Thermal Radiation to Sky Heat Transfer Coefficient",
        "Surface Outside Face Thermal Radiation to Ground Heat Transfer Coefficient",
        "Surface Outside Face Thermal Radiation to Surrounding Surfaces Heat Transfer Coefficient",
        "Surface Outside Face Surrounding Surfaces Average Temperature",
        "Surface Outside Face Heat Emission to Air Rate",
        // Solar and internal-gains radiation absorbed/transmitted at this surface
        "Surface Inside Face Solar Radiation Heat Gain Rate",
        "Surface Inside Face Solar Radiation Heat Gain Rate per Area",
        "Surface Inside Face Solar Radiation Heat Gain Energy",
        "Surface Inside Face Beam Solar Radiation Heat Gain Rate",
        "Surface Inside Face Absorbed Shortwave Radiation Rate",
        "Surface Inside Face Lights Radiation Heat Gain Rate",
        "Surface Inside Face Lights Radiation Heat Gain Rate per Area",
        "Surface Inside Face Lights Radiation Heat Gain Energy",
        "Surface Inside Face Internal Gains Radiation Heat Gain Rate",
        "Surface Inside Face Internal Gains Radiation Heat Gain Rate per Area",
        "Surface Inside Face Internal Gains Radiation Heat Gain Energy",
        "Surface Inside Face System Radiation Heat Gain Rate",
        "Surface Inside Face System Radiation Heat Gain Rate per Area",
        "Surface Inside Face System Radiation Heat Gain Energy",
        "Surface Inside Face Exterior Windows Incident Beam Solar Radiation Rate",
        "Surface Inside Face Exterior Windows Incident Beam Solar Radiation Rate per Area",
        "Surface Inside Face Exterior Windows Incident Beam Solar Radiation Energy",
        "Surface Inside Face Interior Windows Incident Beam Solar Radiation Rate",
        "Surface Inside Face Interior Windows Incident Beam Solar Radiation Rate per Area",
        "Surface Inside Face Interior Windows Incident Beam Solar Radiation Energy",
        "Surface Inside Face Initial Transmitted Diffuse Absorbed Solar Radiation Rate",
        "Surface Inside Face Initial Transmitted Diffuse Transmitted Out Window Solar Radiation Rate",
        "Surface Outside Face Solar Radiation Heat Gain Rate",
        "Surface Outside Face Solar Radiation Heat Gain Rate per Area",
        "Surface Outside Face Solar Radiation Heat Gain Energy",
        "Surface Outside Face Incident Solar Radiation Rate per Area",
        "Surface Outside Face Incident Beam Solar Radiation Rate per Area",
        "Surface Outside Face Incident Sky Diffuse Solar Radiation Rate per Area",
        "Surface Outside Face Incident Ground Diffuse Solar Radiation Rate per Area",
        "Surface Outside Face Incident Sky Diffuse Ground Reflected Solar Radiation Rate per Area",
        "Surface Outside Face Incident Sky Diffuse Surface Reflected Solar Radiation Rate per Area",
        "Surface Outside Face Incident Beam To Beam Surface Reflected Solar Radiation Rate per Area",
        "Surface Outside Face Incident Beam To Diffuse Surface Reflected Solar Radiation Rate per Area",
        "Surface Outside Face Incident Beam To Diffuse Ground Reflected Solar Radiation Rate per Area",
        "Surface Outside Face Beam Solar Incident Angle Cosine Value",
        "Surface Anisotropic Sky Multiplier",
        "Surface Outside Face Sunlit Area",
        "Surface Outside Face Sunlit Fraction",
        // Conduction and heat storage (applicable to opaque doors)
        "Surface Inside Face Conduction Heat Transfer Rate",
        "Surface Inside Face Conduction Heat Gain Rate",
        "Surface Inside Face Conduction Heat Loss Rate",
        "Surface Inside Face Conduction Heat Transfer Rate per Area",
        "Surface Inside Face Conduction Heat Transfer Energy",
        "Surface Outside Face Conduction Heat Transfer Rate",
        "Surface Outside Face Conduction Heat Gain Rate",
        "Surface Outside Face Conduction Heat Loss Rate",
        "Surface Outside Face Conduction Heat Transfer Rate per Area",
        "Surface Outside Face Conduction Heat Transfer Energy",
        "Surface Average Face Conduction Heat Transfer Rate",
        "Surface Average Face Conduction Heat Gain Rate",
        "Surface Average Face Conduction Heat Loss Rate",
        "Surface Average Face Conduction Heat Transfer Rate per Area",
        "Surface Average Face Conduction Heat Transfer Energy",
        "Surface Heat Storage Rate",
        "Surface Heat Storage Gain Rate",
        "Surface Heat Storage Loss Rate",
        "Surface Heat Storage Rate per Area",
        "Surface Heat Storage Energy",
        "Surface Thermal Absorptance",
        "Surface Solar Absorptance",
        // Exterior environment conditions
        "Surface Outside Face Outdoor Air Drybulb Temperature",
        "Surface Outside Face Outdoor Air Wetbulb Temperature",
        "Surface Outside Face Outdoor Air Wind Speed",
        "Surface Outside Face Outdoor Air Wind Direction",
        // Window-specific: heat transfer, transmitted/absorbed solar, glazing, frame, divider, blind, screen, shading device
        "Surface Window Heat Gain Rate",
        "Surface Window Heat Gain Energy",
        "Surface Window Heat Loss Rate",
        "Surface Window Heat Loss Energy",
        "Surface Window Net Heat Transfer Rate",
        "Surface Window Net Heat Transfer Energy",
        "Surface Window Transmitted Solar Radiation Rate",
        "Surface Window Transmitted Solar Radiation Energy",
        "Surface Window Transmitted Beam Solar Radiation Rate",
        "Surface Window Transmitted Beam Solar Radiation Energy",
        "Surface Window Transmitted Beam To Beam Solar Radiation Rate",
        "Surface Window Transmitted Beam To Beam Solar Radiation Energy",
        "Surface Window Transmitted Beam To Diffuse Solar Radiation Rate",
        "Surface Window Transmitted Beam To Diffuse Solar Radiation Energy",
        "Surface Window Transmitted Diffuse Solar Radiation Rate",
        "Surface Window Transmitted Diffuse Solar Radiation Energy",
        "Surface Window Total Glazing Layers Absorbed Solar Radiation Rate",
        "Surface Window Total Glazing Layers Absorbed Solar Radiation Energy",
        "Surface Window Total Glazing Layers Absorbed Shortwave Radiation Rate",
        "Surface Window Total Absorbed Shortwave Radiation Rate Layer 1",
        "Surface Window System Solar Transmittance",
        "Surface Window System Solar Absorptance",
        "Surface Window System Solar Reflectance",
        "Surface Window Glazing Beam to Beam Solar Transmittance",
        "Surface Window Glazing Beam to Diffuse Solar Transmittance",
        "Surface Window Glazing Diffuse to Diffuse Solar Transmittance",
        "Surface Window Front Face Temperature Layer 1",
        "Surface Window Back Face Temperature Layer 1",
        "Surface Window Gap Convective Heat Transfer Rate",
        "Surface Window Gap Convective Heat Transfer Energy",
        "Surface Window Model Solver Iteration Count",
        "Surface Window BSDF Beam Direction Number",
        "Surface Window BSDF Beam Theta Angle",
        "Surface Window BSDF Beam Phi Angle",
        "Surface Window Solar Horizontal Profile Angle",
        "Surface Window Solar Vertical Profile Angle",
        "Surface Window Outside Reveal Reflected Beam Solar Radiation Rate",
        "Surface Window Outside Reveal Reflected Beam Solar Radiation Energy",
        "Surface Window Inside Reveal Reflected Beam Solar Radiation Rate",
        "Surface Window Inside Reveal Reflected Beam Solar Radiation Energy",
        "Surface Window Inside Reveal Absorbed Beam Solar Radiation Rate",
        "Surface Window Inside Face Glazing Condensation Status",
        "Surface Window Inside Face Frame Condensation Status",
        "Surface Window Inside Face Divider Condensation Status",
        "Surface Shading Device Is On Time Fraction",
        "Surface Window Shading Device Absorbed Solar Radiation Rate",
        "Surface Window Shading Device Absorbed Solar Radiation Energy",
        "Surface Storm Window On Off Status",
        "Surface Window Blind Slat Angle",
        "Surface Window Blind Beam to Beam Solar Transmittance",
        "Surface Window Blind Beam to Diffuse Solar Transmittance",
        "Surface Window Blind Diffuse to Diffuse Solar Transmittance",
        "Surface Window Blind and Glazing System Beam Solar Transmittance",
        "Surface Window Blind and Glazing System Diffuse Solar Transmittance",
        "Surface Window Screen Beam to Beam Solar Transmittance",
        "Surface Window Screen Beam to Diffuse Solar Transmittance",
        "Surface Window Screen Diffuse to Diffuse Solar Transmittance",
        "Surface Window Screen and Glazing System Beam Solar Transmittance",
        "Surface Window Screen and Glazing System Diffuse Solar Transmittance",
        "Surface Window Frame Heat Gain Rate",
        "Surface Window Frame Heat Loss Rate",
        "Surface Window Frame Inside Temperature",
        "Surface Window Frame Outside Temperature",
        "Surface Window Divider Heat Gain Rate",
        "Surface Window Divider Heat Loss Rate",
        "Surface Window Divider Inside Temperature",
        "Surface Window Divider Outside Temperature",
        // Daylighting
        "Daylighting Window Reference Point 1 View Luminance",
        "Daylighting Window Reference Point 1 Illuminance",
        "Daylighting Window Reference Point 2 View Luminance",
        "Daylighting Window Reference Point 2 Illuminance",

        // Advanced Variables available only if Output:Diagnostics 'DisplayAdvancedReportVariables' is on
        "Surface Construction Index",
        "Surface Window Inside Face Frame and Divider Zone Heat Gain Rate",
        "Surface Window Inside Face Glazing Zone Convection Heat Gain Rate",
        "Surface Window Inside Face Glazing Net Infrared Heat Transfer Rate",
        "Surface Window Inside Face Shade Zone Convection Heat Gain Rate",
        "Surface Window Inside Face Shade Net Infrared Heat Transfer Rate",
        "Surface Window Inside Face Gap between Shade and Glazing Zone Convection Heat Gain Rate",
        "Surface Window Inside Face Other Convection Heat Gain Rate",
        "Surface Window Shortwave from Zone Back Out Window Heat Transfer Rate",
      };
      return result;
    }

    std::string SubSurface_Impl::subSurfaceType() const {
      auto value = getString(openstudio::FenestrationSurface_DetailedFields::SurfaceType, true);
      OS_ASSERT(value);
      return value.get();
    }

    bool SubSurface_Impl::isSubSurfaceTypeDefaulted() const {
      return isEmpty(openstudio::FenestrationSurface_DetailedFields::SurfaceType);
    }

    bool SubSurface_Impl::setSubSurfaceType(const std::string& subSurfaceType) {
      // Window is the legacy EnergyPlus key, only accepted on load where it is canonicalized
      if (istringEqual("Window", subSurfaceType)) {
        return false;
      }
      return setString(openstudio::FenestrationSurface_DetailedFields::SurfaceType, subSurfaceType, true);
    }

    void SubSurface_Impl::resetSubSurfaceType() {
      OS_ASSERT(setString(openstudio::FenestrationSurface_DetailedFields::SurfaceType, ""));
    }

    boost::optional<double> SubSurface_Impl::viewFactortoGround() const {
      return getDouble(openstudio::FenestrationSurface_DetailedFields::ViewFactortoGround, true);
    }

    bool SubSurface_Impl::isViewFactortoGroundDefaulted() const {
      return isEmpty(openstudio::FenestrationSurface_DetailedFields::ViewFactortoGround);
    }

    bool SubSurface_Impl::isViewFactortoGroundAutocalculated() const {
      if (auto value = getString(openstudio::FenestrationSurface_DetailedFields::ViewFactortoGround, true)) {
        return openstudio::istringEqual(value.get(), "Autocalculate");
      }
      return false;
    }

    boost::optional<ConstructionBase> SubSurface_Impl::construction() const {
      auto adjacentSubSurface_ = adjacentSubSurface();
      if (!adjacentSubSurface_) {
        return PlanarSurface_Impl::construction();
      }
      return resolveAdjacentConstruction(getObject<PlanarSurface>(), constructionWithSearchDistance(), *adjacentSubSurface_,
                                         adjacentSubSurface_->constructionWithSearchDistance());
    }

    boost::optional<ConstructionWithSearchDistance> SubSurface_Impl::constructionWithSearchDistance() const {
      if (auto construction_ = getObject<openstudio::epmodel::SubSurface>().getModelObjectTarget<ConstructionBase>(
            openstudio::FenestrationSurface_DetailedFields::ConstructionName)) {
        return ConstructionWithSearchDistance{SearchDistanceType::Explicit, *construction_};
      }
      return defaultConstructionWithSearchDistance();
    }

    bool SubSurface_Impl::isConstructionDefaulted() const {
      return isEmpty(openstudio::FenestrationSurface_DetailedFields::ConstructionName);
    }

    bool SubSurface_Impl::setConstruction(const ConstructionBase& construction) {
      return setPointer(openstudio::FenestrationSurface_DetailedFields::ConstructionName, construction.handle());
    }

    void SubSurface_Impl::resetConstruction() {
      setString(openstudio::FenestrationSurface_DetailedFields::ConstructionName, "");
    }

    bool SubSurface_Impl::setViewFactortoGround(double viewFactortoGround) {
      return setDouble(openstudio::FenestrationSurface_DetailedFields::ViewFactortoGround, viewFactortoGround);
    }

    void SubSurface_Impl::resetViewFactortoGround() {
      OS_ASSERT(setString(openstudio::FenestrationSurface_DetailedFields::ViewFactortoGround, ""));
    }

    void SubSurface_Impl::autocalculateViewFactortoGround() {
      OS_ASSERT(setString(openstudio::FenestrationSurface_DetailedFields::ViewFactortoGround, "Autocalculate"));
    }

    double SubSurface_Impl::multiplier() const {
      auto value = getDouble(openstudio::FenestrationSurface_DetailedFields::Multiplier, true);
      OS_ASSERT(value);
      return *value;
    }

    bool SubSurface_Impl::isMultiplierDefaulted() const {
      return isEmpty(openstudio::FenestrationSurface_DetailedFields::Multiplier);
    }

    bool SubSurface_Impl::setMultiplier(double multiplier) {
      return setDouble(openstudio::FenestrationSurface_DetailedFields::Multiplier, multiplier);
    }

    void SubSurface_Impl::resetMultiplier() {
      OS_ASSERT(setString(openstudio::FenestrationSurface_DetailedFields::Multiplier, ""));
    }

    unsigned int SubSurface_Impl::numberofVertices() const {
      if (auto value = getInt(openstudio::FenestrationSurface_DetailedFields::NumberofVertices, true)) {
        return static_cast<unsigned int>(*value);
      }
      return static_cast<unsigned int>(vertices().size());
    }

    bool SubSurface_Impl::isNumberofVerticesDefaulted() const {
      return isEmpty(openstudio::FenestrationSurface_DetailedFields::NumberofVertices);
    }

    bool SubSurface_Impl::isNumberofVerticesAutocalculated() const {
      if (auto value = getString(openstudio::FenestrationSurface_DetailedFields::NumberofVertices, true)) {
        return openstudio::istringEqual(value.get(), "Autocalculate");
      }
      return false;
    }

    bool SubSurface_Impl::setNumberofVertices(unsigned int numberofVertices) {
      return setInt(openstudio::FenestrationSurface_DetailedFields::NumberofVertices, numberofVertices);
    }

    void SubSurface_Impl::resetNumberofVertices() {
      OS_ASSERT(setString(openstudio::FenestrationSurface_DetailedFields::NumberofVertices, ""));
    }

    void SubSurface_Impl::autocalculateNumberofVertices() {
      OS_ASSERT(setString(openstudio::FenestrationSurface_DetailedFields::NumberofVertices, "Autocalculate"));
    }

    bool SubSurface_Impl::setVertices(const std::vector<Point3d>& vertices) {
      bool result = PlanarSurface_Impl::setVertices(vertices);

      if (isEmpty(openstudio::FenestrationSurface_DetailedFields::SurfaceType)) {
        if (result) {
          this->assignDefaultSubSurfaceType();
        } else {
          LOG(Error, "Cannot compute default SubSurface properties.");
        }
      }

      return result;
    }

    boost::optional<PlanarSurfaceGroup> SubSurface_Impl::planarSurfaceGroup() const {
      return boost::optional<PlanarSurfaceGroup>(this->space());
    }

    boost::optional<Space> SubSurface_Impl::space() const {
      if (boost::optional<Surface> surface = this->surface()) {
        return surface->space();
      }
      return boost::none;
    }

    bool SubSurface_Impl::subtractFromGrossArea() const {
      return true;
    }

    boost::optional<Surface> SubSurface_Impl::surface() const {
      return getObject<SubSurface>().getModelObjectTarget<Surface>(openstudio::FenestrationSurface_DetailedFields::BuildingSurfaceName);
    }

    bool SubSurface_Impl::setSurface(const Surface& surface) {
      bool emptySurface = isEmpty(openstudio::FenestrationSurface_DetailedFields::BuildingSurfaceName);
      // The type auto-assigned from the tilt alone (no parent surface yet) must be re-derived, e.g. Door vs FixedWindow
      bool typeIsAutoAssigned = isSubSurfaceTypeDefaulted() || (emptySurface && istringEqual(subSurfaceType(), defaultSubSurfaceType()));
      bool result = setPointer(openstudio::FenestrationSurface_DetailedFields::BuildingSurfaceName, surface.handle());
      if (result && emptySurface && typeIsAutoAssigned) {
        assignDefaultSubSurfaceType();
      }
      return result;
    }

    std::string SubSurface_Impl::defaultSubSurfaceType() const {
      std::string result;

      boost::optional<Surface> surface = this->surface();
      if (!surface) {
        double degTilt = radToDeg(this->tilt());
        if (degTilt < 60) {
          result = "Skylight";
        } else if (degTilt < 179) {
          result = "FixedWindow";
        } else {
          result = "Skylight";
        }
      } else {
        std::string surfaceType = surface->surfaceType();
        if (Surface::isCeilingLike(surfaceType) || istringEqual("Floor", surfaceType)) {
          result = "Skylight";
        } else {
          double surfaceMinZ = std::numeric_limits<double>::max();
          for (const Point3d& point : surface->vertices()) {
            surfaceMinZ = std::min(surfaceMinZ, point.z());
          }

          double thisMinZ = std::numeric_limits<double>::max();
          for (const Point3d& point : this->vertices()) {
            thisMinZ = std::min(thisMinZ, point.z());
          }

          if (thisMinZ <= surfaceMinZ) {
            bool isGlassDoor = false;

            // DLM: this surface could have been initialized to FixedWindow and get its construction
            // from the default construction set, this was the source of #1924
            boost::optional<ConstructionBase> construction = this->construction();
            if (!this->isConstructionDefaulted() && construction && construction->isFenestration()) {
              isGlassDoor = true;
            }

            boost::optional<std::string> value = getString(openstudio::FenestrationSurface_DetailedFields::SurfaceType);
            if (value && istringEqual("GlassDoor", *value)) {
              isGlassDoor = true;
            }

            if (isGlassDoor) {
              result = "GlassDoor";
            } else {
              result = "Door";
            }
          } else {
            result = "FixedWindow";
          }
        }
      }

      return result;
    }

    void SubSurface_Impl::assignDefaultSubSurfaceType() {
      std::string defaultSubSurfaceType = this->defaultSubSurfaceType();
      bool test = setSubSurfaceType(defaultSubSurfaceType);
      OS_ASSERT(test);
    }

    bool SubSurface_Impl::allowWindowPropertyFrameAndDivider() const {
      std::string type = subSurfaceType();
      return istringEqual("FixedWindow", type) || istringEqual("OperableWindow", type) || istringEqual("Skylight", type)
             || istringEqual("GlassDoor", type);
    }

    boost::optional<WindowPropertyFrameAndDivider> SubSurface_Impl::windowPropertyFrameAndDivider() const {
      return getObject<SubSurface>().getModelObjectTarget<WindowPropertyFrameAndDivider>(
        openstudio::FenestrationSurface_DetailedFields::FrameandDividerName);
    }

    bool SubSurface_Impl::setWindowPropertyFrameAndDivider(const WindowPropertyFrameAndDivider& windowPropertyFrameAndDivider) {
      if (!allowWindowPropertyFrameAndDivider()) {
        return false;
      }
      return setPointer(openstudio::FenestrationSurface_DetailedFields::FrameandDividerName, windowPropertyFrameAndDivider.handle());
    }

    void SubSurface_Impl::resetWindowPropertyFrameAndDivider() {
      OS_ASSERT(setString(openstudio::FenestrationSurface_DetailedFields::FrameandDividerName, ""));
    }

    boost::optional<SubSurface> SubSurface_Impl::adjacentSubSurface() const {
      return getObject<SubSurface>().getModelObjectTarget<SubSurface>(openstudio::FenestrationSurface_DetailedFields::OutsideBoundaryConditionObject);
    }

    bool SubSurface_Impl::setAdjacentSubSurface(SubSurface& subSurface) {
      bool isSameSubSurface = (subSurface.handle() == getObject<SubSurface>().handle());

      if (multiplier() != subSurface.multiplier()) {
        return false;
      }

      boost::optional<Surface> thisSurface = surface();
      boost::optional<Surface> otherSurface = subSurface.surface();
      if (!thisSurface || !otherSurface) {
        return false;
      }

      boost::optional<Surface> adjacentSurface = thisSurface->adjacentSurface();
      if (!adjacentSurface || adjacentSurface->handle() != otherSurface->handle()) {
        return false;
      }

      std::string thisType = subSurfaceType();
      std::string otherType = subSurface.subSurfaceType();
      if (thisType != otherType) {
        if (thisType != defaultSubSurfaceType()) {
          subSurface.setSubSurfaceType(thisType);
        } else {
          setSubSurfaceType(otherType);
        }
      }

      resetAdjacentSubSurface();
      if (!isSameSubSurface) {
        subSurface.resetAdjacentSubSurface();
      }

      bool result = setPointer(openstudio::FenestrationSurface_DetailedFields::OutsideBoundaryConditionObject, subSurface.handle());
      OS_ASSERT(result);
      if (!isSameSubSurface) {
        result = subSurface.getImpl<SubSurface_Impl>()->setPointer(openstudio::FenestrationSurface_DetailedFields::OutsideBoundaryConditionObject,
                                                                   getObject<SubSurface>().handle());
        OS_ASSERT(result);
      }
      return true;
    }

    void SubSurface_Impl::resetAdjacentSubSurface() {
      OS_ASSERT(setString(openstudio::FenestrationSurface_DetailedFields::OutsideBoundaryConditionObject, ""));
      for (WorkspaceObject& wo : getSources(IddObjectType::FenestrationSurface_Detailed)) {
        OS_ASSERT(wo.setString(openstudio::FenestrationSurface_DetailedFields::OutsideBoundaryConditionObject, ""));
      }
    }

    std::string SubSurface_Impl::outsideBoundaryCondition() const {
      if (auto oSurface = surface()) {
        return oSurface->outsideBoundaryCondition();
      }
      return {};
    }

    std::vector<Point3d> SubSurface_Impl::roughOpeningVertices() const {
      if (auto frameAndDivider = windowPropertyFrameAndDivider()) {
        double fw = frameAndDivider->frameWidth();
        Transformation faceTransform = Transformation::alignFace(vertices());
        std::vector<Point3d> faceVertices = faceTransform.inverse() * vertices();
        auto offset = openstudio::buffer(faceVertices, fw, 0.01);
        if (!offset) {
          faceVertices = openstudio::reverse(faceVertices);
          offset = openstudio::buffer(faceVertices, fw, 0.01);
          if (!offset) {
            return vertices();
          }
        }
        return faceTransform * offset.get();
      }
      return vertices();
    }

    double SubSurface_Impl::roughOpeningArea() const {
      if (auto area = openstudio::getArea(roughOpeningVertices())) {
        return *area;
      }
      return grossArea();
    }

    double SubSurface_Impl::frameArea() const {
      return roughOpeningArea() - grossArea();
    }

    double SubSurface_Impl::dividerArea() const {
      double divArea = 0;
      if (auto frameAndDivider = windowPropertyFrameAndDivider()) {
        double dividerWidth = frameAndDivider->dividerWidth();
        if (dividerWidth == 0) {
          return divArea;
        }
        Transformation faceTransform = Transformation::alignFace(vertices());
        std::vector<Point3d> faceVertices = faceTransform.inverse() * vertices();
        BoundingBox bb;
        bb.addPoints(faceVertices);
        double numHorizDividers = frameAndDivider->numberOfHorizontalDividers();
        if (numHorizDividers != 0 && bb.maxX().has_value() && bb.minX().has_value()) {
          divArea += numHorizDividers * dividerWidth * (*bb.maxX() - *bb.minX());
        }
        double numVertDividers = frameAndDivider->numberOfVerticalDividers();
        if (numVertDividers != 0 && bb.maxY().has_value() && bb.minY().has_value()) {
          divArea += numVertDividers * dividerWidth * (*bb.maxY() - *bb.minY());
        }
      }
      return divArea;
    }

    bool SubSurface_Impl::isSkylight() const {
      return openstudio::istringEqual(subSurfaceType(), "Skylight");
    }

    void SubSurface_Impl::doCanonicalize(LoadContext& context) {
      // Window is the legacy EnergyPlus key. Resolve it by tilt, like defaultSubSurfaceType does for a sub-surface without a base surface
      auto type_ = getString(openstudio::FenestrationSurface_DetailedFields::SurfaceType);
      if (type_ && istringEqual("Window", *type_)) {
        const double degTilt = radToDeg(tilt());
        const std::string newType = (degTilt < 60.0 || degTilt > 179.0) ? "Skylight" : "FixedWindow";
        OS_ASSERT(setString(openstudio::FenestrationSurface_DetailedFields::SurfaceType, newType));
        detail::addLoadInfo(context, "Changed legacy Surface Type 'Window' to '" + newType + "' for SubSurface '" + nameString() + "'.");
      }
    }

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio
