/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_SUBSURFACE_HPP
#define EPMODEL_SUBSURFACE_HPP

#include "EPModelAPI.hpp"
#include "PlanarSurface.hpp"

#include <utilities/idd/IddEnums.hxx>

#include <memory>
#include <vector>

namespace openstudio {
namespace epmodel {

  class Model;
  class Surface;
  class WindowPropertyFrameAndDivider;

  namespace detail {
    class SubSurface_Impl;
  }

  /** \brief Represents the EnergyPlus FenestrationSurface:Detailed object.
   *
   * \par EnergyPlus object
   * \epobject{group-thermal-zone-description-geometry.html#fenestrationsurfacedetailed,FenestrationSurface:Detailed}
   *
   * \par Important behavior
   * The Surface Type field takes the OpenStudio sub-surface types (FixedWindow, OperableWindow, Skylight, Door, GlassDoor,
   * OverheadDoor, TubularDaylightDome, TubularDaylightDiffuser). The legacy EnergyPlus <code>Window</code> key is only accepted on load,
   * where it is canonicalized to Skylight if the tilt is below 60 or above 179 degrees and to FixedWindow otherwise; setSubSurfaceType
   * rejects it. When the type is inferred from the vertices and base surface, the same rules as Model apply.
   * A new SubSurface is named "Sub Surface N" like in Model.
   *
   * \par OpenStudio Model API
   * The corresponding OpenStudio Model class is <code>openstudio::model::SubSurface</code>. <b>Not yet available:</b>
   * Model shading-control and several surface-property/window-geometry relationship methods. EPModel exposes geometry,
   * construction, parent-surface, adjacent-subsurface, and frame/divider relationships, together with the persisted
   * scalar fields.
   *
   * \par Known limitations
   * Shading controls and several Model-only surface-property and window-geometry relationships are not represented by
   * the current EPModel API; EnergyPlus still constrains which parent and adjacent-subsurface links are valid.
   */
  class EPMODEL_API SubSurface : public PlanarSurface
  {
   public:
    explicit SubSurface(const std::vector<Point3d>& vertices, const Model& model);

    virtual ~SubSurface() override = default;
    SubSurface(const SubSurface& other) = default;
    SubSurface(SubSurface&& other) = default;
    SubSurface& operator=(const SubSurface&) = default;
    SubSurface& operator=(SubSurface&&) = default;

    static IddObjectType iddObjectType();

    static std::vector<std::string> validSubSurfaceTypeValues();

    std::string subSurfaceType() const;
    bool isSubSurfaceTypeDefaulted() const;
    bool setSubSurfaceType(const std::string& subSurfaceType);
    void resetSubSurfaceType();

    boost::optional<double> viewFactortoGround() const;
    bool isViewFactortoGroundDefaulted() const;
    bool isViewFactortoGroundAutocalculated() const;
    bool setViewFactortoGround(double viewFactortoGround);
    void resetViewFactortoGround();
    void autocalculateViewFactortoGround();

    double multiplier() const;
    bool isMultiplierDefaulted() const;
    bool setMultiplier(double multiplier);
    void resetMultiplier();

    unsigned int numberofVertices() const;
    bool isNumberofVerticesDefaulted() const;
    bool isNumberofVerticesAutocalculated() const;
    bool setNumberofVertices(unsigned int numberofVertices);
    void resetNumberofVertices();
    void autocalculateNumberofVertices();

    bool allowWindowPropertyFrameAndDivider() const;
    boost::optional<WindowPropertyFrameAndDivider> windowPropertyFrameAndDivider() const;
    bool setWindowPropertyFrameAndDivider(const WindowPropertyFrameAndDivider& windowPropertyFrameAndDivider);
    void resetWindowPropertyFrameAndDivider();

    boost::optional<Surface> surface() const;
    bool setSurface(const Surface& surface);

    /// get the adjacent subsurface
    boost::optional<SubSurface> adjacentSubSurface() const;

    /// set the adjacent subsurface, will fail unless both sub surfaces are parented by surfaces
    /// which are adjacent
    bool setAdjacentSubSurface(SubSurface& subSurface);
    /// reset the adjacent subsurface, will clear references on both this and adjacent sub surface
    void resetAdjacentSubSurface();

    /** Assign default sub surface type based on vertices. */
    void assignDefaultSubSurfaceType();

    /** Return the surface()'s outsideBoundaryCondition, or an empty string. */
    std::string outsideBoundaryCondition() const;

    /* Get the total area of the sub surface rough area which includes the frame */
    double roughOpeningArea() const;

    /* Get the rough opening vertices for the sub surface including the frame */
    std::vector<Point3d> roughOpeningVertices() const;

    // Gets the total area of the frame
    double frameArea() const;

    // Gets the total area of the divider
    double dividerArea() const;

    /** Returns true if subSurfaceType() is Skylight. */
    bool isSkylight() const;

   protected:
    using ImplType = detail::SubSurface_Impl;

    friend class Model;
    friend class openstudio::IdfObject;
    friend class openstudio::detail::IdfObject_Impl;

    explicit SubSurface(std::shared_ptr<detail::SubSurface_Impl> impl);
  };

}  // namespace epmodel
}  // namespace openstudio

#endif
