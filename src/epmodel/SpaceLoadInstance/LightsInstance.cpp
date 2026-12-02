/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "LightsInstance.hpp"
#include "LightsInstance_Impl.hpp"
#include "SpaceLoadDefinition/LightsDefinition.hpp"
#include "SpaceLoadDefinition/LightsDefinition_Impl.hpp"
#include "Schedule/Schedule.hpp"
#include "Schedule/Schedule_Impl.hpp"

#include "Model.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/idd/Lights_Instance_FieldEnums.hxx>
#include <utilities/idd/IddEnums.hxx>

namespace openstudio {
namespace epmodel {

  LightsInstance::LightsInstance(const LightsDefinition& lightsDefinition) : SpaceLoadInstance(LightsInstance::iddObjectType(), lightsDefinition) {
    auto schedule = model().alwaysOnDiscreteSchedule();
    OS_ASSERT(setSchedule(schedule));
    OS_ASSERT(setEndUseSubcategory("General"));
  }

  LightsInstance::LightsInstance(std::shared_ptr<detail::LightsInstance_Impl> impl) : SpaceLoadInstance(std::move(impl)) {}

  IddObjectType LightsInstance::iddObjectType() {
    return IddObjectType::Lights_Instance;
  }

  LightsDefinition LightsInstance::lightsDefinition() const {
    return getImpl<detail::LightsInstance_Impl>()->lightsDefinition();
  }

  bool LightsInstance::setLightsDefinition(const LightsDefinition& definition) {
    return getImpl<detail::LightsInstance_Impl>()->setLightsDefinition(definition);
  }

  boost::optional<Schedule> LightsInstance::schedule() const {
    return getImpl<detail::LightsInstance_Impl>()->schedule();
  }

  bool LightsInstance::isScheduleDefaulted() const {
    return getImpl<detail::LightsInstance_Impl>()->isScheduleDefaulted();
  }

  bool LightsInstance::setSchedule(Schedule& schedule) {
    return getImpl<detail::LightsInstance_Impl>()->setSchedule(schedule);
  }

  void LightsInstance::resetSchedule() {
    getImpl<detail::LightsInstance_Impl>()->resetSchedule();
  }

  double LightsInstance::fractionReplaceable() const {
    return getImpl<detail::LightsInstance_Impl>()->fractionReplaceable();
  }

  bool LightsInstance::isFractionReplaceableDefaulted() const {
    return getImpl<detail::LightsInstance_Impl>()->isFractionReplaceableDefaulted();
  }

  bool LightsInstance::setFractionReplaceable(double fractionReplaceable) {
    return getImpl<detail::LightsInstance_Impl>()->setFractionReplaceable(fractionReplaceable);
  }

  void LightsInstance::resetFractionReplaceable() {
    getImpl<detail::LightsInstance_Impl>()->resetFractionReplaceable();
  }

  bool LightsInstance::setMultiplier(double multiplier) {
    return getImpl<detail::LightsInstance_Impl>()->setMultiplier(multiplier);
  }

  void LightsInstance::resetMultiplier() {
    getImpl<detail::LightsInstance_Impl>()->resetMultiplier();
  }

  std::string LightsInstance::endUseSubcategory() const {
    return getImpl<detail::LightsInstance_Impl>()->endUseSubcategory();
  }

  bool LightsInstance::isEndUseSubcategoryDefaulted() const {
    return getImpl<detail::LightsInstance_Impl>()->isEndUseSubcategoryDefaulted();
  }

  bool LightsInstance::setEndUseSubcategory(const std::string& endUseSubcategory) {
    return getImpl<detail::LightsInstance_Impl>()->setEndUseSubcategory(endUseSubcategory);
  }

  void LightsInstance::resetEndUseSubcategory() {
    getImpl<detail::LightsInstance_Impl>()->resetEndUseSubcategory();
  }

  boost::optional<double> LightsInstance::lightingLevel() const {
    return getImpl<detail::LightsInstance_Impl>()->lightingLevel();
  }

  boost::optional<double> LightsInstance::powerPerFloorArea() const {
    return getImpl<detail::LightsInstance_Impl>()->powerPerFloorArea();
  }

  boost::optional<double> LightsInstance::powerPerPerson() const {
    return getImpl<detail::LightsInstance_Impl>()->powerPerPerson();
  }

  double LightsInstance::getLightingPower(double floorArea, double numPeople) const {
    return getImpl<detail::LightsInstance_Impl>()->getLightingPower(floorArea, numPeople);
  }

  double LightsInstance::getPowerPerFloorArea(double floorArea, double numPeople) const {
    return getImpl<detail::LightsInstance_Impl>()->getPowerPerFloorArea(floorArea, numPeople);
  }

  double LightsInstance::getPowerPerPerson(double floorArea, double numPeople) const {
    return getImpl<detail::LightsInstance_Impl>()->getPowerPerPerson(floorArea, numPeople);
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    unsigned LightsInstance_Impl::parentIndex() const {
      return openstudio::Lights_InstanceFields::ZoneorZoneListorSpaceorSpaceListName;
    }

    unsigned LightsInstance_Impl::definitionIndex() const {
      return openstudio::Lights_InstanceFields::LightsDefinitionName;
    }

    unsigned LightsInstance_Impl::multiplierIndex() const {
      return openstudio::Lights_InstanceFields::Multiplier;
    }

    LightsDefinition LightsInstance_Impl::lightsDefinition() const {
      return definition().cast<LightsDefinition>();
    }

    bool LightsInstance_Impl::setLightsDefinition(const LightsDefinition& definition) {
      if (definition.model() != model()) {
        return false;
      }
      return setPointer(definitionIndex(), definition.handle());
    }

    bool LightsInstance_Impl::setDefinition(const SpaceLoadDefinition& definition) {
      if (auto lightsDefinition = definition.optionalCast<LightsDefinition>()) {
        return setLightsDefinition(*lightsDefinition);
      }
      return false;
    }

    boost::optional<Schedule> LightsInstance_Impl::schedule() const {
      return getObject<ModelObject>().getModelObjectTarget<Schedule>(openstudio::Lights_InstanceFields::ScheduleName);
    }

    bool LightsInstance_Impl::isScheduleDefaulted() const {
      return isEmpty(openstudio::Lights_InstanceFields::ScheduleName);
    }

    bool LightsInstance_Impl::setSchedule(Schedule& schedule) {
      return ModelObject_Impl::setSchedule(openstudio::Lights_InstanceFields::ScheduleName, "LightsInstance", "Lighting", schedule);
    }

    void LightsInstance_Impl::resetSchedule() {
      // EnergyPlus requires a schedule: always-on is the equivalent of Model's "no specific schedule".
      auto schedule = model().alwaysOnDiscreteSchedule();
      OS_ASSERT(setSchedule(schedule));
    }

    double LightsInstance_Impl::fractionReplaceable() const {
      auto value = getDouble(openstudio::Lights_InstanceFields::FractionReplaceable, true);
      OS_ASSERT(value);
      return *value;
    }

    bool LightsInstance_Impl::isFractionReplaceableDefaulted() const {
      return isEmpty(openstudio::Lights_InstanceFields::FractionReplaceable);
    }

    bool LightsInstance_Impl::setFractionReplaceable(double fractionReplaceable) {
      return setDouble(openstudio::Lights_InstanceFields::FractionReplaceable, fractionReplaceable);
    }

    void LightsInstance_Impl::resetFractionReplaceable() {
      OS_ASSERT(setString(openstudio::Lights_InstanceFields::FractionReplaceable, ""));
    }

    bool LightsInstance_Impl::setMultiplier(double multiplier) {
      return setDouble(openstudio::Lights_InstanceFields::Multiplier, multiplier);
    }

    void LightsInstance_Impl::resetMultiplier() {
      OS_ASSERT(setString(openstudio::Lights_InstanceFields::Multiplier, ""));
    }

    std::string LightsInstance_Impl::endUseSubcategory() const {
      auto value = getString(openstudio::Lights_InstanceFields::EndUseSubcategory, true);
      OS_ASSERT(value);
      return *value;
    }

    bool LightsInstance_Impl::isEndUseSubcategoryDefaulted() const {
      return isEmpty(openstudio::Lights_InstanceFields::EndUseSubcategory);
    }

    bool LightsInstance_Impl::setEndUseSubcategory(const std::string& endUseSubcategory) {
      return setString(openstudio::Lights_InstanceFields::EndUseSubcategory, endUseSubcategory);
    }

    void LightsInstance_Impl::resetEndUseSubcategory() {
      OS_ASSERT(setString(openstudio::Lights_InstanceFields::EndUseSubcategory, ""));
    }

    boost::optional<double> LightsInstance_Impl::lightingLevel() const {
      if (auto value = lightsDefinition().lightingLevel()) {
        return *value * multiplier();
      }
      return boost::none;
    }

    boost::optional<double> LightsInstance_Impl::powerPerFloorArea() const {
      if (auto value = lightsDefinition().wattsperSpaceFloorArea()) {
        return *value * multiplier();
      }
      return boost::none;
    }

    boost::optional<double> LightsInstance_Impl::powerPerPerson() const {
      if (auto value = lightsDefinition().wattsperPerson()) {
        return *value * multiplier();
      }
      return boost::none;
    }

    double LightsInstance_Impl::getLightingPower(double floorArea, double numPeople) const {
      return lightsDefinition().getLightingPower(floorArea, numPeople) * multiplier();
    }

    double LightsInstance_Impl::getPowerPerFloorArea(double floorArea, double numPeople) const {
      return lightsDefinition().getPowerPerFloorArea(floorArea, numPeople) * multiplier();
    }

    double LightsInstance_Impl::getPowerPerPerson(double floorArea, double numPeople) const {
      return lightsDefinition().getPowerPerPerson(floorArea, numPeople) * multiplier();
    }

    void LightsInstance_Impl::doCanonicalize(LoadContext& context) {
      SpaceLoadInstance_Impl::doCanonicalize(context);
      if (!initialized()) {
        // Removed by SpaceLoadInstance_Impl because its definition is missing.
        return;
      }

      constexpr auto scheduleField = openstudio::Lights_InstanceFields::ScheduleName;
      if (getObject<ModelObject>().getModelObjectTarget<Schedule>(scheduleField)) {
        return;
      }

      const std::string description = "Lights:Instance '" + nameString() + "'";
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
