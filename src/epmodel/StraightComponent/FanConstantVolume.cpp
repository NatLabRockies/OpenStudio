/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "FanConstantVolume.hpp"
#include "FanConstantVolume_Impl.hpp"

#include "Loop/AirLoopHVAC_Impl.hpp"
#include "HVACComponent/AirLoopHVACOutdoorAirSystem.hpp"
#include "Model.hpp"
#include "Node.hpp"
#include "Schedule/Schedule.hpp"
#include "Schedule/Schedule_Impl.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/core/StringHelpers.hpp>
#include <utilities/idd/Fan_ConstantVolume_FieldEnums.hxx>
#include <utilities/idd/IddEnums.hxx>

namespace openstudio {
namespace epmodel {

  FanConstantVolume::FanConstantVolume(const Model& model) : StraightComponent(FanConstantVolume::iddObjectType(), model) {
    auto impl = getImpl<detail::FanConstantVolume_Impl>();
    OS_ASSERT(impl);
    detail::LoadContext context{const_cast<Model&>(model), SanitizationPolicy::Repair, SanitizationReport{}, {}};  // NOLINT
    impl->canonicalize(context);
    auto schedule = model.alwaysOnDiscreteSchedule();
    OS_ASSERT(setAvailabilitySchedule(schedule));
    autosizeMaximumFlowRate();
    OS_ASSERT(setPressureRise(250.0));
    OS_ASSERT(setEndUseSubcategory(""));
  }

  FanConstantVolume::FanConstantVolume(const Model& model, Schedule& schedule) : StraightComponent(FanConstantVolume::iddObjectType(), model) {
    auto impl = getImpl<detail::FanConstantVolume_Impl>();
    OS_ASSERT(impl);
    detail::LoadContext context{const_cast<Model&>(model), SanitizationPolicy::Repair, SanitizationReport{}, {}};  // NOLINT
    impl->canonicalize(context);
    OS_ASSERT(setAvailabilitySchedule(schedule));
    autosizeMaximumFlowRate();
    OS_ASSERT(setPressureRise(250.0));
    OS_ASSERT(setEndUseSubcategory(""));
  }

  FanConstantVolume::FanConstantVolume(std::shared_ptr<detail::FanConstantVolume_Impl> impl) : StraightComponent(std::move(impl)) {}

  IddObjectType FanConstantVolume::iddObjectType() {
    return IddObjectType::Fan_ConstantVolume;
  }

  bool FanConstantVolume::addToNode(Node& node) {
    return getImpl<detail::FanConstantVolume_Impl>()->addToNode(node);
  }

  Schedule FanConstantVolume::availabilitySchedule() const {
    return getImpl<detail::FanConstantVolume_Impl>()->availabilitySchedule();
  }

  bool FanConstantVolume::setAvailabilitySchedule(Schedule& schedule) {
    return getImpl<detail::FanConstantVolume_Impl>()->setAvailabilitySchedule(schedule);
  }

  double FanConstantVolume::fanTotalEfficiency() const {
    return getImpl<detail::FanConstantVolume_Impl>()->fanTotalEfficiency();
  }

  bool FanConstantVolume::setFanTotalEfficiency(double fanTotalEfficiency) {
    return getImpl<detail::FanConstantVolume_Impl>()->setFanTotalEfficiency(fanTotalEfficiency);
  }

  double FanConstantVolume::fanEfficiency() const {
    return getImpl<detail::FanConstantVolume_Impl>()->fanTotalEfficiency();
  }

  bool FanConstantVolume::setFanEfficiency(double fanEfficiency) {
    return getImpl<detail::FanConstantVolume_Impl>()->setFanTotalEfficiency(fanEfficiency);
  }

  double FanConstantVolume::pressureRise() const {
    return getImpl<detail::FanConstantVolume_Impl>()->pressureRise();
  }

  bool FanConstantVolume::setPressureRise(double pressureRise) {
    return getImpl<detail::FanConstantVolume_Impl>()->setPressureRise(pressureRise);
  }

  boost::optional<double> FanConstantVolume::maximumFlowRate() const {
    return getImpl<detail::FanConstantVolume_Impl>()->maximumFlowRate();
  }

  bool FanConstantVolume::isMaximumFlowRateAutosized() const {
    return getImpl<detail::FanConstantVolume_Impl>()->isMaximumFlowRateAutosized();
  }

  bool FanConstantVolume::setMaximumFlowRate(double maximumFlowRate) {
    return getImpl<detail::FanConstantVolume_Impl>()->setMaximumFlowRate(maximumFlowRate);
  }

  void FanConstantVolume::resetMaximumFlowRate() {
    getImpl<detail::FanConstantVolume_Impl>()->resetMaximumFlowRate();
  }

  void FanConstantVolume::autosizeMaximumFlowRate() {
    getImpl<detail::FanConstantVolume_Impl>()->autosizeMaximumFlowRate();
  }

  double FanConstantVolume::motorEfficiency() const {
    return getImpl<detail::FanConstantVolume_Impl>()->motorEfficiency();
  }

  bool FanConstantVolume::setMotorEfficiency(double motorEfficiency) {
    return getImpl<detail::FanConstantVolume_Impl>()->setMotorEfficiency(motorEfficiency);
  }

  double FanConstantVolume::motorInAirstreamFraction() const {
    return getImpl<detail::FanConstantVolume_Impl>()->motorInAirstreamFraction();
  }

  bool FanConstantVolume::setMotorInAirstreamFraction(double motorInAirstreamFraction) {
    return getImpl<detail::FanConstantVolume_Impl>()->setMotorInAirstreamFraction(motorInAirstreamFraction);
  }

  std::string FanConstantVolume::endUseSubcategory() const {
    return getImpl<detail::FanConstantVolume_Impl>()->endUseSubcategory();
  }

  bool FanConstantVolume::setEndUseSubcategory(const std::string& endUseSubcategory) {
    return getImpl<detail::FanConstantVolume_Impl>()->setEndUseSubcategory(endUseSubcategory);
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    const std::vector<std::string>& FanConstantVolume_Impl::outputVariableNames() const {
      static const std::vector<std::string> results{"Fan Electricity Rate", "Fan Rise in Air Temperature", "Fan Heat Gain to Air",
                                                    "Fan Electricity Energy", "Fan Air Mass Flow Rate"};
      return results;
    }

    unsigned FanConstantVolume_Impl::inletPort() const {
      return Fan_ConstantVolumeFields::AirInletNodeName;
    }

    unsigned FanConstantVolume_Impl::outletPort() const {
      return Fan_ConstantVolumeFields::AirOutletNodeName;
    }

    bool FanConstantVolume_Impl::addToNode(Node& node) {
      if (node.airLoopHVACOutdoorAirSystem()) {
        return StraightComponent_Impl::addToNode(node);
      }

      auto airLoop = node.airLoopHVAC();

      if (airLoop && airLoop->supplyComponent(node.handle())) {
        if (!StraightComponent_Impl::addToNode(node)) {
          return false;
        }

        if (airLoop) {
          auto airLoopImpl = airLoop->getImpl<openstudio::epmodel::detail::AirLoopHVAC_Impl>();
          OS_ASSERT(airLoopImpl);
          airLoopImpl->syncSetpointManagerMixedAirFanNodes();
        }
        return true;
      }

      return false;
    }

    openstudio::epmodel::Schedule FanConstantVolume_Impl::availabilitySchedule() const {
      auto value =
        getObject<ModelObject>().getModelObjectTarget<openstudio::epmodel::Schedule>(openstudio::Fan_ConstantVolumeFields::AvailabilityScheduleName);
      OS_ASSERT(value);
      return *value;
    }

    bool FanConstantVolume_Impl::setAvailabilitySchedule(openstudio::epmodel::Schedule& schedule) {
      return ModelObject_Impl::setSchedule(openstudio::Fan_ConstantVolumeFields::AvailabilityScheduleName, "FanConstantVolume", "Availability",
                                           schedule);
    }

    double FanConstantVolume_Impl::fanTotalEfficiency() const {
      const auto value = getDouble(openstudio::Fan_ConstantVolumeFields::FanTotalEfficiency, true);
      OS_ASSERT(value);
      return *value;
    }

    bool FanConstantVolume_Impl::setFanTotalEfficiency(double fanTotalEfficiency) {
      return setDouble(openstudio::Fan_ConstantVolumeFields::FanTotalEfficiency, fanTotalEfficiency);
    }

    double FanConstantVolume_Impl::pressureRise() const {
      const auto value = getDouble(openstudio::Fan_ConstantVolumeFields::PressureRise, true);
      OS_ASSERT(value);
      return *value;
    }

    bool FanConstantVolume_Impl::setPressureRise(double pressureRise) {
      return setDouble(openstudio::Fan_ConstantVolumeFields::PressureRise, pressureRise);
    }

    boost::optional<double> FanConstantVolume_Impl::maximumFlowRate() const {
      return getDouble(openstudio::Fan_ConstantVolumeFields::MaximumFlowRate, true);
    }

    bool FanConstantVolume_Impl::isMaximumFlowRateAutosized() const {
      if (const auto value = getString(openstudio::Fan_ConstantVolumeFields::MaximumFlowRate, true)) {
        return openstudio::istringEqual(*value, "autosize");
      }
      return false;
    }

    bool FanConstantVolume_Impl::setMaximumFlowRate(double maximumFlowRate) {
      return setDouble(openstudio::Fan_ConstantVolumeFields::MaximumFlowRate, maximumFlowRate);
    }

    void FanConstantVolume_Impl::resetMaximumFlowRate() {
      OS_ASSERT(setString(openstudio::Fan_ConstantVolumeFields::MaximumFlowRate, ""));
    }

    void FanConstantVolume_Impl::autosizeMaximumFlowRate() {
      OS_ASSERT(setString(openstudio::Fan_ConstantVolumeFields::MaximumFlowRate, "autosize"));
    }

    double FanConstantVolume_Impl::motorEfficiency() const {
      const auto value = getDouble(openstudio::Fan_ConstantVolumeFields::MotorEfficiency, true);
      OS_ASSERT(value);
      return *value;
    }

    bool FanConstantVolume_Impl::setMotorEfficiency(double motorEfficiency) {
      return setDouble(openstudio::Fan_ConstantVolumeFields::MotorEfficiency, motorEfficiency);
    }

    double FanConstantVolume_Impl::motorInAirstreamFraction() const {
      const auto value = getDouble(openstudio::Fan_ConstantVolumeFields::MotorInAirstreamFraction, true);
      OS_ASSERT(value);
      return *value;
    }

    bool FanConstantVolume_Impl::setMotorInAirstreamFraction(double motorInAirstreamFraction) {
      return setDouble(openstudio::Fan_ConstantVolumeFields::MotorInAirstreamFraction, motorInAirstreamFraction);
    }

    std::string FanConstantVolume_Impl::endUseSubcategory() const {
      const auto value = getString(openstudio::Fan_ConstantVolumeFields::EndUseSubcategory, true);
      OS_ASSERT(value);
      return *value;
    }

    bool FanConstantVolume_Impl::setEndUseSubcategory(const std::string& endUseSubcategory) {
      return setString(openstudio::Fan_ConstantVolumeFields::EndUseSubcategory, endUseSubcategory);
    }

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio
