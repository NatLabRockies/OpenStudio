/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_LIGHTSDEFINITION_HPP
#define EPMODEL_LIGHTSDEFINITION_HPP

#include "EPModelAPI.hpp"
#include "SpaceLoadDefinition.hpp"

#include <utilities/idd/IddEnums.hxx>

#include <boost/optional.hpp>

#include <memory>
#include <string>
#include <vector>

namespace openstudio {
namespace epmodel {

  class Model;

  namespace detail {
    class LightsDefinition_Impl;
  }

  /** \brief Defines the design level and heat gain fractions of lights, shared by one or more LightsInstance objects.
   *
   * \par EnergyPlus object
   * \epobject{group-internal-gains-people-lights-other.html#lightsdefinition,Lights:Definition}
   *
   * \par Important behavior
   * Setting a lighting level, a power per floor area, or a power per person also selects the matching design level calculation
   * method and clears the other two values. Loading fills a blank value for the selected method with zero.
   *
   * \par OpenStudio Model API
   * The corresponding OpenStudio Model class is <code>openstudio::model::LightsDefinition</code>.
   * <b>Changed:</b> the return air, radiant, and visible fraction setters reject values that would make the three fractions
   * sum to more than 1, which EnergyPlus treats as a severe error.
   * <b>Not yet available:</b> the life-cycle cost, EMS actuator, and EMS internal variable methods.
   *
   * \par Known limitations
   * No known EPModel-specific limitations.
   */
  class EPMODEL_API LightsDefinition : public SpaceLoadDefinition
  {
   public:
    explicit LightsDefinition(const Model& model);

    virtual ~LightsDefinition() override = default;
    LightsDefinition(const LightsDefinition& other) = default;
    LightsDefinition(LightsDefinition&& other) = default;
    LightsDefinition& operator=(const LightsDefinition&) = default;
    LightsDefinition& operator=(LightsDefinition&&) = default;

    static IddObjectType iddObjectType();

    static std::vector<std::string> validDesignLevelCalculationMethodValues();

    std::string designLevelCalculationMethod() const;
    /** If method is a valid design level calculation method, changes this definition to an equivalent power level, under
     *  the assumptions of floorArea (m^2) and numPeople. */
    bool setDesignLevelCalculationMethod(const std::string& method, double floorArea, double numPeople);

    boost::optional<double> lightingLevel() const;
    /** Also sets designLevelCalculationMethod accordingly. */
    bool setLightingLevel(double lightingLevel);

    boost::optional<double> wattsperSpaceFloorArea() const;
    /** Also sets designLevelCalculationMethod accordingly. */
    bool setWattsperSpaceFloorArea(double wattsperSpaceFloorArea);

    boost::optional<double> wattsperPerson() const;
    /** Also sets designLevelCalculationMethod accordingly. */
    bool setWattsperPerson(double wattsperPerson);

    double returnAirFraction() const;
    bool isReturnAirFractionDefaulted() const;
    bool setReturnAirFraction(double returnAirFraction);
    void resetReturnAirFraction();

    double fractionRadiant() const;
    bool isFractionRadiantDefaulted() const;
    bool setFractionRadiant(double fractionRadiant);
    void resetFractionRadiant();

    double fractionVisible() const;
    bool isFractionVisibleDefaulted() const;
    bool setFractionVisible(double fractionVisible);
    void resetFractionVisible();

    bool returnAirFractionCalculatedfromPlenumTemperature() const;
    bool isReturnAirFractionCalculatedfromPlenumTemperatureDefaulted() const;
    bool setReturnAirFractionCalculatedfromPlenumTemperature(bool returnAirFractionCalculatedfromPlenumTemperature);
    void resetReturnAirFractionCalculatedfromPlenumTemperature();

    double returnAirFractionFunctionofPlenumTemperatureCoefficient1() const;
    bool isReturnAirFractionFunctionofPlenumTemperatureCoefficient1Defaulted() const;
    bool setReturnAirFractionFunctionofPlenumTemperatureCoefficient1(double returnAirFractionFunctionofPlenumTemperatureCoefficient1);
    void resetReturnAirFractionFunctionofPlenumTemperatureCoefficient1();

    double returnAirFractionFunctionofPlenumTemperatureCoefficient2() const;
    bool isReturnAirFractionFunctionofPlenumTemperatureCoefficient2Defaulted() const;
    bool setReturnAirFractionFunctionofPlenumTemperatureCoefficient2(double returnAirFractionFunctionofPlenumTemperatureCoefficient2);
    void resetReturnAirFractionFunctionofPlenumTemperatureCoefficient2();

    /** Returns the design level represented by this definition, assuming floorArea (m^2) and numPeople. */
    double getLightingPower(double floorArea, double numPeople) const;

    /** Returns the watts/m^2 represented by this definition, assuming floorArea (m^2) and numPeople. */
    double getPowerPerFloorArea(double floorArea, double numPeople) const;

    /** Returns the watts/person represented by this definition, assuming floorArea (m^2) and numPeople. */
    double getPowerPerPerson(double floorArea, double numPeople) const;

   protected:
    using ImplType = detail::LightsDefinition_Impl;

    friend class Model;
    friend class openstudio::IdfObject;
    friend class openstudio::detail::IdfObject_Impl;

    explicit LightsDefinition(std::shared_ptr<detail::LightsDefinition_Impl> impl);
  };

}  // namespace epmodel
}  // namespace openstudio

#endif
