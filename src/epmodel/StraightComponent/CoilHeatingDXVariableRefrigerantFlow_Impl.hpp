/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_COILHEATINGDXVARIABLEREFRIGERANTFLOW_IMPL_HPP
#define EPMODEL_COILHEATINGDXVARIABLEREFRIGERANTFLOW_IMPL_HPP

#include "StraightComponent/StraightComponent_Impl.hpp"

namespace openstudio {
namespace epmodel {

  class Curve;
  class Schedule;

  namespace detail {

    class EPMODEL_API CoilHeatingDXVariableRefrigerantFlow_Impl : public StraightComponent_Impl
    {
     public:
      using StraightComponent_Impl::StraightComponent_Impl;
      virtual ~CoilHeatingDXVariableRefrigerantFlow_Impl() override = default;

      const std::vector<std::string>& outputVariableNames() const override;

      unsigned inletPort() const override;
      unsigned outletPort() const override;
      bool addToNode(Node& node) override;

      Schedule availabilitySchedule() const;
      bool setAvailabilitySchedule(Schedule& schedule);

      boost::optional<double> ratedTotalHeatingCapacity() const;
      bool setRatedTotalHeatingCapacity(double ratedTotalHeatingCapacity);
      bool isRatedTotalHeatingCapacityAutosized() const;
      void autosizeRatedTotalHeatingCapacity();

      boost::optional<double> ratedAirFlowRate() const;
      bool setRatedAirFlowRate(double ratedAirFlowRate);
      bool isRatedAirFlowRateAutosized() const;
      void autosizeRatedAirFlowRate();

      Curve heatingCapacityRatioModifierFunctionofTemperatureCurve() const;
      bool setHeatingCapacityRatioModifierFunctionofTemperatureCurve(const Curve& curve);

      Curve heatingCapacityModifierFunctionofFlowFractionCurve() const;
      bool setHeatingCapacityModifierFunctionofFlowFractionCurve(const Curve& curve);

      std::vector<ModelObject> children() const override;
    };

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio

#endif
