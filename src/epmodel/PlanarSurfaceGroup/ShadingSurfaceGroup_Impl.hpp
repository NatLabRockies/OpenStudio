/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_SHADINGSURFACEGROUP_IMPL_HPP
#define EPMODEL_SHADINGSURFACEGROUP_IMPL_HPP

#include "PlanarSurfaceGroup_Impl.hpp"

namespace openstudio {
namespace epmodel {

  class ShadingSurface;
  class Space;

  namespace detail {

    class EPMODEL_API ShadingSurfaceGroup_Impl : public PlanarSurfaceGroup_Impl
    {
     public:
      using PlanarSurfaceGroup_Impl::PlanarSurfaceGroup_Impl;
      virtual ~ShadingSurfaceGroup_Impl() override = default;

      openstudio::Transformation transformation() const override;
      openstudio::Transformation buildingTransformation() const override;
      bool setTransformation(const openstudio::Transformation& transformation) override;
      bool changeTransformation(const openstudio::Transformation& transformation) override;
      openstudio::BoundingBox boundingBox() const override;

      std::string shadingSurfaceType() const;
      bool setShadingSurfaceType(const std::string& shadingSurfaceType);

      boost::optional<Space> space() const;
      bool setSpace(const Space& space);
      void resetSpace();

      std::vector<ShadingSurface> shadingSurfaces() const;

     private:
      REGISTER_LOGGER("openstudio.epmodel.ShadingSurfaceGroup");
    };

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio

#endif
