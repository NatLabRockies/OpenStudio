/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_INTERIORPARTITIONSURFACE_IMPL_HPP
#define EPMODEL_INTERIORPARTITIONSURFACE_IMPL_HPP

#include "PlanarSurface_Impl.hpp"

namespace openstudio {
namespace epmodel {

  class ConstructionBase;
  class PlanarSurfaceGroup;
  class Space;

  namespace detail {

    class EPMODEL_API InteriorPartitionSurface_Impl : public PlanarSurface_Impl
    {
     public:
      using PlanarSurface_Impl::PlanarSurface_Impl;
      virtual ~InteriorPartitionSurface_Impl() override = default;

      virtual boost::optional<PlanarSurfaceGroup> planarSurfaceGroup() const override;
      virtual boost::optional<Space> space() const override;
      bool setSpace(const Space& space);
      virtual bool subtractFromGrossArea() const override;
      bool setVertices(const std::vector<Point3d>& vertices) override;
      double grossArea() const override;

      boost::optional<ConstructionWithSearchDistance> constructionWithSearchDistance() const override;
      bool isConstructionDefaulted() const override;
      bool setConstruction(const ConstructionBase& construction) override;
      void resetConstruction() override;

      bool converttoInternalMass() const;
      bool isConverttoInternalMassDefaulted() const;
      bool setConverttoInternalMass(bool converttoInternalMass);
      void resetConverttoInternalMass();

      boost::optional<double> surfaceArea() const;
      bool setSurfaceArea(boost::optional<double> surfaceArea);
      bool setSurfaceArea(double surfaceArea);
      void resetSurfaceArea();

      boost::optional<double> numberofVertices() const;
      bool isNumberofVerticesDefaulted() const;
      bool isNumberofVerticesAutocalculated() const;
      bool setNumberofVertices(boost::optional<double> numberofVertices);
      bool setNumberofVertices(double numberofVertices);
      void resetNumberofVertices();
      void autocalculateNumberofVertices();

     private:
      REGISTER_LOGGER("openstudio.epmodel.InteriorPartitionSurface");
    };

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio

#endif
