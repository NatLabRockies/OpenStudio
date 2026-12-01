/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_PEOPLEDEFINITION_IMPL_HPP
#define EPMODEL_PEOPLEDEFINITION_IMPL_HPP

#include "EPModelAPI.hpp"
#include "SpaceLoadDefinition_Impl.hpp"

#include <boost/optional.hpp>

#include <string>
#include <vector>

namespace openstudio {
namespace epmodel {
  namespace detail {

    struct LoadContext;

    class EPMODEL_API PeopleDefinition_Impl : public SpaceLoadDefinition_Impl
    {
     public:
      using SpaceLoadDefinition_Impl::SpaceLoadDefinition_Impl;
      virtual ~PeopleDefinition_Impl() override = default;

      std::string numberofPeopleCalculationMethod() const;
      bool setNumberOfPeopleCalculationMethod(const std::string& method, double floorArea);

      boost::optional<double> numberofPeople() const;
      bool setNumberofPeople(double numberofPeople);

      boost::optional<double> peopleperSpaceFloorArea() const;
      bool setPeopleperSpaceFloorArea(double peopleperSpaceFloorArea);

      boost::optional<double> spaceFloorAreaperPerson() const;
      bool setSpaceFloorAreaperPerson(double spaceFloorAreaperPerson);

      double fractionRadiant() const;
      bool setFractionRadiant(double fractionRadiant);

      boost::optional<double> sensibleHeatFraction() const;
      bool isSensibleHeatFractionDefaulted() const;
      bool isSensibleHeatFractionAutocalculated() const;
      bool setSensibleHeatFraction(double sensibleHeatFraction);
      void resetSensibleHeatFraction();
      void autocalculateSensibleHeatFraction();

      double carbonDioxideGenerationRate() const;
      bool isCarbonDioxideGenerationRateDefaulted() const;
      bool setCarbonDioxideGenerationRate(double carbonDioxideGenerationRate);
      void resetCarbonDioxideGenerationRate();

      bool enableASHRAE55ComfortWarnings() const;
      bool isEnableASHRAE55ComfortWarningsDefaulted() const;
      bool setEnableASHRAE55ComfortWarnings(bool enableASHRAE55ComfortWarnings);
      void resetEnableASHRAE55ComfortWarnings();

      std::string meanRadiantTemperatureCalculationType() const;
      bool isMeanRadiantTemperatureCalculationTypeDefaulted() const;
      bool setMeanRadiantTemperatureCalculationType(const std::string& meanRadiantTemperatureCalculationType);
      void resetMeanRadiantTemperatureCalculationType();

      boost::optional<std::string> getThermalComfortModelType(int i) const;
      int numThermalComfortModelTypes() const;
      bool pushThermalComfortModelType(const std::string& thermalComfortModelType);
      bool setThermalComfortModelType(int i, const std::string& thermalComfortModelType);
      bool eraseThermalComfortModelType(int i);

      double getNumberOfPeople(double floorArea) const;
      double getPeoplePerFloorArea(double floorArea) const;
      double getFloorAreaPerPerson(double floorArea) const;

     protected:
      void doCanonicalize(LoadContext& context) override;

     private:
      /** The non-blank thermal comfort model types, in field order. */
      std::vector<std::string> thermalComfortModelTypes() const;
      /** Writes types packed into the leading thermal comfort model type fields and blanks the rest. */
      bool setThermalComfortModelTypes(const std::vector<std::string>& types);

      REGISTER_LOGGER("openstudio.epmodel.PeopleDefinition");
    };

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio

#endif
