/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "PlanarSurface/PlanarSurface.hpp"
#include "PlanarSurface/PlanarSurface_Impl.hpp"
#include "ConstructionBase/ConstructionBase.hpp"
#include "ConstructionBase/ConstructionBase_Impl.hpp"

#include "LayeredConstruction/LayeredConstruction.hpp"
#include "LayeredConstruction/LayeredConstruction_Impl.hpp"
#include "Model.hpp"
#include "ModelObject.hpp"
#include "PlanarSurface/SubSurface.hpp"
#include "PlanarSurface/SubSurface_Impl.hpp"
#include "PlanarSurfaceGroup/PlanarSurfaceGroup.hpp"
#include "PlanarSurfaceGroup/Space.hpp"
#include "PlanarSurfaceGroup/Space_Impl.hpp"
#include "ParentObject/Building.hpp"
#include "ParentObject/Building_Impl.hpp"
#include "ResourceObject/ConstructionAssignmentSet.hpp"
#include "ResourceObject/ConstructionAssignmentSet_Impl.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/core/Logger.hpp>
#include <utilities/core/String.hpp>
#include <utilities/geometry/Geometry.hpp>
#include <utilities/geometry/Plane.hpp>
#include <utilities/geometry/Point3d.hpp>
#include <utilities/geometry/Polyhedron.hpp>
#include <utilities/geometry/Transformation.hpp>
#include <utilities/geometry/Vector3d.hpp>
#include <utilities/idf/IdfExtensibleGroup.hpp>

#include <boost/math/constants/constants.hpp>

#include <algorithm>
#include <utility>

namespace openstudio {
namespace epmodel {

  ConstructionWithSearchDistance::ConstructionWithSearchDistance(SearchDistanceType searchDistance, ConstructionBase construction)
    : searchDistance(std::move(searchDistance)), construction(std::move(construction)) {}

  PlanarSurface::PlanarSurface(IddObjectType type, const Model& model, bool fastName, bool isTransient)
    : ParentObject(type, model, fastName, isTransient) {}

  PlanarSurface::PlanarSurface(std::shared_ptr<detail::PlanarSurface_Impl> impl) : ParentObject(std::move(impl)) {}

  boost::optional<Space> PlanarSurface::space() const {
    return getImpl<detail::PlanarSurface_Impl>()->space();
  }

  std::vector<Point3d> PlanarSurface::vertices() const {
    return getImpl<detail::PlanarSurface_Impl>()->vertices();
  }

  bool PlanarSurface::setVertices(const std::vector<Point3d>& vertices) {
    return getImpl<detail::PlanarSurface_Impl>()->setVertices(vertices);
  }

  boost::optional<ConstructionBase> PlanarSurface::construction() const {
    return getImpl<detail::PlanarSurface_Impl>()->construction();
  }

  boost::optional<ConstructionWithSearchDistance> PlanarSurface::constructionWithSearchDistance() const {
    return getImpl<detail::PlanarSurface_Impl>()->constructionWithSearchDistance();
  }

  bool PlanarSurface::isConstructionDefaulted() const {
    return getImpl<detail::PlanarSurface_Impl>()->isConstructionDefaulted();
  }

  bool PlanarSurface::setConstruction(const ConstructionBase& construction) {
    return getImpl<detail::PlanarSurface_Impl>()->setConstruction(construction);
  }

  void PlanarSurface::resetConstruction() {
    getImpl<detail::PlanarSurface_Impl>()->resetConstruction();
  }

  double PlanarSurface::grossArea() const {
    return getImpl<detail::PlanarSurface_Impl>()->grossArea();
  }

  bool PlanarSurface::subtractFromGrossArea() const {
    return getImpl<detail::PlanarSurface_Impl>()->subtractFromGrossArea();
  }

  double PlanarSurface::netArea() const {
    return getImpl<detail::PlanarSurface_Impl>()->netArea();
  }

  Vector3d PlanarSurface::outwardNormal() const {
    return getImpl<detail::PlanarSurface_Impl>()->outwardNormal();
  }

  double PlanarSurface::tilt() const {
    return getImpl<detail::PlanarSurface_Impl>()->tilt();
  }

  double PlanarSurface::azimuth() const {
    return getImpl<detail::PlanarSurface_Impl>()->azimuth();
  }

  Plane PlanarSurface::plane() const {
    return getImpl<detail::PlanarSurface_Impl>()->plane();
  }

  Point3d PlanarSurface::centroid() const {
    return getImpl<detail::PlanarSurface_Impl>()->centroid();
  }

  bool PlanarSurface::isConvex() const {
    return getImpl<detail::PlanarSurface_Impl>()->isConvex();
  }

  std::vector<std::vector<Point3d>> PlanarSurface::triangulation() const {
    return getImpl<detail::PlanarSurface_Impl>()->triangulation();
  }

  bool PlanarSurface::equalVertices(const PlanarSurface& other) const {
    return getImpl<detail::PlanarSurface_Impl>()->equalVertices(other);
  }

  bool PlanarSurface::reverseEqualVertices(const PlanarSurface& other) const {
    return getImpl<detail::PlanarSurface_Impl>()->reverseEqualVertices(other);
  }

  boost::optional<PlanarSurfaceGroup> PlanarSurface::planarSurfaceGroup() const {
    return getImpl<detail::PlanarSurface_Impl>()->planarSurfaceGroup();
  }

  std::vector<PlanarSurface> PlanarSurface::findPlanarSurfaces(const std::vector<PlanarSurface>& planarSurfaces,
                                                               boost::optional<double> minDegreesFromNorth,
                                                               boost::optional<double> maxDegreesFromNorth, boost::optional<double> minDegreesTilt,
                                                               boost::optional<double> maxDegreesTilt, double tol) {
    std::vector<PlanarSurface> result;

    // check inputs
    bool error = false;

    if (minDegreesFromNorth && ((*minDegreesFromNorth < 0) || (*minDegreesFromNorth > 360))) {
      error = true;
      LOG(Error, "minDegreesFromNorth out of range [0-360], " << *minDegreesFromNorth);
    }

    if (maxDegreesFromNorth && ((*maxDegreesFromNorth < 0) || (*maxDegreesFromNorth > 360))) {
      error = true;
      LOG(Error, "maxDegreesFromNorth out of range [0-360], " << *maxDegreesFromNorth);
    }

    if (minDegreesTilt && ((*minDegreesTilt < 0) || (*minDegreesTilt > 180))) {
      error = true;
      LOG(Error, "minDegreesTilt out of range [0-180], " << *minDegreesTilt);
    }

    if (maxDegreesTilt && ((*maxDegreesTilt < 0) || (*maxDegreesTilt > 180))) {
      error = true;
      LOG(Error, "maxDegreesTilt out of range [0-180], " << *maxDegreesTilt);
    }

    if (minDegreesTilt && maxDegreesTilt && (*minDegreesTilt > *maxDegreesTilt)) {
      error = true;
      LOG(Error, "minDegreesTilt (" << *minDegreesTilt << ") > maxDegreesTilt (" << *maxDegreesTilt << ")");
    }

    if (error) {
      return result;
    }

    std::map<PlanarSurfaceGroup, Transformation> siteTransformationMap;
    Vector3d up(0.0, 0.0, 1.0);
    Vector3d north(0.0, 1.0, 0.0);

    // inputs ok, loop over surfaces
    for (const auto& planarSurface : planarSurfaces) {

      // find the transformation to site coordinates
      Transformation siteTransformation;

      boost::optional<PlanarSurfaceGroup> group_ = planarSurface.planarSurfaceGroup();
      if (group_) {
        auto it = siteTransformationMap.find(*group_);

        if (it != siteTransformationMap.end()) {
          siteTransformation = it->second;
        } else {
          siteTransformation = group_->buildingTransformation();
          siteTransformationMap.insert(std::make_pair(*group_, siteTransformation));
        }
      }

      // vertices and outward normal in site coordinates
      Point3dVector siteVertices = siteTransformation * planarSurface.vertices();
      OptionalVector3d siteOutwardNormal = getOutwardNormal(siteVertices);

      if (!siteOutwardNormal) {
        LOG(Error, "Could not compute outward normal for planarSurface " << planarSurface);
        continue;
      }

      double degreesTilt = radToDeg(getAngle(*siteOutwardNormal, up));

      if (minDegreesTilt && (*minDegreesTilt - tol > degreesTilt)) {
        continue;
      }

      if (maxDegreesTilt && (*maxDegreesTilt + tol < degreesTilt)) {
        continue;
      }

      double degreesFromNorth = 0.0;
      if (siteOutwardNormal->x() < 0.0) {
        degreesFromNorth = 360 - radToDeg(getAngle(*siteOutwardNormal, north));
      } else {
        degreesFromNorth = radToDeg(getAngle(*siteOutwardNormal, north));
      }

      if (minDegreesFromNorth && maxDegreesFromNorth) {
        if (*maxDegreesFromNorth >= *minDegreesFromNorth) {
          if ((*minDegreesFromNorth - tol > degreesFromNorth) || (*maxDegreesFromNorth + tol < degreesFromNorth)) {
            continue;
          }
        } else {
          if ((*minDegreesFromNorth - tol > degreesFromNorth) && (*maxDegreesFromNorth + tol < degreesFromNorth)) {
            continue;
          }
        }
      } else if (minDegreesFromNorth && (*minDegreesFromNorth - tol > degreesFromNorth)) {
        continue;
      } else if (maxDegreesFromNorth && (*maxDegreesFromNorth + tol < degreesFromNorth)) {
        continue;
      }

      result.push_back(planarSurface);
    }

    return result;
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    std::vector<Point3d> PlanarSurface_Impl::vertices() const {
      if (!m_cachedVertices) {
        std::vector<Point3d> result;
        for (const auto& group : extensibleGroups()) {
          const auto x = group.getDouble(0);
          const auto y = group.getDouble(1);
          const auto z = group.getDouble(2);
          if (x && y && z) {
            result.emplace_back(*x, *y, *z);
          } else {
            LOG(Error, "Could not read vertex " << group.groupIndex() << " in " << briefDescription() << ".");
          }
        }
        m_cachedVertices = result;
      }
      return m_cachedVertices.get();
    }

    bool PlanarSurface_Impl::setVertices(const std::vector<Point3d>& vertices) {
      const unsigned n = vertices.size();
      if (n < 3) {
        LOG(Error, "Cannot set vertices because size of vertices is " << n << ", which is less than 3.");
        return false;
      }

      try {
        Plane{vertices};
      } catch (const std::exception&) {
        LOG(Error, "Could not compute plane for vertices for '" << nameString() << "'.");
        return false;
      }

      clearExtensibleGroups(false);

      for (const auto& vertex : vertices) {
        std::vector<std::string> values{toString(vertex.x()), toString(vertex.y()), toString(vertex.z())};
        auto group = pushExtensibleGroup(values, false);
        OS_ASSERT(!group.empty());
      }

      clearCachedVariables();
      return true;
    }

    boost::optional<ConstructionBase> PlanarSurface_Impl::construction() const {
      if (auto cwsd_ = constructionWithSearchDistance()) {
        return cwsd_->construction;
      }
      return boost::none;
    }

    boost::optional<ConstructionWithSearchDistance> PlanarSurface_Impl::defaultConstructionWithSearchDistance() const {
      const auto planarSurface = getObject<PlanarSurface>();
      if (auto space_ = space()) {
        return space_->getDefaultConstructionWithSearchDistance(planarSurface);
      }
      if (auto building_ = model().getOptionalUniqueModelObject<Building>()) {
        if (auto cas_ = building_->constructionAssignmentSet()) {
          if (auto construction_ = cas_->getDefaultConstruction(planarSurface)) {
            return ConstructionWithSearchDistance{SearchDistanceType::Building, *construction_};
          }
        }
      }
      return boost::none;
    }

    boost::optional<ConstructionBase> PlanarSurface_Impl::resolveAdjacentConstruction(
      const PlanarSurface& planarSurface, const boost::optional<ConstructionWithSearchDistance>& thisCWSD, const PlanarSurface& adjacentPlanarSurface,
      const boost::optional<ConstructionWithSearchDistance>& adjacentCWSD) {
      if (!thisCWSD) {
        if (!adjacentCWSD) {
          return boost::none;
        }
        // EnergyPlus uses the reverse of the adjacent construction
        return adjacentCWSD->construction;
      }
      if (!adjacentCWSD) {
        return thisCWSD->construction;
      }

      const ConstructionBase& thisConstruction = thisCWSD->construction;
      const ConstructionBase& adjacentConstruction = adjacentCWSD->construction;
      if (thisConstruction.handle() == adjacentConstruction.handle()) {
        return thisConstruction;
      }

      // Different constructions that are already mirror-images of each other: each side keeps its own, regardless of search distance
      auto thisLayered_ = thisConstruction.optionalCast<LayeredConstruction>();
      auto adjacentLayered_ = adjacentConstruction.optionalCast<LayeredConstruction>();
      if (thisLayered_ && adjacentLayered_ && thisLayered_->reverseEqualLayers(*adjacentLayered_)) {
        return thisConstruction;
      }

      if (thisCWSD->searchDistance < adjacentCWSD->searchDistance) {
        return thisConstruction;
      }
      if (thisCWSD->searchDistance > adjacentCWSD->searchDistance) {
        // EnergyPlus uses the reverse of the adjacent construction
        return adjacentConstruction;
      }

      LOG(Warn, planarSurface.briefDescription() << " and its adjacent " << adjacentPlanarSurface.briefDescription()
                                                 << " have different constructions with the same search distance, using '"
                                                 << thisConstruction.nameString() << "'.");
      return thisConstruction;
    }

    double PlanarSurface_Impl::grossArea() const {
      const auto area = getArea(vertices());
      return area ? *area : 0.0;
    }

    double PlanarSurface_Impl::netArea() const {
      double result = grossArea();
      for (const ModelObject& child : children()) {
        const auto subSurface = child.optionalCast<SubSurface>();
        if (subSurface && subSurface->subtractFromGrossArea()) {
          result -= subSurface->multiplier() * subSurface->roughOpeningArea();
        }
      }
      return result;
    }

    Vector3d PlanarSurface_Impl::outwardNormal() const {
      if (!m_cachedOutwardNormal) {
        const auto verts = vertices();
        m_cachedOutwardNormal = getOutwardNormal(verts);
        if (!m_cachedOutwardNormal) {
          LOG_AND_THROW("Cannot compute outward normal for vertices " << verts << ", surface name = '" << nameString() << "'");
        }
      }
      return m_cachedOutwardNormal.get();
    }

    double PlanarSurface_Impl::tilt() const {
      const Vector3d n = outwardNormal();
      const Vector3d up(0.0, 0.0, 1.0);
      return getAngle(n, up);
    }

    double PlanarSurface_Impl::azimuth() const {
      const Vector3d n = outwardNormal();
      const Vector3d north(0.0, 1.0, 0.0);
      const double rawAngle = getAngle(n, north);
      if (n.x() < 0.0) {
        return -rawAngle + 2.0 * boost::math::constants::pi<double>();
      }
      return rawAngle;
    }

    bool PlanarSurface_Impl::equalVertices(const PlanarSurface& other) const {
      return circularEqual(vertices(), other.vertices());
    }

    bool PlanarSurface_Impl::reverseEqualVertices(const PlanarSurface& other) const {
      auto verts2 = other.vertices();
      std::reverse(verts2.begin(), verts2.end());
      return circularEqual(vertices(), verts2);
    }

    Plane PlanarSurface_Impl::plane() const {
      if (!m_cachedPlane) {
        m_cachedPlane = Plane(vertices());
      }
      return m_cachedPlane.get();
    }

    Point3d PlanarSurface_Impl::centroid() const {
      const auto result = getCentroid(vertices());
      OS_ASSERT(result);
      return *result;
    }

    Surface3d PlanarSurface_Impl::surface3d() const {
      return {vertices(), nameString(), 0};
    }

    bool PlanarSurface_Impl::isConvex() const {
      return surface3d().isConvex();
    }

    std::vector<std::vector<Point3d>> PlanarSurface_Impl::triangulation() const {
      if (m_cachedTriangulation.empty()) {
        const Transformation faceTransformation = Transformation::alignFace(vertices());
        const Transformation faceTransformationInverse = faceTransformation.inverse();

        auto faceVertices = faceTransformationInverse * vertices();
        std::reverse(faceVertices.begin(), faceVertices.end());

        std::vector<std::vector<Point3d>> faceHoles;
        for (const ModelObject& child : children()) {
          const auto surface = child.optionalCast<PlanarSurface>();
          if (surface && surface->subtractFromGrossArea()) {
            auto holeVertices = faceTransformationInverse * surface->vertices();
            std::reverse(holeVertices.begin(), holeVertices.end());
            faceHoles.push_back(std::move(holeVertices));
          }
        }

        const auto faceTriangulation = computeTriangulation(faceVertices, faceHoles);
        for (auto faceTriangle : faceTriangulation) {
          std::reverse(faceTriangle.begin(), faceTriangle.end());
          m_cachedTriangulation.push_back(faceTransformation * faceTriangle);
        }
      }
      return m_cachedTriangulation;
    }

    void PlanarSurface_Impl::clearCachedVariables() {
      m_cachedVertices.reset();
      m_cachedPlane.reset();
      m_cachedOutwardNormal.reset();
      m_cachedTriangulation.clear();
    }

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio
