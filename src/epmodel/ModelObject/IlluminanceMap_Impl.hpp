/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_ILLUMINANCEMAP_IMPL_HPP
#define EPMODEL_ILLUMINANCEMAP_IMPL_HPP

#include "ModelObject_Impl.hpp"

#include <boost/optional.hpp>

#include <vector>

namespace openstudio {

class Point3d;
class Transformation;

namespace epmodel {

  class Space;
  class ThermalZone;

  namespace detail {

    struct LoadContext;

    class EPMODEL_API IlluminanceMap_Impl : public ModelObject_Impl
    {
     public:
      using ModelObject_Impl::ModelObject_Impl;
      virtual ~IlluminanceMap_Impl() override = default;

      boost::optional<Space> space() const;
      bool setSpace(const Space& space);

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
      std::vector<Point3d> referencePoints() const;
      std::vector<Point3d> corners() const;

     protected:
      void doCanonicalize(LoadContext& context) override;
    };

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio

#endif
