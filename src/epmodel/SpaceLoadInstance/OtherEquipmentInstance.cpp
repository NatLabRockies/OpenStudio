/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "OtherEquipmentInstance.hpp"
#include "OtherEquipmentInstance_Impl.hpp"
#include "SpaceLoadDefinition/OtherEquipmentDefinition.hpp"
#include "SpaceLoadDefinition/OtherEquipmentDefinition_Impl.hpp"
#include "Schedule/Schedule.hpp"
#include "Schedule/Schedule_Impl.hpp"

#include "Model.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/core/Compare.hpp>
#include <utilities/data/DataEnums.hpp>
#include <utilities/idd/OtherEquipment_Instance_FieldEnums.hxx>
#include <utilities/idd/IddEnums.hxx>
#include <utilities/idd/IddFactory.hxx>
#include <utilities/idd/IddObject.hpp>

#include <stdexcept>

namespace openstudio {
namespace epmodel {

  OtherEquipmentInstance::OtherEquipmentInstance(const OtherEquipmentDefinition& otherEquipmentDefinition)
    : SpaceLoadInstance(OtherEquipmentInstance::iddObjectType(), otherEquipmentDefinition) {
    auto schedule = model().alwaysOnDiscreteSchedule();
    OS_ASSERT(setSchedule(schedule));
    OS_ASSERT(setEndUseSubcategory("General"));
  }

  OtherEquipmentInstance::OtherEquipmentInstance(std::shared_ptr<detail::OtherEquipmentInstance_Impl> impl) : SpaceLoadInstance(std::move(impl)) {}

  IddObjectType OtherEquipmentInstance::iddObjectType() {
    return IddObjectType::OtherEquipment_Instance;
  }

  std::vector<std::string> OtherEquipmentInstance::validFuelTypeValues() {
    return getIddKeyNames(IddFactory::instance().getObject(iddObjectType()).get(), openstudio::OtherEquipment_InstanceFields::FuelType);
  }

  OtherEquipmentDefinition OtherEquipmentInstance::otherEquipmentDefinition() const {
    return getImpl<detail::OtherEquipmentInstance_Impl>()->otherEquipmentDefinition();
  }

  bool OtherEquipmentInstance::setOtherEquipmentDefinition(const OtherEquipmentDefinition& definition) {
    return getImpl<detail::OtherEquipmentInstance_Impl>()->setOtherEquipmentDefinition(definition);
  }

  boost::optional<Schedule> OtherEquipmentInstance::schedule() const {
    return getImpl<detail::OtherEquipmentInstance_Impl>()->schedule();
  }

  bool OtherEquipmentInstance::isScheduleDefaulted() const {
    return getImpl<detail::OtherEquipmentInstance_Impl>()->isScheduleDefaulted();
  }

  bool OtherEquipmentInstance::setSchedule(Schedule& schedule) {
    return getImpl<detail::OtherEquipmentInstance_Impl>()->setSchedule(schedule);
  }

  void OtherEquipmentInstance::resetSchedule() {
    getImpl<detail::OtherEquipmentInstance_Impl>()->resetSchedule();
  }

  bool OtherEquipmentInstance::setMultiplier(double multiplier) {
    return getImpl<detail::OtherEquipmentInstance_Impl>()->setMultiplier(multiplier);
  }

  void OtherEquipmentInstance::resetMultiplier() {
    getImpl<detail::OtherEquipmentInstance_Impl>()->resetMultiplier();
  }

  std::string OtherEquipmentInstance::endUseSubcategory() const {
    return getImpl<detail::OtherEquipmentInstance_Impl>()->endUseSubcategory();
  }

  bool OtherEquipmentInstance::isEndUseSubcategoryDefaulted() const {
    return getImpl<detail::OtherEquipmentInstance_Impl>()->isEndUseSubcategoryDefaulted();
  }

  bool OtherEquipmentInstance::setEndUseSubcategory(const std::string& endUseSubcategory) {
    return getImpl<detail::OtherEquipmentInstance_Impl>()->setEndUseSubcategory(endUseSubcategory);
  }

  void OtherEquipmentInstance::resetEndUseSubcategory() {
    getImpl<detail::OtherEquipmentInstance_Impl>()->resetEndUseSubcategory();
  }

  std::string OtherEquipmentInstance::fuelType() const {
    return getImpl<detail::OtherEquipmentInstance_Impl>()->fuelType();
  }

  bool OtherEquipmentInstance::isFuelTypeDefaulted() const {
    return getImpl<detail::OtherEquipmentInstance_Impl>()->isFuelTypeDefaulted();
  }

  bool OtherEquipmentInstance::setFuelType(const FuelType& fuelType) {
    return getImpl<detail::OtherEquipmentInstance_Impl>()->setFuelType(fuelType);
  }

  bool OtherEquipmentInstance::setFuelType(const std::string& fuelType) {
    return getImpl<detail::OtherEquipmentInstance_Impl>()->setFuelType(fuelType);
  }

  void OtherEquipmentInstance::resetFuelType() {
    getImpl<detail::OtherEquipmentInstance_Impl>()->resetFuelType();
  }

  boost::optional<double> OtherEquipmentInstance::designLevel() const {
    return getImpl<detail::OtherEquipmentInstance_Impl>()->designLevel();
  }

  boost::optional<double> OtherEquipmentInstance::powerPerFloorArea() const {
    return getImpl<detail::OtherEquipmentInstance_Impl>()->powerPerFloorArea();
  }

  boost::optional<double> OtherEquipmentInstance::powerPerPerson() const {
    return getImpl<detail::OtherEquipmentInstance_Impl>()->powerPerPerson();
  }

  double OtherEquipmentInstance::getDesignLevel(double floorArea, double numPeople) const {
    return getImpl<detail::OtherEquipmentInstance_Impl>()->getDesignLevel(floorArea, numPeople);
  }

  double OtherEquipmentInstance::getPowerPerFloorArea(double floorArea, double numPeople) const {
    return getImpl<detail::OtherEquipmentInstance_Impl>()->getPowerPerFloorArea(floorArea, numPeople);
  }

  double OtherEquipmentInstance::getPowerPerPerson(double floorArea, double numPeople) const {
    return getImpl<detail::OtherEquipmentInstance_Impl>()->getPowerPerPerson(floorArea, numPeople);
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    unsigned OtherEquipmentInstance_Impl::parentIndex() const {
      return openstudio::OtherEquipment_InstanceFields::ZoneorZoneListorSpaceorSpaceListName;
    }

    unsigned OtherEquipmentInstance_Impl::definitionIndex() const {
      return openstudio::OtherEquipment_InstanceFields::OtherEquipmentDefinitionName;
    }

    unsigned OtherEquipmentInstance_Impl::multiplierIndex() const {
      return openstudio::OtherEquipment_InstanceFields::Multiplier;
    }

    OtherEquipmentDefinition OtherEquipmentInstance_Impl::otherEquipmentDefinition() const {
      return definition().cast<OtherEquipmentDefinition>();
    }

    bool OtherEquipmentInstance_Impl::setOtherEquipmentDefinition(const OtherEquipmentDefinition& definition) {
      if (definition.model() != model()) {
        return false;
      }
      return setPointer(definitionIndex(), definition.handle());
    }

    bool OtherEquipmentInstance_Impl::setDefinition(const SpaceLoadDefinition& definition) {
      if (auto otherEquipmentDefinition = definition.optionalCast<OtherEquipmentDefinition>()) {
        return setOtherEquipmentDefinition(*otherEquipmentDefinition);
      }
      return false;
    }

    boost::optional<Schedule> OtherEquipmentInstance_Impl::schedule() const {
      return getObject<ModelObject>().getModelObjectTarget<Schedule>(openstudio::OtherEquipment_InstanceFields::ScheduleName);
    }

    bool OtherEquipmentInstance_Impl::isScheduleDefaulted() const {
      return isEmpty(openstudio::OtherEquipment_InstanceFields::ScheduleName);
    }

    bool OtherEquipmentInstance_Impl::setSchedule(Schedule& schedule) {
      return ModelObject_Impl::setSchedule(openstudio::OtherEquipment_InstanceFields::ScheduleName, "OtherEquipmentInstance", "Other Equipment",
                                           schedule);
    }

    void OtherEquipmentInstance_Impl::resetSchedule() {
      // EnergyPlus requires a schedule: always-on is the equivalent of Model's "no specific schedule".
      auto schedule = model().alwaysOnDiscreteSchedule();
      OS_ASSERT(setSchedule(schedule));
    }

    bool OtherEquipmentInstance_Impl::setMultiplier(double multiplier) {
      return setDouble(openstudio::OtherEquipment_InstanceFields::Multiplier, multiplier);
    }

    void OtherEquipmentInstance_Impl::resetMultiplier() {
      OS_ASSERT(setString(openstudio::OtherEquipment_InstanceFields::Multiplier, ""));
    }

    std::string OtherEquipmentInstance_Impl::endUseSubcategory() const {
      auto value = getString(openstudio::OtherEquipment_InstanceFields::EndUseSubcategory, true);
      OS_ASSERT(value);
      return *value;
    }

    bool OtherEquipmentInstance_Impl::isEndUseSubcategoryDefaulted() const {
      return isEmpty(openstudio::OtherEquipment_InstanceFields::EndUseSubcategory);
    }

    bool OtherEquipmentInstance_Impl::setEndUseSubcategory(const std::string& endUseSubcategory) {
      return setString(openstudio::OtherEquipment_InstanceFields::EndUseSubcategory, endUseSubcategory);
    }

    void OtherEquipmentInstance_Impl::resetEndUseSubcategory() {
      OS_ASSERT(setString(openstudio::OtherEquipment_InstanceFields::EndUseSubcategory, ""));
    }

    std::string OtherEquipmentInstance_Impl::fuelType() const {
      auto value = getString(openstudio::OtherEquipment_InstanceFields::FuelType, true);
      OS_ASSERT(value);
      return *value;
    }

    bool OtherEquipmentInstance_Impl::isFuelTypeDefaulted() const {
      return isEmpty(openstudio::OtherEquipment_InstanceFields::FuelType);
    }

    bool OtherEquipmentInstance_Impl::setFuelType(const FuelType& fuelType) {
      return setString(openstudio::OtherEquipment_InstanceFields::FuelType, fuelType.valueDescription());
    }

    bool OtherEquipmentInstance_Impl::setFuelType(const std::string& fuelType) {
      if (istringEqual("None", fuelType)) {
        return setString(openstudio::OtherEquipment_InstanceFields::FuelType, "None");
      }
      try {
        return setFuelType(FuelType{fuelType});
      } catch (const std::runtime_error&) {
        return false;
      }
    }

    void OtherEquipmentInstance_Impl::resetFuelType() {
      OS_ASSERT(setString(openstudio::OtherEquipment_InstanceFields::FuelType, ""));
    }

    boost::optional<double> OtherEquipmentInstance_Impl::designLevel() const {
      if (auto value = otherEquipmentDefinition().designLevel()) {
        return *value * multiplier();
      }
      return boost::none;
    }

    boost::optional<double> OtherEquipmentInstance_Impl::powerPerFloorArea() const {
      if (auto value = otherEquipmentDefinition().wattsperSpaceFloorArea()) {
        return *value * multiplier();
      }
      return boost::none;
    }

    boost::optional<double> OtherEquipmentInstance_Impl::powerPerPerson() const {
      if (auto value = otherEquipmentDefinition().wattsperPerson()) {
        return *value * multiplier();
      }
      return boost::none;
    }

    double OtherEquipmentInstance_Impl::getDesignLevel(double floorArea, double numPeople) const {
      return otherEquipmentDefinition().getDesignLevel(floorArea, numPeople) * multiplier();
    }

    double OtherEquipmentInstance_Impl::getPowerPerFloorArea(double floorArea, double numPeople) const {
      return otherEquipmentDefinition().getPowerPerFloorArea(floorArea, numPeople) * multiplier();
    }

    double OtherEquipmentInstance_Impl::getPowerPerPerson(double floorArea, double numPeople) const {
      return otherEquipmentDefinition().getPowerPerPerson(floorArea, numPeople) * multiplier();
    }

    void OtherEquipmentInstance_Impl::doCanonicalize(LoadContext& context) {
      SpaceLoadInstance_Impl::doCanonicalize(context);
      if (!initialized()) {
        // Removed by SpaceLoadInstance_Impl because its definition is missing.
        return;
      }

      constexpr auto scheduleField = openstudio::OtherEquipment_InstanceFields::ScheduleName;
      if (getObject<ModelObject>().getModelObjectTarget<Schedule>(scheduleField)) {
        return;
      }

      const std::string description = "OtherEquipment:Instance '" + nameString() + "'";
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
