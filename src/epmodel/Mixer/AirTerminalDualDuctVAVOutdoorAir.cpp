/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "Mixer/AirTerminalDualDuctVAVOutdoorAir.hpp"
#include "Mixer/AirTerminalDualDuctVAVOutdoorAir_Impl.hpp"

#include "Loop/AirLoopHVAC_Impl.hpp"
#include "Model.hpp"
#include "Schedule/Schedule.hpp"
#include "Schedule/Schedule_Impl.hpp"
#include "StraightComponent/Node.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/core/StringHelpers.hpp>
#include <utilities/idd/AirTerminal_DualDuct_VAV_OutdoorAir_FieldEnums.hxx>
#include <utilities/idd/IddEnums.hxx>
#include <utilities/idd/IddFactory.hxx>
#include <utilities/idd/IddObject.hpp>

#include <limits>

namespace openstudio {
namespace epmodel {

  AirTerminalDualDuctVAVOutdoorAir::AirTerminalDualDuctVAVOutdoorAir(const Model& model)
    : Mixer(AirTerminalDualDuctVAVOutdoorAir::iddObjectType(), model) {
    auto alwaysOn = model.alwaysOnDiscreteSchedule();
    const bool availabilityScheduleSet =
      setPointer(openstudio::AirTerminal_DualDuct_VAV_OutdoorAirFields::AvailabilityScheduleName, alwaysOn.handle());
    OS_ASSERT(availabilityScheduleSet);
    (void)availabilityScheduleSet;

    // Keep non-optional scalar getter strictness aligned with preserved model API.
    const bool ventilationModeSet = setPerPersonVentilationRateMode("CurrentOccupancy");
    OS_ASSERT(ventilationModeSet);
    (void)ventilationModeSet;

    // Mirror model constructor autosize behavior for Maximum Terminal Air Flow Rate.
    autosizeMaximumTerminalAirFlowRate();
  }

  AirTerminalDualDuctVAVOutdoorAir::AirTerminalDualDuctVAVOutdoorAir(std::shared_ptr<detail::AirTerminalDualDuctVAVOutdoorAir_Impl> impl)
    : Mixer(std::move(impl)) {}

  IddObjectType AirTerminalDualDuctVAVOutdoorAir::iddObjectType() {
    return IddObjectType::AirTerminal_DualDuct_VAV_OutdoorAir;
  }

  Schedule AirTerminalDualDuctVAVOutdoorAir::availabilitySchedule() const {
    return getImpl<detail::AirTerminalDualDuctVAVOutdoorAir_Impl>()->availabilitySchedule();
  }

  bool AirTerminalDualDuctVAVOutdoorAir::setAvailabilitySchedule(Schedule& schedule) {
    return getImpl<detail::AirTerminalDualDuctVAVOutdoorAir_Impl>()->setAvailabilitySchedule(schedule);
  }

  std::vector<std::string> AirTerminalDualDuctVAVOutdoorAir::perPersonVentilationRateModeValues() {
    return getIddKeyNames(IddFactory::instance().getObject(iddObjectType()).get(),
                          openstudio::AirTerminal_DualDuct_VAV_OutdoorAirFields::PerPersonVentilationRateMode);
  }

  boost::optional<double> AirTerminalDualDuctVAVOutdoorAir::maximumTerminalAirFlowRate() const {
    return getImpl<detail::AirTerminalDualDuctVAVOutdoorAir_Impl>()->maximumTerminalAirFlowRate();
  }

  bool AirTerminalDualDuctVAVOutdoorAir::isMaximumTerminalAirFlowRateAutosized() const {
    return getImpl<detail::AirTerminalDualDuctVAVOutdoorAir_Impl>()->isMaximumTerminalAirFlowRateAutosized();
  }

  bool AirTerminalDualDuctVAVOutdoorAir::setMaximumTerminalAirFlowRate(double maximumTerminalAirFlowRate) {
    return getImpl<detail::AirTerminalDualDuctVAVOutdoorAir_Impl>()->setMaximumTerminalAirFlowRate(maximumTerminalAirFlowRate);
  }

  void AirTerminalDualDuctVAVOutdoorAir::autosizeMaximumTerminalAirFlowRate() {
    getImpl<detail::AirTerminalDualDuctVAVOutdoorAir_Impl>()->autosizeMaximumTerminalAirFlowRate();
  }

  std::string AirTerminalDualDuctVAVOutdoorAir::perPersonVentilationRateMode() const {
    return getImpl<detail::AirTerminalDualDuctVAVOutdoorAir_Impl>()->perPersonVentilationRateMode();
  }

  bool AirTerminalDualDuctVAVOutdoorAir::setPerPersonVentilationRateMode(const std::string& perPersonVentilationRateMode) {
    return getImpl<detail::AirTerminalDualDuctVAVOutdoorAir_Impl>()->setPerPersonVentilationRateMode(perPersonVentilationRateMode);
  }

  boost::optional<Node> AirTerminalDualDuctVAVOutdoorAir::outdoorAirInletNode() const {
    return getImpl<detail::AirTerminalDualDuctVAVOutdoorAir_Impl>()->outdoorAirInletNode();
  }

  boost::optional<Node> AirTerminalDualDuctVAVOutdoorAir::recirculatedAirInletNode() const {
    return getImpl<detail::AirTerminalDualDuctVAVOutdoorAir_Impl>()->recirculatedAirInletNode();
  }

  bool AirTerminalDualDuctVAVOutdoorAir::addToNode(Node& node) {
    return getImpl<detail::AirTerminalDualDuctVAVOutdoorAir_Impl>()->addToNode(node);
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    const std::vector<std::string>& AirTerminalDualDuctVAVOutdoorAir_Impl::outputVariableNames() const {
      static const std::vector<std::string> result{// These apply to all AirTerminals
                                                   "Zone Air Terminal Sensible Heating Energy",
                                                   "Zone Air Terminal Sensible Heating Rate",
                                                   "Zone Air Terminal Sensible Cooling Energy",
                                                   "Zone Air Terminal Sensible Cooling Rate",

                                                   "Zone Air Terminal Outdoor Air Duct Damper Position",
                                                   "Zone Air Terminal Recirculated Air Duct Damper Position",
                                                   "Zone Air Terminal Outdoor Air Fraction"};
      return result;
    }

    unsigned AirTerminalDualDuctVAVOutdoorAir_Impl::outletPort() const {
      return openstudio::AirTerminal_DualDuct_VAV_OutdoorAirFields::AirOutletNodeName;
    }

    unsigned AirTerminalDualDuctVAVOutdoorAir_Impl::inletPort(unsigned branchIndex) const {
      if (branchIndex == 0u) {
        return openstudio::AirTerminal_DualDuct_VAV_OutdoorAirFields::OutdoorAirInletNodeName;
      }
      if (branchIndex == 1u) {
        return openstudio::AirTerminal_DualDuct_VAV_OutdoorAirFields::RecirculatedAirInletNodeName;
      }
      return std::numeric_limits<unsigned>::max();
    }

    bool AirTerminalDualDuctVAVOutdoorAir_Impl::addToNode(openstudio::epmodel::Node& node) {
      auto terminal = getObject<AirTerminalDualDuctVAVOutdoorAir>().cast<Mixer>();
      return AirLoopHVAC_Impl::addDualDuctTerminalToNode(terminal, node);
    }

    std::vector<openstudio::IdfObject> AirTerminalDualDuctVAVOutdoorAir_Impl::remove() {
      auto terminal = getObject<AirTerminalDualDuctVAVOutdoorAir>().cast<Mixer>();
      if (!AirLoopHVAC_Impl::removeDualDuctTerminalFromAirLoopHVAC(terminal)) {
        return {};
      }
      return Mixer_Impl::remove();
    }

    boost::optional<openstudio::epmodel::Node> AirTerminalDualDuctVAVOutdoorAir_Impl::outdoorAirInletNode() const {
      if (auto object = inletModelObject(0u)) {
        return object->optionalCast<Node>();
      }
      return boost::none;
    }

    boost::optional<openstudio::epmodel::Node> AirTerminalDualDuctVAVOutdoorAir_Impl::recirculatedAirInletNode() const {
      if (auto object = inletModelObject(1u)) {
        return object->optionalCast<Node>();
      }
      return boost::none;
    }

    Schedule AirTerminalDualDuctVAVOutdoorAir_Impl::availabilitySchedule() const {
      auto schedule =
        getObject<ModelObject>().getModelObjectTarget<Schedule>(openstudio::AirTerminal_DualDuct_VAV_OutdoorAirFields::AvailabilityScheduleName);
      OS_ASSERT(schedule);
      return *schedule;
    }

    bool AirTerminalDualDuctVAVOutdoorAir_Impl::setAvailabilitySchedule(Schedule& schedule) {
      return ModelObject_Impl::setSchedule(openstudio::AirTerminal_DualDuct_VAV_OutdoorAirFields::AvailabilityScheduleName,
                                           "AirTerminalDualDuctVAVOutdoorAir", "Availability Schedule", schedule);
    }

    boost::optional<double> AirTerminalDualDuctVAVOutdoorAir_Impl::maximumTerminalAirFlowRate() const {
      return getDouble(openstudio::AirTerminal_DualDuct_VAV_OutdoorAirFields::MaximumTerminalAirFlowRate, true);
    }

    bool AirTerminalDualDuctVAVOutdoorAir_Impl::isMaximumTerminalAirFlowRateAutosized() const {
      if (auto value = getString(openstudio::AirTerminal_DualDuct_VAV_OutdoorAirFields::MaximumTerminalAirFlowRate, true)) {
        return openstudio::istringEqual(*value, "autosize");
      }
      return false;
    }

    bool AirTerminalDualDuctVAVOutdoorAir_Impl::setMaximumTerminalAirFlowRate(double maximumTerminalAirFlowRate) {
      return setDouble(openstudio::AirTerminal_DualDuct_VAV_OutdoorAirFields::MaximumTerminalAirFlowRate, maximumTerminalAirFlowRate);
    }

    void AirTerminalDualDuctVAVOutdoorAir_Impl::autosizeMaximumTerminalAirFlowRate() {
      const bool autosized = setString(openstudio::AirTerminal_DualDuct_VAV_OutdoorAirFields::MaximumTerminalAirFlowRate, "autosize");
      OS_ASSERT(autosized);
      (void)autosized;
    }

    std::string AirTerminalDualDuctVAVOutdoorAir_Impl::perPersonVentilationRateMode() const {
      const auto value = getString(openstudio::AirTerminal_DualDuct_VAV_OutdoorAirFields::PerPersonVentilationRateMode, true);
      OS_ASSERT(value);
      return *value;
    }

    bool AirTerminalDualDuctVAVOutdoorAir_Impl::setPerPersonVentilationRateMode(const std::string& perPersonVentilationRateMode) {
      return setString(openstudio::AirTerminal_DualDuct_VAV_OutdoorAirFields::PerPersonVentilationRateMode, perPersonVentilationRateMode);
    }

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio
