/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_COILHEATINGELECTRIC_IMPL_HPP
#define EPMODEL_COILHEATINGELECTRIC_IMPL_HPP

#include "StraightComponent/StraightComponent_Impl.hpp"

namespace openstudio {
namespace epmodel {
  class Node;
  class Schedule;
  namespace detail {

    class EPMODEL_API CoilHeatingElectric_Impl : public StraightComponent_Impl
    {
     public:
      using StraightComponent_Impl::StraightComponent_Impl;
      virtual ~CoilHeatingElectric_Impl() override = default;

      const std::vector<std::string>& outputVariableNames() const override;

      unsigned inletPort() const override;
      unsigned outletPort() const override;

      bool addToNode(Node& node) override;

      Schedule availabilitySchedule() const;
      bool setAvailabilitySchedule(Schedule& schedule);

      boost::optional<Node> temperatureSetpointNode() const;
      bool setTemperatureSetpointNode(Node& temperatureSetpointNode);
      void resetTemperatureSetpointNode();

      double efficiency() const;
      bool isEfficiencyDefaulted() const;
      bool setEfficiency(double efficiency);
      void resetEfficiency();

      boost::optional<double> nominalCapacity() const;
      bool isNominalCapacityDefaulted() const;
      bool isNominalCapacityAutosized() const;
      bool setNominalCapacity(double nominalCapacity);
      void resetNominalCapacity();
      void autosizeNominalCapacity();
      boost::optional<double> autosizedNominalCapacity() const;

      void doCanonicalize(LoadContext& context) override;
    };

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio

#endif
