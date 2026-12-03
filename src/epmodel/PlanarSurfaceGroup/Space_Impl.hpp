/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_SPACE_IMPL_HPP
#define EPMODEL_SPACE_IMPL_HPP

#include "PlanarSurfaceGroup/PlanarSurfaceGroup_Impl.hpp"
#include "../PlanarSurface/Surface.hpp"

namespace openstudio {

class BoundingBox;
class Polyhedron;
class Transformation;

namespace epmodel {

  class BuildingStory;
  class ConstructionAssignmentSet;
  class DesignSpecificationOutdoorAir;
  class Space;
  class SpaceType;
  class ThermalZone;

  namespace detail {

    class EPMODEL_API Space_Impl : public PlanarSurfaceGroup_Impl
    {
     public:
      using PlanarSurfaceGroup_Impl::PlanarSurfaceGroup_Impl;
      virtual ~Space_Impl() override = default;

      double ceilingHeight() const;
      bool isCeilingHeightDefaulted() const;
      bool isCeilingHeightAutocalculated() const;
      bool setCeilingHeight(double ceilingHeight);
      void autocalculateCeilingHeight();
      void resetCeilingHeight();

      double volume() const;
      bool isVolumeDefaulted() const;
      bool isVolumeAutocalculated() const;
      bool setVolume(double volume);
      void autocalculateVolume();
      void resetVolume();

      double floorArea() const;
      bool isFloorAreaDefaulted() const;
      bool isFloorAreaAutocalculated() const;
      bool setFloorArea(double floorArea);
      void autocalculateFloorArea();
      void resetFloorArea();

      boost::optional<BuildingStory> buildingStory() const;
      bool setBuildingStory(BuildingStory& buildingStory);

      boost::optional<openstudio::epmodel::ThermalZone> thermalZone() const;
      bool setThermalZone(const openstudio::epmodel::ThermalZone& thermalZone);
      void resetThermalZone();
      boost::optional<openstudio::epmodel::DesignSpecificationOutdoorAir> designSpecificationOutdoorAir() const;
      bool setDesignSpecificationOutdoorAir(const openstudio::epmodel::DesignSpecificationOutdoorAir& designSpecificationOutdoorAir);

      boost::optional<SpaceType> spaceType() const;
      bool setSpaceType(const SpaceType& spaceType);
      void resetSpaceType();

      boost::optional<ConstructionAssignmentSet> constructionAssignmentSet() const;
      bool setConstructionAssignmentSet(const ConstructionAssignmentSet& constructionAssignmentSet);
      void resetConstructionAssignmentSet();

      boost::optional<ConstructionBase> getDefaultConstruction(const PlanarSurface& planarSurface) const;
      boost::optional<ConstructionWithSearchDistance> getDefaultConstructionWithSearchDistance(const PlanarSurface& planarSurface) const;

      void doCanonicalize(LoadContext& context) override;

      std::vector<openstudio::IdfObject> remove() override;

      std::vector<Surface> surfaces() const;

      void unmatchSurfaces();

      void matchSurfaces(Space& other);

      void intersectSurfaces(Space& other);

      /** Find surfaces within angular range, specified in degrees and in the site coordinate system, an unset optional means no limit.
       *  Values for degrees from North are between 0 and 360 and for degrees tilt they are between 0 and 180.
       *  Note that maxDegreesFromNorth may be less than minDegreesFromNorth,
       *  e.g. to search between NorthWest and NorthEast set minDegreesFromNorth = 315 and maxDegreesFromNorth = 45.
       *  The value of maxDegreesTilt must be greater than or equal to minDegreesTilt.  A tolerance of one degree is applied by default. */
      std::vector<Surface> findSurfaces(boost::optional<double> minDegreesFromNorth, boost::optional<double> maxDegreesFromNorth,
                                        boost::optional<double> minDegreesTilt, boost::optional<double> maxDegreesTilt, double tol) const;

      Polyhedron polyhedron() const;
      bool isEnclosedVolume() const;

      openstudio::Transformation transformation() const override;
      openstudio::Transformation buildingTransformation() const override;
      bool setTransformation(const openstudio::Transformation& transformation) override;
      bool changeTransformation(const openstudio::Transformation& transformation) override;
      openstudio::BoundingBox boundingBox() const override;

     private:
      /** The SpaceLists listing this space, excluding BuildingStory companion lists. */
      std::vector<SpaceType> spaceTypes() const;

      REGISTER_LOGGER("openstudio.epmodel.Space");

      mutable boost::optional<std::vector<Surface>> m_cachedNonConvexSurfaces;
      mutable boost::optional<bool> m_cachedIsConvex;
      mutable boost::optional<bool> m_cachedIsEnclosed;
    };

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio

#endif
