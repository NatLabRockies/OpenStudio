/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_SPACE_HPP
#define EPMODEL_SPACE_HPP

#include "EPModelAPI.hpp"
#include "PlanarSurfaceGroup/PlanarSurfaceGroup.hpp"

#include "../utilities/geometry/Point3d.hpp"
#include "../utilities/idd/IddEnums.hpp"

#include <memory>

namespace openstudio {

class Polyhedron;
class Transformation;

namespace epmodel {

  class BuildingStory;
  class ConstructionAssignmentSet;
  class ConstructionBase;
  struct ConstructionWithSearchDistance;
  class Model;
  class DesignSpecificationOutdoorAir;
  class PlanarSurface;
  class SpaceType;
  class Surface;
  class ThermalZone;

  namespace detail {
    class Space_Impl;
  }

  /** \brief Represents the EnergyPlus Space object.
   *
   * \par EnergyPlus object
   * \epobject{group-thermal-zone-description-geometry.html#space,Space}
   *
   * \par OpenStudio Model API
   * The corresponding OpenStudio Model class is <code>openstudio::model::Space</code>. <b>Changed:</b> design-specification outdoor air is routed through <code>Sizing:Zone</code> and <code>DesignSpecification:OutdoorAir:SpaceList</code>, rather than an OS:Space field. EPModel stores ceiling height, volume, and floor area directly on <code>Space</code>. A SpaceType is an EnergyPlus SpaceList: the EnergyPlus Space Type reporting tag names which of the SpaceLists listing a space is its SpaceType, and <code>setSpaceType()</code> manages that tag and that membership only. <b>Renamed:</b> <code>defaultConstructionSet()</code>, <code>setDefaultConstructionSet()</code>, and <code>resetDefaultConstructionSet()</code> are <code>constructionAssignmentSet()</code>, <code>setConstructionAssignmentSet()</code>, and <code>resetConstructionAssignmentSet()</code>, matching the EnergyPlus field and the <code>ConstructionAssignmentSet</code> class that replaces <code>DefaultConstructionSet</code>.
   *
   * \par Known limitations
   * Surface assignment synchronizes redundant BuildingSurface Zone Name fields. Unzoned-space outdoor-air assignment uses an orphan space-list object.
   */
  class EPMODEL_API Space : public PlanarSurfaceGroup
  {
   public:
    explicit Space(const Model& model);

    static boost::optional<Space> fromFloorPrint(const std::vector<Point3d>& floorPrint, double floorHeight, const Model& model,
                                                 const std::string& spaceName = {});

    virtual ~Space() override = default;
    Space(const Space& other) = default;
    Space(Space&& other) = default;
    Space& operator=(const Space&) = default;
    Space& operator=(Space&&) = default;

    static IddObjectType iddObjectType();

    double ceilingHeight() const;
    bool setCeilingHeight(double ceilingHeight);
    bool isCeilingHeightDefaulted() const;
    bool isCeilingHeightAutocalculated() const;
    void autocalculateCeilingHeight();
    void resetCeilingHeight();

    double volume() const;
    bool setVolume(double volume);
    bool isVolumeDefaulted() const;
    bool isVolumeAutocalculated() const;
    void autocalculateVolume();
    void resetVolume();

    double floorArea() const;
    bool setFloorArea(double floorArea);
    bool isFloorAreaDefaulted() const;
    bool isFloorAreaAutocalculated() const;
    void autocalculateFloorArea();
    void resetFloorArea();

    boost::optional<BuildingStory> buildingStory() const;
    bool setBuildingStory(BuildingStory& buildingStory);

    /** Returns the SpaceType (a SpaceList that is not a BuildingStory's) listing this space and named by the EnergyPlus
     *  Space Type tag. Other SpaceLists listing this space, such as ones targeted by loads, are not its SpaceType. */
    boost::optional<SpaceType> spaceType() const;
    /** Adds this space to spaceType, removes it from its current spaceType() if any, and sets the EnergyPlus Space Type
     *  tag to the name of spaceType. Other SpaceLists listing this space are left untouched. Fails for a BuildingStory's
     *  SpaceList. */
    bool setSpaceType(const SpaceType& spaceType);
    /** Removes this space from its current spaceType() and resets the EnergyPlus Space Type tag. Other SpaceLists listing
     *  this space are left untouched. */
    void resetSpaceType();

    boost::optional<ThermalZone> thermalZone() const;
    bool setThermalZone(const ThermalZone& thermalZone);
    void resetThermalZone();
    boost::optional<DesignSpecificationOutdoorAir> designSpecificationOutdoorAir() const;
    bool setDesignSpecificationOutdoorAir(const DesignSpecificationOutdoorAir& designSpecificationOutdoorAir);

    /// Returns the ConstructionAssignmentSet used by this space's surfaces that do not name a construction. It takes precedence over the Building's set.
    boost::optional<ConstructionAssignmentSet> constructionAssignmentSet() const;
    bool setConstructionAssignmentSet(const ConstructionAssignmentSet& constructionAssignmentSet);
    void resetConstructionAssignmentSet();

    /** Returns the construction assigned to planarSurface by this space's ConstructionAssignmentSet, else by the Building's. See
     *  ConstructionAssignmentSet::getDefaultConstruction. */
    boost::optional<ConstructionBase> getDefaultConstruction(const PlanarSurface& planarSurface) const;

    /** Same as getDefaultConstruction, along with where it was found: SearchDistanceType::Space if assigned by this space's set,
     *  SearchDistanceType::Building if by the Building's. */
    boost::optional<ConstructionWithSearchDistance> getDefaultConstructionWithSearchDistance(const PlanarSurface& planarSurface) const;

    /// Returns all \link Surface Surfaces \endlink in this space.
    std::vector<Surface> surfaces() const;

    /** Unmatch any matched surfaces and sub surfaces in this space. */
    void unmatchSurfaces();

    /** Match surfaces and sub surfaces in this space with those in the other. */
    void matchSurfaces(Space& other);

    /** Intersect surfaces in this space with those in the other. */
    void intersectSurfaces(Space& other);

    /** Find surfaces within angular range, specified in degrees and in the site coordinate system, an unset optional means no limit.
     *  Values for degrees from North are between 0 and 360 and for degrees tilt they are between 0 and 180.
     *  Note that maxDegreesFromNorth may be less than minDegreesFromNorth,
     *  e.g. to search between NorthWest and NorthEast set minDegreesFromNorth = 315 and maxDegreesFromNorth = 45.
     *  The value of maxDegreesTilt must be greater than or equal to minDegreesTilt.  A tolerance of one degree is applied by default. */
    std::vector<Surface> findSurfaces(boost::optional<double> minDegreesFromNorth, boost::optional<double> maxDegreesFromNorth,
                                      boost::optional<double> minDegreesTilt, boost::optional<double> maxDegreesTilt, double tol = 1.0) const;
    Polyhedron polyhedron() const;
    bool isEnclosedVolume() const;

   protected:
    using ImplType = detail::Space_Impl;

    friend class openstudio::IdfObject;
    friend class openstudio::detail::IdfObject_Impl;
    friend class Model;

    explicit Space(std::shared_ptr<detail::Space_Impl> impl);

   private:
    REGISTER_LOGGER("openstudio.epmodel.Space");
  };

  /** Intersect surfaces between all spaces in the vector. */
  EPMODEL_API void intersectSurfaces(std::vector<Space>& spaces);

  /** Match surfaces and sub surfaces between all spaces in the vector. */
  EPMODEL_API void matchSurfaces(std::vector<Space>& spaces);

  /** Unmatch surfaces and sub surfaces for all spaces in the vector. */
  EPMODEL_API void unmatchSurfaces(std::vector<Space>& spaces);

}  // namespace epmodel
}  // namespace openstudio

#endif
