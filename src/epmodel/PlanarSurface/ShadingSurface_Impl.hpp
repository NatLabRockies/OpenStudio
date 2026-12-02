/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_SHADINGSURFACE_IMPL_HPP
#define EPMODEL_SHADINGSURFACE_IMPL_HPP

#include "PlanarSurface_Impl.hpp"

namespace openstudio {
namespace epmodel {

  class ConstructionBase;
  class PlanarSurfaceGroup;
  class Schedule;
  class ShadingSurfaceGroup;
  class Space;

  namespace detail {

    class EPMODEL_API ShadingSurface_Impl : public PlanarSurface_Impl
    {
     public:
      using PlanarSurface_Impl::PlanarSurface_Impl;
      virtual ~ShadingSurface_Impl() override = default;

      virtual boost::optional<PlanarSurfaceGroup> planarSurfaceGroup() const override;
      virtual boost::optional<Space> space() const override;
      virtual bool subtractFromGrossArea() const override;

      boost::optional<ConstructionWithSearchDistance> constructionWithSearchDistance() const override;
      bool isConstructionDefaulted() const override;
      bool setConstruction(const ConstructionBase& construction) override;
      void resetConstruction() override;

      boost::optional<ShadingSurfaceGroup> shadingSurfaceGroup() const;
      bool setShadingSurfaceGroup(const ShadingSurfaceGroup& shadingSurfaceGroup);

      boost::optional<Schedule> transmittanceSchedule() const;
      bool setTransmittanceSchedule(Schedule& schedule);
      void resetTransmittanceSchedule();

      /** Attaches a new Shading:Zone:Detailed to the outdoor surface of the Space closest to its vertices. */
      bool setBaseSurfaceFromSpace(const Space& space);

      void doCanonicalize(LoadContext& context) override;

     private:
      REGISTER_LOGGER("openstudio.epmodel.ShadingSurface");
    };

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio

#endif
