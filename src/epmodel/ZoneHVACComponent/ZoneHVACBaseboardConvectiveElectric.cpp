/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "ZoneHVACComponent/ZoneHVACBaseboardConvectiveElectric.hpp"
#include "ZoneHVACComponent/ZoneHVACBaseboardConvectiveElectric_Impl.hpp"

#include "Model.hpp"
#include "Schedule/Schedule.hpp"
#include "Schedule/Schedule_Impl.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/core/StringHelpers.hpp>
#include <utilities/idd/IddEnums.hxx>
#include <utilities/idd/ZoneHVAC_Baseboard_Convective_Electric_FieldEnums.hxx>

namespace openstudio {
namespace epmodel {

  ZoneHVACBaseboardConvectiveElectric::ZoneHVACBaseboardConvectiveElectric(const Model& model)
    : ZoneHVACComponent(ZoneHVACBaseboardConvectiveElectric::iddObjectType(), model) {
    OS_ASSERT(getImpl<detail::ZoneHVACBaseboardConvectiveElectric_Impl>());

    auto alwaysOn = model.alwaysOnDiscreteSchedule();
    OS_ASSERT(setAvailabilitySchedule(alwaysOn));
    autosizeNominalCapacity();
    OS_ASSERT(setEfficiency(1.0));
  }

  ZoneHVACBaseboardConvectiveElectric::ZoneHVACBaseboardConvectiveElectric(std::shared_ptr<detail::ZoneHVACBaseboardConvectiveElectric_Impl> impl)
    : ZoneHVACComponent(std::move(impl)) {}

  IddObjectType ZoneHVACBaseboardConvectiveElectric::iddObjectType() {
    return IddObjectType::ZoneHVAC_Baseboard_Convective_Electric;
  }

  Schedule ZoneHVACBaseboardConvectiveElectric::availabilitySchedule() const {
    return getImpl<detail::ZoneHVACBaseboardConvectiveElectric_Impl>()->availabilitySchedule();
  }

  bool ZoneHVACBaseboardConvectiveElectric::setAvailabilitySchedule(Schedule& schedule) {
    return getImpl<detail::ZoneHVACBaseboardConvectiveElectric_Impl>()->setAvailabilitySchedule(schedule);
  }

  boost::optional<double> ZoneHVACBaseboardConvectiveElectric::nominalCapacity() const {
    return getImpl<detail::ZoneHVACBaseboardConvectiveElectric_Impl>()->nominalCapacity();
  }

  bool ZoneHVACBaseboardConvectiveElectric::isNominalCapacityAutosized() const {
    return getImpl<detail::ZoneHVACBaseboardConvectiveElectric_Impl>()->isNominalCapacityAutosized();
  }

  bool ZoneHVACBaseboardConvectiveElectric::setNominalCapacity(double nominalCapacity) {
    return getImpl<detail::ZoneHVACBaseboardConvectiveElectric_Impl>()->setNominalCapacity(nominalCapacity);
  }

  void ZoneHVACBaseboardConvectiveElectric::autosizeNominalCapacity() {
    getImpl<detail::ZoneHVACBaseboardConvectiveElectric_Impl>()->autosizeNominalCapacity();
  }

  boost::optional<double> ZoneHVACBaseboardConvectiveElectric::efficiency() const {
    return getImpl<detail::ZoneHVACBaseboardConvectiveElectric_Impl>()->efficiency();
  }

  bool ZoneHVACBaseboardConvectiveElectric::isEfficiencyDefaulted() const {
    return getImpl<detail::ZoneHVACBaseboardConvectiveElectric_Impl>()->isEfficiencyDefaulted();
  }

  bool ZoneHVACBaseboardConvectiveElectric::setEfficiency(double efficiency) {
    return getImpl<detail::ZoneHVACBaseboardConvectiveElectric_Impl>()->setEfficiency(efficiency);
  }

  void ZoneHVACBaseboardConvectiveElectric::resetEfficiency() {
    getImpl<detail::ZoneHVACBaseboardConvectiveElectric_Impl>()->resetEfficiency();
  }

  namespace detail {

    const std::vector<std::string>& ZoneHVACBaseboardConvectiveElectric_Impl::outputVariableNames() const {
      static const std::vector<std::string> result{"Baseboard Total Heating Rate", "Baseboard Total Heating Energy", "Baseboard Electricity Energy",
                                                   "Baseboard Electricity Rate"};
      return result;
    }

    void ZoneHVACBaseboardConvectiveElectric_Impl::doCanonicalize(LoadContext& context) {
      auto owner = getObject<ModelObject>();
      constexpr auto field = openstudio::ZoneHVAC_Baseboard_Convective_ElectricFields::AvailabilityScheduleName;
      const auto rawAvailability = openstudio::detail::IdfObject_Impl::getString(field, false, true);
      if ((!rawAvailability || rawAvailability->empty()) && !owner.getModelObjectTarget<Schedule>(field)) {
        auto alwaysOn = model().alwaysOnDiscreteSchedule();
        if (setAvailabilitySchedule(alwaysOn)) {
          detail::addLoadInfo(context,
                              "Attached the always-on availability schedule to ZoneHVAC:Baseboard:Convective:Electric '" + owner.nameString() + "'.");
        } else {
          detail::addLoadError(context, "Failed to attach the always-on availability schedule to ZoneHVAC:Baseboard:Convective:Electric '"
                                          + owner.nameString() + "'.");
        }
      }
    }

    Schedule ZoneHVACBaseboardConvectiveElectric_Impl::availabilitySchedule() const {
      auto target =
        getObject<ModelObject>().getModelObjectTarget<Schedule>(openstudio::ZoneHVAC_Baseboard_Convective_ElectricFields::AvailabilityScheduleName);
      OS_ASSERT(target);
      return *target;
    }

    bool ZoneHVACBaseboardConvectiveElectric_Impl::setAvailabilitySchedule(Schedule& schedule) {
      return ModelObject_Impl::setSchedule(openstudio::ZoneHVAC_Baseboard_Convective_ElectricFields::AvailabilityScheduleName,
                                           "ZoneHVACBaseboardConvectiveElectric", "Availability", schedule);
    }

    boost::optional<double> ZoneHVACBaseboardConvectiveElectric_Impl::nominalCapacity() const {
      return getDouble(ZoneHVAC_Baseboard_Convective_ElectricFields::HeatingDesignCapacity, true);
    }

    bool ZoneHVACBaseboardConvectiveElectric_Impl::isNominalCapacityAutosized() const {
      if (auto value = getString(ZoneHVAC_Baseboard_Convective_ElectricFields::HeatingDesignCapacity, true)) {
        return openstudio::istringEqual(*value, "autosize");
      }
      return false;
    }

    bool ZoneHVACBaseboardConvectiveElectric_Impl::setNominalCapacity(double nominalCapacity) {
      const bool result = setDouble(ZoneHVAC_Baseboard_Convective_ElectricFields::HeatingDesignCapacity, nominalCapacity);
      OS_ASSERT(result);
      return result;
    }

    void ZoneHVACBaseboardConvectiveElectric_Impl::autosizeNominalCapacity() {
      OS_ASSERT(setString(ZoneHVAC_Baseboard_Convective_ElectricFields::HeatingDesignCapacity, "autosize"));
    }

    boost::optional<double> ZoneHVACBaseboardConvectiveElectric_Impl::efficiency() const {
      return getDouble(ZoneHVAC_Baseboard_Convective_ElectricFields::Efficiency, true);
    }

    bool ZoneHVACBaseboardConvectiveElectric_Impl::isEfficiencyDefaulted() const {
      return isEmpty(ZoneHVAC_Baseboard_Convective_ElectricFields::Efficiency);
    }

    bool ZoneHVACBaseboardConvectiveElectric_Impl::setEfficiency(double efficiency) {
      return setDouble(ZoneHVAC_Baseboard_Convective_ElectricFields::Efficiency, efficiency);
    }

    void ZoneHVACBaseboardConvectiveElectric_Impl::resetEfficiency() {
      OS_ASSERT(setString(ZoneHVAC_Baseboard_Convective_ElectricFields::Efficiency, ""));
    }

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio
