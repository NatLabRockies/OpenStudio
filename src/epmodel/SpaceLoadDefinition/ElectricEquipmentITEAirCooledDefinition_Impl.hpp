/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_ELECTRICEQUIPMENTITEAIRCOOLEDDEFINITION_IMPL_HPP
#define EPMODEL_ELECTRICEQUIPMENTITEAIRCOOLEDDEFINITION_IMPL_HPP

#include "EPModelAPI.hpp"
#include "SpaceLoadDefinition_Impl.hpp"

#include <boost/optional.hpp>

#include <string>

namespace openstudio {
namespace epmodel {

  class Curve;
  class Schedule;

  namespace detail {

    struct LoadContext;

    class EPMODEL_API ElectricEquipmentITEAirCooledDefinition_Impl : public SpaceLoadDefinition_Impl
    {
     public:
      using SpaceLoadDefinition_Impl::SpaceLoadDefinition_Impl;
      virtual ~ElectricEquipmentITEAirCooledDefinition_Impl() override = default;

      std::string airFlowCalculationMethod() const;
      bool setAirFlowCalculationMethod(const std::string& airFlowCalculationMethod);

      std::string designPowerInputCalculationMethod() const;
      bool setDesignPowerInputCalculationMethod(const std::string& designPowerInputCalculationMethod, double floorArea);

      boost::optional<double> designLevel() const;
      bool setDesignLevel(double designLevel);

      boost::optional<double> wattsperSpaceFloorArea() const;
      bool setWattsperSpaceFloorArea(double wattsperSpaceFloorArea);

      Curve cPUPowerInputFunctionofLoadingandAirTemperatureCurve() const;
      bool setCPUPowerInputFunctionofLoadingandAirTemperatureCurve(const Curve& curve);

      double designFanPowerInputFraction() const;
      bool isDesignFanPowerInputFractionDefaulted() const;
      bool setDesignFanPowerInputFraction(double designFanPowerInputFraction);
      void resetDesignFanPowerInputFraction();

      boost::optional<double> designFanAirFlowRateperPowerInput() const;
      bool setDesignFanAirFlowRateperPowerInput(double designFanAirFlowRateperPowerInput);

      Curve airFlowFunctionofLoadingandAirTemperatureCurve() const;
      bool setAirFlowFunctionofLoadingandAirTemperatureCurve(const Curve& curve);

      Curve fanPowerInputFunctionofFlowCurve() const;
      bool setFanPowerInputFunctionofFlowCurve(const Curve& curve);

      double designEnteringAirTemperature() const;
      bool isDesignEnteringAirTemperatureDefaulted() const;
      bool setDesignEnteringAirTemperature(double designEnteringAirTemperature);
      void resetDesignEnteringAirTemperature();

      std::string environmentalClass() const;
      bool setEnvironmentalClass(const std::string& environmentalClass);

      std::string airInletConnectionType() const;
      bool setAirInletConnectionType(const std::string& airInletConnectionType);

      double designRecirculationFraction() const;
      bool isDesignRecirculationFractionDefaulted() const;
      bool setDesignRecirculationFraction(double designRecirculationFraction);
      void resetDesignRecirculationFraction();

      boost::optional<Curve> recirculationFunctionofLoadingandSupplyTemperatureCurve() const;
      bool setRecirculationFunctionofLoadingandSupplyTemperatureCurve(const Curve& curve);
      void resetRecirculationFunctionofLoadingandSupplyTemperatureCurve();

      double designElectricPowerSupplyEfficiency() const;
      bool isDesignElectricPowerSupplyEfficiencyDefaulted() const;
      bool setDesignElectricPowerSupplyEfficiency(double designElectricPowerSupplyEfficiency);
      void resetDesignElectricPowerSupplyEfficiency();

      boost::optional<Curve> electricPowerSupplyEfficiencyFunctionofPartLoadRatioCurve() const;
      bool setElectricPowerSupplyEfficiencyFunctionofPartLoadRatioCurve(const Curve& curve);
      void resetElectricPowerSupplyEfficiencyFunctionofPartLoadRatioCurve();

      double fractionofElectricPowerSupplyLossestoZone() const;
      bool isFractionofElectricPowerSupplyLossestoZoneDefaulted() const;
      bool setFractionofElectricPowerSupplyLossestoZone(double fractionofElectricPowerSupplyLossestoZone);
      void resetFractionofElectricPowerSupplyLossestoZone();

      boost::optional<double> supplyTemperatureDifference() const;
      bool isSupplyTemperatureDifferenceDefaulted() const;
      bool setSupplyTemperatureDifference(double supplyTemperatureDifference);
      void resetSupplyTemperatureDifference();

      boost::optional<Schedule> supplyTemperatureDifferenceSchedule() const;
      bool setSupplyTemperatureDifferenceSchedule(Schedule& schedule);
      void resetSupplyTemperatureDifferenceSchedule();

      boost::optional<double> returnTemperatureDifference() const;
      bool isReturnTemperatureDifferenceDefaulted() const;
      bool setReturnTemperatureDifference(double returnTemperatureDifference);
      void resetReturnTemperatureDifference();

      boost::optional<Schedule> returnTemperatureDifferenceSchedule() const;
      bool setReturnTemperatureDifferenceSchedule(Schedule& schedule);
      void resetReturnTemperatureDifferenceSchedule();

      double getDesignLevel(double floorArea) const;
      double getPowerPerFloorArea(double floorArea) const;

     protected:
      void doCanonicalize(LoadContext& context) override;

     private:
      boost::optional<Curve> optionalCurve(unsigned fieldIndex) const;

      REGISTER_LOGGER("openstudio.epmodel.ElectricEquipmentITEAirCooledDefinition");
    };

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio

#endif
