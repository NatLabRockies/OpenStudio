/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_AVAILABILITYMANAGERSCHEDULEDOFF_IMPL_HPP
#define EPMODEL_AVAILABILITYMANAGERSCHEDULEDOFF_IMPL_HPP

#include "AvailabilityManager/AvailabilityManager_Impl.hpp"

namespace openstudio {
namespace epmodel {

  class Schedule;

  namespace detail {

    class EPMODEL_API AvailabilityManagerScheduledOff_Impl : public AvailabilityManager_Impl
    {
     public:
      using AvailabilityManager_Impl::AvailabilityManager_Impl;
      virtual ~AvailabilityManagerScheduledOff_Impl() override = default;

      const std::vector<std::string>& outputVariableNames() const override;

      openstudio::epmodel::Schedule schedule() const;
      bool setSchedule(openstudio::epmodel::Schedule& schedule);
      void doCanonicalize(LoadContext& context) override;
    };

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio

#endif
