/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "ElectricEquipmentInstance.hpp"
#include "ElectricEquipmentInstance_Impl.hpp"
#include "SpaceLoadDefinition/ElectricEquipmentDefinition.hpp"
#include "SpaceLoadDefinition/ElectricEquipmentDefinition_Impl.hpp"
#include "Schedule/Schedule.hpp"
#include "Schedule/Schedule_Impl.hpp"

#include "Model.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/idd/ElectricEquipment_Instance_FieldEnums.hxx>
#include <utilities/idd/IddEnums.hxx>

namespace openstudio {
namespace epmodel {

  ElectricEquipmentInstance::ElectricEquipmentInstance(const ElectricEquipmentDefinition& electricEquipmentDefinition)
    : SpaceLoadInstance(ElectricEquipmentInstance::iddObjectType(), electricEquipmentDefinition) {
    auto schedule = model().alwaysOnDiscreteSchedule();
    OS_ASSERT(setSchedule(schedule));
    OS_ASSERT(setEndUseSubcategory("General"));
  }

  ElectricEquipmentInstance::ElectricEquipmentInstance(std::shared_ptr<detail::ElectricEquipmentInstance_Impl> impl)
    : SpaceLoadInstance(std::move(impl)) {}

  IddObjectType ElectricEquipmentInstance::iddObjectType() {
    return IddObjectType::ElectricEquipment_Instance;
  }

  ElectricEquipmentDefinition ElectricEquipmentInstance::electricEquipmentDefinition() const {
    return getImpl<detail::ElectricEquipmentInstance_Impl>()->electricEquipmentDefinition();
  }

  bool ElectricEquipmentInstance::setElectricEquipmentDefinition(const ElectricEquipmentDefinition& definition) {
    return getImpl<detail::ElectricEquipmentInstance_Impl>()->setElectricEquipmentDefinition(definition);
  }

  boost::optional<Schedule> ElectricEquipmentInstance::schedule() const {
    return getImpl<detail::ElectricEquipmentInstance_Impl>()->schedule();
  }

  bool ElectricEquipmentInstance::isScheduleDefaulted() const {
    return getImpl<detail::ElectricEquipmentInstance_Impl>()->isScheduleDefaulted();
  }

  bool ElectricEquipmentInstance::setSchedule(Schedule& schedule) {
    return getImpl<detail::ElectricEquipmentInstance_Impl>()->setSchedule(schedule);
  }

  void ElectricEquipmentInstance::resetSchedule() {
    getImpl<detail::ElectricEquipmentInstance_Impl>()->resetSchedule();
  }

  bool ElectricEquipmentInstance::setMultiplier(double multiplier) {
    return getImpl<detail::ElectricEquipmentInstance_Impl>()->setMultiplier(multiplier);
  }

  void ElectricEquipmentInstance::resetMultiplier() {
    getImpl<detail::ElectricEquipmentInstance_Impl>()->resetMultiplier();
  }

  std::string ElectricEquipmentInstance::endUseSubcategory() const {
    return getImpl<detail::ElectricEquipmentInstance_Impl>()->endUseSubcategory();
  }

  bool ElectricEquipmentInstance::isEndUseSubcategoryDefaulted() const {
    return getImpl<detail::ElectricEquipmentInstance_Impl>()->isEndUseSubcategoryDefaulted();
  }

  bool ElectricEquipmentInstance::setEndUseSubcategory(const std::string& endUseSubcategory) {
    return getImpl<detail::ElectricEquipmentInstance_Impl>()->setEndUseSubcategory(endUseSubcategory);
  }

  void ElectricEquipmentInstance::resetEndUseSubcategory() {
    getImpl<detail::ElectricEquipmentInstance_Impl>()->resetEndUseSubcategory();
  }

  boost::optional<double> ElectricEquipmentInstance::designLevel() const {
    return getImpl<detail::ElectricEquipmentInstance_Impl>()->designLevel();
  }

  boost::optional<double> ElectricEquipmentInstance::powerPerFloorArea() const {
    return getImpl<detail::ElectricEquipmentInstance_Impl>()->powerPerFloorArea();
  }

  boost::optional<double> ElectricEquipmentInstance::powerPerPerson() const {
    return getImpl<detail::ElectricEquipmentInstance_Impl>()->powerPerPerson();
  }

  double ElectricEquipmentInstance::getDesignLevel(double floorArea, double numPeople) const {
    return getImpl<detail::ElectricEquipmentInstance_Impl>()->getDesignLevel(floorArea, numPeople);
  }

  double ElectricEquipmentInstance::getPowerPerFloorArea(double floorArea, double numPeople) const {
    return getImpl<detail::ElectricEquipmentInstance_Impl>()->getPowerPerFloorArea(floorArea, numPeople);
  }

  double ElectricEquipmentInstance::getPowerPerPerson(double floorArea, double numPeople) const {
    return getImpl<detail::ElectricEquipmentInstance_Impl>()->getPowerPerPerson(floorArea, numPeople);
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    unsigned ElectricEquipmentInstance_Impl::parentIndex() const {
      return openstudio::ElectricEquipment_InstanceFields::ZoneorZoneListorSpaceorSpaceListName;
    }

    unsigned ElectricEquipmentInstance_Impl::definitionIndex() const {
      return openstudio::ElectricEquipment_InstanceFields::ElectricEquipmentDefinitionName;
    }

    unsigned ElectricEquipmentInstance_Impl::multiplierIndex() const {
      return openstudio::ElectricEquipment_InstanceFields::Multiplier;
    }

    ElectricEquipmentDefinition ElectricEquipmentInstance_Impl::electricEquipmentDefinition() const {
      return definition().cast<ElectricEquipmentDefinition>();
    }

    bool ElectricEquipmentInstance_Impl::setElectricEquipmentDefinition(const ElectricEquipmentDefinition& definition) {
      if (definition.model() != model()) {
        return false;
      }
      return setPointer(definitionIndex(), definition.handle());
    }

    bool ElectricEquipmentInstance_Impl::setDefinition(const SpaceLoadDefinition& definition) {
      if (auto electricEquipmentDefinition = definition.optionalCast<ElectricEquipmentDefinition>()) {
        return setElectricEquipmentDefinition(*electricEquipmentDefinition);
      }
      return false;
    }

    boost::optional<Schedule> ElectricEquipmentInstance_Impl::schedule() const {
      return getObject<ModelObject>().getModelObjectTarget<Schedule>(openstudio::ElectricEquipment_InstanceFields::ScheduleName);
    }

    bool ElectricEquipmentInstance_Impl::isScheduleDefaulted() const {
      return isEmpty(openstudio::ElectricEquipment_InstanceFields::ScheduleName);
    }

    bool ElectricEquipmentInstance_Impl::setSchedule(Schedule& schedule) {
      return ModelObject_Impl::setSchedule(openstudio::ElectricEquipment_InstanceFields::ScheduleName, "ElectricEquipmentInstance",
                                           "Electric Equipment", schedule);
    }

    void ElectricEquipmentInstance_Impl::resetSchedule() {
      // EnergyPlus requires a schedule: always-on is the equivalent of Model's "no specific schedule".
      auto schedule = model().alwaysOnDiscreteSchedule();
      OS_ASSERT(setSchedule(schedule));
    }

    bool ElectricEquipmentInstance_Impl::setMultiplier(double multiplier) {
      return setDouble(openstudio::ElectricEquipment_InstanceFields::Multiplier, multiplier);
    }

    void ElectricEquipmentInstance_Impl::resetMultiplier() {
      OS_ASSERT(setString(openstudio::ElectricEquipment_InstanceFields::Multiplier, ""));
    }

    std::string ElectricEquipmentInstance_Impl::endUseSubcategory() const {
      auto value = getString(openstudio::ElectricEquipment_InstanceFields::EndUseSubcategory, true);
      OS_ASSERT(value);
      return *value;
    }

    bool ElectricEquipmentInstance_Impl::isEndUseSubcategoryDefaulted() const {
      return isEmpty(openstudio::ElectricEquipment_InstanceFields::EndUseSubcategory);
    }

    bool ElectricEquipmentInstance_Impl::setEndUseSubcategory(const std::string& endUseSubcategory) {
      return setString(openstudio::ElectricEquipment_InstanceFields::EndUseSubcategory, endUseSubcategory);
    }

    void ElectricEquipmentInstance_Impl::resetEndUseSubcategory() {
      OS_ASSERT(setString(openstudio::ElectricEquipment_InstanceFields::EndUseSubcategory, ""));
    }

    boost::optional<double> ElectricEquipmentInstance_Impl::designLevel() const {
      if (auto value = electricEquipmentDefinition().designLevel()) {
        return *value * multiplier();
      }
      return boost::none;
    }

    boost::optional<double> ElectricEquipmentInstance_Impl::powerPerFloorArea() const {
      if (auto value = electricEquipmentDefinition().wattsperSpaceFloorArea()) {
        return *value * multiplier();
      }
      return boost::none;
    }

    boost::optional<double> ElectricEquipmentInstance_Impl::powerPerPerson() const {
      if (auto value = electricEquipmentDefinition().wattsperPerson()) {
        return *value * multiplier();
      }
      return boost::none;
    }

    double ElectricEquipmentInstance_Impl::getDesignLevel(double floorArea, double numPeople) const {
      return electricEquipmentDefinition().getDesignLevel(floorArea, numPeople) * multiplier();
    }

    double ElectricEquipmentInstance_Impl::getPowerPerFloorArea(double floorArea, double numPeople) const {
      return electricEquipmentDefinition().getPowerPerFloorArea(floorArea, numPeople) * multiplier();
    }

    double ElectricEquipmentInstance_Impl::getPowerPerPerson(double floorArea, double numPeople) const {
      return electricEquipmentDefinition().getPowerPerPerson(floorArea, numPeople) * multiplier();
    }

    void ElectricEquipmentInstance_Impl::doCanonicalize(LoadContext& context) {
      SpaceLoadInstance_Impl::doCanonicalize(context);
      if (!initialized()) {
        // Removed by SpaceLoadInstance_Impl because its definition is missing.
        return;
      }

      constexpr auto scheduleField = openstudio::ElectricEquipment_InstanceFields::ScheduleName;
      if (getObject<ModelObject>().getModelObjectTarget<Schedule>(scheduleField)) {
        return;
      }

      const std::string description = "ElectricEquipment:Instance '" + nameString() + "'";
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
