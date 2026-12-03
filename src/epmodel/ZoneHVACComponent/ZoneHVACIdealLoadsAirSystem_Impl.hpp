/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_ZONEHVACIDEALLOADSAIRSYSTEM_IMPL_HPP
#define EPMODEL_ZONEHVACIDEALLOADSAIRSYSTEM_IMPL_HPP

#include "ZoneHVACComponent_Impl.hpp"

#include <boost/optional.hpp>
#include <string>

namespace openstudio {
namespace epmodel {

  class DesignSpecificationOutdoorAir;
  class Schedule;

  namespace detail {

    class EPMODEL_API ZoneHVACIdealLoadsAirSystem_Impl : public ZoneHVACComponent_Impl
    {
     public:
      using ZoneHVACComponent_Impl::ZoneHVACComponent_Impl;
      virtual ~ZoneHVACIdealLoadsAirSystem_Impl() override = default;

      const std::vector<std::string>& outputVariableNames() const override;

      unsigned inletPort() const override;
      unsigned outletPort() const override;

      boost::optional<Schedule> availabilitySchedule() const;
      bool setAvailabilitySchedule(Schedule& availabilitySchedule);
      void resetAvailabilitySchedule();

      double maximumHeatingSupplyAirTemperature() const;
      bool isMaximumHeatingSupplyAirTemperatureDefaulted() const;
      bool setMaximumHeatingSupplyAirTemperature(double maximumHeatingSupplyAirTemperature);
      void resetMaximumHeatingSupplyAirTemperature();

      double minimumCoolingSupplyAirTemperature() const;
      bool isMinimumCoolingSupplyAirTemperatureDefaulted() const;
      bool setMinimumCoolingSupplyAirTemperature(double minimumCoolingSupplyAirTemperature);
      void resetMinimumCoolingSupplyAirTemperature();

      double maximumHeatingSupplyAirHumidityRatio() const;
      bool isMaximumHeatingSupplyAirHumidityRatioDefaulted() const;
      bool setMaximumHeatingSupplyAirHumidityRatio(double maximumHeatingSupplyAirHumidityRatio);
      void resetMaximumHeatingSupplyAirHumidityRatio();

      double minimumCoolingSupplyAirHumidityRatio() const;
      bool isMinimumCoolingSupplyAirHumidityRatioDefaulted() const;
      bool setMinimumCoolingSupplyAirHumidityRatio(double minimumCoolingSupplyAirHumidityRatio);
      void resetMinimumCoolingSupplyAirHumidityRatio();

      std::string heatingLimit() const;
      bool isHeatingLimitDefaulted() const;
      bool setHeatingLimit(const std::string& heatingLimit);
      void resetHeatingLimit();

      boost::optional<double> maximumHeatingAirFlowRate() const;
      bool isMaximumHeatingAirFlowRateAutosized() const;
      bool setMaximumHeatingAirFlowRate(double maximumHeatingAirFlowRate);
      void resetMaximumHeatingAirFlowRate();
      void autosizeMaximumHeatingAirFlowRate();
      boost::optional<double> autosizedMaximumHeatingAirFlowRate() const;

      boost::optional<double> maximumSensibleHeatingCapacity() const;
      bool isMaximumSensibleHeatingCapacityAutosized() const;
      bool setMaximumSensibleHeatingCapacity(double maximumSensibleHeatingCapacity);
      void resetMaximumSensibleHeatingCapacity();
      void autosizeMaximumSensibleHeatingCapacity();
      boost::optional<double> autosizedMaximumSensibleHeatingCapacity() const;

      std::string coolingLimit() const;
      bool isCoolingLimitDefaulted() const;
      bool setCoolingLimit(const std::string& coolingLimit);
      void resetCoolingLimit();

      boost::optional<double> maximumCoolingAirFlowRate() const;
      bool isMaximumCoolingAirFlowRateAutosized() const;
      bool setMaximumCoolingAirFlowRate(double maximumCoolingAirFlowRate);
      void resetMaximumCoolingAirFlowRate();
      void autosizeMaximumCoolingAirFlowRate();
      boost::optional<double> autosizedMaximumCoolingAirFlowRate() const;

      boost::optional<double> maximumTotalCoolingCapacity() const;
      bool isMaximumTotalCoolingCapacityAutosized() const;
      bool setMaximumTotalCoolingCapacity(double maximumTotalCoolingCapacity);
      void resetMaximumTotalCoolingCapacity();
      void autosizeMaximumTotalCoolingCapacity();
      boost::optional<double> autosizedMaximumTotalCoolingCapacity() const;

      boost::optional<Schedule> heatingAvailabilitySchedule() const;
      bool setHeatingAvailabilitySchedule(Schedule& heatingAvailabilitySchedule);
      void resetHeatingAvailabilitySchedule();

      boost::optional<Schedule> coolingAvailabilitySchedule() const;
      bool setCoolingAvailabilitySchedule(Schedule& coolingAvailabilitySchedule);
      void resetCoolingAvailabilitySchedule();

      std::string dehumidificationControlType() const;
      bool isDehumidificationControlTypeDefaulted() const;
      bool setDehumidificationControlType(const std::string& dehumidificationControlType);
      void resetDehumidificationControlType();

      double coolingSensibleHeatRatio() const;
      bool isCoolingSensibleHeatRatioDefaulted() const;
      bool setCoolingSensibleHeatRatio(double coolingSensibleHeatRatio);
      void resetCoolingSensibleHeatRatio();

      std::string humidificationControlType() const;
      bool isHumidificationControlTypeDefaulted() const;
      bool setHumidificationControlType(const std::string& humidificationControlType);
      void resetHumidificationControlType();

      boost::optional<DesignSpecificationOutdoorAir> designSpecificationOutdoorAirObject() const;
      bool setDesignSpecificationOutdoorAirObject(const DesignSpecificationOutdoorAir& designSpecificationOutdoorAir);
      void resetDesignSpecificationOutdoorAirObject();

      std::string demandControlledVentilationType() const;
      bool isDemandControlledVentilationTypeDefaulted() const;
      bool setDemandControlledVentilationType(const std::string& demandControlledVentilationType);
      void resetDemandControlledVentilationType();

      std::string outdoorAirEconomizerType() const;
      bool isOutdoorAirEconomizerTypeDefaulted() const;
      bool setOutdoorAirEconomizerType(const std::string& outdoorAirEconomizerType);
      void resetOutdoorAirEconomizerType();

      std::string heatRecoveryType() const;
      bool isHeatRecoveryTypeDefaulted() const;
      bool setHeatRecoveryType(const std::string& heatRecoveryType);
      void resetHeatRecoveryType();

      double sensibleHeatRecoveryEffectiveness() const;
      bool isSensibleHeatRecoveryEffectivenessDefaulted() const;
      bool setSensibleHeatRecoveryEffectiveness(double sensibleHeatRecoveryEffectiveness);
      void resetSensibleHeatRecoveryEffectiveness();

      double latentHeatRecoveryEffectiveness() const;
      bool isLatentHeatRecoveryEffectivenessDefaulted() const;
      bool setLatentHeatRecoveryEffectiveness(double latentHeatRecoveryEffectiveness);
      void resetLatentHeatRecoveryEffectiveness();

      boost::optional<Schedule> heatingFuelEfficiencySchedule() const;
      bool setHeatingFuelEfficiencySchedule(Schedule& heatingFuelEfficiencySchedule);
      void resetHeatingFuelEfficiencySchedule();

      std::string heatingFuelType() const;
      bool setHeatingFuelType(const std::string& heatingFuelType);

      boost::optional<Schedule> coolingFuelEfficiencySchedule() const;
      bool setCoolingFuelEfficiencySchedule(Schedule& coolingFuelEfficiencySchedule);
      void resetCoolingFuelEfficiencySchedule();

      std::string coolingFuelType() const;
      bool setCoolingFuelType(const std::string& coolingFuelType);
    };

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio

#endif
