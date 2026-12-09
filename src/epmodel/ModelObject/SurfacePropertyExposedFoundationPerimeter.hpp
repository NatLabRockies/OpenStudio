/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_SURFACEPROPERTYEXPOSEDFOUNDATIONPERIMETER_HPP
#define EPMODEL_SURFACEPROPERTYEXPOSEDFOUNDATIONPERIMETER_HPP

#include "EPModelAPI.hpp"
#include "ModelObject.hpp"

#include <utilities/idd/IddEnums.hxx>

#include <memory>
#include <vector>

namespace openstudio {
namespace epmodel {

  class Model;
  class Surface;

  namespace detail {
    class SurfacePropertyExposedFoundationPerimeter_Impl;
  }

  /** \brief SurfacePropertyExposedFoundationPerimeter.
   *
   * \par EnergyPlus object
   * \epobject{group-advanced-surface-concepts.html#surfaceproperty-exposedfoundationperimeter,SurfaceProperty:ExposedFoundationPerimeter}.
   *
   * \par OpenStudio Model API
   * The corresponding OpenStudio Model class is <code>openstudio::model::SurfacePropertyExposedFoundationPerimeter</code>.
   * <b>Added:</b> construction from <code>Model</code> alone, which leaves the Surface unset, and
   * <code>exposedPerimeterCalculationMethodValues()</code>.
   * <b>Not yet available:</b> the deprecated <code>surfaceName()</code>.
   *
   * \par Known limitations
   * An object made with the Model-only constructor has no Surface, which EnergyPlus requires, and there is no public
   * setter for one; use Surface::createSurfacePropertyExposedFoundationPerimeter instead. Removing the Surface leaves this
   * object without one.
   */
  class EPMODEL_API SurfacePropertyExposedFoundationPerimeter : public ModelObject
  {
   public:
    explicit SurfacePropertyExposedFoundationPerimeter(const Model& model);

    /** Creates the exposed foundation perimeter of surface. exposedPerimeter is the total exposed perimeter or the exposed
     *  perimeter fraction, as exposedPerimeterCalculationMethod says. Throws if surface already has one. */
    explicit SurfacePropertyExposedFoundationPerimeter(Surface& surface, std::string exposedPerimeterCalculationMethod, double exposedPerimeter);

    virtual ~SurfacePropertyExposedFoundationPerimeter() override = default;
    SurfacePropertyExposedFoundationPerimeter(const SurfacePropertyExposedFoundationPerimeter& other) = default;
    SurfacePropertyExposedFoundationPerimeter(SurfacePropertyExposedFoundationPerimeter&& other) = default;
    SurfacePropertyExposedFoundationPerimeter& operator=(const SurfacePropertyExposedFoundationPerimeter&) = default;
    SurfacePropertyExposedFoundationPerimeter& operator=(SurfacePropertyExposedFoundationPerimeter&&) = default;

    static IddObjectType iddObjectType();

    static std::vector<std::string> exposedPerimeterCalculationMethodValues();

    /** @name Field accessors */
    //@{

    /** Throws if the Surface is not set. */
    Surface surface() const;

    std::string exposedPerimeterCalculationMethod() const;
    bool setExposedPerimeterCalculationMethod(const std::string& exposedPerimeterCalculationMethod);

    boost::optional<double> totalExposedPerimeter() const;
    bool setTotalExposedPerimeter(double totalExposedPerimeter);

    double exposedPerimeterFraction() const;
    bool isExposedPerimeterFractionDefaulted() const;
    bool setExposedPerimeterFraction(double exposedPerimeterFraction);
    void resetExposedPerimeterFraction();

    //@}

   protected:
    using ImplType = detail::SurfacePropertyExposedFoundationPerimeter_Impl;

    friend class Model;
    friend class openstudio::IdfObject;
    friend class openstudio::detail::IdfObject_Impl;

    explicit SurfacePropertyExposedFoundationPerimeter(std::shared_ptr<detail::SurfacePropertyExposedFoundationPerimeter_Impl> impl);

   private:
    REGISTER_LOGGER("openstudio.epmodel.SurfacePropertyExposedFoundationPerimeter");
  };

}  // namespace epmodel
}  // namespace openstudio

#endif
