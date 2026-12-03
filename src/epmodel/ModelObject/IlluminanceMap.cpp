/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "IlluminanceMap.hpp"
#include "IlluminanceMap_Impl.hpp"

#include "HVACComponent/ThermalZone.hpp"
#include "HVACComponent/ThermalZone_Impl.hpp"
#include "PlanarSurfaceGroup/Space.hpp"
#include "PlanarSurfaceGroup/Space_Impl.hpp"

#include "Model.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/data/Vector.hpp>
#include <utilities/geometry/Point3d.hpp>
#include <utilities/geometry/Transformation.hpp>
#include <utilities/geometry/Vector3d.hpp>
#include <utilities/idd/IddEnums.hxx>
#include <utilities/idd/Output_IlluminanceMap_FieldEnums.hxx>
#include <utilities/math/FloatCompare.hpp>

namespace openstudio {
namespace epmodel {

  IlluminanceMap::IlluminanceMap(const Model& model) : ModelObject(IlluminanceMap::iddObjectType(), model) {
    // Name it like Model's IlluminanceMap instead of the IDD-derived "Output Illuminance Map"
    setName(model.nextName("Illuminance Map", true));
    // NOTE: [model-parity-override] Number of X / Y Grid Points: Model 10 / 10, E+ default 2 / 2
    OS_ASSERT(setNumberofXGridPoints(10));
    OS_ASSERT(setNumberofYGridPoints(10));
  }

  IlluminanceMap::IlluminanceMap(std::shared_ptr<detail::IlluminanceMap_Impl> impl) : ModelObject(std::move(impl)) {}

  IddObjectType IlluminanceMap::iddObjectType() {
    return IddObjectType::Output_IlluminanceMap;
  }

  boost::optional<Space> IlluminanceMap::space() const {
    return getImpl<detail::IlluminanceMap_Impl>()->space();
  }

  bool IlluminanceMap::setSpace(const Space& space) {
    return getImpl<detail::IlluminanceMap_Impl>()->setSpace(space);
  }

  boost::optional<ThermalZone> IlluminanceMap::thermalZone() const {
    return getImpl<detail::IlluminanceMap_Impl>()->thermalZone();
  }

  bool IlluminanceMap::setThermalZone(const ThermalZone& thermalZone) {
    return getImpl<detail::IlluminanceMap_Impl>()->setThermalZone(thermalZone);
  }

  double IlluminanceMap::originXCoordinate() const {
    return getImpl<detail::IlluminanceMap_Impl>()->originXCoordinate();
  }

  bool IlluminanceMap::setOriginXCoordinate(double originXCoordinate) {
    return getImpl<detail::IlluminanceMap_Impl>()->setOriginXCoordinate(originXCoordinate);
  }

  double IlluminanceMap::originYCoordinate() const {
    return getImpl<detail::IlluminanceMap_Impl>()->originYCoordinate();
  }

  bool IlluminanceMap::setOriginYCoordinate(double originYCoordinate) {
    return getImpl<detail::IlluminanceMap_Impl>()->setOriginYCoordinate(originYCoordinate);
  }

  double IlluminanceMap::originZCoordinate() const {
    return getImpl<detail::IlluminanceMap_Impl>()->originZCoordinate();
  }

  bool IlluminanceMap::setOriginZCoordinate(double originZCoordinate) {
    return getImpl<detail::IlluminanceMap_Impl>()->setOriginZCoordinate(originZCoordinate);
  }

  double IlluminanceMap::xLength() const {
    return getImpl<detail::IlluminanceMap_Impl>()->xLength();
  }

  bool IlluminanceMap::isXLengthDefaulted() const {
    return getImpl<detail::IlluminanceMap_Impl>()->isXLengthDefaulted();
  }

  bool IlluminanceMap::setXLength(double xLength) {
    return getImpl<detail::IlluminanceMap_Impl>()->setXLength(xLength);
  }

  void IlluminanceMap::resetXLength() {
    getImpl<detail::IlluminanceMap_Impl>()->resetXLength();
  }

  int IlluminanceMap::numberofXGridPoints() const {
    return getImpl<detail::IlluminanceMap_Impl>()->numberofXGridPoints();
  }

  bool IlluminanceMap::isNumberofXGridPointsDefaulted() const {
    return getImpl<detail::IlluminanceMap_Impl>()->isNumberofXGridPointsDefaulted();
  }

  bool IlluminanceMap::setNumberofXGridPoints(int numberofXGridPoints) {
    return getImpl<detail::IlluminanceMap_Impl>()->setNumberofXGridPoints(numberofXGridPoints);
  }

  void IlluminanceMap::resetNumberofXGridPoints() {
    getImpl<detail::IlluminanceMap_Impl>()->resetNumberofXGridPoints();
  }

  double IlluminanceMap::yLength() const {
    return getImpl<detail::IlluminanceMap_Impl>()->yLength();
  }

  bool IlluminanceMap::isYLengthDefaulted() const {
    return getImpl<detail::IlluminanceMap_Impl>()->isYLengthDefaulted();
  }

  bool IlluminanceMap::setYLength(double yLength) {
    return getImpl<detail::IlluminanceMap_Impl>()->setYLength(yLength);
  }

  void IlluminanceMap::resetYLength() {
    getImpl<detail::IlluminanceMap_Impl>()->resetYLength();
  }

  int IlluminanceMap::numberofYGridPoints() const {
    return getImpl<detail::IlluminanceMap_Impl>()->numberofYGridPoints();
  }

  bool IlluminanceMap::isNumberofYGridPointsDefaulted() const {
    return getImpl<detail::IlluminanceMap_Impl>()->isNumberofYGridPointsDefaulted();
  }

  bool IlluminanceMap::setNumberofYGridPoints(int numberofYGridPoints) {
    return getImpl<detail::IlluminanceMap_Impl>()->setNumberofYGridPoints(numberofYGridPoints);
  }

  void IlluminanceMap::resetNumberofYGridPoints() {
    getImpl<detail::IlluminanceMap_Impl>()->resetNumberofYGridPoints();
  }

  openstudio::Transformation IlluminanceMap::transformation() const {
    return getImpl<detail::IlluminanceMap_Impl>()->transformation();
  }

  std::vector<Point3d> IlluminanceMap::referencePoints() const {
    return getImpl<detail::IlluminanceMap_Impl>()->referencePoints();
  }

  std::vector<Point3d> IlluminanceMap::corners() const {
    return getImpl<detail::IlluminanceMap_Impl>()->corners();
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    boost::optional<Space> IlluminanceMap_Impl::space() const {
      return getObject<ModelObject>().getModelObjectTarget<Space>(openstudio::Output_IlluminanceMapFields::ZoneorSpaceName);
    }

    bool IlluminanceMap_Impl::setSpace(const Space& space) {
      if (space.model() != model()) {
        return false;
      }
      return setPointer(openstudio::Output_IlluminanceMapFields::ZoneorSpaceName, space.handle());
    }

    boost::optional<ThermalZone> IlluminanceMap_Impl::thermalZone() const {
      if (auto space = this->space()) {
        return space->thermalZone();
      }
      return getObject<ModelObject>().getModelObjectTarget<ThermalZone>(openstudio::Output_IlluminanceMapFields::ZoneorSpaceName);
    }

    bool IlluminanceMap_Impl::setThermalZone(const ThermalZone& thermalZone) {
      if (thermalZone.model() != model()) {
        return false;
      }
      // Model's ThermalZone has a single illuminance map, and EnergyPlus would report every map located on the zone
      if (auto current = thermalZone.illuminanceMap(); current && (*current != getObject<IlluminanceMap>())) {
        return false;
      }
      return setPointer(openstudio::Output_IlluminanceMapFields::ZoneorSpaceName, thermalZone.handle());
    }

    double IlluminanceMap_Impl::originXCoordinate() const {
      const auto value = getDouble(openstudio::Output_IlluminanceMapFields::XMinimumCoordinate, true);
      OS_ASSERT(value);
      return *value;
    }

    bool IlluminanceMap_Impl::setOriginXCoordinate(double originXCoordinate) {
      // The origin moves the whole map: keep its length
      const double xLength = this->xLength();
      return setDouble(openstudio::Output_IlluminanceMapFields::XMinimumCoordinate, originXCoordinate)
             && setDouble(openstudio::Output_IlluminanceMapFields::XMaximumCoordinate, originXCoordinate + xLength);
    }

    double IlluminanceMap_Impl::originYCoordinate() const {
      const auto value = getDouble(openstudio::Output_IlluminanceMapFields::YMinimumCoordinate, true);
      OS_ASSERT(value);
      return *value;
    }

    bool IlluminanceMap_Impl::setOriginYCoordinate(double originYCoordinate) {
      // The origin moves the whole map: keep its length
      const double yLength = this->yLength();
      return setDouble(openstudio::Output_IlluminanceMapFields::YMinimumCoordinate, originYCoordinate)
             && setDouble(openstudio::Output_IlluminanceMapFields::YMaximumCoordinate, originYCoordinate + yLength);
    }

    double IlluminanceMap_Impl::originZCoordinate() const {
      const auto value = getDouble(openstudio::Output_IlluminanceMapFields::Zheight, true);
      OS_ASSERT(value);
      return *value;
    }

    bool IlluminanceMap_Impl::setOriginZCoordinate(double originZCoordinate) {
      return setDouble(openstudio::Output_IlluminanceMapFields::Zheight, originZCoordinate);
    }

    double IlluminanceMap_Impl::xLength() const {
      const auto xMax = getDouble(openstudio::Output_IlluminanceMapFields::XMaximumCoordinate, true);
      OS_ASSERT(xMax);
      return *xMax - originXCoordinate();
    }

    bool IlluminanceMap_Impl::isXLengthDefaulted() const {
      // The length is the difference of the maximum and minimum coordinates, which rounds
      return openstudio::equal(xLength(), 1.0, 1e-6);
    }

    bool IlluminanceMap_Impl::setXLength(double xLength) {
      // EnergyPlus rejects a maximum below the minimum
      if (xLength < 0.0) {
        return false;
      }
      return setDouble(openstudio::Output_IlluminanceMapFields::XMaximumCoordinate, originXCoordinate() + xLength);
    }

    void IlluminanceMap_Impl::resetXLength() {
      OS_ASSERT(setXLength(1.0));
    }

    int IlluminanceMap_Impl::numberofXGridPoints() const {
      const auto value = getInt(openstudio::Output_IlluminanceMapFields::NumberofXGridPoints, true);
      OS_ASSERT(value);
      return *value;
    }

    bool IlluminanceMap_Impl::isNumberofXGridPointsDefaulted() const {
      return isEmpty(openstudio::Output_IlluminanceMapFields::NumberofXGridPoints);
    }

    bool IlluminanceMap_Impl::setNumberofXGridPoints(int numberofXGridPoints) {
      return setInt(openstudio::Output_IlluminanceMapFields::NumberofXGridPoints, numberofXGridPoints);
    }

    void IlluminanceMap_Impl::resetNumberofXGridPoints() {
      OS_ASSERT(setString(openstudio::Output_IlluminanceMapFields::NumberofXGridPoints, ""));
    }

    double IlluminanceMap_Impl::yLength() const {
      const auto yMax = getDouble(openstudio::Output_IlluminanceMapFields::YMaximumCoordinate, true);
      OS_ASSERT(yMax);
      return *yMax - originYCoordinate();
    }

    bool IlluminanceMap_Impl::isYLengthDefaulted() const {
      // The length is the difference of the maximum and minimum coordinates, which rounds
      return openstudio::equal(yLength(), 1.0, 1e-6);
    }

    bool IlluminanceMap_Impl::setYLength(double yLength) {
      // EnergyPlus rejects a maximum below the minimum
      if (yLength < 0.0) {
        return false;
      }
      return setDouble(openstudio::Output_IlluminanceMapFields::YMaximumCoordinate, originYCoordinate() + yLength);
    }

    void IlluminanceMap_Impl::resetYLength() {
      OS_ASSERT(setYLength(1.0));
    }

    int IlluminanceMap_Impl::numberofYGridPoints() const {
      const auto value = getInt(openstudio::Output_IlluminanceMapFields::NumberofYGridPoints, true);
      OS_ASSERT(value);
      return *value;
    }

    bool IlluminanceMap_Impl::isNumberofYGridPointsDefaulted() const {
      return isEmpty(openstudio::Output_IlluminanceMapFields::NumberofYGridPoints);
    }

    bool IlluminanceMap_Impl::setNumberofYGridPoints(int numberofYGridPoints) {
      return setInt(openstudio::Output_IlluminanceMapFields::NumberofYGridPoints, numberofYGridPoints);
    }

    void IlluminanceMap_Impl::resetNumberofYGridPoints() {
      OS_ASSERT(setString(openstudio::Output_IlluminanceMapFields::NumberofYGridPoints, ""));
    }

    openstudio::Transformation IlluminanceMap_Impl::transformation() const {
      // EnergyPlus maps cannot be rotated: only translate to the origin
      return Transformation::translation(Vector3d(originXCoordinate(), originYCoordinate(), originZCoordinate()));
    }

    std::vector<Point3d> IlluminanceMap_Impl::referencePoints() const {
      std::vector<Point3d> result;
      for (double y : linspace(0, yLength(), numberofYGridPoints())) {
        for (double x : linspace(0, xLength(), numberofXGridPoints())) {
          result.emplace_back(x, y, 0);
        }
      }
      return result;
    }

    std::vector<Point3d> IlluminanceMap_Impl::corners() const {
      const double xLength = this->xLength();
      const double yLength = this->yLength();
      return {
        {0, yLength, 0},
        {0, 0, 0},
        {xLength, 0, 0},
        {xLength, yLength, 0},
      };
    }

    void IlluminanceMap_Impl::doCanonicalize(LoadContext& context) {
      // EnergyPlus requires a zone or space; keep the map so the user can assign one rather than silently dropping it.
      if (getTarget(openstudio::Output_IlluminanceMapFields::ZoneorSpaceName)) {
        return;
      }
      const std::string description = "Output:IlluminanceMap '" + nameString() + "'";
      const auto rawName = getString(openstudio::Output_IlluminanceMapFields::ZoneorSpaceName, false, true).value_or("");
      if (rawName.empty()) {
        addLoadWarning(context, description + " has a blank zone or space.");
      } else {
        addLoadWarning(context, "Preserved unresolved zone or space reference '" + rawName + "' on " + description + ".");
      }
    }

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio
