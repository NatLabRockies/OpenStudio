/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_DISTRICTHEATINGWATER_IMPL_HPP
#define EPMODEL_DISTRICTHEATINGWATER_IMPL_HPP

#include "StraightComponent/StraightComponent_Impl.hpp"

namespace openstudio {
namespace epmodel {

  class Node;
  class Schedule;

  namespace detail {

    class EPMODEL_API DistrictHeatingWater_Impl : public StraightComponent_Impl
    {
     public:
      using StraightComponent_Impl::StraightComponent_Impl;
      virtual ~DistrictHeatingWater_Impl() override = default;

      const std::vector<std::string>& outputVariableNames() const override;

      unsigned inletPort() const override;
      unsigned outletPort() const override;
      bool addToNode(Node& node) override;

      boost::optional<double> nominalCapacity() const;
      Schedule capacityFractionSchedule() const;
      bool setNominalCapacity(double nominalCapacity);
      bool setCapacityFractionSchedule(Schedule& schedule);
      void autosizeNominalCapacity();
      bool isNominalCapacityAutosized() const;
      boost::optional<double> autosizedNominalCapacity() const;
    };

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio

#endif
