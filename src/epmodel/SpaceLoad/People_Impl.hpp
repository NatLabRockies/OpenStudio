/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_PEOPLE_IMPL_HPP
#define EPMODEL_PEOPLE_IMPL_HPP

#include "SpaceLoad_Impl.hpp"

#include <vector>

namespace openstudio {
namespace epmodel {

  namespace detail {

    class EPMODEL_API People_Impl : public SpaceLoad_Impl
    {
     public:
      using SpaceLoad_Impl::SpaceLoad_Impl;
      virtual ~People_Impl() override = default;

      const std::vector<std::string>& outputVariableNames() const override;

      std::string clothingInsulationCalculationMethod() const;
      bool setClothingInsulationCalculationMethod(const std::string& clothingInsulationCalculationMethod);
      std::vector<std::string> clothingInsulationCalculationMethodValues() const;

      double coldStressTemperatureThreshold() const;
      bool isColdStressTemperatureThresholdDefaulted() const;
      bool setColdStressTemperatureThreshold(double coldStressTemperatureThreshold);
      void resetColdStressTemperatureThreshold();

      double heatStressTemperatureThreshold() const;
      bool isHeatStressTemperatureThresholdDefaulted() const;
      bool setHeatStressTemperatureThreshold(double heatStressTemperatureThreshold);
      void resetHeatStressTemperatureThreshold();

      bool setMultiplier(double multiplier);
      void resetMultiplier();

     protected:
      unsigned parentIndex() const override;
    };

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio

#endif
