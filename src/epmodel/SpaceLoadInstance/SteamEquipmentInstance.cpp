/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "SteamEquipmentInstance.hpp"
#include "SteamEquipmentInstance_Impl.hpp"
#include "SpaceLoadDefinition/SteamEquipmentDefinition.hpp"
#include "SpaceLoadDefinition/SteamEquipmentDefinition_Impl.hpp"
#include "Schedule/Schedule.hpp"
#include "Schedule/Schedule_Impl.hpp"

#include "Model.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/idd/SteamEquipment_Instance_FieldEnums.hxx>
#include <utilities/idd/IddEnums.hxx>

namespace openstudio {
namespace epmodel {

  SteamEquipmentInstance::SteamEquipmentInstance(const SteamEquipmentDefinition& steamEquipmentDefinition)
    : SpaceLoadInstance(SteamEquipmentInstance::iddObjectType(), steamEquipmentDefinition) {
    auto schedule = model().alwaysOnDiscreteSchedule();
    OS_ASSERT(setSchedule(schedule));
    OS_ASSERT(setEndUseSubcategory("General"));
  }

  SteamEquipmentInstance::SteamEquipmentInstance(std::shared_ptr<detail::SteamEquipmentInstance_Impl> impl) : SpaceLoadInstance(std::move(impl)) {}

  IddObjectType SteamEquipmentInstance::iddObjectType() {
    return IddObjectType::SteamEquipment_Instance;
  }

  SteamEquipmentDefinition SteamEquipmentInstance::steamEquipmentDefinition() const {
    return getImpl<detail::SteamEquipmentInstance_Impl>()->steamEquipmentDefinition();
  }

  bool SteamEquipmentInstance::setSteamEquipmentDefinition(const SteamEquipmentDefinition& definition) {
    return getImpl<detail::SteamEquipmentInstance_Impl>()->setSteamEquipmentDefinition(definition);
  }

  boost::optional<Schedule> SteamEquipmentInstance::schedule() const {
    return getImpl<detail::SteamEquipmentInstance_Impl>()->schedule();
  }

  bool SteamEquipmentInstance::isScheduleDefaulted() const {
    return getImpl<detail::SteamEquipmentInstance_Impl>()->isScheduleDefaulted();
  }

  bool SteamEquipmentInstance::setSchedule(Schedule& schedule) {
    return getImpl<detail::SteamEquipmentInstance_Impl>()->setSchedule(schedule);
  }

  void SteamEquipmentInstance::resetSchedule() {
    getImpl<detail::SteamEquipmentInstance_Impl>()->resetSchedule();
  }

  bool SteamEquipmentInstance::setMultiplier(double multiplier) {
    return getImpl<detail::SteamEquipmentInstance_Impl>()->setMultiplier(multiplier);
  }

  void SteamEquipmentInstance::resetMultiplier() {
    getImpl<detail::SteamEquipmentInstance_Impl>()->resetMultiplier();
  }

  std::string SteamEquipmentInstance::endUseSubcategory() const {
    return getImpl<detail::SteamEquipmentInstance_Impl>()->endUseSubcategory();
  }

  bool SteamEquipmentInstance::isEndUseSubcategoryDefaulted() const {
    return getImpl<detail::SteamEquipmentInstance_Impl>()->isEndUseSubcategoryDefaulted();
  }

  bool SteamEquipmentInstance::setEndUseSubcategory(const std::string& endUseSubcategory) {
    return getImpl<detail::SteamEquipmentInstance_Impl>()->setEndUseSubcategory(endUseSubcategory);
  }

  void SteamEquipmentInstance::resetEndUseSubcategory() {
    getImpl<detail::SteamEquipmentInstance_Impl>()->resetEndUseSubcategory();
  }

  boost::optional<double> SteamEquipmentInstance::designLevel() const {
    return getImpl<detail::SteamEquipmentInstance_Impl>()->designLevel();
  }

  boost::optional<double> SteamEquipmentInstance::powerPerFloorArea() const {
    return getImpl<detail::SteamEquipmentInstance_Impl>()->powerPerFloorArea();
  }

  boost::optional<double> SteamEquipmentInstance::powerPerPerson() const {
    return getImpl<detail::SteamEquipmentInstance_Impl>()->powerPerPerson();
  }

  double SteamEquipmentInstance::getDesignLevel(double floorArea, double numPeople) const {
    return getImpl<detail::SteamEquipmentInstance_Impl>()->getDesignLevel(floorArea, numPeople);
  }

  double SteamEquipmentInstance::getPowerPerFloorArea(double floorArea, double numPeople) const {
    return getImpl<detail::SteamEquipmentInstance_Impl>()->getPowerPerFloorArea(floorArea, numPeople);
  }

  double SteamEquipmentInstance::getPowerPerPerson(double floorArea, double numPeople) const {
    return getImpl<detail::SteamEquipmentInstance_Impl>()->getPowerPerPerson(floorArea, numPeople);
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    unsigned SteamEquipmentInstance_Impl::parentIndex() const {
      return openstudio::SteamEquipment_InstanceFields::ZoneorZoneListorSpaceorSpaceListName;
    }

    unsigned SteamEquipmentInstance_Impl::definitionIndex() const {
      return openstudio::SteamEquipment_InstanceFields::SteamEquipmentDefinitionName;
    }

    unsigned SteamEquipmentInstance_Impl::multiplierIndex() const {
      return openstudio::SteamEquipment_InstanceFields::Multiplier;
    }

    SteamEquipmentDefinition SteamEquipmentInstance_Impl::steamEquipmentDefinition() const {
      return definition().cast<SteamEquipmentDefinition>();
    }

    bool SteamEquipmentInstance_Impl::setSteamEquipmentDefinition(const SteamEquipmentDefinition& definition) {
      if (definition.model() != model()) {
        return false;
      }
      return setPointer(definitionIndex(), definition.handle());
    }

    bool SteamEquipmentInstance_Impl::setDefinition(const SpaceLoadDefinition& definition) {
      if (auto steamEquipmentDefinition = definition.optionalCast<SteamEquipmentDefinition>()) {
        return setSteamEquipmentDefinition(*steamEquipmentDefinition);
      }
      return false;
    }

    boost::optional<Schedule> SteamEquipmentInstance_Impl::schedule() const {
      return getObject<ModelObject>().getModelObjectTarget<Schedule>(openstudio::SteamEquipment_InstanceFields::ScheduleName);
    }

    bool SteamEquipmentInstance_Impl::isScheduleDefaulted() const {
      return isEmpty(openstudio::SteamEquipment_InstanceFields::ScheduleName);
    }

    bool SteamEquipmentInstance_Impl::setSchedule(Schedule& schedule) {
      return ModelObject_Impl::setSchedule(openstudio::SteamEquipment_InstanceFields::ScheduleName, "SteamEquipmentInstance", "Steam Equipment",
                                           schedule);
    }

    void SteamEquipmentInstance_Impl::resetSchedule() {
      // EnergyPlus requires a schedule: always-on is the equivalent of Model's "no specific schedule".
      auto schedule = model().alwaysOnDiscreteSchedule();
      OS_ASSERT(setSchedule(schedule));
    }

    bool SteamEquipmentInstance_Impl::setMultiplier(double multiplier) {
      return setDouble(openstudio::SteamEquipment_InstanceFields::Multiplier, multiplier);
    }

    void SteamEquipmentInstance_Impl::resetMultiplier() {
      OS_ASSERT(setString(openstudio::SteamEquipment_InstanceFields::Multiplier, ""));
    }

    std::string SteamEquipmentInstance_Impl::endUseSubcategory() const {
      auto value = getString(openstudio::SteamEquipment_InstanceFields::EndUseSubcategory, true);
      OS_ASSERT(value);
      return *value;
    }

    bool SteamEquipmentInstance_Impl::isEndUseSubcategoryDefaulted() const {
      return isEmpty(openstudio::SteamEquipment_InstanceFields::EndUseSubcategory);
    }

    bool SteamEquipmentInstance_Impl::setEndUseSubcategory(const std::string& endUseSubcategory) {
      return setString(openstudio::SteamEquipment_InstanceFields::EndUseSubcategory, endUseSubcategory);
    }

    void SteamEquipmentInstance_Impl::resetEndUseSubcategory() {
      OS_ASSERT(setString(openstudio::SteamEquipment_InstanceFields::EndUseSubcategory, ""));
    }

    boost::optional<double> SteamEquipmentInstance_Impl::designLevel() const {
      if (auto value = steamEquipmentDefinition().designLevel()) {
        return *value * multiplier();
      }
      return boost::none;
    }

    boost::optional<double> SteamEquipmentInstance_Impl::powerPerFloorArea() const {
      if (auto value = steamEquipmentDefinition().wattsperSpaceFloorArea()) {
        return *value * multiplier();
      }
      return boost::none;
    }

    boost::optional<double> SteamEquipmentInstance_Impl::powerPerPerson() const {
      if (auto value = steamEquipmentDefinition().wattsperPerson()) {
        return *value * multiplier();
      }
      return boost::none;
    }

    double SteamEquipmentInstance_Impl::getDesignLevel(double floorArea, double numPeople) const {
      return steamEquipmentDefinition().getDesignLevel(floorArea, numPeople) * multiplier();
    }

    double SteamEquipmentInstance_Impl::getPowerPerFloorArea(double floorArea, double numPeople) const {
      return steamEquipmentDefinition().getPowerPerFloorArea(floorArea, numPeople) * multiplier();
    }

    double SteamEquipmentInstance_Impl::getPowerPerPerson(double floorArea, double numPeople) const {
      return steamEquipmentDefinition().getPowerPerPerson(floorArea, numPeople) * multiplier();
    }

    void SteamEquipmentInstance_Impl::doCanonicalize(LoadContext& context) {
      SpaceLoadInstance_Impl::doCanonicalize(context);
      if (!initialized()) {
        // Removed by SpaceLoadInstance_Impl because its definition is missing.
        return;
      }

      constexpr auto scheduleField = openstudio::SteamEquipment_InstanceFields::ScheduleName;
      if (getObject<ModelObject>().getModelObjectTarget<Schedule>(scheduleField)) {
        return;
      }

      const std::string description = "SteamEquipment:Instance '" + nameString() + "'";
      const auto rawName = getString(scheduleField, false, true).value_or("");
      if (!rawName.empty()) {
        addLoadWarning(context, "Preserved unresolved schedule reference '" + rawName + "' on " + description + ".");
        return;
      }
      if (!context.repairEnabled()) {
        addLoadWarning(context, description + " has a blank schedule.");
        return;
      }
      auto schedule = model().alwaysOnDiscreteSchedule();
      if (setSchedule(schedule)) {
        addLoadInfo(context, "Attached the always-on discrete schedule to " + description + ".");
      } else {
        addLoadError(context, "Failed to attach the always-on discrete schedule to " + description + ".");
      }
    }

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio
