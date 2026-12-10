/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "ModelObject.hpp"
#include "ModelObject_Impl.hpp"
#include "Model.hpp"
#include "Model_Impl.hpp"
#include "Node.hpp"
#include "ResourceObject/ScheduleTypeLimits.hpp"
#include "ResourceObject/ScheduleTypeLimits_Impl.hpp"
#include "Schedule/Schedule.hpp"

#include "../../utilities/core/Assert.hpp"
#include "../../utilities/core/StringHelpers.hpp"
#include "../../utilities/idf/IdfObject.hpp"
#include "../../utilities/idf/WorkspaceObject_Impl.hpp"
#include "../../utilities/sql/SqlFile.hpp"

#include <array>
#include <cmath>
#include <limits>
#include <string>

namespace openstudio {
namespace epmodel {

  ModelObject::ModelObject(IddObjectType type, const Model& model, bool fastName, bool isTransient)
    : WorkspaceObject(model.getImpl<detail::Model_Impl>()->createObject(IdfObject(type, fastName), false, isTransient)) {
    auto modelImpl = model.getImpl<detail::Model_Impl>();
    openstudio::detail::WorkspaceObject_ImplPtrVector impls;
    impls.push_back(openstudio::IdfObject::getImpl<openstudio::detail::WorkspaceObject_Impl>());
    modelImpl->addObjects(impls, openstudio::UHPointerVector(), openstudio::HUPointerVector(), false, false, false);
  }

  ModelObject::ModelObject(std::shared_ptr<ImplType> impl) : WorkspaceObject(std::move(impl)) {}

  Model ModelObject::model() const {
    return getImpl<detail::ModelObject_Impl>()->model();
  }

  ModelObject ModelObject::create(IddObjectType type, const Model& model, bool fastName) {
    return ModelObject(type, model, fastName);
  }

  bool ModelObject::operator<(const ModelObject& right) const {
    return (getImpl<detail::ModelObject_Impl>()) < (right.getImpl<detail::ModelObject_Impl>());
  }

  bool ModelObject::operator==(const ModelObject& other) const {
    return (handle() == other.handle());
  }

  bool ModelObject::operator!=(const ModelObject& other) const {
    return (handle() != other.handle());
  }

  boost::optional<double> ModelObject::getAutosizedValue(const std::string& valueName, const std::string& units) const {
    return getImpl<detail::ModelObject_Impl>()->getAutosizedValue(valueName, units);
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    struct ScheduleTypeSpec
    {
      const char* className;
      const char* scheduleDisplayName;
      bool isContinuous;
      bool enforceNumericType;
      const char* unitType;
      double lowerLimitValue;
      double upperLimitValue;
    };

    static constexpr double kNoLower = -std::numeric_limits<double>::infinity();
    static constexpr double kNoUpper = std::numeric_limits<double>::infinity();

    const ScheduleTypeSpec* findScheduleTypeSpec(const std::string& className, const std::string& scheduleDisplayName) {
      static constexpr std::array<ScheduleTypeSpec, 245> specs{{
        {"AirLoopHVAC", "Availability Manager Scheduled On", false, true, "Availability", 0.0, 1.0},
        {"AirLoopHVACDedicatedOutdoorAirSystem", "Availability Schedule", false, true, "Availability", 0.0, 1.0},
        {"AirConditionerVariableRefrigerantFlow", "Availability Schedule", false, true, "Availability", 0.0, 1.0},
        {"AirConditionerVariableRefrigerantFlow", "Thermostat Priority Schedule", false, true, "ControlMode", 0.0, 1.0},
        {"AirConditionerVariableRefrigerantFlow", "Basin Heater Operating Schedule", false, true, "Availability", 0.0, 1.0},
        {"ControllerOutdoorAir", "Minimum Outdoor Air", true, true, "", 0.0, 1.0},
        {"ControllerOutdoorAir", "Minimum Fraction of Outdoor Air", true, true, "", 0.0, 1.0},
        {"ControllerOutdoorAir", "Maximum Fraction of Outdoor Air", true, true, "", 0.0, 1.0},
        {"ControllerOutdoorAir", "Time of Day Economizer Control", false, true, "Availability", 0.0, 1.0},
        {"ControllerMechanicalVentilation", "Availability Schedule", false, true, "Availability", 0.0, 1.0},
        {"DesignSpecificationOutdoorAir", "Outdoor Air Flow Rate", true, true, "", 0.0, 1.0},
        {"ElectricEquipmentInstance", "Electric Equipment", true, false, "", 0.0, 1.0},
        {"ElectricEquipmentITEAirCooledDefinition", "Supply Temperature Difference Schedule", true, true, "Temperature", 0.0, kNoUpper},
        {"ElectricEquipmentITEAirCooledDefinition", "Return Temperature Difference Schedule", true, true, "Temperature", kNoLower, 0.0},
        {"ElectricEquipmentITEAirCooledInstance", "Design Power Input", true, false, "", 0.0, 1.0},
        {"ElectricEquipmentITEAirCooledInstance", "CPU Loading", true, false, "", 0.0, 1.0},
        {"ElectricLoadCenterDistribution", "Track  Scheme", true, false, "", 0.0, kNoUpper},
        {"ElectricLoadCenterDistribution", "Storage Charge Power Fraction", true, false, "", 0.0, 1.0},
        {"ElectricLoadCenterDistribution", "Storage Discharge Power Fraction", true, false, "", 0.0, 1.0},
        {"ElectricLoadCenterDistribution", "Storage Control Utility Demand Target Fraction", true, false, "", -1.0, 1.0},
        {"ElectricLoadCenterInverterLookUpTable", "Availability", false, true, "Availability", 0.0, 1.0},
        {"ElectricLoadCenterInverterSimple", "Availability", false, true, "Availability", 0.0, 1.0},
        {"ElectricLoadCenterStorageSimple", "Availability", false, true, "Availability", 0.0, 1.0},
        {"ElectricLoadCenterStorageConverter", "Availability", false, true, "Availability", 0.0, 1.0},
        {"ElectricLoadCenterStorageLiIonNMCBattery", "Availability", false, true, "Availability", 0.0, 1.0},
        {"ElectricLoadCenterTransformer", "Availability", false, true, "Availability", 0.0, 1.0},
        {"GeneratorWindTurbine", "Availability", false, true, "Availability", 0.0, 1.0},
        {"GasEquipmentInstance", "Gas Equipment", true, false, "", 0.0, 1.0},
        {"HotWaterEquipmentInstance", "Hot Water Equipment", true, false, "", 0.0, 1.0},
        {"LightsInstance", "Lighting", true, false, "", 0.0, 1.0},
        {"OtherEquipmentInstance", "Other Equipment", true, false, "", kNoLower, kNoUpper},
        {"PeopleInstance", "Number of People", true, false, "", 0.0, 1.0},
        {"PeopleInstance", "Activity Level", true, false, "ActivityLevel", 0.0, kNoUpper},
        {"PeopleInstance", "Work Efficiency", true, false, "", 0.0, 1.0},
        {"PeopleInstance", "Clothing Insulation Calculation Method", false, true, "", 1.0, 2.0},
        {"PeopleInstance", "Clothing Insulation", true, false, "ClothingInsulation", 0.0, kNoUpper},
        {"PeopleInstance", "Air Velocity", true, false, "Velocity", 0.0, kNoUpper},
        {"PeopleInstance", "Ankle Level Air Velocity", true, false, "Velocity", 0.0, kNoUpper},
        {"SteamEquipmentInstance", "Steam Equipment", true, false, "", 0.0, 1.0},
        {"SwimmingPoolIndoor", "Activity Factor", true, false, "", 0.0, kNoUpper},
        {"SwimmingPoolIndoor", "Make-up Water Supply", true, true, "Temperature", kNoLower, kNoUpper},
        {"SwimmingPoolIndoor", "Cover", true, false, "", 0.0, 1.0},
        {"SwimmingPoolIndoor", "Setpoint Temperature Schedule", true, true, "Temperature", kNoLower, kNoUpper},
        {"SwimmingPoolIndoor", "People Schedule", true, false, "", 0.0, 1.0},
        {"SwimmingPoolIndoor", "People Heat Gain Schedule", true, true, "ActivityLevel", 0.0, kNoUpper},
        {"AvailabilityManagerScheduled", "Availability Manager Scheduled", false, true, "Availability", 0.0, 1.0},
        {"AvailabilityManagerScheduledOn", "Availability Manager Scheduled On", false, true, "Availability", 0.0, 1.0},
        {"AvailabilityManagerScheduledOff", "Availability Manager Scheduled Off", false, true, "Availability", 0.0, 1.0},
        {"SetpointManagerScheduled", "(Exact, Min, Max) Temperature", true, true, "Temperature", kNoLower, kNoUpper},
        {"SetpointManagerScheduled", "(Exact, Min, Max) Humidity Ratio", true, true, "Dimensionless", 0.0, kNoUpper},
        {"SetpointManagerScheduled", "(Exact, Min, Max) Mass Flow Rate", true, true, "MassFlowRate", 0.0, kNoUpper},
        {"SetpointManagerScheduledDualSetpoint", "High Setpoint", true, true, "Temperature", kNoLower, kNoUpper},
        {"SetpointManagerScheduledDualSetpoint", "Low Setpoint", true, true, "Temperature", kNoLower, kNoUpper},
        {"SetpointManagerOutdoorAirReset", "Setpoint Manager Outdoor Air Reset", true, true, "", 0.0, kNoUpper},
        {"ThermostatSetpointDualSetpoint", "Heating Setpoint Temperature", true, true, "Temperature", kNoLower, kNoUpper},
        {"ThermostatSetpointDualSetpoint", "Cooling Setpoint Temperature", true, true, "Temperature", kNoLower, kNoUpper},
        {"ZoneControlThermostatStagedDualSetpoint", "Heating Temperature Setpoint Schedule", true, true, "Temperature", kNoLower, kNoUpper},
        {"ZoneControlThermostatStagedDualSetpoint", "Cooling Temperature Setpoint Base Schedule", true, true, "Temperature", kNoLower, kNoUpper},
        {"ZoneControlHumidistat", "Humidifying Relative Humidity Setpoint", true, true, "Percent", 0.0, 100.0},
        {"ZoneControlHumidistat", "Dehumidifying Relative Humidity Setpoint", true, true, "Percent", 0.0, 100.0},
        {"ZoneControlContaminantController", "Carbon Dioxide Control Availability", false, true, "Availability", 0.0, 1.0},
        {"ZoneControlContaminantController", "Carbon Dioxide Setpoint", true, true, "", 0.0, kNoUpper},
        {"ZoneControlContaminantController", "Minimum Carbon Dioxide Concentration", true, true, "", 0.0, kNoUpper},
        {"ZoneControlContaminantController", "Generic Contaminant Control Availability", false, true, "Availability", 0.0, 1.0},
        {"ZoneControlContaminantController", "Generic Contaminant Setpoint", true, true, "", 0.0, kNoUpper},
        {"FanConstantVolume", "Availability", false, true, "Availability", 0.0, 1.0},
        {"FanOnOff", "Availability", false, true, "Availability", 0.0, 1.0},
        {"FanVariableVolume", "Availability", false, true, "Availability", 0.0, 1.0},
        {"FanSystemModel", "Availability", false, true, "Availability", 0.0, 1.0},
        {"FanZoneExhaust", "Availability", false, true, "Availability", 0.0, 1.0},
        {"FanZoneExhaust", "Flow Fraction", true, true, "Dimensionless", 0.0, 1.0},
        {"FanZoneExhaust", "Minimum Zone Temperature Limit", true, true, "Temperature", kNoLower, kNoUpper},
        {"FanZoneExhaust", "Balanced Exhaust Fraction", true, true, "Dimensionless", 0.0, 1.0},
        {"ZoneHVACUnitHeater", "Availability", false, true, "Availability", 0.0, 1.0},
        {"ZoneHVACUnitVentilator", "Availability", false, true, "Availability", 0.0, 1.0},
        {"ZoneHVACUnitVentilator", "Supply Air Fan Operating Mode", false, true, "Availability", 0.0, 1.0},
        {"ZoneHVACFourPipeFanCoil", "Availability", false, true, "Availability", 0.0, 1.0},
        {"ZoneHVACFourPipeFanCoil", "Outdoor Air", true, true, "Dimensionless", 0.0, 1.0},
        {"ZoneHVACFourPipeFanCoil", "Supply Air Fan Operating Mode", false, true, "Availability", 0.0, 1.0},
        {"ZoneHVACPackagedTerminalAirConditioner", "Availability", false, true, "Availability", 0.0, 1.0},
        {"ZoneHVACPackagedTerminalAirConditioner", "Supply Air Fan Operating Mode", false, true, "ControlMode", 0.0, 1.0},
        {"ZoneHVACPackagedTerminalHeatPump", "Availability", false, true, "Availability", 0.0, 1.0},
        {"ZoneHVACPackagedTerminalHeatPump", "Supply Air Fan Operating Mode", false, true, "ControlMode", 0.0, 1.0},
        {"ZoneHVACWaterToAirHeatPump", "Availability", false, true, "Availability", 0.0, 1.0},
        {"ZoneHVACWaterToAirHeatPump", "Supply Air Fan Operating Mode", false, true, "Availability", 0.0, 1.0},
        {"ZoneHVACBaseboardConvectiveElectric", "Availability", false, true, "Availability", 0.0, 1.0},
        {"ZoneVentilationWindandStackOpenArea", "Opening Area Fraction Schedule", true, false, "", 0.0, 1.0},
        {"ZoneVentilationWindandStackOpenArea", "Minimum Indoor Temperature", true, true, "Temperature", kNoLower, kNoUpper},
        {"ZoneVentilationWindandStackOpenArea", "Maximum Indoor Temperature", true, true, "Temperature", kNoLower, kNoUpper},
        {"ZoneVentilationWindandStackOpenArea", "Delta Temperature", true, true, "DeltaTemperature", kNoLower, kNoUpper},
        {"ZoneVentilationWindandStackOpenArea", "Minimum Outdoor Temperature", true, true, "Temperature", kNoLower, kNoUpper},
        {"ZoneVentilationWindandStackOpenArea", "Maximum Outdoor Temperature", true, true, "Temperature", kNoLower, kNoUpper},
        {"ZoneHVACBaseboardConvectiveWater", "Availability", false, true, "Availability", 0.0, 1.0},
        {"ZoneHVACIdealLoadsAirSystem", "Availability", false, true, "Availability", 0.0, 1.0},
        {"ZoneHVACIdealLoadsAirSystem", "Heating Availability", false, true, "Availability", 0.0, 1.0},
        {"ZoneHVACIdealLoadsAirSystem", "Cooling Availability", false, true, "Availability", 0.0, 1.0},
        {"ZoneHVACIdealLoadsAirSystem", "Heating Fuel Efficiency", true, true, "", kNoLower, kNoUpper},
        {"ZoneHVACIdealLoadsAirSystem", "Cooling Fuel Efficiency", true, true, "", kNoLower, kNoUpper},
        {"ZoneHVACDehumidifierDX", "Availability", false, true, "Availability", 0.0, 1.0},
        {"ZoneHVACBaseboardRadiantConvectiveWater", "Availability", false, true, "Availability", 0.0, 1.0},
        {"ZoneHVACBaseboardRadiantConvectiveElectric", "Availability", false, true, "Availability", 0.0, 1.0},
        {"ZoneHVACHighTemperatureRadiant", "Availability", false, true, "Availability", 0.0, 1.0},
        {"ZoneHVACHighTemperatureRadiant", "Heating Setpoint Temperature", true, true, "Temperature", kNoLower, kNoUpper},
        {"ZoneHVACLowTemperatureRadiantElectric", "Availability", false, true, "Availability", 0.0, 1.0},
        {"ZoneHVACLowTemperatureRadiantElectric", "Heating Setpoint Temperature", true, true, "Temperature", kNoLower, kNoUpper},
        {"ZoneHVACEnergyRecoveryVentilator", "Availability", false, true, "Availability", 0.0, 1.0},
        {"ZoneHVACEnergyRecoveryVentilatorController", "Time of Day Economizer Flow Control", true, true, "", 0.0, 1.0},
        {"ZoneHVACEvaporativeCoolerUnit", "Availability", false, true, "Availability", 0.0, 1.0},
        {"EvaporativeCoolerDirectResearchSpecial", "Availability", false, false, "Availability", 0.0, 1.0},
        {"EvaporativeCoolerIndirectResearchSpecial", "Availability", false, false, "Availability", 0.0, 1.0},
        {"ZoneHVACTerminalUnitVariableRefrigerantFlow", "Terminal Unit Availability", false, true, "Availability", 0.0, 1.0},
        {"ZoneHVACTerminalUnitVariableRefrigerantFlow", "Supply Air Fan Operating Mode", false, true, "Availability", 0.0, 1.0},
        {"AirTerminalDualDuctConstantVolume", "Availability Schedule", false, true, "Availability", 0.0, 1.0},
        {"AirTerminalDualDuctVAV", "Availability Schedule", false, true, "Availability", 0.0, 1.0},
        {"AirTerminalDualDuctVAV", "Minimum Air Flow Turndown", true, true, "", 0.0, 1.0},
        {"AirTerminalDualDuctVAVOutdoorAir", "Availability Schedule", false, true, "Availability", 0.0, 1.0},
        {"AirTerminalSingleDuctConstantVolumeCooledBeam", "Availability", false, true, "Availability", 0.0, 1.0},
        {"AirLoopHVACUnitarySystem", "Availability", false, true, "Availability", 0.0, 1.0},
        {"AirLoopHVACUnitarySystem", "Supply Air Fan Operating Mode", false, true, "Availability", 0.0, 1.0},
        {"AirTerminalSingleDuctConstantVolumeFourPipeInduction", "Availability", false, true, "Availability", 0.0, 1.0},
        {"AirLoopHVACUnitaryHeatPumpAirToAir", "Availability", false, true, "Availability", 0.0, 1.0},
        {"AirLoopHVACUnitaryHeatPumpAirToAir", "Supply Air Fan Operating Mode", false, true, "Availability", 0.0, 1.0},
        {"AirLoopHVACUnitaryHeatPumpAirToAirMultiSpeed", "Availability Schedule", false, true, "Availability", 0.0, 1.0},
        {"AirLoopHVACUnitaryHeatPumpAirToAirMultiSpeed", "Supply Air Fan Operating Mode Schedule", false, true, "Availability", 0.0, 1.0},
        {"AirLoopHVACUnitaryHeatCool", "Availability", false, true, "Availability", 0.0, 1.0},
        {"AirLoopHVACUnitaryHeatCool", "Supply Air Fan Operating Mode", false, true, "Availability", 0.0, 1.0},
        {"AirLoopHVACUnitaryHeatCoolVAVChangeoverBypass", "Availability Schedule", false, true, "Availability", 0.0, 1.0},
        {"AirLoopHVACUnitaryHeatCoolVAVChangeoverBypass", "Outdoor Air Flow Rate Multiplier Schedule", true, true, "Dimensionless", 0.0, 1.0},
        {"AirLoopHVACUnitaryHeatCoolVAVChangeoverBypass", "Supply Air Fan Operating Mode Schedule", false, true, "Availability", 0.0, 1.0},
        {"CoilCoolingDXCurveFitPerformance", "Evaporative Condenser Basin Heater Operating Schedule", false, true, "Availability", 0.0, 1.0},
        {"CoilCoolingDXSingleSpeed", "Availability", false, true, "Availability", 0.0, 1.0},
        {"CoilCoolingDXSingleSpeed", "Basin Heater Operation", false, true, "Availability", 0.0, 1.0},
        {"CoilCoolingWater", "Availability", false, true, "Availability", 0.0, 1.0},
        {"CoilHeatingDXSingleSpeed", "Availability", false, true, "Availability", 0.0, 1.0},
        {"CoilHeatingWater", "Availability", false, true, "Availability", 0.0, 1.0},
        {"HeatExchangerFluidToFluid", "Availability", false, true, "Availability", 0.0, 1.0},
        {"HeatExchangerAirToAirSensibleAndLatent", "Availability", false, true, "Availability", 0.0, 1.0},
        {"HeatExchangerDesiccantBalancedFlow", "Availability", false, true, "Availability", 0.0, 1.0},
        {"ThermalStorageChilledWaterStratified", "Setpoint Temperature", true, true, "Temperature", kNoLower, kNoUpper},
        {"ThermalStorageChilledWaterStratified", "Ambient Temperature", true, true, "Temperature", kNoLower, kNoUpper},
        {"ThermalStorageChilledWaterStratified", "Use Side Availability", false, true, "Availability", 0.0, 1.0},
        {"ThermalStorageChilledWaterStratified", "Source Side Availability", false, true, "Availability", 0.0, 1.0},
        {"WaterHeaterMixed", "Setpoint Temperature", true, true, "Temperature", kNoLower, kNoUpper},
        {"WaterHeaterMixed", "Ambient Temperature", true, true, "Temperature", kNoLower, kNoUpper},
        {"WaterHeaterMixed", "Use Flow Rate Fraction", true, true, "Dimensionless", 0.0, 1.0},
        {"WaterHeaterMixed", "Cold Water Supply Temperature", true, true, "Temperature", kNoLower, kNoUpper},
        {"WaterHeaterMixed", "Indirect Alternate Setpoint Temperature", true, true, "Temperature", kNoLower, kNoUpper},
        {"WaterHeaterStratified", "Heater 1 Setpoint Temperature", true, true, "Temperature", kNoLower, kNoUpper},
        {"WaterHeaterStratified", "Heater 2 Setpoint Temperature", true, true, "Temperature", kNoLower, kNoUpper},
        {"WaterHeaterStratified", "Ambient Temperature", true, true, "Temperature", kNoLower, kNoUpper},
        {"WaterHeaterStratified", "Use Flow Rate Fraction", true, true, "Dimensionless", 0.0, 1.0},
        {"WaterHeaterStratified", "Cold Water Supply Temperature", true, true, "Temperature", kNoLower, kNoUpper},
        {"WaterHeaterStratified", "Indirect Alternate Setpoint Temperature", true, true, "Temperature", kNoLower, kNoUpper},
        {"WaterUseConnections", "Hot Water Supply Temperature", true, true, "Temperature", kNoLower, kNoUpper},
        {"WaterUseConnections", "Cold Water Supply Temperature", true, true, "Temperature", kNoLower, kNoUpper},
        {"WaterUseEquipment", "Flow Rate Fraction", true, true, "", 0.0, 1.0},
        {"HeatPumpAirToWater", "Operating Mode Control", false, true, "", 0.0, 2.0},
        {"RefrigerationCondenserWaterCooled", "Water Outlet Temperature", true, true, "Temperature", kNoLower, kNoUpper},
        {"RefrigerationCase", "Availability", false, true, "Availability", 0.0, 1.0},
        {"RefrigerationCase", "Case Lighting", true, true, "", 0.0, 1.0},
        {"RefrigerationCase", "Case Defrost", true, true, "", 0.0, 1.0},
        {"RefrigerationCase", "Case Defrost Drip-Down", true, true, "", 0.0, 1.0},
        {"RefrigerationCase", "Refrigerated Case Restocking", true, true, "LinearPowerDensity", 0.0, kNoUpper},
        {"RefrigerationCase", "Case Credit Fraction", true, true, "", 0.0, 1.0},
        {"RefrigerationCompressorRack", "Water Cooled Condenser Outlet Temperature", true, true, "Temperature", kNoLower, kNoUpper},
        {"RefrigerationCompressorRack", "Evaporative Condenser Availability", false, true, "Availability", 0.0, 1.0},
        {"RefrigerationCondenserEvaporativeCooled", "Evaporative Condenser Availability", false, true, "Availability", 0.0, 1.0},
        {"CentralHeatPumpSystem", "Ancillary Operation", false, true, "Availability", 0.0, 1.0},
        {"ChillerElectricEIR", "Basin Heater Operating", false, true, "Availability", 0.0, 1.0},
        {"CoolingTowerSingleSpeed", "Basin Heater Operating", false, true, "Availability", 0.0, 1.0},
        {"CoolingTowerSingleSpeed", "Blowdown Makeup Water Usage", true, true, "VolumetricFlowRate", 0.0, kNoUpper},
        {"CoolingTowerVariableSpeed", "Basin Heater Operating Schedule", false, true, "Availability", 0.0, 1.0},
        {"CoolingTowerVariableSpeed", "Blowdown Makeup Water Usage Schedule", true, true, "VolumetricFlowRate", 0.0, kNoUpper},
        {"CoolingTowerTwoSpeed", "Basin Heater Operating", false, true, "Availability", 0.0, 1.0},
        {"CoolingTowerTwoSpeed", "Blowdown Makeup Water Usage", true, true, "VolumetricFlowRate", 0.0, kNoUpper},
        {"EvaporativeFluidCoolerSingleSpeed", "Blowdown Makeup Water Usage", true, true, "VolumetricFlowRate", 0.0, kNoUpper},
        {"EvaporativeFluidCoolerTwoSpeed", "Blowdown Makeup Water Usage", true, true, "VolumetricFlowRate", 0.0, kNoUpper},
        {"ChillerElectricEIR", "Heat Recovery Inlet High Temperature Limit", true, true, "Temperature", kNoLower, kNoUpper},
        {"ChillerElectricEIR", "Temperature Difference Across Condenser", true, true, "Temperature", kNoLower, kNoUpper},
        {"ChillerElectricASHRAE205", "Ambient Temperature", true, true, "Temperature", kNoLower, kNoUpper},
        {"ChillerElectricReformulatedEIR", "Heat Recovery Inlet High Temperature Limit", true, true, "Temperature", kNoLower, kNoUpper},
        {"ChillerElectricReformulatedEIR", "Temperature Difference Across Condenser", true, true, "Temperature", kNoLower, kNoUpper},
        {"CoilWaterHeatingAirToWaterHeatPump", "Availability Schedule", false, true, "Availability", 0.0, 1.0},
        {"CoilWaterHeatingAirToWaterHeatPumpWrapped", "Availability Schedule", false, true, "Availability", 0.0, 1.0},
        {"CoilCoolingWaterToAirHeatPumpEquationFit", "Availability Schedule", false, true, "Availability", 0.0, 1.0},
        {"CoilHeatingWaterToAirHeatPumpEquationFit", "Availability Schedule", false, true, "Availability", 0.0, 1.0},
        {"CoilCoolingWaterToAirHeatPumpVariableSpeedEquationFit", "Availability Schedule", false, true, "Availability", 0.0, 1.0},
        {"CoilHeatingWaterToAirHeatPumpVariableSpeedEquationFit", "Availability Schedule", false, true, "Availability", 0.0, 1.0},
        {"CoilWaterHeatingAirToWaterHeatPumpVariableSpeed", "Availability Schedule", false, true, "Availability", 0.0, 1.0},
        {"WaterHeaterHeatPump", "Availability", false, true, "Availability", 0.0, 1.0},
        {"WaterHeaterHeatPump", "Compressor Setpoint Temperature", true, true, "Temperature", kNoLower, kNoUpper},
        {"WaterHeaterHeatPump", "Inlet Air Temperature", true, true, "Temperature", kNoLower, kNoUpper},
        {"WaterHeaterHeatPump", "Inlet Air Humidity", true, true, "Dimensionless", 0.0, 1.0},
        {"WaterHeaterHeatPump", "Compressor Ambient Temperature", true, true, "Temperature", kNoLower, kNoUpper},
        {"WaterHeaterHeatPump", "Inlet Air Mixer", true, true, "Dimensionless", 0.0, 1.0},
        {"WaterHeaterHeatPumpWrappedCondenser", "Availability", false, true, "Availability", 0.0, 1.0},
        {"WaterHeaterHeatPumpWrappedCondenser", "Compressor Setpoint Temperature", true, true, "Temperature", kNoLower, kNoUpper},
        {"WaterHeaterHeatPumpWrappedCondenser", "Inlet Air Temperature", true, true, "Temperature", kNoLower, kNoUpper},
        {"WaterHeaterHeatPumpWrappedCondenser", "Inlet Air Humidity", true, true, "Dimensionless", 0.0, 1.0},
        {"WaterHeaterHeatPumpWrappedCondenser", "Compressor Ambient Temperature", true, true, "Temperature", kNoLower, kNoUpper},
        {"WaterHeaterHeatPumpWrappedCondenser", "Inlet Air Mixer", true, true, "Dimensionless", 0.0, 1.0},
        {"DistrictCooling", "Capacity Fraction", true, true, "Dimensionless", 0.0, kNoUpper},
        {"DistrictHeatingWater", "Capacity Fraction", true, true, "Dimensionless", 0.0, kNoUpper},
        {"DistrictHeatingSteam", "Capacity Fraction", true, true, "Dimensionless", 0.0, kNoUpper},
        {"LoadProfilePlant", "Load", true, false, "", kNoLower, kNoUpper},
        {"LoadProfilePlant", "Flow Rate Fraction", true, false, "", 0.0, 1.0},
        {"PlantComponentTemperatureSource", "Source Temperature", true, false, "Temperature", kNoLower, kNoUpper},
        {"PipeIndoor", "Ambient Temperature Schedule", true, true, "Temperature", kNoLower, kNoUpper},
        {"PipeIndoor", "Ambient Air Velocity Schedule", true, true, "Velocity", 0.0, kNoUpper},
        {"PumpConstantSpeed", "Pump Flow Rate", true, true, "", 0.0, 1.0},
        {"PumpVariableSpeed", "Pump Flow Rate", true, true, "", 0.0, 1.0},
        {"PumpVariableSpeed", "Pump RPM", true, true, "RotationsPerMinute", kNoLower, kNoUpper},
        {"PumpVariableSpeed", "Minimum RPM", true, true, "RotationsPerMinute", kNoLower, kNoUpper},
        {"PumpVariableSpeed", "Maximum RPM", true, true, "RotationsPerMinute", kNoLower, kNoUpper},
        {"PumpVariableSpeed", "Minimum Pressure", true, true, "Pressure", kNoLower, kNoUpper},
        {"PumpVariableSpeed", "Maximum Pressure", true, true, "Pressure", kNoLower, kNoUpper},
        {"HeaderedPumpsConstantSpeed", "Pump Flow Rate Schedule", true, true, "", 0.0, 1.0},
        {"HeaderedPumpsVariableSpeed", "Pump Flow Rate Schedule", true, true, "", 0.0, 1.0},
        {"AirTerminalSingleDuctConstantVolumeNoReheat", "Availability", false, true, "Availability", 0.0, 1.0},
        {"AirTerminalSingleDuctConstantVolumeReheat", "Availability", false, true, "Availability", 0.0, 1.0},
        {"AirTerminalSingleDuctConstantVolumeFourPipeBeam", "Primary Air Availability", false, true, "Availability", 0.0, 1.0},
        {"AirTerminalSingleDuctConstantVolumeFourPipeBeam", "Cooling Availability", false, true, "Availability", 0.0, 1.0},
        {"AirTerminalSingleDuctConstantVolumeFourPipeBeam", "Heating Availability", false, true, "Availability", 0.0, 1.0},
        {"AirTerminalSingleDuctVAVNoReheat", "Availability", false, true, "Availability", 0.0, 1.0},
        {"AirTerminalSingleDuctVAVNoReheat", "Minimum Air Flow Fraction", true, true, "Dimensionless", 0.0, 1.0},
        {"AirTerminalSingleDuctVAVNoReheat", "Minimum Air Flow Turndown", true, true, "Dimensionless", 0.0, 1.0},
        {"AirTerminalSingleDuctVAVReheat", "Availability", false, true, "Availability", 0.0, 1.0},
        {"AirTerminalSingleDuctVAVReheat", "Minimum Air Flow Fraction", true, true, "Dimensionless", 0.0, 1.0},
        {"AirTerminalSingleDuctVAVReheat", "Minimum Air Flow Turndown", true, true, "Dimensionless", 0.0, 1.0},
        {"AirTerminalSingleDuctSeriesPIUReheat", "Availability", false, true, "Availability", 0.0, 1.0},
        {"AirTerminalSingleDuctParallelPIUReheat", "Availability", false, true, "Availability", 0.0, 1.0},
        {"AirTerminalSingleDuctVAVHeatAndCoolNoReheat", "Availability", false, true, "Availability", 0.0, 1.0},
        {"AirTerminalSingleDuctVAVHeatAndCoolNoReheat", "Minimum Air Flow Turndown", true, true, "Dimensionless", 0.0, 1.0},
        {"AirTerminalSingleDuctVAVReheatVariableSpeedFan", "Availability", false, true, "Availability", 0.0, 1.0},
        {"AirTerminalSingleDuctVAVHeatAndCoolReheat", "Availability", false, true, "Availability", 0.0, 1.0},
        {"AirTerminalSingleDuctVAVHeatAndCoolReheat", "Minimum Air Flow Turndown", true, true, "Dimensionless", 0.0, 1.0},
        {"HumidifierSteamElectric", "Availability", false, true, "Availability", 0.0, 1.0},
        {"HumidifierSteamGas", "Availability", false, true, "Availability", 0.0, 1.0},
        {"FanComponentModel", "Availability", false, true, "Availability", 0.0, 1.0},
        {"CoilWaterHeatingDesuperheater", "Availability", false, true, "Availability", 0.0, 1.0},
        {"CoilWaterHeatingDesuperheater", "Setpoint Temperature", true, true, "Temperature", kNoLower, kNoUpper},
        {"CoilHeatingGas", "Availability", false, true, "Availability", 0.0, 1.0},
        {"CoilHeatingElectric", "Availability", false, true, "Availability", 0.0, 1.0},
        {"CoilHeatingElectricMultiStage", "Availability Schedule", false, true, "Availability", 0.0, 1.0},
        {"CoilHeatingGasMultiStage", "Availability Schedule", false, true, "Availability", 0.0, 1.0},
      }};

      for (const auto& spec : specs) {
        if (openstudio::istringEqual(className, spec.className) && openstudio::istringEqual(scheduleDisplayName, spec.scheduleDisplayName)) {
          return &spec;
        }
      }

      return nullptr;
    }

    std::string defaultScheduleTypeLimitsName(const ScheduleTypeSpec& spec) {
      std::string result = spec.unitType;
      if (result.empty()) {
        if (spec.isContinuous) {
          if ((spec.lowerLimitValue == 0.0) && (spec.upperLimitValue == 1.0)) {
            result = "Fractional";
          } else {
            result = "Dimensionless";
          }
        } else if ((spec.lowerLimitValue == 0.0) && (spec.upperLimitValue == 1.0)) {
          result = "Binary";
        } else {
          result = "Integer";
        }
      } else if (openstudio::istringEqual(result, "Availability")) {
        result = "OnOff";
      }
      return result;
    }

    bool isDimensionlessEquivalentUnitType(const std::string& unitType) {
      return unitType.empty() || openstudio::istringEqual(unitType, "Dimensionless") || openstudio::istringEqual(unitType, "Availability")
             || openstudio::istringEqual(unitType, "ControlMode");
    }

    bool isUnitTypeCompatible(const ScheduleTypeSpec& spec, const openstudio::epmodel::ScheduleTypeLimits& limits) {
      std::string candidateUnitType;
      if (!limits.isUnitTypeDefaulted()) {
        candidateUnitType = limits.unitType();
      }

      if (isDimensionlessEquivalentUnitType(spec.unitType)) {
        return isDimensionlessEquivalentUnitType(candidateUnitType);
      }

      return !candidateUnitType.empty() && openstudio::istringEqual(candidateUnitType, spec.unitType);
    }

    bool isScheduleTypeCompatible(const ScheduleTypeSpec& spec, const openstudio::epmodel::ScheduleTypeLimits& limits) {
      if (spec.enforceNumericType) {
        if (auto numericType = limits.numericType()) {
          const auto* expectedNumericType = spec.isContinuous ? "Continuous" : "Discrete";
          if (!openstudio::istringEqual(*numericType, expectedNumericType)) {
            return false;
          }
        }
      }

      if (!isUnitTypeCompatible(spec, limits)) {
        return false;
      }

      if (std::isfinite(spec.lowerLimitValue)) {
        if (!limits.lowerLimitValue() || (*limits.lowerLimitValue() < spec.lowerLimitValue)) {
          return false;
        }
      }

      if (std::isfinite(spec.upperLimitValue)) {
        if (!limits.upperLimitValue() || (*limits.upperLimitValue() > spec.upperLimitValue)) {
          return false;
        }
      }

      return true;
    }

    // Whether limits are exactly what makeScheduleTypeLimits would create for spec, so they can be shared instead of duplicated
    bool isDefaultScheduleTypeLimits(const ScheduleTypeSpec& spec, const openstudio::epmodel::ScheduleTypeLimits& limits) {
      const auto numericType = limits.numericType();
      if (!numericType || !openstudio::istringEqual(*numericType, spec.isContinuous ? "Continuous" : "Discrete")) {
        return false;
      }
      if (!isUnitTypeCompatible(spec, limits)) {
        return false;
      }
      const auto lower = limits.lowerLimitValue();
      if (std::isfinite(spec.lowerLimitValue) ? (!lower || (*lower != spec.lowerLimitValue)) : lower.has_value()) {
        return false;
      }
      const auto upper = limits.upperLimitValue();
      return std::isfinite(spec.upperLimitValue) ? (upper && (*upper == spec.upperLimitValue)) : !upper.has_value();
    }

    openstudio::epmodel::ScheduleTypeLimits makeScheduleTypeLimits(const ScheduleTypeSpec& spec, openstudio::epmodel::Model model) {
      openstudio::epmodel::ScheduleTypeLimits limits(model);
      if (!defaultScheduleTypeLimitsName(spec).empty()) {
        limits.setName(defaultScheduleTypeLimitsName(spec));
      }
      if (std::isfinite(spec.lowerLimitValue)) {
        OS_ASSERT(limits.setLowerLimitValue(spec.lowerLimitValue));
      }
      if (std::isfinite(spec.upperLimitValue)) {
        OS_ASSERT(limits.setUpperLimitValue(spec.upperLimitValue));
      }
      OS_ASSERT(limits.setNumericType(spec.isContinuous ? "Continuous" : "Discrete"));
      if (std::string(spec.unitType).empty()) {
        limits.resetUnitType();
      } else {
        OS_ASSERT(limits.setUnitType(spec.unitType));
      }
      return limits;
    }

    ModelObject_Impl::ModelObject_Impl(const openstudio::IdfObject& idfObject, Model_Impl* model, bool keepHandle)
      : openstudio::detail::WorkspaceObject_Impl(idfObject, model, keepHandle) {}

    ModelObject_Impl::ModelObject_Impl(const openstudio::detail::WorkspaceObject_Impl& other, Model_Impl* model, bool keepHandle)
      : openstudio::detail::WorkspaceObject_Impl(other, model, keepHandle) {}

    openstudio::epmodel::Model ModelObject_Impl::model() const {
      return workspace().cast<Model>();
    }

    void ModelObject_Impl::canonicalize(LoadContext& context) {
      if (context.visited.contains(handle())) {
        return;
      }
      context.visited.insert(handle());
      doCanonicalize(context);
    }

    void ModelObject_Impl::doCanonicalize(LoadContext&) {}

    boost::optional<double> ModelObject_Impl::getAutosizedValueFromInitializationSummary(const std::string& valueName,
                                                                                         const std::string& units) const {
      if (!name()) {
        LOG_FREE(Warn, "openstudio.epmodel.ModelObject",
                 "This object does not have a name, cannot retrieve the autosized value '" << valueName << "'.");
        return boost::none;
      }

      if (!model().sqlFile()) {
        LOG_FREE(Warn, "openstudio.epmodel.ModelObject", "This model has no sql file, cannot retrieve the autosized value '" << valueName << "'.");
        return boost::none;
      }

      std::string sqlName = name().get();
      boost::to_upper(sqlName);

      const std::string rowsQuery = R"(
      SELECT RowName FROM TabularDataWithStrings
        WHERE ReportName = 'InitializationSummary'
        AND ReportForString = 'Entire Facility'
        AND TableName = 'Component Sizing Information'
        AND Value = ?;)";

      auto rowNames = model().sqlFile()->execAndReturnVectorOfString(rowsQuery, sqlName);
      if (!rowNames) {
        LOG_FREE(Warn, "openstudio.epmodel.ModelObject",
                 "Could not find a component called '" << sqlName << "' in any rows of the InitializationSummary Component Sizing table.");
        return boost::none;
      }

      std::string valueNameAndUnits = valueName;
      if (units == "typo_in_energyplus") {
        valueNameAndUnits += " []";
      } else if (!units.empty()) {
        valueNameAndUnits += " [" + units + "]";
      }

      for (const std::string& rowName : *rowNames) {
        const std::string rowCheckQuery = R"(
        SELECT Value FROM TabularDataWithStrings
          WHERE ReportName = 'InitializationSummary'
          AND ReportForString = 'Entire Facility'
          AND TableName = 'Component Sizing Information'
          AND RowName = ?
          AND Value = ?;)";
        const auto rowValueName = model().sqlFile()->execAndReturnFirstString(rowCheckQuery, rowName, valueNameAndUnits);
        if (!rowValueName) {
          continue;
        }

        const std::string valQuery = R"(
        SELECT Value FROM TabularDataWithStrings
          WHERE ReportName = 'InitializationSummary'
          AND ReportForString = 'Entire Facility'
          AND TableName = 'Component Sizing Information'
          AND ColumnName='Value'
          AND RowName = ?;)";
        if (auto val = model().sqlFile()->execAndReturnFirstDouble(valQuery, rowName)) {
          return val;
        }
      }

      LOG_FREE(Debug, "openstudio.epmodel.ModelObject",
               "The autosized value query for '" << valueNameAndUnits << "' of '" << sqlName << "' returned no value.");
      return boost::none;
    }

    boost::optional<double> ModelObject_Impl::getAutosizedValue(const std::string& valueName, const std::string& units,
                                                                std::string overrideCompType) const {
      if (!name()) {
        LOG_FREE(Warn, "openstudio.epmodel.ModelObject",
                 "This object does not have a name, cannot retrieve the autosized value '" << valueName << "'.");
        return boost::none;
      }

      if (!model().sqlFile()) {
        LOG_FREE(Warn, "openstudio.epmodel.ModelObject", "This model has no sql file, cannot retrieve the autosized value '" << valueName << "'.");
        return boost::none;
      }

      std::string sqlName = name().get();
      boost::to_upper(sqlName);

      if (overrideCompType.empty()) {
        overrideCompType = iddObject().type().valueDescription();
      }

      const std::string directQuery = R"sql(
      SELECT Value FROM ComponentSizes
        WHERE CompType = ?
          AND CompName = ?
          AND Description = ?
          AND Units = ?;
    )sql";

      auto val = model().sqlFile()->execAndReturnFirstDouble(directQuery, overrideCompType, sqlName, valueName, units);
      if (!val) {
        LOG_FREE(Debug, "openstudio.epmodel.ModelObject",
                 "The direct autosized value query returned no value for component type '"
                   << overrideCompType << "', component '" << sqlName << "', description '" << valueName << "', units '" << units << "'.");
      }
      return val;
    }

    boost::optional<openstudio::epmodel::Node> ModelObject_Impl::resolvedNodeTarget(unsigned fieldIndex) const {
      if (auto node = getObject<openstudio::epmodel::ModelObject>().getModelObjectTarget<openstudio::epmodel::Node>(fieldIndex)) {
        return node;
      }

      auto name = getString(fieldIndex);
      if (name && !name->empty()) {
        // WorkspaceObject::getTarget(...) already treats Node fields as a
        // special case and may materialize the pointer during const lookup.
        // We follow the same rule here: resolving an already-named Node is
        // restoring the live link for existing persisted meaning, not
        // inventing new topology.
        auto node = model().getOrCreateTransientByName<openstudio::epmodel::Node>(*name);
        if (!const_cast<ModelObject_Impl*>(this)->setPointer(fieldIndex, node.handle(), false)) {
          LOG_FREE(Warn, "openstudio.epmodel.ModelObject",
                   "Resolved transient Node '" << node.nameString() << "' for field index " << fieldIndex << " but failed to attach the pointer.");
          return boost::none;
        }
        return node;
      }

      return boost::none;
    }

    openstudio::epmodel::Node ModelObject_Impl::resolvedOrCreatedNodeTarget(unsigned fieldIndex, const std::string& suggestedName) {
      if (auto existingNode = resolvedNodeTarget(fieldIndex)) {
        return *existingNode;
      }

      // The field was blank, so this call is choosing a new node on purpose
      // rather than merely materializing persisted meaning.
      auto node = model().getOrCreateTransientByName<openstudio::epmodel::Node>(suggestedName);
      OS_ASSERT(setPointer(fieldIndex, node.handle(), false));
      return node;
    }

    bool ModelObject_Impl::setSchedule(unsigned fieldIndex, const std::string& className, const std::string& scheduleDisplayName,
                                       openstudio::epmodel::Schedule& schedule) {
      if (schedule.model() != model()) {
        return false;
      }

      const auto* spec = findScheduleTypeSpec(className, scheduleDisplayName);
      if (!spec) {
        return false;
      }

      if (auto limits = schedule.scheduleTypeLimits()) {
        if (!isScheduleTypeCompatible(*spec, *limits)) {
          return false;
        }
      } else {
        // Like Model's ScheduleTypeRegistry::getOrCreateScheduleTypeLimits: reuse the default limits when the model already has them
        // (e.g. "OnOff" from Model::alwaysOnDiscreteSchedule), rather than creating "OnOff 1"
        auto existing = model().getConcreteModelObjectByName<openstudio::epmodel::ScheduleTypeLimits>(defaultScheduleTypeLimitsName(*spec));
        if (existing && isDefaultScheduleTypeLimits(*spec, *existing)) {
          if (!schedule.setScheduleTypeLimits(*existing)) {
            return false;
          }
        } else {
          auto candidate = makeScheduleTypeLimits(*spec, model());
          if (!schedule.setScheduleTypeLimits(candidate)) {
            candidate.remove();
            return false;
          }
        }
      }

      return setPointer(fieldIndex, schedule.handle(), false);
    }

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio
