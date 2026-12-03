/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "AvailabilityManager/AvailabilityManagerScheduled.hpp"
#include "AvailabilityManager/AvailabilityManagerScheduled_Impl.hpp"

#include "Model.hpp"
#include "Schedule/Schedule.hpp"
#include "Schedule/Schedule_Impl.hpp"
#include "Schedule/ScheduleConstant.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/idd/IddEnums.hxx>
#include <utilities/idd/AvailabilityManager_Scheduled_FieldEnums.hxx>

namespace openstudio {
namespace epmodel {

  AvailabilityManagerScheduled::AvailabilityManagerScheduled(const Model& model)
    : AvailabilityManager(AvailabilityManagerScheduled::iddObjectType(), model) {
    auto impl = getImpl<detail::AvailabilityManagerScheduled_Impl>();
    OS_ASSERT(impl);
    // Like Model: share the model's always-on schedule rather than creating a new constant schedule for each manager
    auto schedule = model.alwaysOnDiscreteSchedule();
    OS_ASSERT(setSchedule(schedule));
  }

  AvailabilityManagerScheduled::AvailabilityManagerScheduled(std::shared_ptr<detail::AvailabilityManagerScheduled_Impl> impl)
    : AvailabilityManager(std::move(impl)) {}

  IddObjectType AvailabilityManagerScheduled::iddObjectType() {
    return IddObjectType::AvailabilityManager_Scheduled;
  }

  Schedule AvailabilityManagerScheduled::schedule() const {
    return getImpl<detail::AvailabilityManagerScheduled_Impl>()->schedule();
  }

  bool AvailabilityManagerScheduled::setSchedule(Schedule& schedule) {
    return getImpl<detail::AvailabilityManagerScheduled_Impl>()->setSchedule(schedule);
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    const std::vector<std::string>& AvailabilityManagerScheduled_Impl::outputVariableNames() const {
      static const std::vector<std::string> result{"Availability Manager Scheduled Control Status"};
      return result;
    }

    openstudio::epmodel::Schedule AvailabilityManagerScheduled_Impl::schedule() const {
      auto schedule =
        getObject<ModelObject>().getModelObjectTarget<openstudio::epmodel::Schedule>(openstudio::AvailabilityManager_ScheduledFields::ScheduleName);
      OS_ASSERT(schedule);
      return *schedule;
    }

    bool AvailabilityManagerScheduled_Impl::setSchedule(openstudio::epmodel::Schedule& schedule) {
      return ModelObject_Impl::setSchedule(openstudio::AvailabilityManager_ScheduledFields::ScheduleName, "AvailabilityManagerScheduled",
                                           "Availability Manager Scheduled", schedule);
    }

    void AvailabilityManagerScheduled_Impl::doCanonicalize(LoadContext& context) {
      auto manager = getObject<openstudio::epmodel::AvailabilityManagerScheduled>();
      if (auto schedule = getObject<ModelObject>().getModelObjectTarget<openstudio::epmodel::Schedule>(
            openstudio::AvailabilityManager_ScheduledFields::ScheduleName)) {
        OS_ASSERT(setPointer(openstudio::AvailabilityManager_ScheduledFields::ScheduleName, schedule->handle(), false));
        return;
      }

      if (auto scheduleName = getString(openstudio::AvailabilityManager_ScheduledFields::ScheduleName)) {
        if (!scheduleName->empty()) {
          for (const auto& candidate : model().getObjectsByName(*scheduleName, true)) {
            if (auto schedule = candidate.optionalCast<openstudio::epmodel::Schedule>()) {
              OS_ASSERT(setPointer(openstudio::AvailabilityManager_ScheduledFields::ScheduleName, schedule->handle(), false));
              return;
            }
          }
        }
      }

      ScheduleConstant schedule(model());
      OS_ASSERT(schedule.setValue(1.0));
      if (!manager.nameString().empty()) {
        schedule.setName(manager.nameString() + " Schedule");
      }

      OS_ASSERT(setPointer(openstudio::AvailabilityManager_ScheduledFields::ScheduleName, schedule.handle(), false));
      detail::addLoadInfo(context, "Created default schedule '" + schedule.nameString() + "' for AvailabilityManager:Scheduled '"
                                     + manager.nameString() + "'.");
    }

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio
