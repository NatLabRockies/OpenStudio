/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "SpaceLoadInstance/WaterUseEquipment.hpp"
#include "SpaceLoadInstance/WaterUseEquipment_Impl.hpp"

#include "Model.hpp"
#include "Schedule/Schedule.hpp"
#include "Schedule/Schedule_Impl.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/idd/IddEnums.hxx>
#include <utilities/idd/WaterUse_Equipment_FieldEnums.hxx>

namespace openstudio {
namespace epmodel {

  WaterUseEquipment::WaterUseEquipment(const Model& model) : ModelObject(WaterUseEquipment::iddObjectType(), model) {}

  WaterUseEquipment::WaterUseEquipment(std::shared_ptr<detail::WaterUseEquipment_Impl> impl) : ModelObject(std::move(impl)) {}

  IddObjectType WaterUseEquipment::iddObjectType() {
    return IddObjectType::WaterUse_Equipment;
  }

  std::string WaterUseEquipment::endUseSubcategory() const {
    return getImpl<detail::WaterUseEquipment_Impl>()->endUseSubcategory();
  }

  bool WaterUseEquipment::isEndUseSubcategoryDefaulted() const {
    return getImpl<detail::WaterUseEquipment_Impl>()->isEndUseSubcategoryDefaulted();
  }

  bool WaterUseEquipment::setEndUseSubcategory(const std::string& endUseSubcategory) {
    return getImpl<detail::WaterUseEquipment_Impl>()->setEndUseSubcategory(endUseSubcategory);
  }

  void WaterUseEquipment::resetEndUseSubcategory() {
    getImpl<detail::WaterUseEquipment_Impl>()->resetEndUseSubcategory();
  }

  double WaterUseEquipment::peakFlowRate() const {
    return getImpl<detail::WaterUseEquipment_Impl>()->peakFlowRate();
  }

  bool WaterUseEquipment::setPeakFlowRate(double peakFlowRate) {
    return getImpl<detail::WaterUseEquipment_Impl>()->setPeakFlowRate(peakFlowRate);
  }

  boost::optional<Schedule> WaterUseEquipment::flowRateFractionSchedule() const {
    return getImpl<detail::WaterUseEquipment_Impl>()->flowRateFractionSchedule();
  }

  bool WaterUseEquipment::setFlowRateFractionSchedule(Schedule& flowRateFractionSchedule) {
    return getImpl<detail::WaterUseEquipment_Impl>()->setFlowRateFractionSchedule(flowRateFractionSchedule);
  }

  void WaterUseEquipment::resetFlowRateFractionSchedule() {
    getImpl<detail::WaterUseEquipment_Impl>()->resetFlowRateFractionSchedule();
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    const std::vector<std::string>& WaterUseEquipment_Impl::outputVariableNames() const {
      static const std::vector<std::string> result{
        "Water Use Equipment Hot Water Mass Flow Rate", "Water Use Equipment Cold Water Mass Flow Rate", "Water Use Equipment Total Mass Flow Rate",
        "Water Use Equipment Hot Water Volume Flow Rate", "Water Use Equipment Cold Water Volume Flow Rate",
        "Water Use Equipment Total Volume Flow Rate", "Water Use Equipment Hot Water Volume", "Water Use Equipment Cold Water Volume",
        "Water Use Equipment Total Volume", "Water Use Equipment Mains Water Volume", "Water Use Equipment Hot Water Temperature",
        "Water Use Equipment Cold Water Temperature", "Water Use Equipment Target Water Temperature", "Water Use Equipment Mixed Water Temperature",
        "Water Use Equipment Drain Water Temperature", "Water Use Equipment Heating Rate", "Water Use Equipment Heating Energy",

        // The Key is the name of the Water Use Equipment, not the zone,
        // so it's appropriate to report it here rather than the ThermalZone
        // cf EnergyPlus/WaterUse.cc
        "Water Use Equipment Zone Sensible Heat Gain Rate", "Water Use Equipment Zone Sensible Heat Gain Energy",
        "Water Use Equipment Zone Latent Gain Rate", "Water Use Equipment Zone Latent Gain Energy",
        "Water Use Equipment Zone Moisture Gain Mass Flow Rate", "Water Use Equipment Zone Moisture Gain Mass"

      };
      return result;
    }

    std::string WaterUseEquipment_Impl::endUseSubcategory() const {
      const auto value = getString(openstudio::WaterUse_EquipmentFields::EndUseSubcategory, true);
      OS_ASSERT(value);
      return *value;
    }

    bool WaterUseEquipment_Impl::isEndUseSubcategoryDefaulted() const {
      return isEmpty(openstudio::WaterUse_EquipmentFields::EndUseSubcategory);
    }

    bool WaterUseEquipment_Impl::setEndUseSubcategory(const std::string& endUseSubcategory) {
      const bool result = setString(openstudio::WaterUse_EquipmentFields::EndUseSubcategory, endUseSubcategory);
      OS_ASSERT(result);
      return result;
    }

    void WaterUseEquipment_Impl::resetEndUseSubcategory() {
      OS_ASSERT(setString(openstudio::WaterUse_EquipmentFields::EndUseSubcategory, ""));
    }

    double WaterUseEquipment_Impl::peakFlowRate() const {
      const auto value = getDouble(openstudio::WaterUse_EquipmentFields::PeakFlowRate, true);
      OS_ASSERT(value);
      return *value;
    }

    bool WaterUseEquipment_Impl::setPeakFlowRate(double peakFlowRate) {
      return setDouble(openstudio::WaterUse_EquipmentFields::PeakFlowRate, peakFlowRate);
    }

    boost::optional<Schedule> WaterUseEquipment_Impl::flowRateFractionSchedule() const {
      return getObject<ModelObject>().getModelObjectTarget<Schedule>(openstudio::WaterUse_EquipmentFields::FlowRateFractionScheduleName);
    }

    bool WaterUseEquipment_Impl::setFlowRateFractionSchedule(Schedule& schedule) {
      bool result = setSchedule(openstudio::WaterUse_EquipmentFields::FlowRateFractionScheduleName, "WaterUseEquipment", "Flow Rate Fraction", schedule);
      return result;
    }

    void WaterUseEquipment_Impl::resetFlowRateFractionSchedule() {
      bool result = setString(openstudio::WaterUse_EquipmentFields::FlowRateFractionScheduleName, "");
      OS_ASSERT(result);
    }

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio
