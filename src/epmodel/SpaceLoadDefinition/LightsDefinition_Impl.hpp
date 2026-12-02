/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_LIGHTSDEFINITION_IMPL_HPP
#define EPMODEL_LIGHTSDEFINITION_IMPL_HPP

#include "EPModelAPI.hpp"
#include "SpaceLoadDefinition_Impl.hpp"

#include <boost/optional.hpp>

#include <string>

namespace openstudio {
namespace epmodel {
  namespace detail {

    struct LoadContext;

    class EPMODEL_API LightsDefinition_Impl : public SpaceLoadDefinition_Impl
    {
     public:
      using SpaceLoadDefinition_Impl::SpaceLoadDefinition_Impl;
      virtual ~LightsDefinition_Impl() override = default;

      std::string designLevelCalculationMethod() const;
      bool setDesignLevelCalculationMethod(const std::string& method, double floorArea, double numPeople);

      boost::optional<double> lightingLevel() const;
      bool setLightingLevel(double lightingLevel);

      boost::optional<double> wattsperSpaceFloorArea() const;
      bool setWattsperSpaceFloorArea(double wattsperSpaceFloorArea);

      boost::optional<double> wattsperPerson() const;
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

      double getLightingPower(double floorArea, double numPeople) const;
      double getPowerPerFloorArea(double floorArea, double numPeople) const;
      double getPowerPerPerson(double floorArea, double numPeople) const;

     protected:
      void doCanonicalize(LoadContext& context) override;

     private:
      REGISTER_LOGGER("openstudio.epmodel.LightsDefinition");
    };

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio

#endif
