/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_FANZONEEXHAUST_IMPL_HPP
#define EPMODEL_FANZONEEXHAUST_IMPL_HPP

#include "ZoneHVACComponent_Impl.hpp"

#include <string>
#include <vector>

namespace openstudio {
namespace epmodel {

  class ThermalZone;
  class Schedule;

  namespace detail {

    class EPMODEL_API FanZoneExhaust_Impl : public ZoneHVACComponent_Impl
    {
     public:
      using ZoneHVACComponent_Impl::ZoneHVACComponent_Impl;
      virtual ~FanZoneExhaust_Impl() override = default;

      const std::vector<std::string>& outputVariableNames() const override;

      bool addToThermalZone(ThermalZone& thermalZone) override;
      void removeFromThermalZone() override;
      unsigned inletPort() const override;
      unsigned outletPort() const override;

      std::vector<std::string> systemAvailabilityManagerCouplingModeValues() const;

      boost::optional<Schedule> availabilitySchedule() const;
      bool setAvailabilitySchedule(Schedule& schedule);
      void resetAvailabilitySchedule();

      double fanTotalEfficiency() const;
      bool setFanTotalEfficiency(double fanTotalEfficiency);

      double pressureRise() const;
      bool setPressureRise(double pressureRise);

      boost::optional<double> maximumFlowRate() const;
      bool setMaximumFlowRate(double maximumFlowRate);
      void resetMaximumFlowRate();

      std::string endUseSubcategory() const;
      bool setEndUseSubcategory(const std::string& endUseSubcategory);

      boost::optional<Schedule> flowFractionSchedule() const;
      bool setFlowFractionSchedule(Schedule& schedule);
      void resetFlowFractionSchedule();

      std::string systemAvailabilityManagerCouplingMode() const;
      bool setSystemAvailabilityManagerCouplingMode(const std::string& systemAvailabilityManagerCouplingMode);

      boost::optional<Schedule> minimumZoneTemperatureLimitSchedule() const;
      bool setMinimumZoneTemperatureLimitSchedule(Schedule& schedule);
      void resetMinimumZoneTemperatureLimitSchedule();

      boost::optional<Schedule> balancedExhaustFractionSchedule() const;
      bool setBalancedExhaustFractionSchedule(Schedule& schedule);
      void resetBalancedExhaustFractionSchedule();
    };

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio

#endif
