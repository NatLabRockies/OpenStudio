/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_OTHEREQUIPMENTDEFINITION_IMPL_HPP
#define EPMODEL_OTHEREQUIPMENTDEFINITION_IMPL_HPP

#include "EPModelAPI.hpp"
#include "SpaceLoadDefinition_Impl.hpp"

#include <boost/optional.hpp>

#include <string>

namespace openstudio {
namespace epmodel {
  namespace detail {

    struct LoadContext;

    class EPMODEL_API OtherEquipmentDefinition_Impl : public SpaceLoadDefinition_Impl
    {
     public:
      using SpaceLoadDefinition_Impl::SpaceLoadDefinition_Impl;
      virtual ~OtherEquipmentDefinition_Impl() override = default;

      std::string designLevelCalculationMethod() const;
      bool setDesignLevelCalculationMethod(const std::string& method, double floorArea, double numPeople);

      boost::optional<double> designLevel() const;
      bool setDesignLevel(double designLevel);

      boost::optional<double> wattsperSpaceFloorArea() const;
      bool setWattsperSpaceFloorArea(double wattsperSpaceFloorArea);

      boost::optional<double> wattsperPerson() const;
      bool setWattsperPerson(double wattsperPerson);

      double fractionLatent() const;
      bool isFractionLatentDefaulted() const;
      bool setFractionLatent(double fractionLatent);
      void resetFractionLatent();

      double fractionRadiant() const;
      bool isFractionRadiantDefaulted() const;
      bool setFractionRadiant(double fractionRadiant);
      void resetFractionRadiant();

      double fractionLost() const;
      bool isFractionLostDefaulted() const;
      bool setFractionLost(double fractionLost);
      void resetFractionLost();

      double carbonDioxideGenerationRate() const;
      bool isCarbonDioxideGenerationRateDefaulted() const;
      bool setCarbonDioxideGenerationRate(double carbonDioxideGenerationRate);
      void resetCarbonDioxideGenerationRate();

      double getDesignLevel(double floorArea, double numPeople) const;
      double getPowerPerFloorArea(double floorArea, double numPeople) const;
      double getPowerPerPerson(double floorArea, double numPeople) const;

     protected:
      void doCanonicalize(LoadContext& context) override;

     private:
      bool isDesignLevelMethod() const;
      bool isPowerPerFloorAreaMethod() const;
      bool isPowerPerPersonMethod() const;

      REGISTER_LOGGER("openstudio.epmodel.OtherEquipmentDefinition");
    };

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio

#endif
