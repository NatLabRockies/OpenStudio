/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "GasEquipmentInstance.hpp"
#include "GasEquipmentInstance_Impl.hpp"
#include "SpaceLoadDefinition/GasEquipmentDefinition.hpp"
#include "SpaceLoadDefinition/GasEquipmentDefinition_Impl.hpp"
#include "Schedule/Schedule.hpp"
#include "Schedule/Schedule_Impl.hpp"

#include "Model.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/idd/GasEquipment_Instance_FieldEnums.hxx>
#include <utilities/idd/IddEnums.hxx>

namespace openstudio {
namespace epmodel {

  GasEquipmentInstance::GasEquipmentInstance(const GasEquipmentDefinition& gasEquipmentDefinition)
    : SpaceLoadInstance(GasEquipmentInstance::iddObjectType(), gasEquipmentDefinition) {
    auto schedule = model().alwaysOnDiscreteSchedule();
    OS_ASSERT(setSchedule(schedule));
    OS_ASSERT(setEndUseSubcategory("General"));
  }

  GasEquipmentInstance::GasEquipmentInstance(std::shared_ptr<detail::GasEquipmentInstance_Impl> impl) : SpaceLoadInstance(std::move(impl)) {}

  IddObjectType GasEquipmentInstance::iddObjectType() {
    return IddObjectType::GasEquipment_Instance;
  }

  GasEquipmentDefinition GasEquipmentInstance::gasEquipmentDefinition() const {
    return getImpl<detail::GasEquipmentInstance_Impl>()->gasEquipmentDefinition();
  }

  bool GasEquipmentInstance::setGasEquipmentDefinition(const GasEquipmentDefinition& definition) {
    return getImpl<detail::GasEquipmentInstance_Impl>()->setGasEquipmentDefinition(definition);
  }

  boost::optional<Schedule> GasEquipmentInstance::schedule() const {
    return getImpl<detail::GasEquipmentInstance_Impl>()->schedule();
  }

  bool GasEquipmentInstance::isScheduleDefaulted() const {
    return getImpl<detail::GasEquipmentInstance_Impl>()->isScheduleDefaulted();
  }

  bool GasEquipmentInstance::setSchedule(Schedule& schedule) {
    return getImpl<detail::GasEquipmentInstance_Impl>()->setSchedule(schedule);
  }

  void GasEquipmentInstance::resetSchedule() {
    getImpl<detail::GasEquipmentInstance_Impl>()->resetSchedule();
  }

  bool GasEquipmentInstance::setMultiplier(double multiplier) {
    return getImpl<detail::GasEquipmentInstance_Impl>()->setMultiplier(multiplier);
  }

  void GasEquipmentInstance::resetMultiplier() {
    getImpl<detail::GasEquipmentInstance_Impl>()->resetMultiplier();
  }

  std::string GasEquipmentInstance::endUseSubcategory() const {
    return getImpl<detail::GasEquipmentInstance_Impl>()->endUseSubcategory();
  }

  bool GasEquipmentInstance::isEndUseSubcategoryDefaulted() const {
    return getImpl<detail::GasEquipmentInstance_Impl>()->isEndUseSubcategoryDefaulted();
  }

  bool GasEquipmentInstance::setEndUseSubcategory(const std::string& endUseSubcategory) {
    return getImpl<detail::GasEquipmentInstance_Impl>()->setEndUseSubcategory(endUseSubcategory);
  }

  void GasEquipmentInstance::resetEndUseSubcategory() {
    getImpl<detail::GasEquipmentInstance_Impl>()->resetEndUseSubcategory();
  }

  boost::optional<double> GasEquipmentInstance::designLevel() const {
    return getImpl<detail::GasEquipmentInstance_Impl>()->designLevel();
  }

  boost::optional<double> GasEquipmentInstance::powerPerFloorArea() const {
    return getImpl<detail::GasEquipmentInstance_Impl>()->powerPerFloorArea();
  }

  boost::optional<double> GasEquipmentInstance::powerPerPerson() const {
    return getImpl<detail::GasEquipmentInstance_Impl>()->powerPerPerson();
  }

  double GasEquipmentInstance::getDesignLevel(double floorArea, double numPeople) const {
    return getImpl<detail::GasEquipmentInstance_Impl>()->getDesignLevel(floorArea, numPeople);
  }

  double GasEquipmentInstance::getPowerPerFloorArea(double floorArea, double numPeople) const {
    return getImpl<detail::GasEquipmentInstance_Impl>()->getPowerPerFloorArea(floorArea, numPeople);
  }

  double GasEquipmentInstance::getPowerPerPerson(double floorArea, double numPeople) const {
    return getImpl<detail::GasEquipmentInstance_Impl>()->getPowerPerPerson(floorArea, numPeople);
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    unsigned GasEquipmentInstance_Impl::parentIndex() const {
      return openstudio::GasEquipment_InstanceFields::ZoneorZoneListorSpaceorSpaceListName;
    }

    unsigned GasEquipmentInstance_Impl::definitionIndex() const {
      return openstudio::GasEquipment_InstanceFields::GasEquipmentDefinitionName;
    }

    unsigned GasEquipmentInstance_Impl::multiplierIndex() const {
      return openstudio::GasEquipment_InstanceFields::Multiplier;
    }

    GasEquipmentDefinition GasEquipmentInstance_Impl::gasEquipmentDefinition() const {
      return definition().cast<GasEquipmentDefinition>();
    }

    bool GasEquipmentInstance_Impl::setGasEquipmentDefinition(const GasEquipmentDefinition& definition) {
      if (definition.model() != model()) {
        return false;
      }
      return setPointer(definitionIndex(), definition.handle());
    }

    bool GasEquipmentInstance_Impl::setDefinition(const SpaceLoadDefinition& definition) {
      if (auto gasEquipmentDefinition = definition.optionalCast<GasEquipmentDefinition>()) {
        return setGasEquipmentDefinition(*gasEquipmentDefinition);
      }
      return false;
    }

    boost::optional<Schedule> GasEquipmentInstance_Impl::schedule() const {
      return getObject<ModelObject>().getModelObjectTarget<Schedule>(openstudio::GasEquipment_InstanceFields::ScheduleName);
    }

    bool GasEquipmentInstance_Impl::isScheduleDefaulted() const {
      return isEmpty(openstudio::GasEquipment_InstanceFields::ScheduleName);
    }

    bool GasEquipmentInstance_Impl::setSchedule(Schedule& schedule) {
      return ModelObject_Impl::setSchedule(openstudio::GasEquipment_InstanceFields::ScheduleName, "GasEquipmentInstance", "Gas Equipment", schedule);
    }

    void GasEquipmentInstance_Impl::resetSchedule() {
      // EnergyPlus requires a schedule: always-on is the equivalent of Model's "no specific schedule".
      auto schedule = model().alwaysOnDiscreteSchedule();
      OS_ASSERT(setSchedule(schedule));
    }

    bool GasEquipmentInstance_Impl::setMultiplier(double multiplier) {
      return setDouble(openstudio::GasEquipment_InstanceFields::Multiplier, multiplier);
    }

    void GasEquipmentInstance_Impl::resetMultiplier() {
      OS_ASSERT(setString(openstudio::GasEquipment_InstanceFields::Multiplier, ""));
    }

    std::string GasEquipmentInstance_Impl::endUseSubcategory() const {
      auto value = getString(openstudio::GasEquipment_InstanceFields::EndUseSubcategory, true);
      OS_ASSERT(value);
      return *value;
    }

    bool GasEquipmentInstance_Impl::isEndUseSubcategoryDefaulted() const {
      return isEmpty(openstudio::GasEquipment_InstanceFields::EndUseSubcategory);
    }

    bool GasEquipmentInstance_Impl::setEndUseSubcategory(const std::string& endUseSubcategory) {
      return setString(openstudio::GasEquipment_InstanceFields::EndUseSubcategory, endUseSubcategory);
    }

    void GasEquipmentInstance_Impl::resetEndUseSubcategory() {
      OS_ASSERT(setString(openstudio::GasEquipment_InstanceFields::EndUseSubcategory, ""));
    }

    boost::optional<double> GasEquipmentInstance_Impl::designLevel() const {
      if (auto value = gasEquipmentDefinition().designLevel()) {
        return *value * multiplier();
      }
      return boost::none;
    }

    boost::optional<double> GasEquipmentInstance_Impl::powerPerFloorArea() const {
      if (auto value = gasEquipmentDefinition().wattsperSpaceFloorArea()) {
        return *value * multiplier();
      }
      return boost::none;
    }

    boost::optional<double> GasEquipmentInstance_Impl::powerPerPerson() const {
      if (auto value = gasEquipmentDefinition().wattsperPerson()) {
        return *value * multiplier();
      }
      return boost::none;
    }

    double GasEquipmentInstance_Impl::getDesignLevel(double floorArea, double numPeople) const {
      return gasEquipmentDefinition().getDesignLevel(floorArea, numPeople) * multiplier();
    }

    double GasEquipmentInstance_Impl::getPowerPerFloorArea(double floorArea, double numPeople) const {
      return gasEquipmentDefinition().getPowerPerFloorArea(floorArea, numPeople) * multiplier();
    }

    double GasEquipmentInstance_Impl::getPowerPerPerson(double floorArea, double numPeople) const {
      return gasEquipmentDefinition().getPowerPerPerson(floorArea, numPeople) * multiplier();
    }

    void GasEquipmentInstance_Impl::doCanonicalize(LoadContext& context) {
      SpaceLoadInstance_Impl::doCanonicalize(context);
      if (!initialized()) {
        // Removed by SpaceLoadInstance_Impl because its definition is missing.
        return;
      }

      constexpr auto scheduleField = openstudio::GasEquipment_InstanceFields::ScheduleName;
      if (getObject<ModelObject>().getModelObjectTarget<Schedule>(scheduleField)) {
        return;
      }

      const std::string description = "GasEquipment:Instance '" + nameString() + "'";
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
