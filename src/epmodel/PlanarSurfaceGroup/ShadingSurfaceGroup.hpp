/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_SHADINGSURFACEGROUP_HPP
#define EPMODEL_SHADINGSURFACEGROUP_HPP

#include "EPModelAPI.hpp"
#include "PlanarSurfaceGroup.hpp"

#include <utilities/idd/IddEnums.hxx>

#include <memory>
#include <string>
#include <vector>

namespace openstudio {
namespace epmodel {

  class Model;
  class ShadingSurface;
  class Space;

  namespace detail {
    class ShadingSurfaceGroup_Impl;
  }

  /** \brief Groups the shading surfaces of one type: Site, Building, or those attached to a Space.
   *
   * \par EnergyPlus object
   * No standalone EnergyPlus object. This is a transient wrapper that is never saved: EnergyPlus has no shading
   * surface group (the Model ForwardTranslator only flattens it). The group is implied by the type of the
   * \epobject{group-thermal-zone-description-geometry.html#shadingsitedetailed-shadingbuildingdetailed,Shading:Site:Detailed},
   * \epobject{group-thermal-zone-description-geometry.html#shadingsitedetailed-shadingbuildingdetailed,Shading:Building:Detailed} or
   * \epobject{group-thermal-zone-description-geometry.html#shadingzonedetailed-000,Shading:Zone:Detailed}
   * objects, and by the Space of the base surface of the latter.
   *
   * \par Important behavior
   * A new group is named "Shading Surface Group N" like in Model, and is of type "Building". Loading creates a group of the
   * matching type for every type (and Space) that has shading surfaces. Its ShadingSurface members are all the surfaces
   * of its type, and for a Space group those whose base surface is in that Space, so two groups of the same type and
   * Space share the same surfaces. Surface coordinates are not transformed by the group, so its transformation is
   * always the identity.
   *
   * \par OpenStudio Model API
   * The corresponding OpenStudio Model class is <code>openstudio::model::ShadingSurfaceGroup</code>.
   * <b>Changed:</b> <code>shadingSurfaces()</code> is derived from the type (and Space) of the group, so changing them
   * changes the members; <code>setTransformation()</code> and <code>changeTransformation()</code> only accept the identity.
   * <b>Not yet available:</b> <code>directionofRelativeNorth()</code> and the origin accessors, and the shaded
   * surface and sub surface methods (<code>shadedSurface()</code>, <code>shadedSubSurface()</code>,
   * <code>setShadedSurface()</code>, <code>setShadedSubSurface()</code>, <code>resetShadedObject()</code>).
   *
   * \par Known limitations
   * Groups are not persisted, so a group's name is not preserved across save and load.
   */
  class EPMODEL_API ShadingSurfaceGroup : public PlanarSurfaceGroup
  {
   public:
    static constexpr bool is_transient = true;

    explicit ShadingSurfaceGroup(const Model& model);

    virtual ~ShadingSurfaceGroup() override = default;
    ShadingSurfaceGroup(const ShadingSurfaceGroup& other) = default;
    ShadingSurfaceGroup(ShadingSurfaceGroup&& other) = default;
    ShadingSurfaceGroup& operator=(const ShadingSurfaceGroup&) = default;
    ShadingSurfaceGroup& operator=(ShadingSurfaceGroup&&) = default;

    static IddObjectType iddObjectType();
    static std::vector<std::string> validShadingSurfaceTypeValues();

    std::string shadingSurfaceType() const;
    /** Fails for "Space" when the Space is not set (use setSpace()). */
    bool setShadingSurfaceType(const std::string& shadingSurfaceType);

    boost::optional<Space> space() const;
    bool setSpace(const Space& space);
    /** Sets the type back to "Building". */
    void resetSpace();

    std::vector<ShadingSurface> shadingSurfaces() const;

   protected:
    using ImplType = detail::ShadingSurfaceGroup_Impl;

    friend class Model;
    friend class openstudio::IdfObject;
    friend class openstudio::detail::IdfObject_Impl;

    explicit ShadingSurfaceGroup(std::shared_ptr<detail::ShadingSurfaceGroup_Impl> impl);

   private:
    REGISTER_LOGGER("openstudio.epmodel.ShadingSurfaceGroup");
  };

}  // namespace epmodel
}  // namespace openstudio

#endif
