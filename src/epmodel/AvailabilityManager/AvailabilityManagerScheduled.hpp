/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_AVAILABILITYMANAGERSCHEDULED_HPP
#define EPMODEL_AVAILABILITYMANAGERSCHEDULED_HPP

#include "EPModelAPI.hpp"
#include "AvailabilityManager/AvailabilityManager.hpp"

#include <memory>

namespace openstudio {
namespace epmodel {

  class Model;
  class Schedule;

  namespace detail {
    class AvailabilityManagerScheduled_Impl;
  }

  /** \brief Turns a loop on or off according to an availability schedule.
   *
   * \par EnergyPlus object
   * \epobject{group-system-availability-managers.html#availabilitymanagerscheduled,AvailabilityManager:Scheduled}
   *
   * \par Important behavior
   * A schedule value above zero makes the loop available, and zero forces it off, unlike
   * AvailabilityManager:ScheduledOn, whose zero value takes no action.
   * A newly constructed manager uses the model's always-on discrete schedule, like Model.
   * <code>setSchedule()</code> enforces the EnergyPlus Availability schedule
   * type, and loading repairs a missing or unresolved schedule by reconnecting
   * a named schedule or creating a new constant-one schedule.
   *
   * \par OpenStudio Model API
   * The corresponding OpenStudio Model class is
   * <code>openstudio::model::AvailabilityManagerScheduled</code>.
   * No known public API differences.
   *
   * \par Known limitations
   * No known EPModel-specific limitations.
   */
  class EPMODEL_API AvailabilityManagerScheduled : public AvailabilityManager
  {
   public:
    explicit AvailabilityManagerScheduled(const Model& model);

    virtual ~AvailabilityManagerScheduled() override = default;
    AvailabilityManagerScheduled(const AvailabilityManagerScheduled& other) = default;
    AvailabilityManagerScheduled(AvailabilityManagerScheduled&& other) = default;
    AvailabilityManagerScheduled& operator=(const AvailabilityManagerScheduled&) = default;
    AvailabilityManagerScheduled& operator=(AvailabilityManagerScheduled&&) = default;

    static IddObjectType iddObjectType();

    Schedule schedule() const;
    bool setSchedule(Schedule& schedule);

   protected:
    using ImplType = detail::AvailabilityManagerScheduled_Impl;

    friend class Model;
    friend class openstudio::IdfObject;
    friend class openstudio::detail::IdfObject_Impl;

    explicit AvailabilityManagerScheduled(std::shared_ptr<detail::AvailabilityManagerScheduled_Impl> impl);
  };

}  // namespace epmodel
}  // namespace openstudio

#endif
