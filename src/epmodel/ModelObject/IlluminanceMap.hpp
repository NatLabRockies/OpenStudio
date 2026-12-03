/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_ILLUMINANCEMAP_HPP
#define EPMODEL_ILLUMINANCEMAP_HPP

#include "EPModelAPI.hpp"
#include "ModelObject.hpp"

#include <utilities/idd/IddEnums.hxx>

#include <memory>
#include <vector>

namespace openstudio {

class Point3d;
class Transformation;

namespace epmodel {

  class Model;
  class Space;
  class ThermalZone;

  namespace detail {
    class IlluminanceMap_Impl;
  }

  /** \brief A rectangular grid of points where EnergyPlus reports daylighting illuminance.
   *
   * \par EnergyPlus object
   * <code>Output:IlluminanceMap</code>
   *
   * \par Important behavior
   * The map is located either on a Space (setSpace()) or on a ThermalZone (setThermalZone()), which is stored in the single
   * <code>Zone or Space Name</code> field. ThermalZone::setIlluminanceMap() moves the map from its Space to the zone, which is what Model's
   * ForwardTranslator writes. EnergyPlus reports every map that has a location, whether or not a ThermalZone links it.
   * New objects are named like Model's IlluminanceMap ("Illuminance Map 1").
   *
   * \par OpenStudio Model API
   * The corresponding OpenStudio Model class is <code>openstudio::model::IlluminanceMap</code>.
   * <b>Not yet available:</b> <code>psiRotationAroundXAxis()</code>, <code>thetaRotationAroundYAxis()</code>, <code>phiRotationAroundZAxis()</code>,
   * their setters and resets, and <code>setTransformation()</code>: EnergyPlus maps cannot be rotated.
   * <b>Changed:</b> <code>space()</code> is empty when the map is located on a ThermalZone. <code>setThermalZone()</code> fails when the zone
   * already has another map. Removing the Space or ThermalZone the map is located on removes the map. The origin is in zone coordinates, since EPModel spaces
   * have no origin of their own, and <code>transformation()</code> is a translation to it. <code>resetXLength()</code> and
   * <code>resetYLength()</code> set the length back to Model's 1 m, and <code>isXLengthDefaulted()</code> / <code>isYLengthDefaulted()</code> are
   * true when the length is 1 m. <code>resetNumberofXGridPoints()</code> and <code>resetNumberofYGridPoints()</code> blank the field, which
   * EnergyPlus reads as 2 points, not Model's 10. <code>setXLength()</code> and <code>setYLength()</code> reject a negative length, which
   * EnergyPlus rejects.
   * <b>Added:</b> <code>thermalZone()</code>, <code>setThermalZone()</code>.
   *
   * \par Known limitations
   * The map must have a Space or a ThermalZone: EnergyPlus requires the field, so there is no reset.
   */
  class EPMODEL_API IlluminanceMap : public ModelObject
  {
   public:
    explicit IlluminanceMap(const Model& model);

    virtual ~IlluminanceMap() override = default;
    IlluminanceMap(const IlluminanceMap& other) = default;
    IlluminanceMap(IlluminanceMap&& other) = default;
    IlluminanceMap& operator=(const IlluminanceMap&) = default;
    IlluminanceMap& operator=(IlluminanceMap&&) = default;

    static IddObjectType iddObjectType();

    boost::optional<Space> space() const;
    bool setSpace(const Space& space);

    /** The ThermalZone the map is located on, or the ThermalZone of its Space. */
    boost::optional<ThermalZone> thermalZone() const;
    bool setThermalZone(const ThermalZone& thermalZone);

    double originXCoordinate() const;
    bool setOriginXCoordinate(double originXCoordinate);

    double originYCoordinate() const;
    bool setOriginYCoordinate(double originYCoordinate);

    double originZCoordinate() const;
    bool setOriginZCoordinate(double originZCoordinate);

    double xLength() const;
    bool isXLengthDefaulted() const;
    bool setXLength(double xLength);
    void resetXLength();

    int numberofXGridPoints() const;
    bool isNumberofXGridPointsDefaulted() const;
    bool setNumberofXGridPoints(int numberofXGridPoints);
    void resetNumberofXGridPoints();

    double yLength() const;
    bool isYLengthDefaulted() const;
    bool setYLength(double yLength);
    void resetYLength();

    int numberofYGridPoints() const;
    bool isNumberofYGridPointsDefaulted() const;
    bool setNumberofYGridPoints(int numberofYGridPoints);
    void resetNumberofYGridPoints();

    openstudio::Transformation transformation() const;

    /** The grid points, relative to the origin. */
    std::vector<Point3d> referencePoints() const;

    /** The corners of the map, relative to the origin. */
    std::vector<Point3d> corners() const;

   protected:
    using ImplType = detail::IlluminanceMap_Impl;

    friend class Model;
    friend class openstudio::IdfObject;
    friend class openstudio::detail::IdfObject_Impl;

    explicit IlluminanceMap(std::shared_ptr<detail::IlluminanceMap_Impl> impl);
  };

}  // namespace epmodel
}  // namespace openstudio

#endif
