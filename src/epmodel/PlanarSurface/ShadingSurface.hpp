/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_SHADINGSURFACE_HPP
#define EPMODEL_SHADINGSURFACE_HPP

#include "EPModelAPI.hpp"
#include "PlanarSurface.hpp"

#include <utilities/geometry/Point3d.hpp>
#include <utilities/idd/IddEnums.hxx>

#include <memory>

namespace openstudio {
namespace epmodel {

  class Model;
  class Schedule;
  class ShadingSurfaceGroup;

  namespace detail {
    class ShadingSurface_Impl;
  }

  /** \brief Represents a shading surface that casts shadows but takes no part in heat transfer.
   *
   * \par EnergyPlus object
   * \epobject{group-thermal-zone-description-geometry.html#shadingsitedetailed-shadingbuildingdetailed,Shading:Site:Detailed},
   * \epobject{group-thermal-zone-description-geometry.html#shadingsitedetailed-shadingbuildingdetailed,Shading:Building:Detailed} or
   * \epobject{group-thermal-zone-description-geometry.html#shadingzonedetailed-000,Shading:Zone:Detailed},
   * depending on the type of the ShadingSurfaceGroup the surface belongs to. A ShadingSurface constructed from vertices
   * alone is a <code>Shading:Building:Detailed</code>.
   *
   * \par Important behavior
   * The new surface is named "Shading Surface N" like in Model. The vertices are stored as given, in the coordinates
   * EnergyPlus expects for the object type (world coordinates for Site, building coordinates for Building, zone
   * coordinates for Zone), which is what Model's ForwardTranslator writes after applying the group transformation.
   * The type of the EnergyPlus object, hence the group type, is fixed at construction.
   * A <code>Shading:Zone:Detailed</code> is attached to a base surface chosen, as the ForwardTranslator does, as the
   * outdoor surface of the group's Space closest to the shading surface; <code>space()</code> is the Space of that base surface.
   *
   * \par OpenStudio Model API
   * The corresponding OpenStudio Model class is <code>openstudio::model::ShadingSurface</code>.
   * <b>Added:</b> a constructor taking a ShadingSurfaceGroup, which selects the EnergyPlus object type.
   * <b>Changed:</b> <code>setShadingSurfaceGroup()</code> only accepts a group of the same type (and Space, for Space groups)
   * as the current one; <code>construction()</code> is always empty and <code>setConstruction()</code> always fails, since
   * the EnergyPlus shading objects have no construction field.
   * <b>Not yet available:</b> <code>resetShadingSurfaceGroup()</code>, <code>numberofVertices()</code> and its related methods,
   * <code>isTransmittanceScheduleDefaulted()</code>.
   *
   * \par Known limitations
   * The surface cannot be moved to a group of another type, and the vertex coordinates are not transformed by the group.
   */
  class EPMODEL_API ShadingSurface : public PlanarSurface
  {
   public:
    explicit ShadingSurface(const std::vector<Point3d>& vertices, const Model& model);

    /** Creates a shading surface of the type of the group (and in its Space for a Space group). Throws if a Space group
     *  has no outdoor surface to attach the shading surface to. */
    explicit ShadingSurface(const std::vector<Point3d>& vertices, const ShadingSurfaceGroup& shadingSurfaceGroup);

    virtual ~ShadingSurface() override = default;
    ShadingSurface(const ShadingSurface& other) = default;
    ShadingSurface(ShadingSurface&& other) = default;
    ShadingSurface& operator=(const ShadingSurface&) = default;
    ShadingSurface& operator=(ShadingSurface&&) = default;

    static IddObjectType iddObjectType();

    boost::optional<ShadingSurfaceGroup> shadingSurfaceGroup() const;
    bool setShadingSurfaceGroup(const ShadingSurfaceGroup& shadingSurfaceGroup);

    boost::optional<Schedule> transmittanceSchedule() const;
    bool setTransmittanceSchedule(Schedule& schedule);
    void resetTransmittanceSchedule();

   protected:
    using ImplType = detail::ShadingSurface_Impl;

    friend class Model;
    friend class openstudio::IdfObject;
    friend class openstudio::detail::IdfObject_Impl;

    explicit ShadingSurface(std::shared_ptr<detail::ShadingSurface_Impl> impl);

   private:
    REGISTER_LOGGER("openstudio.epmodel.ShadingSurface");
  };

}  // namespace epmodel
}  // namespace openstudio

#endif
