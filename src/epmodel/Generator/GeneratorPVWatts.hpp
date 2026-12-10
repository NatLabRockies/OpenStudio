/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_GENERATORPVWATTS_HPP
#define EPMODEL_GENERATORPVWATTS_HPP

#include "EPModelAPI.hpp"
#include "Generator/Generator.hpp"

#include <utilities/idd/IddEnums.hxx>

#include <memory>
#include <vector>

namespace openstudio {
namespace epmodel {

  class Model;
  class PlanarSurface;

  namespace detail {
    class GeneratorPVWatts_Impl;
  }

  /** \brief Represents a PVWatts photovoltaic generator.
   *
   * \par EnergyPlus object
   * \epobject{group-electric-load-center-generator.html#generatorpvwatts,Generator:PVWatts}
   *
   * \par Important behavior
   * <code>setSurface(...)</code> clears the tilt and azimuth angles: EnergyPlus takes them from the surface.
   *
   * \par OpenStudio Model API
   * The corresponding OpenStudio Model class is
   * <code>openstudio::model::GeneratorPVWatts</code>.
   *
   * - <b>Added:</b> A constructor that takes only the model, which leaves
   *   the required DC system capacity blank; and
   *   <code>pvWattsVersionValues()</code>, <code>moduleTypeValues()</code>, and
   *   <code>arrayTypeValues()</code>, which expose the valid EnergyPlus choice
   *   keys.
   * - <b>Changed:</b> <code>setSurface(...)</code> and the constructor that takes a surface accept only a
   *   <code>Surface</code>; Model also accepts a <code>ShadingSurface</code>. Given another kind of surface, Model
   *   clears the tilt and azimuth angles and returns true without setting it; EPModel returns false and leaves the
   *   angles unchanged.
   *
   * \par Known limitations
   * EPModel wraps the <code>Shading:*</code> surfaces without the <code>PlanarSurface</code> base, so a generator
   * cannot be placed on one through this class, and <code>surface()</code> is empty when an imported generator
   * references one.
   */
  class EPMODEL_API GeneratorPVWatts : public Generator
  {
   public:
    explicit GeneratorPVWatts(const Model& model);

    /** Throws, without leaving the generator in the model, when the DC system capacity is not valid. */
    GeneratorPVWatts(const Model& model, double dcSystemCapacity);

    /** Throws, without leaving the generator in the model, when the surface or the DC system capacity is not valid. */
    GeneratorPVWatts(const Model& model, const PlanarSurface& surface, double dcSystemCapacity);

    virtual ~GeneratorPVWatts() override = default;
    GeneratorPVWatts(const GeneratorPVWatts& other) = default;
    GeneratorPVWatts(GeneratorPVWatts&& other) = default;
    GeneratorPVWatts& operator=(const GeneratorPVWatts&) = default;
    GeneratorPVWatts& operator=(GeneratorPVWatts&&) = default;

    static IddObjectType iddObjectType();

    static std::vector<std::string> pvWattsVersionValues();
    static std::vector<std::string> moduleTypeValues();
    static std::vector<std::string> arrayTypeValues();

    std::string pvWattsVersion() const;

    double dcSystemCapacity() const;
    bool setDCSystemCapacity(double dcSystemCapacity);

    std::string moduleType() const;
    bool isModuleTypeDefaulted() const;
    bool setModuleType(const std::string& moduleType);
    void resetModuleType();

    std::string arrayType() const;
    bool isArrayTypeDefaulted() const;
    bool setArrayType(const std::string& arrayType);
    void resetArrayType();

    double systemLosses() const;
    bool isSystemLossesDefaulted() const;
    bool setSystemLosses(double systemLosses);
    void resetSystemLosses();

    double tiltAngle() const;
    bool isTiltAngleDefaulted() const;
    bool setTiltAngle(double tiltAngle);
    void resetTiltAngle();

    double azimuthAngle() const;
    bool isAzimuthAngleDefaulted() const;
    bool setAzimuthAngle(double azimuthAngle);
    void resetAzimuthAngle();

    double groundCoverageRatio() const;
    bool isGroundCoverageRatioDefaulted() const;
    bool setGroundCoverageRatio(double groundCoverageRatio);
    void resetGroundCoverageRatio();

    boost::optional<PlanarSurface> surface() const;
    // Only a Surface is accepted
    bool setSurface(const PlanarSurface& surface);
    void resetSurface();

   protected:
    using ImplType = detail::GeneratorPVWatts_Impl;

    friend class Model;
    friend class openstudio::IdfObject;
    friend class openstudio::detail::IdfObject_Impl;

    explicit GeneratorPVWatts(std::shared_ptr<detail::GeneratorPVWatts_Impl> impl);
  };

}  // namespace epmodel
}  // namespace openstudio

#endif
