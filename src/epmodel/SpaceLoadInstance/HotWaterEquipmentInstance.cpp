/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "HotWaterEquipmentInstance.hpp"
#include "HotWaterEquipmentInstance_Impl.hpp"
#include "SpaceLoadDefinition/HotWaterEquipmentDefinition.hpp"
#include "SpaceLoadDefinition/HotWaterEquipmentDefinition_Impl.hpp"
#include "Schedule/Schedule.hpp"
#include "Schedule/Schedule_Impl.hpp"

#include "Model.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/idd/HotWaterEquipment_Instance_FieldEnums.hxx>
#include <utilities/idd/IddEnums.hxx>

namespace openstudio {
namespace epmodel {

  HotWaterEquipmentInstance::HotWaterEquipmentInstance(const HotWaterEquipmentDefinition& hotWaterEquipmentDefinition)
    : SpaceLoadInstance(HotWaterEquipmentInstance::iddObjectType(), hotWaterEquipmentDefinition) {
    auto schedule = model().alwaysOnDiscreteSchedule();
    OS_ASSERT(setSchedule(schedule));
    OS_ASSERT(setEndUseSubcategory("General"));
  }

  HotWaterEquipmentInstance::HotWaterEquipmentInstance(std::shared_ptr<detail::HotWaterEquipmentInstance_Impl> impl)
    : SpaceLoadInstance(std::move(impl)) {}

  IddObjectType HotWaterEquipmentInstance::iddObjectType() {
    return IddObjectType::HotWaterEquipment_Instance;
  }

  HotWaterEquipmentDefinition HotWaterEquipmentInstance::hotWaterEquipmentDefinition() const {
    return getImpl<detail::HotWaterEquipmentInstance_Impl>()->hotWaterEquipmentDefinition();
  }

  bool HotWaterEquipmentInstance::setHotWaterEquipmentDefinition(const HotWaterEquipmentDefinition& definition) {
    return getImpl<detail::HotWaterEquipmentInstance_Impl>()->setHotWaterEquipmentDefinition(definition);
  }

  boost::optional<Schedule> HotWaterEquipmentInstance::schedule() const {
    return getImpl<detail::HotWaterEquipmentInstance_Impl>()->schedule();
  }

  bool HotWaterEquipmentInstance::isScheduleDefaulted() const {
    return getImpl<detail::HotWaterEquipmentInstance_Impl>()->isScheduleDefaulted();
  }

  bool HotWaterEquipmentInstance::setSchedule(Schedule& schedule) {
    return getImpl<detail::HotWaterEquipmentInstance_Impl>()->setSchedule(schedule);
  }

  void HotWaterEquipmentInstance::resetSchedule() {
    getImpl<detail::HotWaterEquipmentInstance_Impl>()->resetSchedule();
  }

  bool HotWaterEquipmentInstance::setMultiplier(double multiplier) {
    return getImpl<detail::HotWaterEquipmentInstance_Impl>()->setMultiplier(multiplier);
  }

  void HotWaterEquipmentInstance::resetMultiplier() {
    getImpl<detail::HotWaterEquipmentInstance_Impl>()->resetMultiplier();
  }

  std::string HotWaterEquipmentInstance::endUseSubcategory() const {
    return getImpl<detail::HotWaterEquipmentInstance_Impl>()->endUseSubcategory();
  }

  bool HotWaterEquipmentInstance::isEndUseSubcategoryDefaulted() const {
    return getImpl<detail::HotWaterEquipmentInstance_Impl>()->isEndUseSubcategoryDefaulted();
  }

  bool HotWaterEquipmentInstance::setEndUseSubcategory(const std::string& endUseSubcategory) {
    return getImpl<detail::HotWaterEquipmentInstance_Impl>()->setEndUseSubcategory(endUseSubcategory);
  }

  void HotWaterEquipmentInstance::resetEndUseSubcategory() {
    getImpl<detail::HotWaterEquipmentInstance_Impl>()->resetEndUseSubcategory();
  }

  boost::optional<double> HotWaterEquipmentInstance::designLevel() const {
    return getImpl<detail::HotWaterEquipmentInstance_Impl>()->designLevel();
  }

  boost::optional<double> HotWaterEquipmentInstance::powerPerFloorArea() const {
    return getImpl<detail::HotWaterEquipmentInstance_Impl>()->powerPerFloorArea();
  }

  boost::optional<double> HotWaterEquipmentInstance::powerPerPerson() const {
    return getImpl<detail::HotWaterEquipmentInstance_Impl>()->powerPerPerson();
  }

  double HotWaterEquipmentInstance::getDesignLevel(double floorArea, double numPeople) const {
    return getImpl<detail::HotWaterEquipmentInstance_Impl>()->getDesignLevel(floorArea, numPeople);
  }

  double HotWaterEquipmentInstance::getPowerPerFloorArea(double floorArea, double numPeople) const {
    return getImpl<detail::HotWaterEquipmentInstance_Impl>()->getPowerPerFloorArea(floorArea, numPeople);
  }

  double HotWaterEquipmentInstance::getPowerPerPerson(double floorArea, double numPeople) const {
    return getImpl<detail::HotWaterEquipmentInstance_Impl>()->getPowerPerPerson(floorArea, numPeople);
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    unsigned HotWaterEquipmentInstance_Impl::parentIndex() const {
      return openstudio::HotWaterEquipment_InstanceFields::ZoneorZoneListorSpaceorSpaceListName;
    }

    unsigned HotWaterEquipmentInstance_Impl::definitionIndex() const {
      return openstudio::HotWaterEquipment_InstanceFields::HotWaterEquipmentDefinitionName;
    }

    unsigned HotWaterEquipmentInstance_Impl::multiplierIndex() const {
      return openstudio::HotWaterEquipment_InstanceFields::Multiplier;
    }

    HotWaterEquipmentDefinition HotWaterEquipmentInstance_Impl::hotWaterEquipmentDefinition() const {
      return definition().cast<HotWaterEquipmentDefinition>();
    }

    bool HotWaterEquipmentInstance_Impl::setHotWaterEquipmentDefinition(const HotWaterEquipmentDefinition& definition) {
      if (definition.model() != model()) {
        return false;
      }
      return setPointer(definitionIndex(), definition.handle());
    }

    bool HotWaterEquipmentInstance_Impl::setDefinition(const SpaceLoadDefinition& definition) {
      if (auto hotWaterEquipmentDefinition = definition.optionalCast<HotWaterEquipmentDefinition>()) {
        return setHotWaterEquipmentDefinition(*hotWaterEquipmentDefinition);
      }
      return false;
    }

    boost::optional<Schedule> HotWaterEquipmentInstance_Impl::schedule() const {
      return getObject<ModelObject>().getModelObjectTarget<Schedule>(openstudio::HotWaterEquipment_InstanceFields::ScheduleName);
    }

    bool HotWaterEquipmentInstance_Impl::isScheduleDefaulted() const {
      return isEmpty(openstudio::HotWaterEquipment_InstanceFields::ScheduleName);
    }

    bool HotWaterEquipmentInstance_Impl::setSchedule(Schedule& schedule) {
      return ModelObject_Impl::setSchedule(openstudio::HotWaterEquipment_InstanceFields::ScheduleName, "HotWaterEquipmentInstance",
                                           "Hot Water Equipment", schedule);
    }

    void HotWaterEquipmentInstance_Impl::resetSchedule() {
      // EnergyPlus requires a schedule: always-on is the equivalent of Model's "no specific schedule".
      auto schedule = model().alwaysOnDiscreteSchedule();
      OS_ASSERT(setSchedule(schedule));
    }

    bool HotWaterEquipmentInstance_Impl::setMultiplier(double multiplier) {
      return setDouble(openstudio::HotWaterEquipment_InstanceFields::Multiplier, multiplier);
    }

    void HotWaterEquipmentInstance_Impl::resetMultiplier() {
      OS_ASSERT(setString(openstudio::HotWaterEquipment_InstanceFields::Multiplier, ""));
    }

    std::string HotWaterEquipmentInstance_Impl::endUseSubcategory() const {
      auto value = getString(openstudio::HotWaterEquipment_InstanceFields::EndUseSubcategory, true);
      OS_ASSERT(value);
      return *value;
    }

    bool HotWaterEquipmentInstance_Impl::isEndUseSubcategoryDefaulted() const {
      return isEmpty(openstudio::HotWaterEquipment_InstanceFields::EndUseSubcategory);
    }

    bool HotWaterEquipmentInstance_Impl::setEndUseSubcategory(const std::string& endUseSubcategory) {
      return setString(openstudio::HotWaterEquipment_InstanceFields::EndUseSubcategory, endUseSubcategory);
    }

    void HotWaterEquipmentInstance_Impl::resetEndUseSubcategory() {
      OS_ASSERT(setString(openstudio::HotWaterEquipment_InstanceFields::EndUseSubcategory, ""));
    }

    boost::optional<double> HotWaterEquipmentInstance_Impl::designLevel() const {
      if (auto value = hotWaterEquipmentDefinition().designLevel()) {
        return *value * multiplier();
      }
      return boost::none;
    }

    boost::optional<double> HotWaterEquipmentInstance_Impl::powerPerFloorArea() const {
      if (auto value = hotWaterEquipmentDefinition().wattsperSpaceFloorArea()) {
        return *value * multiplier();
      }
      return boost::none;
    }

    boost::optional<double> HotWaterEquipmentInstance_Impl::powerPerPerson() const {
      if (auto value = hotWaterEquipmentDefinition().wattsperPerson()) {
        return *value * multiplier();
      }
      return boost::none;
    }

    double HotWaterEquipmentInstance_Impl::getDesignLevel(double floorArea, double numPeople) const {
      return hotWaterEquipmentDefinition().getDesignLevel(floorArea, numPeople) * multiplier();
    }

    double HotWaterEquipmentInstance_Impl::getPowerPerFloorArea(double floorArea, double numPeople) const {
      return hotWaterEquipmentDefinition().getPowerPerFloorArea(floorArea, numPeople) * multiplier();
    }

    double HotWaterEquipmentInstance_Impl::getPowerPerPerson(double floorArea, double numPeople) const {
      return hotWaterEquipmentDefinition().getPowerPerPerson(floorArea, numPeople) * multiplier();
    }

    void HotWaterEquipmentInstance_Impl::doCanonicalize(LoadContext& context) {
      SpaceLoadInstance_Impl::doCanonicalize(context);
      if (!initialized()) {
        // Removed by SpaceLoadInstance_Impl because its definition is missing.
        return;
      }

      constexpr auto scheduleField = openstudio::HotWaterEquipment_InstanceFields::ScheduleName;
      if (getObject<ModelObject>().getModelObjectTarget<Schedule>(scheduleField)) {
        return;
      }

      const std::string description = "HotWaterEquipment:Instance '" + nameString() + "'";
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
