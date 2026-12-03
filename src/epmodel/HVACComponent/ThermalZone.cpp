/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "HVACComponent/ThermalZone.hpp"
#include "HVACComponent/ThermalZone_Impl.hpp"

#include "HVACComponent/HVACComponent.hpp"
#include "Loop/AirLoopHVAC.hpp"
#include "Loop/AirLoopHVAC_Impl.hpp"
#include "Mixer/AirLoopHVACReturnPlenum.hpp"
#include "Mixer/AirLoopHVACReturnPlenum_Impl.hpp"
#include "Mixer/AirLoopHVACZoneMixer.hpp"
#include "Mixer/AirLoopHVACZoneMixer_Impl.hpp"
#include "Mixer/Mixer.hpp"
#include "Splitter/AirLoopHVACZoneSplitter.hpp"
#include "Splitter/AirLoopHVACZoneSplitter_Impl.hpp"
#include "Splitter/AirLoopHVACSupplyPlenum.hpp"
#include "Splitter/AirLoopHVACSupplyPlenum_Impl.hpp"
#include "ResourceObject/DesignSpecificationOutdoorAir.hpp"
#include "ResourceObject/DesignSpecificationOutdoorAir_Impl.hpp"
#include "Model.hpp"
#include "Node.hpp"
#include "SizingZone.hpp"
#include "SizingZone_Impl.hpp"
#include "PlanarSurfaceGroup/Space.hpp"
#include "PlanarSurfaceGroup/Space_Impl.hpp"
#include "ModelObject/ZoneHVACEquipmentConnections.hpp"
#include "ModelObject/ZoneHVACEquipmentConnections_Impl.hpp"
#include "ModelObject/AirLoopHVACReturnPath.hpp"
#include "ModelObject/AirLoopHVACReturnPath_Impl.hpp"
#include "ModelObject/AirLoopHVACSupplyPath.hpp"
#include "ModelObject/AirLoopHVACSupplyPath_Impl.hpp"
#include "ModelObject/NodeList.hpp"
#include "ModelObject/NodeList_Impl.hpp"
#include "ModelObject/ZoneHVACEquipmentList.hpp"
#include "ModelObject/ZoneHVACEquipmentList_Impl.hpp"
#include "ModelObject/ZoneControlContaminantController.hpp"
#include "ModelObject/ZoneControlContaminantController_Impl.hpp"
#include "ModelObject/ZoneControlHumidistat.hpp"
#include "ModelObject/ZoneControlHumidistat_Impl.hpp"
#include "ResourceObject/ScheduleTypeLimits.hpp"
#include "Schedule/Schedule.hpp"
#include "Schedule/Schedule_Impl.hpp"
#include "Schedule/ScheduleConstant.hpp"
#include "Schedule/ScheduleConstant_Impl.hpp"
#include "Thermostat/Thermostat.hpp"
#include "Thermostat/ThermostatSetpointDualSetpoint_Impl.hpp"
#include "Thermostat/ThermostatSetpointDualSetpoint.hpp"
#include "ZoneHVACComponent/ZoneHVACComponent.hpp"
#include "ZoneHVACComponent/ZoneHVACComponent_Impl.hpp"
#include "ZoneHVACComponent/ZoneHVACIdealLoadsAirSystem.hpp"
#include "ZoneHVACComponent/ZoneHVACIdealLoadsAirSystem_Impl.hpp"
#include "StraightComponent/AirLoopHVACUnitaryHeatCoolVAVChangeoverBypass.hpp"
#include "StraightComponent/AirLoopHVACUnitaryHeatCoolVAVChangeoverBypass_Impl.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/core/Compare.hpp>
#include <utilities/core/Logger.hpp>
#include <utilities/idd/AirLoopHVAC_ReturnPlenum_FieldEnums.hxx>
#include <utilities/idd/AirLoopHVAC_SupplyPlenum_FieldEnums.hxx>
#include <utilities/idd/AirLoopHVAC_ZoneMixer_FieldEnums.hxx>
#include <utilities/idd/AirLoopHVAC_ZoneSplitter_FieldEnums.hxx>
#include <utilities/idd/Daylighting_Controls_FieldEnums.hxx>
#include <utilities/idd/Daylighting_ReferencePoint_FieldEnums.hxx>
#include <utilities/idd/IddFactory.hxx>
#include <utilities/idd/IddEnums.hxx>
#include <utilities/idd/Output_IlluminanceMap_FieldEnums.hxx>
#include <utilities/idd/Zone_FieldEnums.hxx>
#include <utilities/idd/ZoneControl_ContaminantController_FieldEnums.hxx>
#include <utilities/idd/ZoneControl_Humidistat_FieldEnums.hxx>
#include <utilities/idd/ZoneControl_Thermostat_FieldEnums.hxx>
#include <utilities/idd/ZoneHVAC_EquipmentConnections_FieldEnums.hxx>
#include <utilities/idd/ZoneList_FieldEnums.hxx>
#include <utilities/idd/OS_ZoneVentilation_DesignFlowRate_FieldEnums.hxx>
#include <utilities/idd/ZoneVentilation_DesignFlowRate_FieldEnums.hxx>
#include <utilities/idf/IdfObject.hpp>
#include <utilities/idf/IdfExtensibleGroup.hpp>
#include <utilities/idf/WorkspaceExtensibleGroup.hpp>
#include <utilities/idf/WorkspaceObject.hpp>
#include <utilities/idf/WorkspaceObject_Impl.hpp>

#include <algorithm>
#include <set>

namespace openstudio {
namespace epmodel {

  ThermalZone::ThermalZone(const Model& model) : ModelObject(ThermalZone::iddObjectType(), model) {
    // Name it like Model's ThermalZone instead of the IDD-derived "Zone"
    setName(model.nextName("Thermal Zone", true));
    auto impl = getImpl<detail::ThermalZone_Impl>();
    OS_ASSERT(impl);
    detail::LoadContext context{const_cast<Model&>(model), SanitizationPolicy::Repair, SanitizationReport{}, {}};  // NOLINT
    impl->canonicalize(context);
  }

  ThermalZone::ThermalZone(std::shared_ptr<detail::ThermalZone_Impl> impl) : ModelObject(std::move(impl)) {}

  IddObjectType ThermalZone::iddObjectType() {
    return IddObjectType::Zone;
  }

  bool ThermalZone::addToNode(Node& node) {
    return getImpl<detail::ThermalZone_Impl>()->addToNode(node);
  }

  SizingZone ThermalZone::sizingZone() const {
    return getImpl<detail::ThermalZone_Impl>()->sizingZone();
  }

  int ThermalZone::multiplier() const {
    return getImpl<detail::ThermalZone_Impl>()->multiplier();
  }

  bool ThermalZone::isMultiplierDefaulted() const {
    return getImpl<detail::ThermalZone_Impl>()->isMultiplierDefaulted();
  }

  bool ThermalZone::setMultiplier(int multiplier) {
    return getImpl<detail::ThermalZone_Impl>()->setMultiplier(multiplier);
  }

  void ThermalZone::resetMultiplier() {
    getImpl<detail::ThermalZone_Impl>()->resetMultiplier();
  }

  boost::optional<double> ThermalZone::ceilingHeight() const {
    return getImpl<detail::ThermalZone_Impl>()->ceilingHeight();
  }

  bool ThermalZone::isCeilingHeightDefaulted() const {
    return getImpl<detail::ThermalZone_Impl>()->isCeilingHeightDefaulted();
  }

  bool ThermalZone::isCeilingHeightAutocalculated() const {
    return getImpl<detail::ThermalZone_Impl>()->isCeilingHeightAutocalculated();
  }

  bool ThermalZone::setCeilingHeight(boost::optional<double> ceilingHeight) {
    return getImpl<detail::ThermalZone_Impl>()->setCeilingHeight(ceilingHeight);
  }

  bool ThermalZone::setCeilingHeight(double ceilingHeight) {
    return getImpl<detail::ThermalZone_Impl>()->setCeilingHeight(ceilingHeight);
  }

  void ThermalZone::resetCeilingHeight() {
    getImpl<detail::ThermalZone_Impl>()->resetCeilingHeight();
  }

  void ThermalZone::autocalculateCeilingHeight() {
    getImpl<detail::ThermalZone_Impl>()->autocalculateCeilingHeight();
  }

  boost::optional<double> ThermalZone::volume() const {
    return getImpl<detail::ThermalZone_Impl>()->volume();
  }

  bool ThermalZone::isVolumeDefaulted() const {
    return getImpl<detail::ThermalZone_Impl>()->isVolumeDefaulted();
  }

  bool ThermalZone::isVolumeAutocalculated() const {
    return getImpl<detail::ThermalZone_Impl>()->isVolumeAutocalculated();
  }

  bool ThermalZone::setVolume(boost::optional<double> volume) {
    return getImpl<detail::ThermalZone_Impl>()->setVolume(volume);
  }

  bool ThermalZone::setVolume(double volume) {
    return getImpl<detail::ThermalZone_Impl>()->setVolume(volume);
  }

  void ThermalZone::resetVolume() {
    getImpl<detail::ThermalZone_Impl>()->resetVolume();
  }

  void ThermalZone::autocalculateVolume() {
    getImpl<detail::ThermalZone_Impl>()->autocalculateVolume();
  }

  boost::optional<std::string> ThermalZone::zoneInsideConvectionAlgorithm() const {
    return getImpl<detail::ThermalZone_Impl>()->zoneInsideConvectionAlgorithm();
  }

  boost::optional<std::string> ThermalZone::zoneOutsideConvectionAlgorithm() const {
    return getImpl<detail::ThermalZone_Impl>()->zoneOutsideConvectionAlgorithm();
  }

  bool ThermalZone::setZoneInsideConvectionAlgorithm(boost::optional<std::string> zoneInsideConvectionAlgorithm) {
    return getImpl<detail::ThermalZone_Impl>()->setZoneInsideConvectionAlgorithm(zoneInsideConvectionAlgorithm);
  }

  bool ThermalZone::setZoneInsideConvectionAlgorithm(const std::string& zoneInsideConvectionAlgorithm) {
    return getImpl<detail::ThermalZone_Impl>()->setZoneInsideConvectionAlgorithm(zoneInsideConvectionAlgorithm);
  }

  void ThermalZone::resetZoneInsideConvectionAlgorithm() {
    getImpl<detail::ThermalZone_Impl>()->resetZoneInsideConvectionAlgorithm();
  }

  bool ThermalZone::setZoneOutsideConvectionAlgorithm(boost::optional<std::string> zoneOutsideConvectionAlgorithm) {
    return getImpl<detail::ThermalZone_Impl>()->setZoneOutsideConvectionAlgorithm(zoneOutsideConvectionAlgorithm);
  }

  bool ThermalZone::setZoneOutsideConvectionAlgorithm(const std::string& zoneOutsideConvectionAlgorithm) {
    return getImpl<detail::ThermalZone_Impl>()->setZoneOutsideConvectionAlgorithm(zoneOutsideConvectionAlgorithm);
  }

  void ThermalZone::resetZoneOutsideConvectionAlgorithm() {
    getImpl<detail::ThermalZone_Impl>()->resetZoneOutsideConvectionAlgorithm();
  }

  bool ThermalZone::useIdealAirLoads() const {
    return getImpl<detail::ThermalZone_Impl>()->useIdealAirLoads();
  }

  bool ThermalZone::setUseIdealAirLoads(bool useIdealAirLoads) {
    return getImpl<detail::ThermalZone_Impl>()->setUseIdealAirLoads(useIdealAirLoads);
  }

  boost::optional<Thermostat> ThermalZone::thermostat() const {
    return getImpl<detail::ThermalZone_Impl>()->thermostat();
  }

  bool ThermalZone::setThermostat(const Thermostat& thermostat) {
    return getImpl<detail::ThermalZone_Impl>()->setThermostat(thermostat);
  }

  void ThermalZone::resetThermostat() {
    getImpl<detail::ThermalZone_Impl>()->resetThermostat();
  }

  boost::optional<ThermostatSetpointDualSetpoint> ThermalZone::thermostatSetpointDualSetpoint() const {
    return getImpl<detail::ThermalZone_Impl>()->thermostatSetpointDualSetpoint();
  }

  bool ThermalZone::setThermostatSetpointDualSetpoint(const ThermostatSetpointDualSetpoint& thermostat) {
    return getImpl<detail::ThermalZone_Impl>()->setThermostatSetpointDualSetpoint(thermostat);
  }

  void ThermalZone::resetThermostatSetpointDualSetpoint() {
    getImpl<detail::ThermalZone_Impl>()->resetThermostatSetpointDualSetpoint();
  }

  boost::optional<ZoneControlHumidistat> ThermalZone::zoneControlHumidistat() const {
    return getImpl<detail::ThermalZone_Impl>()->zoneControlHumidistat();
  }

  bool ThermalZone::setZoneControlHumidistat(const ZoneControlHumidistat& humidistat) {
    return getImpl<detail::ThermalZone_Impl>()->setZoneControlHumidistat(humidistat);
  }

  void ThermalZone::resetZoneControlHumidistat() {
    getImpl<detail::ThermalZone_Impl>()->resetZoneControlHumidistat();
  }

  boost::optional<ZoneControlContaminantController> ThermalZone::zoneControlContaminantController() const {
    return getImpl<detail::ThermalZone_Impl>()->zoneControlContaminantController();
  }

  bool ThermalZone::setZoneControlContaminantController(const ZoneControlContaminantController& contaminantController) {
    return getImpl<detail::ThermalZone_Impl>()->setZoneControlContaminantController(contaminantController);
  }

  void ThermalZone::resetZoneControlContaminantController() {
    getImpl<detail::ThermalZone_Impl>()->resetZoneControlContaminantController();
  }

  OptionalModelObject ThermalZone::returnAirModelObject() const {
    return getImpl<detail::ThermalZone_Impl>()->returnAirModelObject();
  }

  std::vector<ModelObject> ThermalZone::returnAirModelObjects() const {
    return getImpl<detail::ThermalZone_Impl>()->returnAirModelObjects();
  }

  Node ThermalZone::zoneAirNode() const {
    return getImpl<detail::ThermalZone_Impl>()->zoneAirNode();
  }

  bool ThermalZone::setSupplyPlenum(const ThermalZone& plenumZone) {
    return getImpl<detail::ThermalZone_Impl>()->setSupplyPlenum(plenumZone);
  }

  bool ThermalZone::setSupplyPlenum(const ThermalZone& plenumZone, unsigned branchIndex) {
    return getImpl<detail::ThermalZone_Impl>()->setSupplyPlenum(plenumZone, branchIndex);
  }

  void ThermalZone::removeSupplyPlenum() {
    getImpl<detail::ThermalZone_Impl>()->removeSupplyPlenum();
  }

  void ThermalZone::removeSupplyPlenum(const AirLoopHVAC& airLoop) {
    getImpl<detail::ThermalZone_Impl>()->removeSupplyPlenum(airLoop);
  }

  void ThermalZone::removeSupplyPlenum(unsigned branchIndex) {
    getImpl<detail::ThermalZone_Impl>()->removeSupplyPlenum(branchIndex);
  }

  void ThermalZone::removeSupplyPlenum(const AirLoopHVAC& airLoop, unsigned branchIndex) {
    getImpl<detail::ThermalZone_Impl>()->removeSupplyPlenum(airLoop, branchIndex);
  }

  bool ThermalZone::setReturnPlenum(const ThermalZone& plenumZone) {
    return getImpl<detail::ThermalZone_Impl>()->setReturnPlenum(plenumZone);
  }

  bool ThermalZone::setReturnPlenum(const ThermalZone& plenumZone, AirLoopHVAC& airLoop) {
    return getImpl<detail::ThermalZone_Impl>()->setReturnPlenum(plenumZone, airLoop);
  }

  void ThermalZone::removeReturnPlenum() {
    getImpl<detail::ThermalZone_Impl>()->removeReturnPlenum();
  }

  void ThermalZone::removeReturnPlenum(AirLoopHVAC& airLoop) {
    getImpl<detail::ThermalZone_Impl>()->removeReturnPlenum(airLoop);
  }

  bool ThermalZone::addEquipment(const ModelObject& equipment) {
    return getImpl<detail::ThermalZone_Impl>()->addEquipment(equipment);
  }

  bool ThermalZone::removeEquipment(const ModelObject& equipment) {
    return getImpl<detail::ThermalZone_Impl>()->removeEquipment(equipment);
  }

  std::vector<ModelObject> ThermalZone::equipment() const {
    return getImpl<detail::ThermalZone_Impl>()->equipment();
  }

  boost::optional<AirLoopHVAC> ThermalZone::airLoopHVAC() const {
    return getImpl<detail::ThermalZone_Impl>()->airLoopHVAC();
  }

  boost::optional<HVACComponent> ThermalZone::airLoopHVACTerminal() const {
    return getImpl<detail::ThermalZone_Impl>()->airLoopHVACTerminal();
  }

  std::vector<HVACComponent> ThermalZone::airLoopHVACTerminals() const {
    return getImpl<detail::ThermalZone_Impl>()->airLoopHVACTerminals();
  }

  std::vector<std::string> ThermalZone::control1ObjectTypeValues() {
    return detail::ThermalZone_Impl::control1ObjectTypeValues();
  }

  std::string ThermalZone::control1ObjectType() const {
    return getImpl<detail::ThermalZone_Impl>()->control1ObjectType();
  }

  bool ThermalZone::setControl1ObjectType(const std::string& control1ObjectType) {
    return getImpl<detail::ThermalZone_Impl>()->setControl1ObjectType(control1ObjectType);
  }

  std::vector<std::string> ThermalZone::control2ObjectTypeValues() {
    return detail::ThermalZone_Impl::control2ObjectTypeValues();
  }

  boost::optional<std::string> ThermalZone::control2ObjectType() const {
    return getImpl<detail::ThermalZone_Impl>()->control2ObjectType();
  }

  bool ThermalZone::setControl2ObjectType(const std::string& control2ObjectType) {
    return getImpl<detail::ThermalZone_Impl>()->setControl2ObjectType(control2ObjectType);
  }

  void ThermalZone::resetControl2ObjectType() {
    getImpl<detail::ThermalZone_Impl>()->resetControl2ObjectType();
  }

  std::vector<std::string> ThermalZone::control3ObjectTypeValues() {
    return detail::ThermalZone_Impl::control3ObjectTypeValues();
  }

  boost::optional<std::string> ThermalZone::control3ObjectType() const {
    return getImpl<detail::ThermalZone_Impl>()->control3ObjectType();
  }

  bool ThermalZone::setControl3ObjectType(const std::string& control3ObjectType) {
    return getImpl<detail::ThermalZone_Impl>()->setControl3ObjectType(control3ObjectType);
  }

  void ThermalZone::resetControl3ObjectType() {
    getImpl<detail::ThermalZone_Impl>()->resetControl3ObjectType();
  }

  std::vector<std::string> ThermalZone::control4ObjectTypeValues() {
    return detail::ThermalZone_Impl::control4ObjectTypeValues();
  }

  boost::optional<std::string> ThermalZone::control4ObjectType() const {
    return getImpl<detail::ThermalZone_Impl>()->control4ObjectType();
  }

  bool ThermalZone::setControl4ObjectType(const std::string& control4ObjectType) {
    return getImpl<detail::ThermalZone_Impl>()->setControl4ObjectType(control4ObjectType);
  }

  void ThermalZone::resetControl4ObjectType() {
    getImpl<detail::ThermalZone_Impl>()->resetControl4ObjectType();
  }

  double ThermalZone::temperatureDifferenceBetweenCutoutAndSetpoint() const {
    return getImpl<detail::ThermalZone_Impl>()->temperatureDifferenceBetweenCutoutAndSetpoint();
  }

  bool ThermalZone::isTemperatureDifferenceBetweenCutoutAndSetpointDefaulted() const {
    return getImpl<detail::ThermalZone_Impl>()->isTemperatureDifferenceBetweenCutoutAndSetpointDefaulted();
  }

  bool ThermalZone::setTemperatureDifferenceBetweenCutoutAndSetpoint(double temperatureDifferenceBetweenCutoutAndSetpoint) {
    return getImpl<detail::ThermalZone_Impl>()->setTemperatureDifferenceBetweenCutoutAndSetpoint(temperatureDifferenceBetweenCutoutAndSetpoint);
  }

  void ThermalZone::resetTemperatureDifferenceBetweenCutoutAndSetpoint() {
    getImpl<detail::ThermalZone_Impl>()->resetTemperatureDifferenceBetweenCutoutAndSetpoint();
  }

  std::string ThermalZone::outdoorAirMethod() const {
    return getImpl<detail::ThermalZone_Impl>()->outdoorAirMethod();
  }

  bool ThermalZone::setOutdoorAirMethod(const std::string& outdoorAirMethod) {
    return getImpl<detail::ThermalZone_Impl>()->setOutdoorAirMethod(outdoorAirMethod);
  }

  double ThermalZone::outdoorAirFlowperPerson() const {
    return getImpl<detail::ThermalZone_Impl>()->outdoorAirFlowperPerson();
  }

  bool ThermalZone::setOutdoorAirFlowperPerson(double outdoorAirFlowperPerson) {
    return getImpl<detail::ThermalZone_Impl>()->setOutdoorAirFlowperPerson(outdoorAirFlowperPerson);
  }

  double ThermalZone::outdoorAirFlowperFloorArea() const {
    return getImpl<detail::ThermalZone_Impl>()->outdoorAirFlowperFloorArea();
  }

  bool ThermalZone::setOutdoorAirFlowperFloorArea(double outdoorAirFlowperFloorArea) {
    return getImpl<detail::ThermalZone_Impl>()->setOutdoorAirFlowperFloorArea(outdoorAirFlowperFloorArea);
  }

  double ThermalZone::outdoorAirFlowRate() const {
    return getImpl<detail::ThermalZone_Impl>()->outdoorAirFlowRate();
  }

  bool ThermalZone::setOutdoorAirFlowRate(double outdoorAirFlowRate) {
    return getImpl<detail::ThermalZone_Impl>()->setOutdoorAirFlowRate(outdoorAirFlowRate);
  }

  double ThermalZone::outdoorAirFlowAirChangesperHour() const {
    return getImpl<detail::ThermalZone_Impl>()->outdoorAirFlowAirChangesperHour();
  }

  bool ThermalZone::setOutdoorAirFlowAirChangesperHour(double outdoorAirFlowAirChangesperHour) {
    return getImpl<detail::ThermalZone_Impl>()->setOutdoorAirFlowAirChangesperHour(outdoorAirFlowAirChangesperHour);
  }

  double ThermalZone::designFlowRate() const {
    return getImpl<detail::ThermalZone_Impl>()->designFlowRate();
  }

  bool ThermalZone::setDesignFlowRate(double designFlowRate) {
    return getImpl<detail::ThermalZone_Impl>()->setDesignFlowRate(designFlowRate);
  }

  double ThermalZone::flowRateperZoneFloorArea() const {
    return getImpl<detail::ThermalZone_Impl>()->flowRateperZoneFloorArea();
  }

  bool ThermalZone::setFlowRateperZoneFloorArea(double flowRateperZoneFloorArea) {
    return getImpl<detail::ThermalZone_Impl>()->setFlowRateperZoneFloorArea(flowRateperZoneFloorArea);
  }

  double ThermalZone::flowRateperPerson() const {
    return getImpl<detail::ThermalZone_Impl>()->flowRateperPerson();
  }

  bool ThermalZone::setFlowRateperPerson(double flowRateperPerson) {
    return getImpl<detail::ThermalZone_Impl>()->setFlowRateperPerson(flowRateperPerson);
  }

  double ThermalZone::airChangesperHour() const {
    return getImpl<detail::ThermalZone_Impl>()->airChangesperHour();
  }

  bool ThermalZone::setAirChangesperHour(double airChangesperHour) {
    return getImpl<detail::ThermalZone_Impl>()->setAirChangesperHour(airChangesperHour);
  }

  std::vector<std::string> ThermalZone::ventilationTypeValues() {
    auto iddObject = openstudio::IddFactory::instance().getObject(IddObjectType::OS_ZoneVentilation_DesignFlowRate);
    OS_ASSERT(iddObject);
    return getIddKeyNames(*iddObject, OS_ZoneVentilation_DesignFlowRateFields::VentilationType);
  }

  std::string ThermalZone::ventilationType() const {
    return getImpl<detail::ThermalZone_Impl>()->ventilationType();
  }

  bool ThermalZone::setVentilationType(const std::string& ventilationType) {
    return getImpl<detail::ThermalZone_Impl>()->setVentilationType(ventilationType);
  }

  double ThermalZone::fanPressureRise() const {
    return getImpl<detail::ThermalZone_Impl>()->fanPressureRise();
  }

  bool ThermalZone::setFanPressureRise(double fanPressureRise) {
    return getImpl<detail::ThermalZone_Impl>()->setFanPressureRise(fanPressureRise);
  }

  double ThermalZone::fanTotalEfficiency() const {
    return getImpl<detail::ThermalZone_Impl>()->fanTotalEfficiency();
  }

  bool ThermalZone::setFanTotalEfficiency(double fanTotalEfficiency) {
    return getImpl<detail::ThermalZone_Impl>()->setFanTotalEfficiency(fanTotalEfficiency);
  }

  double ThermalZone::constantTermCoefficient() const {
    return getImpl<detail::ThermalZone_Impl>()->constantTermCoefficient();
  }

  bool ThermalZone::setConstantTermCoefficient(double constantTermCoefficient) {
    return getImpl<detail::ThermalZone_Impl>()->setConstantTermCoefficient(constantTermCoefficient);
  }

  double ThermalZone::temperatureTermCoefficient() const {
    return getImpl<detail::ThermalZone_Impl>()->temperatureTermCoefficient();
  }

  bool ThermalZone::setTemperatureTermCoefficient(double temperatureTermCoefficient) {
    return getImpl<detail::ThermalZone_Impl>()->setTemperatureTermCoefficient(temperatureTermCoefficient);
  }

  double ThermalZone::velocityTermCoefficient() const {
    return getImpl<detail::ThermalZone_Impl>()->velocityTermCoefficient();
  }

  bool ThermalZone::setVelocityTermCoefficient(double velocityTermCoefficient) {
    return getImpl<detail::ThermalZone_Impl>()->setVelocityTermCoefficient(velocityTermCoefficient);
  }

  double ThermalZone::velocitySquaredTermCoefficient() const {
    return getImpl<detail::ThermalZone_Impl>()->velocitySquaredTermCoefficient();
  }

  bool ThermalZone::setVelocitySquaredTermCoefficient(double velocitySquaredTermCoefficient) {
    return getImpl<detail::ThermalZone_Impl>()->setVelocitySquaredTermCoefficient(velocitySquaredTermCoefficient);
  }

  double ThermalZone::minimumIndoorTemperature() const {
    return getImpl<detail::ThermalZone_Impl>()->minimumIndoorTemperature();
  }

  bool ThermalZone::setMinimumIndoorTemperature(double minimumIndoorTemperature) {
    return getImpl<detail::ThermalZone_Impl>()->setMinimumIndoorTemperature(minimumIndoorTemperature);
  }

  double ThermalZone::maximumIndoorTemperature() const {
    return getImpl<detail::ThermalZone_Impl>()->maximumIndoorTemperature();
  }

  bool ThermalZone::setMaximumIndoorTemperature(double maximumIndoorTemperature) {
    return getImpl<detail::ThermalZone_Impl>()->setMaximumIndoorTemperature(maximumIndoorTemperature);
  }

  double ThermalZone::deltaTemperature() const {
    return getImpl<detail::ThermalZone_Impl>()->deltaTemperature();
  }

  bool ThermalZone::setDeltaTemperature(double deltaTemperature) {
    return getImpl<detail::ThermalZone_Impl>()->setDeltaTemperature(deltaTemperature);
  }

  double ThermalZone::minimumOutdoorTemperature() const {
    return getImpl<detail::ThermalZone_Impl>()->minimumOutdoorTemperature();
  }

  bool ThermalZone::setMinimumOutdoorTemperature(double minimumOutdoorTemperature) {
    return getImpl<detail::ThermalZone_Impl>()->setMinimumOutdoorTemperature(minimumOutdoorTemperature);
  }

  double ThermalZone::maximumOutdoorTemperature() const {
    return getImpl<detail::ThermalZone_Impl>()->maximumOutdoorTemperature();
  }

  bool ThermalZone::setMaximumOutdoorTemperature(double maximumOutdoorTemperature) {
    return getImpl<detail::ThermalZone_Impl>()->setMaximumOutdoorTemperature(maximumOutdoorTemperature);
  }

  double ThermalZone::maximumWindSpeed() const {
    return getImpl<detail::ThermalZone_Impl>()->maximumWindSpeed();
  }

  bool ThermalZone::setMaximumWindSpeed(double maximumWindSpeed) {
    return getImpl<detail::ThermalZone_Impl>()->setMaximumWindSpeed(maximumWindSpeed);
  }

  std::vector<std::string> ThermalZone::densityBasisValues() {
    auto iddObject = openstudio::IddFactory::instance().getObject(IddObjectType::OS_ZoneVentilation_DesignFlowRate);
    OS_ASSERT(iddObject);
    return getIddKeyNames(*iddObject, OS_ZoneVentilation_DesignFlowRateFields::DensityBasis);
  }

  std::string ThermalZone::densityBasis() const {
    return getImpl<detail::ThermalZone_Impl>()->densityBasis();
  }

  bool ThermalZone::setDensityBasis(const std::string& densityBasis) {
    return getImpl<detail::ThermalZone_Impl>()->setDensityBasis(densityBasis);
  }

  double ThermalZone::fractionofZoneControlledbyPrimaryDaylightingControl() const {
    return getImpl<detail::ThermalZone_Impl>()->fractionofZoneControlledbyPrimaryDaylightingControl();
  }

  bool ThermalZone::isFractionofZoneControlledbyPrimaryDaylightingControlDefaulted() const {
    return getImpl<detail::ThermalZone_Impl>()->isFractionofZoneControlledbyPrimaryDaylightingControlDefaulted();
  }

  bool ThermalZone::setFractionofZoneControlledbyPrimaryDaylightingControl(double fractionofZoneControlledbyPrimaryDaylightingControl) {
    return getImpl<detail::ThermalZone_Impl>()->setFractionofZoneControlledbyPrimaryDaylightingControl(
      fractionofZoneControlledbyPrimaryDaylightingControl);
  }

  void ThermalZone::resetFractionofZoneControlledbyPrimaryDaylightingControl() {
    getImpl<detail::ThermalZone_Impl>()->resetFractionofZoneControlledbyPrimaryDaylightingControl();
  }

  double ThermalZone::fractionofZoneControlledbySecondaryDaylightingControl() const {
    return getImpl<detail::ThermalZone_Impl>()->fractionofZoneControlledbySecondaryDaylightingControl();
  }

  bool ThermalZone::isFractionofZoneControlledbySecondaryDaylightingControlDefaulted() const {
    return getImpl<detail::ThermalZone_Impl>()->isFractionofZoneControlledbySecondaryDaylightingControlDefaulted();
  }

  bool ThermalZone::setFractionofZoneControlledbySecondaryDaylightingControl(double fractionofZoneControlledbySecondaryDaylightingControl) {
    return getImpl<detail::ThermalZone_Impl>()->setFractionofZoneControlledbySecondaryDaylightingControl(
      fractionofZoneControlledbySecondaryDaylightingControl);
  }

  void ThermalZone::resetFractionofZoneControlledbySecondaryDaylightingControl() {
    getImpl<detail::ThermalZone_Impl>()->resetFractionofZoneControlledbySecondaryDaylightingControl();
  }

  double ThermalZone::primaryDaylightingControlXCoordinate() const {
    return getImpl<detail::ThermalZone_Impl>()->primaryDaylightingControlXCoordinate();
  }

  double ThermalZone::primaryDaylightingControlYCoordinate() const {
    return getImpl<detail::ThermalZone_Impl>()->primaryDaylightingControlYCoordinate();
  }

  double ThermalZone::primaryDaylightingControlZCoordinate() const {
    return getImpl<detail::ThermalZone_Impl>()->primaryDaylightingControlZCoordinate();
  }

  bool ThermalZone::setPrimaryDaylightingControlXCoordinate(double primaryDaylightingControlXCoordinate) {
    return getImpl<detail::ThermalZone_Impl>()->setPrimaryDaylightingControlXCoordinate(primaryDaylightingControlXCoordinate);
  }

  bool ThermalZone::setPrimaryDaylightingControlYCoordinate(double primaryDaylightingControlYCoordinate) {
    return getImpl<detail::ThermalZone_Impl>()->setPrimaryDaylightingControlYCoordinate(primaryDaylightingControlYCoordinate);
  }

  bool ThermalZone::setPrimaryDaylightingControlZCoordinate(double primaryDaylightingControlZCoordinate) {
    return getImpl<detail::ThermalZone_Impl>()->setPrimaryDaylightingControlZCoordinate(primaryDaylightingControlZCoordinate);
  }

  double ThermalZone::secondaryDaylightingControlXCoordinate() const {
    return getImpl<detail::ThermalZone_Impl>()->secondaryDaylightingControlXCoordinate();
  }

  double ThermalZone::secondaryDaylightingControlYCoordinate() const {
    return getImpl<detail::ThermalZone_Impl>()->secondaryDaylightingControlYCoordinate();
  }

  double ThermalZone::secondaryDaylightingControlZCoordinate() const {
    return getImpl<detail::ThermalZone_Impl>()->secondaryDaylightingControlZCoordinate();
  }

  bool ThermalZone::setSecondaryDaylightingControlXCoordinate(double secondaryDaylightingControlXCoordinate) {
    return getImpl<detail::ThermalZone_Impl>()->setSecondaryDaylightingControlXCoordinate(secondaryDaylightingControlXCoordinate);
  }

  bool ThermalZone::setSecondaryDaylightingControlYCoordinate(double secondaryDaylightingControlYCoordinate) {
    return getImpl<detail::ThermalZone_Impl>()->setSecondaryDaylightingControlYCoordinate(secondaryDaylightingControlYCoordinate);
  }

  bool ThermalZone::setSecondaryDaylightingControlZCoordinate(double secondaryDaylightingControlZCoordinate) {
    return getImpl<detail::ThermalZone_Impl>()->setSecondaryDaylightingControlZCoordinate(secondaryDaylightingControlZCoordinate);
  }

  double ThermalZone::illuminanceMapOriginXCoordinate() const {
    return getImpl<detail::ThermalZone_Impl>()->illuminanceMapOriginXCoordinate();
  }

  bool ThermalZone::setIlluminanceMapOriginXCoordinate(double illuminanceMapOriginXCoordinate) {
    return getImpl<detail::ThermalZone_Impl>()->setIlluminanceMapOriginXCoordinate(illuminanceMapOriginXCoordinate);
  }

  double ThermalZone::illuminanceMapOriginYCoordinate() const {
    return getImpl<detail::ThermalZone_Impl>()->illuminanceMapOriginYCoordinate();
  }

  bool ThermalZone::setIlluminanceMapOriginYCoordinate(double illuminanceMapOriginYCoordinate) {
    return getImpl<detail::ThermalZone_Impl>()->setIlluminanceMapOriginYCoordinate(illuminanceMapOriginYCoordinate);
  }

  double ThermalZone::illuminanceMapOriginZCoordinate() const {
    return getImpl<detail::ThermalZone_Impl>()->illuminanceMapOriginZCoordinate();
  }

  bool ThermalZone::setIlluminanceMapOriginZCoordinate(double illuminanceMapOriginZCoordinate) {
    return getImpl<detail::ThermalZone_Impl>()->setIlluminanceMapOriginZCoordinate(illuminanceMapOriginZCoordinate);
  }

  double ThermalZone::illuminanceMapXLength() const {
    return getImpl<detail::ThermalZone_Impl>()->illuminanceMapXLength();
  }

  bool ThermalZone::setIlluminanceMapXLength(double illuminanceMapXLength) {
    return getImpl<detail::ThermalZone_Impl>()->setIlluminanceMapXLength(illuminanceMapXLength);
  }

  int ThermalZone::illuminanceMapNumberofXGridPoints() const {
    return getImpl<detail::ThermalZone_Impl>()->illuminanceMapNumberofXGridPoints();
  }

  bool ThermalZone::setIlluminanceMapNumberofXGridPoints(int illuminanceMapNumberofXGridPoints) {
    return getImpl<detail::ThermalZone_Impl>()->setIlluminanceMapNumberofXGridPoints(illuminanceMapNumberofXGridPoints);
  }

  double ThermalZone::illuminanceMapYLength() const {
    return getImpl<detail::ThermalZone_Impl>()->illuminanceMapYLength();
  }

  bool ThermalZone::setIlluminanceMapYLength(double illuminanceMapYLength) {
    return getImpl<detail::ThermalZone_Impl>()->setIlluminanceMapYLength(illuminanceMapYLength);
  }

  int ThermalZone::illuminanceMapNumberofYGridPoints() const {
    return getImpl<detail::ThermalZone_Impl>()->illuminanceMapNumberofYGridPoints();
  }

  bool ThermalZone::setIlluminanceMapNumberofYGridPoints(int illuminanceMapNumberofYGridPoints) {
    return getImpl<detail::ThermalZone_Impl>()->setIlluminanceMapNumberofYGridPoints(illuminanceMapNumberofYGridPoints);
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    const std::vector<std::string>& ThermalZone_Impl::outputVariableNames() const {
      static const std::vector<std::string> result{

        /*
       * Zone Thermal Output
       */

        // Outdoor
        "Zone Outdoor Air Drybulb Temperature", "Zone Outdoor Air Wetbulb Temperature", "Zone Outdoor Air Wind Speed",

        // Internal
        "Zone Total Internal Radiant Heating Energy", "Zone Total Internal Radiant Heating Rate",
        "Zone Total Internal Visible Radiation Heating Energy", "Zone Total Internal Visible Radiation Heating Rate",
        "Zone Total Internal Convective Heating Energy", "Zone Total Internal Convective Heating Rate", "Zone Total Internal Latent Gain Energy",
        "Zone Total Internal Latent Gain Rate", "Zone Total Internal Total Heating Energy", "Zone Total Internal Total Heating Rate",

        // Temperatures and RH
        "Zone Mean Air Temperature",  // Zone level
        "Zone Air Temperature",       // HVAC level
        "Zone Mean Air Dewpoint Temperature", "Zone Mean Radiant Temperature", "Zone Standard Mean Radiant Temperature", "Zone Operative Temperature",
        "Zone Air Humidity Ratio", "Zone Air Relative Humidity",

        // Heat Balance
        "Zone Air Heat Balance Internal Convective Heat Gain Rate", "Zone Air Heat Balance Surface Convection Rate",
        "Zone Air Heat Balance Interzone Air Transfer Rate", "Zone Air Heat Balance Outdoor Air Transfer Rate",
        "Zone Air Heat Balance System Air Transfer Rate", "Zone Air Heat Balance System Convective Heat Gain Rate",
        "Zone Air Heat Balance Air Energy Storage Rate", "Zone Air Heat Balance Deviation Rate",

        // Air System
        "Zone Air System Sensible Heating Energy", "Zone Air System Sensible Cooling Energy", "Zone Air System Sensible Heating Rate",
        "Zone Air System Sensible Cooling Rate",

        /*
       * Zone Outputs from LOADS: Equipment, People, Lights
       */

        // TODO:: All of this section should be dynamic (if no ElectricEquipment, don't propose the output...)

        // Electric Equipment
        "Zone Electric Equipment Electricity Rate", "Zone Electric Equipment Electricity Energy", "Zone Electric Equipment Radiant Heating Energy",
        "Zone Electric Equipment Radiant Heating Rate", "Zone Electric Equipment Convective Heating Energy",
        "Zone Electric Equipment Convective Heating Rate", "Zone Electric Equipment Latent Gain Energy", "Zone Electric Equipment Latent Gain Rate",
        "Zone Electric Equipment Lost Heat Energy", "Zone Electric Equipment Lost Heat Rate", "Zone Electric Equipment Total Heating Energy",
        "Zone Electric Equipment Total Heating Rate",

        // Gas Equipment
        "Zone Gas Equipment NaturalGas Rate", "Zone Gas Equipment NaturalGas Energy", "Zone Gas Equipment Radiant Heating Energy",
        "Zone Gas Equipment Radiant Heating Rate", "Zone Gas Equipment Convective Heating Energy", "Zone Gas Equipment Convective Heating Rate",
        "Zone Gas Equipment Latent Gain Energy", "Zone Gas Equipment Latent Gain Rate", "Zone Gas Equipment Lost Heat Energy",
        "Zone Gas Equipment Lost Heat Rate", "Zone Gas Equipment Total Heating Energy", "Zone Gas Equipment Total Heating Rate",

        // HotWater Equipment
        "Zone Hot Water Equipment District Heating Rate", "Zone Hot Water Equipment District Heating Energy",
        "Zone Hot Water Equipment Radiant Heating Energy", "Zone Hot Water Equipment Radiant Heating Rate",
        "Zone Hot Water Equipment Convective Heating Energy", "Zone Hot Water Equipment Convective Heating Rate",
        "Zone Hot Water Equipment Latent Gain Energy", "Zone Hot Water Equipment Latent Gain Rate", "Zone Hot Water Equipment Lost Heat Energy",
        "Zone Hot Water Equipment Lost Heat Rate", "Zone Hot Water Equipment Total Heating Energy", "Zone Hot Water Equipment Total Heating Rate",

        // IT Equipment
        "Zone ITE Adjusted Return Air Temperature ", "Zone ITE CPU Electricity Rate ", "Zone ITE Fan Electricity Rate ",
        "Zone ITE UPS Electricity Rate ", "Zone ITE CPU Electricity Rate at Design Inlet Conditions ",
        "Zone ITE Fan Electricity Rate at Design Inlet Conditions ", "Zone ITE UPS Heat Gain to Zone Rate ", "Zone ITE Total Heat Gain to Zone Rate ",
        "Zone ITE CPU Electricity Energy ", "Zone ITE Fan Electricity Energy ", "Zone ITE UPS Electricity Energy ",
        "Zone ITE CPU Electricity Energy at Design Inlet Conditions ", "Zone ITE Fan Electricity Energy at Design Inlet Conditions ",
        "Zone ITE UPS Heat Gain to Zone Energy ", "Zone ITE Total Heat Gain to Zone Energy ", "Zone ITE Standard Density Air Volume Flow Rate ",
        "Zone ITE Air Mass Flow Rate ", "Zone ITE Average Supply Heat Index ", "Zone ITE Any Air Inlet Operating Range Exceeded Time ",
        "Zone ITE Any Air Inlet Dry-Bulb Temperature Above Operating Range Time ",
        "Zone ITE Any Air Inlet Dry-Bulb Temperature Below Operating Range Time ",
        "Zone ITE Any Air Inlet Dewpoint Temperature Above Operating Range Time ",
        "Zone ITE Any Air Inlet Dewpoint Temperature Below Operating Range Time ",
        "Zone ITE Any Air Inlet Relative Humidity Above Operating Range Time ",
        "Zone ITE Any Air Inlet Relative Humidity Below Operating Range Time ",

        // Lights
        // TODO: if zone.spaces.select{|s| s.lights.size > 0}.size > 0
        "Zone Lights Electricity Rate", "Zone Lights Radiant Heating Energy", "Zone Lights Radiant Heating Rate",
        "Zone Lights Visible Radiation Heating Energy", "Zone Lights Visible Radiation Heating Rate", "Zone Lights Convective Heating Energy",
        "Zone Lights Convective Heating Rate", "Zone Lights Return Air Heating Energy", "Zone Lights Return Air Heating Rate",
        "Zone Lights Total Heating Energy", "Zone Lights Total Heating Rate", "Zone Lights Electricity Energy",

        // OtherEquipment
        "Zone Other Equipment Radiant Heating Energy", "Zone Other Equipment Radiant Heating Rate", "Zone Other Equipment Convective Heating Energy",
        "Zone Other Equipment Convective Heating Rate", "Zone Other Equipment Latent Gain Energy", "Zone Other Equipment Latent Gain Rate",
        "Zone Other Equipment Lost Heat Energy", "Zone Other Equipment Lost Heat Rate", "Zone Other Equipment Total Heating Energy",
        "Zone Other Equipment Total Heating Rate",

        // People
        "Zone People Occupant Count", "Zone People Radiant Heating Energy", "Zone People Radiant Heating Rate",
        "Zone People Convective Heating Energy", "Zone People Convective Heating Rate", "Zone People Sensible Heating Energy",
        "Zone People Sensible Heating Rate", "Zone People Latent Gain Energy", "Zone People Latent Gain Rate", "Zone People Total Heating Energy",
        "Zone People Total Heating Rate",

        // TODO: check if has thermal comfort enabled
        // Ruby pseudo code...
        //zone.spaces.each do |s|
        //next if s.people.size == 0
        //s.people.each do |p|
        //pd = p.peopleDefinition
        //next if pd.numThermalComfortModelTypes == 0
        //for i in (0..pd.numThermalComfortModelTypes-1)
        //t = pd.getThermalComfortModelType(i)
        //if t in ["Fanger", "Pierce", "KSU", "AdaptiveASH55", "AdaptiveCEN15251"]
        //puts t
        //end
        //end
        //end
        //end
        // JM: Not sure which model outputs these, maybe all
        "Zone Thermal Comfort Mean Radiant Temperature", "Zone Thermal Comfort Operative Temperature",
        "Zone Thermal Comfort Clothing Surface Temperature",
        // if Fanger
        "Zone Thermal Comfort Fanger Model PMV", "Zone Thermal Comfort Fanger Model PPD",
        // if Pierce
        "Zone Thermal Comfort Pierce Model Effective Temperature PMV", "Zone Thermal Comfort Pierce Model Standard Effective Temperature PMV",
        "Zone Thermal Comfort Pierce Model Discomfort Index", "Zone Thermal Comfort Pierce Model Thermal Sensation Index",
        // if KSU
        "Zone Thermal Comfort KSU Model Thermal Sensation Index",
        // if AdaptiveASH55
        "Zone Thermal Comfort ASHRAE 55 Adaptive Model 80% Acceptability Status",
        "Zone Thermal Comfort ASHRAE 55 Adaptive Model 90% Acceptability Status",
        "Zone Thermal Comfort ASHRAE 55 Adaptive Model Running Average Outdoor Air Temperature",
        "Zone Thermal Comfort ASHRAE 55 Adaptive Model Temperature",
        // if AdaptiveCEN15251
        "Zone Thermal Comfort CEN 15251 Adaptive Model Category I Status", "Zone Thermal Comfort CEN 15251 Adaptive Model Category II Status",
        "Zone Thermal Comfort CEN 15251 Adaptive Model Category III Status",
        "Zone Thermal Comfort CEN 15251 Adaptive Model Running Average Outdoor Air Temperature",
        "Zone Thermal Comfort CEN 15251 Adaptive Model Temperature",

        // Steam Equipment
        "Zone Steam Equipment District Heating Rate", "Zone Steam Equipment District Heating Energy", "Zone Steam Equipment Radiant Heating Energy",
        "Zone Steam Equipment Radiant Heating Rate", "Zone Steam Equipment Convective Heating Energy", "Zone Steam Equipment Convective Heating Rate",
        "Zone Steam Equipment Latent Gain Energy", "Zone Steam Equipment Latent Gain Rate", "Zone Steam Equipment Lost Heat Energy",
        "Zone Steam Equipment Lost Heat Rate", "Zone Steam Equipment Total Heating Energy", "Zone Steam Equipment Total Heating Rate",

        /*
       * Zone Outputs from Daylighting Controls
       */

        "Daylighting Lighting Power Multiplier",

        // DLM: this is a static list so no dynamic
        //if (primaryDaylightingControl()){
        "Daylighting Reference Point 1 Illuminance", "Daylighting Reference Point 1 Glare Index",
        "Daylighting Reference Point 1 Glare Index Setpoint Exceeded Time",
        "Daylighting Reference Point 1 Daylight Illuminance Setpoint Exceeded Time",
        //}

        //if (secondaryDaylightingControl()){
        "Daylighting Reference Point 2 Illuminance", "Daylighting Reference Point 2 Glare Index",
        "Daylighting Reference Point 2 Glare Index Setpoint Exceeded Time",
        "Daylighting Reference Point 2 Daylight Illuminance Setpoint Exceeded Time",
        //}

        /*
       * Zone Outputs from Surfaces
       */

        // Opaque
        // Output variables applicable to opaque heat transfer surfaces (FLOOR, WALL, ROOF, DOOR).
        // if Output:Diagnostics is used
        //"Zone Opaque Surface Inside Face Conduction",
        //"Zone Opaque Surface Inside Faces Total Conduction Heat Gain Rate",
        //"Zone Opaque Surface Inside Faces Total Conduction Heat Loss Rate",
        //"Zone Opaque Surface Inside Faces Total Conduction Heat Gain Energy",
        //"Zone Opaque Surface Inside Faces Total Conduction Heat Loss Energy",
        //"Zone Opaque Surface Outside Face Conduction",
        //"Zone Opaque Surface Outside Face Conduction Gain",
        //"Zone Opaque Surface Outside Face Conduction Loss",

        // Window
        "Zone Windows Total Transmitted Solar Radiation Rate", "Zone Windows Total Transmitted Solar Radiation Energy",

        "Zone Windows Total Heat Gain Rate", "Zone Windows Total Heat Gain Energy", "Zone Windows Total Heat Loss Rate",
        "Zone Windows Total Heat Loss Energy",

        "Zone Exterior Windows Total Transmitted Beam Solar Radiation Rate", "Zone Exterior Windows Total Transmitted Beam Solar Radiation Energy",
        "Zone Exterior Windows Total Transmitted Diffuse Solar Radiation Rate",
        "Zone Exterior Windows Total Transmitted Diffuse Solar Radiation Energy",

        "Zone Interior Windows Total Transmitted Beam Solar Radiation Rate", "Zone Interior Windows Total Transmitted Beam Solar Radiation Energy",
        "Zone Interior Windows Total Transmitted Diffuse Solar Radiation Rate",
        "Zone Interior Windows Total Transmitted Diffuse Solar Radiation Energy",

        /*
       * Zone Outputs from other
       */

        // Infiltration
        // If infiltration is used
        "Zone Infiltration Sensible Heat Loss Energy", "Zone Infiltration Sensible Heat Gain Energy", "Zone Infiltration Latent Heat Loss Energy",
        "Zone Infiltration Latent Heat Gain Energy", "Zone Infiltration Total Heat Loss Energy", "Zone Infiltration Total Heat Gain Energy",
        "Zone Infiltration Current Density Volume Flow Rate", "Zone Infiltration Standard Density Volume Flow Rate",
        "Zone Infiltration Current Density Volume", "Zone Infiltration Standard Density Volume", "Zone Infiltration Mass",
        "Zone Infiltration Mass Flow Rate", "Zone Infiltration Current Density Air Change Rate", "Zone Infiltration Outdoor Density Volume Flow Rate",
        "Zone Infiltration Standard Density Air Change Rate", "Zone Infiltration Outdoor Density Air Change Rate",

        // ZoneVentilation:DesignFlowRate
        "Zone Ventilation Sensible Heat Loss Energy", "Zone Ventilation Sensible Heat Gain Energy", "Zone Ventilation Latent Heat Loss Energy",
        "Zone Ventilation Latent Heat Gain Energy", "Zone Ventilation Total Heat Loss Energy", "Zone Ventilation Total Heat Gain Energy",
        "Zone Ventilation Current Density Volume Flow Rate", "Zone Ventilation Standard Density Volume Flow Rate",
        "Zone Ventilation Current Density Volume", "Zone Ventilation Standard Density Volume", "Zone Ventilation Mass",
        "Zone Ventilation Mass Flow Rate", "Zone Ventilation Current Density Air Change Rate", "Zone Ventilation Fan Electricity Energy",
        "Zone Ventilation Air Inlet Temperature", "Zone Ventilation Outdoor Density Volume Flow Rate",
        "Zone Ventilation Standard Density Air Change Rate", "Zone Ventilation Outdoor Density Air Change Rate",

        "Zone Predicted Sensible Load to Setpoint Heat Transfer Rate", "Zone Predicted Sensible Load to Heating Setpoint Heat Transfer Rate",
        "Zone Predicted Sensible Load to Cooling Setpoint Heat Transfer Rate", "Zone Predicted Moisture Load Moisture Transfer Rate",
        "Zone Predicted Moisture Load to Humidifying Setpoint Moisture Transfer Rate",
        "Zone Predicted Moisture Load to Dehumidifying Setpoint Moisture Transfer Rate",

        "Zone Thermostat Control Type", "Zone Thermostat Heating Setpoint Temperature", "Zone Thermostat Cooling Setpoint Temperature",

        "Zone Mechanical Ventilation No Load Heat Removal Energy", "Zone Mechanical Ventilation Cooling Load Increase Energy",
        "Zone Mechanical Ventilation Cooling Load Increase Energy Due to Overheating Energy",
        "Zone Mechanical Ventilation Cooling Load Decrease Energy", "Zone Mechanical Ventilation No Load Heat Addition Energy",
        "Zone Mechanical Ventilation No Load Heat Removal Energy", "Zone Mechanical Ventilation Cooling Load Increase Energy",
        "Zone Mechanical Ventilation Cooling Load Increase Energy Due to Overheating Energy",
        "Zone Mechanical Ventilation Cooling Load Decrease Energy", "Zone Mechanical Ventilation No Load Heat Addition Energy",
        "Zone Mechanical Ventilation Heating Load Increase Energy",
        "Zone Mechanical Ventilation Heating Load Increase Energy Due to Overcooling Energy",
        "Zone Mechanical Ventilation Heating Load Decrease Energy", "Zone Mechanical Ventilation Mass Flow Rate", "Zone Mechanical Ventilation Mass",
        "Zone Mechanical Ventilation Standard Density Volume Flow Rate", "Zone Mechanical Ventilation Standard Density Volume",
        "Zone Mechanical Ventilation Current Density Volume Flow Rate", "Zone Mechanical Ventilation Current Density Volume",
        "Zone Mechanical Ventilation Air Changes per Hour",

        // ZoneContaminantAirBalance
        // The following output variables are available when Carbon Dioxide Concentration = Yes.
        "Zone Air CO2 Internal Gain Volume Flow Rate", "Zone Air CO2 Concentration",
        // The following output variable is available when Generic Contaminant Concentration = Yes.
        "Zone Generic Air Contaminant Generation Volume Flow Rate", "Zone Air Generic Air Contaminant Concentration",

        // Refrigeration:AirChiller
        // TODO: implement test to see if AirChiller.
        "Refrigeration Zone Air Chiller Sensible Cooling Rate", "Refrigeration Zone Air Chiller Sensible Cooling Energy",
        "Refrigeration Zone Air Chiller Heating Rate", "Refrigeration Zone Air Chiller Heating Energy",
        "Refrigeration Zone Air Chiller Latent Cooling Rate", "Refrigeration Zone Air Chiller Latent Cooling Energy",
        "Refrigeration Zone Air Chiller Total Cooling Rate", "Refrigeration Zone Air Chiller Total Cooling Energy",
        "Refrigeration Zone Air Chiller Water Removed Mass Flow Rate",

        // RefrigerationWalkin
        // TODO: test
        "Refrigeration Walk In Zone Sensible Cooling Rate", "Refrigeration Walk In Zone Sensible Cooling Energy",
        "Refrigeration Walk In Zone Sensible Heating Rate", "Refrigeration Walk In Zone Sensible Heating Energy",
        "Refrigeration Walk In Zone Latent Rate", "Refrigeration Walk In Zone Latent Energy"

      };
      return result;
    }

    namespace {

      // TODO: Numerous anonymous helper functions are "sus"

      constexpr unsigned kPrimaryDaylightingReferencePointIndex = 0u;
      constexpr unsigned kSecondaryDaylightingReferencePointIndex = 1u;

      const std::vector<std::string>& zoneControlThermostatControlTypeKeys() {
        static const std::vector<std::string> keys{"ThermostatSetpoint:SingleHeating", "ThermostatSetpoint:SingleCooling",
                                                   "ThermostatSetpoint:SingleHeatingOrCooling", "ThermostatSetpoint:DualSetpoint"};
        return keys;
      }

      bool zoneControlThermostatTargetsZone(const ThermalZone& zone, const openstudio::WorkspaceObject& zoneControl) {
        const auto zoneName = zone.nameString();
        if (zoneName.empty()) {
          return false;
        }

        if (auto zoneOrListName = zoneControl.getString(openstudio::ZoneControl_ThermostatFields::ZoneorZoneListName, true)) {
          if (openstudio::istringEqual(*zoneOrListName, zoneName)) {
            return true;
          }

          if (auto zoneListObject = zone.model().getObjectByTypeAndName(openstudio::IddObjectType::ZoneList, *zoneOrListName)) {
            auto zoneListGroups = zoneListObject->extensibleGroups();
            for (const auto& group : zoneListGroups) {
              if (auto zoneListEntry = group.getString(openstudio::ZoneListExtensibleFields::ZoneName, true)) {
                if (openstudio::istringEqual(*zoneListEntry, zoneName)) {
                  return true;
                }
              }
            }
          }
        }

        return false;
      }

      boost::optional<double> thermostatControlValue(const Thermostat& thermostat) {
        switch (thermostat.iddObject().type().value()) {
          case openstudio::IddObjectType::ThermostatSetpoint_SingleHeating:
            return 1.0;
          case openstudio::IddObjectType::ThermostatSetpoint_SingleCooling:
            return 2.0;
          case openstudio::IddObjectType::ThermostatSetpoint_DualSetpoint:
            return 4.0;
          default:
            return boost::none;
        }
      }

      struct ThermostatControlScheduleEvidence
      {
        boost::optional<Schedule> managed;
        std::string raw;
        std::vector<Schedule> candidates;
        bool exact = false;
      };

      ThermostatControlScheduleEvidence thermostatControlScheduleEvidence(const openstudio::WorkspaceObject& zoneControl, const ThermalZone& zone) {
        constexpr auto field = openstudio::ZoneControl_ThermostatFields::ControlTypeScheduleName;
        ThermostatControlScheduleEvidence result;
        const auto managedValue = zoneControl.getField(field, false);
        if (managedValue) {
          const auto managedHandle = openstudio::toUUID(*managedValue);
          if (!managedHandle.isNull()) {
            result.managed = zone.model().getModelObject<Schedule>(managedHandle);
          }
        }

        const auto workspaceImpl = zoneControl.getImpl<openstudio::detail::WorkspaceObject_Impl>();
        OS_ASSERT(workspaceImpl);
        const auto raw = workspaceImpl->openstudio::detail::IdfObject_Impl::getString(
          openstudio::ZoneControl_ThermostatFields::ControlTypeScheduleName, false, true);
        result.raw = raw.value_or("");

        const auto candidateName = !result.raw.empty() ? result.raw : (result.managed ? result.managed->nameString() : std::string{});
        if (!candidateName.empty()) {
          const auto candidateHandle = openstudio::toUUID(candidateName);
          if (!candidateHandle.isNull()) {
            if (auto candidate = zone.model().getModelObject<Schedule>(candidateHandle)) {
              result.candidates.push_back(*candidate);
            }
          } else {
            for (const auto& schedule : zone.model().getModelObjects<Schedule>()) {
              if (openstudio::istringEqual(schedule.nameString(), candidateName)) {
                result.candidates.push_back(schedule);
              }
            }
          }
        }

        const bool rawAgrees =
          result.raw.empty()
          || (result.managed
              && (openstudio::toUUID(result.raw) == result.managed->handle() || openstudio::istringEqual(result.raw, result.managed->nameString())));
        result.exact =
          result.managed && rawAgrees && result.candidates.size() == 1u && result.candidates.front().handle() == result.managed->handle();
        return result;
      }

      bool ensureThermostatControlSchedule(openstudio::WorkspaceObject& zoneControl, const ThermalZone& zone, double controlValue) {
        const auto evidence = thermostatControlScheduleEvidence(zoneControl, zone);
        if (evidence.exact) {
          return true;
        }
        if (evidence.managed || !evidence.raw.empty()) {
          return false;
        }

        ScheduleConstant schedule(zone.model());
        OS_ASSERT(schedule.setName(zone.nameString() + " Thermostat Control Type Schedule"));
        OS_ASSERT(schedule.setValue(controlValue));
        ScheduleTypeLimits limits(zone.model());
        OS_ASSERT(limits.setName(zone.nameString() + " Thermostat Control Type Schedule Limits"));
        OS_ASSERT(limits.setLowerLimitValue(0.0));
        OS_ASSERT(limits.setUpperLimitValue(4.0));
        OS_ASSERT(limits.setNumericType("Discrete"));
        OS_ASSERT(schedule.setScheduleTypeLimits(limits));
        if (!zoneControl.setPointer(openstudio::ZoneControl_ThermostatFields::ControlTypeScheduleName, schedule.handle())) {
          schedule.remove();
          if (limits.sources().empty()) {
            limits.remove();
          }
          return false;
        }
        return true;
      }

      bool zoneVentilationTargetsZone(const ThermalZone& zone, const openstudio::WorkspaceObject& zoneVentilation) {
        const auto zoneName = zone.nameString();
        if (zoneName.empty()) {
          return false;
        }

        auto zoneOrSpaceName =
          zoneVentilation.getString(openstudio::ZoneVentilation_DesignFlowRateFields::ZoneorZoneListorSpaceorSpaceListName, true);
        if (!zoneOrSpaceName || zoneOrSpaceName->empty()) {
          return false;
        }

        if (openstudio::istringEqual(*zoneOrSpaceName, zoneName)) {
          return true;
        }

        if (auto zoneListObject = zone.model().getObjectByTypeAndName(openstudio::IddObjectType::ZoneList, *zoneOrSpaceName)) {
          auto zoneListGroups = zoneListObject->extensibleGroups();
          for (const auto& group : zoneListGroups) {
            if (auto zoneListEntry = group.getString(openstudio::ZoneListExtensibleFields::ZoneName, true)) {
              if (openstudio::istringEqual(*zoneListEntry, zoneName)) {
                return true;
              }
            }
          }
        }

        if (auto spaceObject = zone.model().getObjectByTypeAndName(openstudio::IddObjectType::Space, *zoneOrSpaceName)) {
          if (auto space = spaceObject->optionalCast<openstudio::epmodel::Space>()) {
            if (auto associatedZone = space->thermalZone()) {
              if (*associatedZone == zone) {
                return true;
              }
            }
          }
        }

        return false;
      }

      boost::optional<openstudio::WorkspaceObject> daylightingControlsForZone(const ThermalZone& zone) {
        for (const auto& object : zone.model().getObjectsByType(openstudio::IddObjectType::Daylighting_Controls)) {
          auto zoneOrSpaceName = object.getString(openstudio::Daylighting_ControlsFields::ZoneorSpaceName, true);
          if (zoneOrSpaceName && openstudio::istringEqual(*zoneOrSpaceName, zone.nameString())) {
            return object;
          }
        }
        return boost::none;
      }

      boost::optional<openstudio::WorkspaceObject> daylightingReferencePointForZone(const ThermalZone& zone, unsigned referencePointIndex) {
        auto daylightingControls = daylightingControlsForZone(zone);
        if (!daylightingControls) {
          return boost::none;
        }

        const auto groups = daylightingControls->extensibleGroups();
        if (referencePointIndex >= groups.size()) {
          return boost::none;
        }

        auto group = groups[referencePointIndex].optionalCast<openstudio::WorkspaceExtensibleGroup>();
        if (!group) {
          return boost::none;
        }

        auto referencePointName = group->getString(openstudio::Daylighting_ControlsExtensibleFields::DaylightingReferencePointName, true);
        if (!referencePointName || referencePointName->empty()) {
          return boost::none;
        }

        return zone.model().getObjectByTypeAndName(openstudio::IddObjectType::Daylighting_ReferencePoint, *referencePointName);
      }

      boost::optional<openstudio::WorkspaceObject> outputIlluminanceMapForZone(const ThermalZone& zone) {
        for (const auto& object : zone.model().getObjectsByType(openstudio::IddObjectType::Output_IlluminanceMap)) {
          auto zoneOrSpaceName = object.getString(openstudio::Output_IlluminanceMapFields::ZoneorSpaceName, true);
          if (zoneOrSpaceName && openstudio::istringEqual(*zoneOrSpaceName, zone.nameString())) {
            return object;
          }
        }
        return boost::none;
      }

      bool setZoneSplitterBranchNode(AirLoopHVACZoneSplitter& splitter, unsigned branchIndex, const Node& branchNode) {
        return splitter.setOutletModelObject(branchIndex, branchNode.cast<ModelObject>());
      }

      bool setZoneMixerBranchNode(AirLoopHVACZoneMixer& mixer, unsigned branchIndex, const Node& branchNode) {
        return mixer.setInletModelObject(branchIndex, branchNode.cast<ModelObject>());
      }

    }  // namespace

    boost::optional<openstudio::epmodel::ZoneHVACEquipmentConnections> ThermalZone_Impl::zoneHVACEquipmentConnections() const {
      auto zone = getObject<openstudio::epmodel::ThermalZone>();
      for (const auto& conn : model().getConcreteModelObjects<openstudio::epmodel::ZoneHVACEquipmentConnections>()) {
        if (conn.thermalZone() == zone) {
          return conn;
        }
      }
      return boost::none;
    }

    openstudio::epmodel::ZoneHVACEquipmentConnections ThermalZone_Impl::getZoneHVACEquipmentConnections() {
      if (auto conn = zoneHVACEquipmentConnections()) {
        return *conn;
      }

      return openstudio::epmodel::ZoneHVACEquipmentConnections(getObject<openstudio::epmodel::ThermalZone>());
    }

    boost::optional<openstudio::epmodel::ZoneHVACEquipmentList> ThermalZone_Impl::zoneHVACEquipmentList() const {
      auto conn = zoneHVACEquipmentConnections();
      if (!conn) {
        return boost::none;
      }

      return conn->zoneHVACEquipmentList();
    }

    openstudio::epmodel::ZoneHVACEquipmentList ThermalZone_Impl::getZoneHVACEquipmentList() {
      return getZoneHVACEquipmentConnections().zoneHVACEquipmentList();
    }

    bool ThermalZone_Impl::addToNode(openstudio::epmodel::Node& node) {
      if (node.model() != model()) {
        return false;
      }

      auto loop = node.airLoopHVAC();
      if (!loop) {
        return false;
      }

      auto zoneSplitter = loop->zoneSplitter();
      auto zoneMixer = loop->zoneMixer();
      const auto splitterOutlets = zoneSplitter.outletModelObjects();
      const auto mixerInlets = zoneMixer.inletModelObjects();
      const auto thisNode = node.cast<openstudio::epmodel::ModelObject>();

      boost::optional<unsigned> targetBranchIndex;
      const auto sharedCount = std::min(splitterOutlets.size(), mixerInlets.size());
      for (unsigned i = 0; i < sharedCount; ++i) {
        if ((splitterOutlets[i] == thisNode) && (mixerInlets[i] == thisNode)) {
          targetBranchIndex = i;
          break;
        }
      }
      if (!targetBranchIndex) {
        return false;
      }

      if (useIdealAirLoads() && !setUseIdealAirLoads(false)) {
        return false;
      }

      const auto zone = getObject<openstudio::epmodel::ThermalZone>();
      const std::string zoneInletNodeName = zone.nameString() + " Demand Branch Node";
      auto zoneInletNode = model().getOrCreateTransientByName<openstudio::epmodel::Node>(zoneInletNodeName);
      const std::string zoneReturnNodeName = zone.nameString() + " Demand Return Node";
      auto zoneReturnNode = model().getOrCreateTransientByName<openstudio::epmodel::Node>(zoneReturnNodeName);

      if ((splitterOutlets[*targetBranchIndex] == zoneInletNode.cast<openstudio::epmodel::ModelObject>())
          && (mixerInlets[*targetBranchIndex] == zoneReturnNode.cast<openstudio::epmodel::ModelObject>())) {
        return false;
      }

      if (!setZoneSplitterBranchNode(zoneSplitter, *targetBranchIndex, zoneInletNode)) {
        return false;
      }

      if (!setZoneMixerBranchNode(zoneMixer, *targetBranchIndex, zoneReturnNode)) {
        return false;
      }

      auto zoneConnections = getZoneHVACEquipmentConnections();
      auto zoneConnectionsImpl = zoneConnections.getImpl<openstudio::epmodel::detail::ZoneHVACEquipmentConnections_Impl>();
      OS_ASSERT(zoneConnectionsImpl);
      if (!zoneConnectionsImpl->addZoneAirInletNode(zoneInletNode)) {
        return false;
      }
      if (!zoneConnectionsImpl->addZoneReturnAirNode(zoneReturnNode)) {
        return false;
      }

      for (const auto& airLoop : model().getConcreteModelObjects<openstudio::epmodel::AirLoopHVAC>()) {
        airLoop.getImpl<openstudio::epmodel::detail::AirLoopHVAC_Impl>()->syncControllerMechanicalVentilationZoneOutdoorAirEntries();
      }

      return true;
    }

    boost::optional<openstudio::epmodel::SizingZone> ThermalZone_Impl::optionalSizingZone() const {
      auto zone = getObject<openstudio::epmodel::ThermalZone>();
      for (const auto& sizingZone : model().getConcreteModelObjects<openstudio::epmodel::SizingZone>()) {
        auto sizingZoneImpl = sizingZone.getImpl<openstudio::epmodel::detail::SizingZone_Impl>();
        OS_ASSERT(sizingZoneImpl);
        auto sizingZoneThermalZone = sizingZoneImpl->optionalThermalZone();
        if (sizingZoneThermalZone && (*sizingZoneThermalZone == zone)) {
          return sizingZone;
        }
      }
      return boost::none;
    }

    openstudio::epmodel::SizingZone ThermalZone_Impl::sizingZone() {
      if (auto result = optionalSizingZone()) {
        return *result;
      }

      return openstudio::epmodel::SizingZone(model(), getObject<openstudio::epmodel::ThermalZone>());
    }

    int ThermalZone_Impl::multiplier() const {
      auto value = getInt(openstudio::ZoneFields::Multiplier, true);
      OS_ASSERT(value);
      return value.get();
    }

    bool ThermalZone_Impl::isMultiplierDefaulted() const {
      return isEmpty(openstudio::ZoneFields::Multiplier);
    }

    bool ThermalZone_Impl::setMultiplier(int multiplier) {
      return setInt(openstudio::ZoneFields::Multiplier, multiplier);
    }

    void ThermalZone_Impl::resetMultiplier() {
      bool result = setString(openstudio::ZoneFields::Multiplier, "");
      OS_ASSERT(result);
    }

    boost::optional<double> ThermalZone_Impl::ceilingHeight() const {
      return getDouble(openstudio::ZoneFields::CeilingHeight, true);
    }

    bool ThermalZone_Impl::isCeilingHeightDefaulted() const {
      return isEmpty(openstudio::ZoneFields::CeilingHeight);
    }

    bool ThermalZone_Impl::isCeilingHeightAutocalculated() const {
      bool result = false;
      if (auto value = getString(openstudio::ZoneFields::CeilingHeight, true)) {
        result = openstudio::istringEqual(*value, "autocalculate");
      }
      return result;
    }

    bool ThermalZone_Impl::setCeilingHeight(boost::optional<double> ceilingHeight) {
      bool result = false;
      if (ceilingHeight) {
        result = setDouble(openstudio::ZoneFields::CeilingHeight, ceilingHeight.get());
      } else {
        result = setString(openstudio::ZoneFields::CeilingHeight, "");
      }
      OS_ASSERT(result);
      return result;
    }

    bool ThermalZone_Impl::setCeilingHeight(double ceilingHeight) {
      bool result = setDouble(openstudio::ZoneFields::CeilingHeight, ceilingHeight);
      OS_ASSERT(result);
      return result;
    }

    void ThermalZone_Impl::resetCeilingHeight() {
      bool result = setString(openstudio::ZoneFields::CeilingHeight, "");
      OS_ASSERT(result);
    }

    void ThermalZone_Impl::autocalculateCeilingHeight() {
      bool result = setString(openstudio::ZoneFields::CeilingHeight, "autocalculate");
      OS_ASSERT(result);
    }

    boost::optional<double> ThermalZone_Impl::volume() const {
      return getDouble(openstudio::ZoneFields::Volume, true);
    }

    bool ThermalZone_Impl::isVolumeDefaulted() const {
      return isEmpty(openstudio::ZoneFields::Volume);
    }

    bool ThermalZone_Impl::isVolumeAutocalculated() const {
      bool result = false;
      if (auto value = getString(openstudio::ZoneFields::Volume, true)) {
        result = openstudio::istringEqual(*value, "autocalculate");
      }
      return result;
    }

    bool ThermalZone_Impl::setVolume(boost::optional<double> volume) {
      bool result = false;
      if (volume) {
        result = setDouble(openstudio::ZoneFields::Volume, volume.get());
      } else {
        result = setString(openstudio::ZoneFields::Volume, "");
      }
      OS_ASSERT(result);
      return result;
    }

    bool ThermalZone_Impl::setVolume(double volume) {
      bool result = setDouble(openstudio::ZoneFields::Volume, volume);
      OS_ASSERT(result);
      return result;
    }

    void ThermalZone_Impl::resetVolume() {
      bool result = setString(openstudio::ZoneFields::Volume, "");
      OS_ASSERT(result);
    }

    void ThermalZone_Impl::autocalculateVolume() {
      bool result = setString(openstudio::ZoneFields::Volume, "autocalculate");
      OS_ASSERT(result);
    }

    boost::optional<std::string> ThermalZone_Impl::zoneInsideConvectionAlgorithm() const {
      return getString(openstudio::ZoneFields::ZoneInsideConvectionAlgorithm, true);
    }

    boost::optional<std::string> ThermalZone_Impl::zoneOutsideConvectionAlgorithm() const {
      return getString(openstudio::ZoneFields::ZoneOutsideConvectionAlgorithm, true);
    }

    bool ThermalZone_Impl::setZoneInsideConvectionAlgorithm(boost::optional<std::string> zoneInsideConvectionAlgorithm) {
      bool result = false;
      if (zoneInsideConvectionAlgorithm) {
        result = setString(openstudio::ZoneFields::ZoneInsideConvectionAlgorithm, zoneInsideConvectionAlgorithm.get());
      } else {
        result = setString(openstudio::ZoneFields::ZoneInsideConvectionAlgorithm, "");
      }
      return result;
    }

    bool ThermalZone_Impl::setZoneInsideConvectionAlgorithm(const std::string& zoneInsideConvectionAlgorithm) {
      return setString(openstudio::ZoneFields::ZoneInsideConvectionAlgorithm, zoneInsideConvectionAlgorithm);
    }

    void ThermalZone_Impl::resetZoneInsideConvectionAlgorithm() {
      bool result = setString(openstudio::ZoneFields::ZoneInsideConvectionAlgorithm, "");
      OS_ASSERT(result);
    }

    bool ThermalZone_Impl::setZoneOutsideConvectionAlgorithm(boost::optional<std::string> zoneOutsideConvectionAlgorithm) {
      bool result = false;
      if (zoneOutsideConvectionAlgorithm) {
        result = setString(openstudio::ZoneFields::ZoneOutsideConvectionAlgorithm, zoneOutsideConvectionAlgorithm.get());
      } else {
        result = setString(openstudio::ZoneFields::ZoneOutsideConvectionAlgorithm, "");
      }
      return result;
    }

    bool ThermalZone_Impl::setZoneOutsideConvectionAlgorithm(const std::string& zoneOutsideConvectionAlgorithm) {
      return setString(openstudio::ZoneFields::ZoneOutsideConvectionAlgorithm, zoneOutsideConvectionAlgorithm);
    }

    void ThermalZone_Impl::resetZoneOutsideConvectionAlgorithm() {
      bool result = setString(openstudio::ZoneFields::ZoneOutsideConvectionAlgorithm, "");
      OS_ASSERT(result);
    }

    std::vector<openstudio::epmodel::ZoneHVACIdealLoadsAirSystem> ThermalZone_Impl::idealAirLoadsObjects() const {
      auto zone = getObject<openstudio::epmodel::ThermalZone>();
      std::vector<openstudio::epmodel::ZoneHVACIdealLoadsAirSystem> result;
      for (const auto& system : model().getConcreteModelObjects<openstudio::epmodel::ZoneHVACIdealLoadsAirSystem>()) {
        if (auto systemZone = system.thermalZone()) {
          if (*systemZone == zone) {
            result.emplace_back(system);
          }
        }
      }
      return result;
    }

    bool ThermalZone_Impl::useIdealAirLoads() const {
      return !idealAirLoadsObjects().empty();
    }

    bool ThermalZone_Impl::setUseIdealAirLoads(bool useIdealAirLoads) {
      auto zone = getObject<openstudio::epmodel::ThermalZone>();
      if (useIdealAirLoads) {
        if (auto airLoop = zone.airLoopHVAC()) {
          if (!airLoop->removeBranchForZone(zone)) {
            return false;
          }
        }

        for (auto& component : equipment()) {
          if (!component.optionalCast<openstudio::epmodel::ZoneHVACIdealLoadsAirSystem>()) {
            component.remove();
          }
        }

        auto idealLoadsObjects = idealAirLoadsObjects();
        if (!idealLoadsObjects.empty()) {
          return true;
        }

        openstudio::epmodel::ZoneHVACIdealLoadsAirSystem idealLoads(model());
        return idealLoads.addToThermalZone(zone);
      }

      bool result = true;
      for (auto& idealLoads : idealAirLoadsObjects()) {
        result = !idealLoads.remove().empty() && result;
      }
      return result;
    }

    boost::optional<openstudio::epmodel::Thermostat> ThermalZone_Impl::thermostat() const {
      if (auto object = zoneControlThermostatObject()) {
        if (auto target = object->getTarget(openstudio::ZoneControl_ThermostatFields::Control1Name)) {
          return target->optionalCast<openstudio::epmodel::Thermostat>();
        }
      }
      return boost::none;
    }

    bool ThermalZone_Impl::setThermostat(const openstudio::epmodel::Thermostat& thermostat) {
      if (thermostat.model() != model()) {
        return false;
      }

      const auto controlValue = thermostatControlValue(thermostat);
      if (!controlValue) {
        return false;
      }

      auto zone = getObject<openstudio::epmodel::ThermalZone>();
      if (auto currentThermostat = thermostatSetpointDualSetpoint()) {
        currentThermostat->getImpl<openstudio::epmodel::detail::ThermostatSetpointDualSetpoint_Impl>()
          ->syncTemperatureDifferenceBetweenCutoutAndSetpointFromThermalZone(zone);
      }

      bool incomingDualSetpointHasLiveTemperatureDifference = false;
      bool incomingDualSetpointTemperatureDifferenceDefaulted = true;
      double incomingDualSetpointTemperatureDifference = 0.0;
      if (auto incomingDualSetpoint = thermostat.optionalCast<openstudio::epmodel::ThermostatSetpointDualSetpoint>()) {
        if (auto sourceZone = incomingDualSetpoint->thermalZone()) {
          incomingDualSetpointHasLiveTemperatureDifference = true;
          incomingDualSetpointTemperatureDifferenceDefaulted = sourceZone->isTemperatureDifferenceBetweenCutoutAndSetpointDefaulted();
          incomingDualSetpointTemperatureDifference = sourceZone->temperatureDifferenceBetweenCutoutAndSetpoint();
          incomingDualSetpoint->getImpl<openstudio::epmodel::detail::ThermostatSetpointDualSetpoint_Impl>()
            ->syncTemperatureDifferenceBetweenCutoutAndSetpointFromThermalZone(*sourceZone);
        }
      }

      if (auto current = this->thermostat()) {
        const auto currentControlValue = thermostatControlValue(*current);
        if (!currentControlValue || *currentControlValue != *controlValue) {
          return false;
        }
        if (*current == thermostat) {
          return true;
        }
      }

      const auto existingZoneControl = zoneControlThermostatObject();
      if (existingZoneControl && !thermostatControlScheduleEvidence(*existingZoneControl, zone).exact) {
        return false;
      }

      auto assigned = thermostat;
      boost::optional<openstudio::epmodel::Thermostat> stagedClone;
      for (const auto& zoneControl : model().getObjectsByType(openstudio::IddObjectType::ZoneControl_Thermostat)) {
        if (auto target = zoneControl.getTarget(openstudio::ZoneControl_ThermostatFields::Control1Name)) {
          if ((*target == thermostat) && !zoneControlThermostatTargetsZone(zone, zoneControl)) {
            auto clonedObject = model().addObject(thermostat.clone());
            if (!clonedObject) {
              return false;
            }
            assigned = clonedObject->cast<openstudio::epmodel::Thermostat>();
            stagedClone = assigned;
            break;
          }
        }
      }

      const bool createdZoneControl = !existingZoneControl;
      auto object = existingZoneControl ? *existingZoneControl : getOrCreateZoneControlThermostatObject();
      const auto discardCreatedZoneControl = [&]() {
        if (!createdZoneControl) {
          return;
        }
        boost::optional<ScheduleConstant> generatedSchedule;
        boost::optional<ScheduleTypeLimits> generatedLimits;
        if (auto target = object.getTarget(openstudio::ZoneControl_ThermostatFields::ControlTypeScheduleName)) {
          generatedSchedule = target->optionalCast<ScheduleConstant>();
          if (generatedSchedule) {
            generatedLimits = generatedSchedule->scheduleTypeLimits();
          }
        }
        object.remove();
        if (generatedSchedule) {
          generatedSchedule->remove();
        }
        if (generatedLimits && generatedLimits->sources().empty()) {
          generatedLimits->remove();
        }
      };
      if (createdZoneControl && !ensureThermostatControlSchedule(object, zone, *controlValue)) {
        discardCreatedZoneControl();
        if (stagedClone) {
          stagedClone->remove();
        }
        return false;
      }

      const auto previousType = object.getString(openstudio::ZoneControl_ThermostatFields::Control1ObjectType, false, true).value_or("");
      if (!object.setString(openstudio::ZoneControl_ThermostatFields::Control1ObjectType, assigned.iddObject().name())) {
        discardCreatedZoneControl();
        if (stagedClone) {
          stagedClone->remove();
        }
        return false;
      }
      if (!object.setPointer(openstudio::ZoneControl_ThermostatFields::Control1Name, assigned.handle())) {
        if (createdZoneControl) {
          discardCreatedZoneControl();
        } else {
          OS_ASSERT(object.setString(openstudio::ZoneControl_ThermostatFields::Control1ObjectType, previousType));
        }
        if (stagedClone) {
          stagedClone->remove();
        }
        return false;
      }

      if (auto dualSetpoint = assigned.optionalCast<openstudio::epmodel::ThermostatSetpointDualSetpoint>()) {
        if (incomingDualSetpointHasLiveTemperatureDifference) {
          if (incomingDualSetpointTemperatureDifferenceDefaulted) {
            zone.resetTemperatureDifferenceBetweenCutoutAndSetpoint();
          } else {
            OS_ASSERT(zone.setTemperatureDifferenceBetweenCutoutAndSetpoint(incomingDualSetpointTemperatureDifference));
          }
          dualSetpoint->getImpl<openstudio::epmodel::detail::ThermostatSetpointDualSetpoint_Impl>()
            ->syncTemperatureDifferenceBetweenCutoutAndSetpointFromThermalZone(zone);
        } else {
          dualSetpoint->getImpl<openstudio::epmodel::detail::ThermostatSetpointDualSetpoint_Impl>()
            ->applyTemperatureDifferenceBetweenCutoutAndSetpointToThermalZone(zone);
        }
      }
      return true;
    }

    void ThermalZone_Impl::resetThermostat() {
      const auto zone = getObject<openstudio::epmodel::ThermalZone>();
      if (auto currentThermostat = thermostatSetpointDualSetpoint()) {
        currentThermostat->getImpl<openstudio::epmodel::detail::ThermostatSetpointDualSetpoint_Impl>()
          ->syncTemperatureDifferenceBetweenCutoutAndSetpointFromThermalZone(zone);
      }

      if (auto object = zoneControlThermostatObject()) {
        OS_ASSERT(object->setString(openstudio::ZoneControl_ThermostatFields::Control1ObjectType, ""));
        OS_ASSERT(object->setString(openstudio::ZoneControl_ThermostatFields::Control1Name, ""));

        const auto hasControl = [&object](const unsigned field) {
          const auto value = object->getString(field, false, true);
          return value && !value->empty();
        };
        if (!hasControl(openstudio::ZoneControl_ThermostatFields::Control2Name) && !hasControl(openstudio::ZoneControl_ThermostatFields::Control3Name)
            && !hasControl(openstudio::ZoneControl_ThermostatFields::Control4Name)) {
          object->remove();
        }
      }
    }

    boost::optional<openstudio::epmodel::ThermostatSetpointDualSetpoint> ThermalZone_Impl::thermostatSetpointDualSetpoint() const {
      if (auto genericThermostat = thermostat()) {
        return genericThermostat->optionalCast<openstudio::epmodel::ThermostatSetpointDualSetpoint>();
      }
      return boost::none;
    }

    bool ThermalZone_Impl::setThermostatSetpointDualSetpoint(const openstudio::epmodel::ThermostatSetpointDualSetpoint& thermostat) {
      return setThermostat(thermostat);
    }

    void ThermalZone_Impl::resetThermostatSetpointDualSetpoint() {
      resetThermostat();
    }

    boost::optional<openstudio::epmodel::ZoneControlHumidistat> ThermalZone_Impl::zoneControlHumidistat() const {
      const auto zone = getObject<openstudio::epmodel::ThermalZone>();
      for (const auto& humidistat : model().getConcreteModelObjects<openstudio::epmodel::ZoneControlHumidistat>()) {
        if (auto target = humidistat.getTarget(openstudio::ZoneControl_HumidistatFields::ZoneName)) {
          if (*target == zone) {
            return humidistat;
          }
        } else if (auto zoneName = humidistat.getString(openstudio::ZoneControl_HumidistatFields::ZoneName, true)) {
          if (openstudio::istringEqual(*zoneName, zone.nameString())) {
            return humidistat;
          }
        }
      }
      return boost::none;
    }

    bool ThermalZone_Impl::setZoneControlHumidistat(const openstudio::epmodel::ZoneControlHumidistat& humidistat) {
      if (humidistat.model() != model()) {
        return false;
      }

      auto current = zoneControlHumidistat();
      if (current && (*current == humidistat)) {
        return true;
      }

      auto assigned = humidistat;
      boost::optional<openstudio::epmodel::ZoneControlHumidistat> stagedClone;
      const auto zone = getObject<openstudio::epmodel::ThermalZone>();
      if (auto zoneName = humidistat.getString(openstudio::ZoneControl_HumidistatFields::ZoneName, true)) {
        if (!zoneName->empty() && !openstudio::istringEqual(*zoneName, zone.nameString())) {
          auto clonedObject = model().addObject(humidistat.clone());
          if (!clonedObject) {
            return false;
          }
          assigned = clonedObject->cast<openstudio::epmodel::ZoneControlHumidistat>();
          stagedClone = assigned;
          if (auto humidifying = humidistat.humidifyingRelativeHumiditySetpointSchedule();
              humidifying && !assigned.setHumidifyingRelativeHumiditySetpointSchedule(*humidifying)) {
            stagedClone->remove();
            return false;
          }
          if (auto dehumidifying = humidistat.dehumidifyingRelativeHumiditySetpointSchedule();
              dehumidifying && !assigned.setDehumidifyingRelativeHumiditySetpointSchedule(*dehumidifying)) {
            stagedClone->remove();
            return false;
          }
        }
      }

      if (!assigned.setPointer(openstudio::ZoneControl_HumidistatFields::ZoneName, zone.handle())) {
        if (stagedClone) {
          stagedClone->remove();
        }
        return false;
      }

      if (current) {
        current->remove();
      }
      return true;
    }

    void ThermalZone_Impl::resetZoneControlHumidistat() {
      if (auto humidistat = zoneControlHumidistat()) {
        humidistat->remove();
      }
    }

    std::vector<openstudio::IdfObject> ThermalZone_Impl::remove() {
      resetZoneControlHumidistat();
      return ModelObject_Impl::remove();
    }

    boost::optional<openstudio::epmodel::ZoneControlContaminantController> ThermalZone_Impl::zoneControlContaminantController() const {
      const auto zone = getObject<openstudio::epmodel::ThermalZone>();
      for (const auto& controller : model().getConcreteModelObjects<openstudio::epmodel::ZoneControlContaminantController>()) {
        if (auto target = controller.getTarget(openstudio::ZoneControl_ContaminantControllerFields::ZoneName)) {
          if (*target == zone) {
            return controller;
          }
        } else if (auto zoneName = controller.getString(openstudio::ZoneControl_ContaminantControllerFields::ZoneName, true)) {
          if (openstudio::istringEqual(*zoneName, zone.nameString())) {
            return controller;
          }
        }
      }
      return boost::none;
    }

    bool ThermalZone_Impl::setZoneControlContaminantController(const openstudio::epmodel::ZoneControlContaminantController& contaminantController) {
      if (contaminantController.model() != model()) {
        return false;
      }

      if (auto current = zoneControlContaminantController()) {
        if (*current == contaminantController) {
          return true;
        }
      }

      auto assigned = contaminantController;
      const auto zone = getObject<openstudio::epmodel::ThermalZone>();
      if (auto zoneName = contaminantController.getString(openstudio::ZoneControl_ContaminantControllerFields::ZoneName, true)) {
        if (!zoneName->empty() && !openstudio::istringEqual(*zoneName, zone.nameString())) {
          auto clonedObject = model().addObject(contaminantController.clone());
          if (!clonedObject) {
            return false;
          }
          assigned = clonedObject->cast<openstudio::epmodel::ZoneControlContaminantController>();
        }
      }

      resetZoneControlContaminantController();
      return assigned.setPointer(openstudio::ZoneControl_ContaminantControllerFields::ZoneName, zone.handle());
    }

    void ThermalZone_Impl::resetZoneControlContaminantController() {
      if (auto controller = zoneControlContaminantController()) {
        OS_ASSERT(controller->setString(openstudio::ZoneControl_ContaminantControllerFields::ZoneName, ""));
      }
    }

    boost::optional<openstudio::epmodel::ModelObject> ThermalZone_Impl::returnAirModelObject() const {
      const auto modelObjects = returnAirModelObjects();
      if (!modelObjects.empty()) {
        return modelObjects.front();
      }
      return boost::none;
    }

    std::vector<openstudio::epmodel::ModelObject> ThermalZone_Impl::returnAirModelObjects() const {
      std::vector<openstudio::epmodel::ModelObject> result;
      if (auto connections = zoneHVACEquipmentConnections()) {
        for (const auto& node : connections->zoneReturnAirNodes()) {
          result.emplace_back(node.cast<openstudio::epmodel::ModelObject>());
        }
      }
      return result;
    }

    openstudio::epmodel::Node ThermalZone_Impl::zoneAirNode() const {
      auto connections = const_cast<ThermalZone_Impl*>(this)->getZoneHVACEquipmentConnections();
      return connections.zoneAirNode();
    }

    boost::optional<openstudio::epmodel::Node> ThermalZone_Impl::plenumZoneNode() {
      const auto zone = getObject<openstudio::epmodel::ThermalZone>();
      if (!equipment().empty() || airLoopHVAC()) {
        return boost::none;
      }

      if (auto connections = zoneHVACEquipmentConnections()) {
        if (!connections->zoneAirInletNodes().empty() || !connections->zoneAirExhaustNodes().empty() || !connections->zoneReturnAirNodes().empty()
            || !connections->zoneHVACEquipmentList().equipment().empty()) {
          return boost::none;
        }
        return connections->zoneAirNode();
      }

      return model().getOrCreateTransientByName<openstudio::epmodel::Node>(zone.nameString() + " Air Node");
    }

    void ThermalZone_Impl::clearConditioningForPlenum() {
      auto connections = zoneHVACEquipmentConnections();
      boost::optional<openstudio::epmodel::ZoneHVACEquipmentList> equipmentList;
      std::vector<openstudio::epmodel::NodeList> ownedNodeLists;
      if (connections) {
        equipmentList = connections->zoneHVACEquipmentList();
        for (const unsigned field : {openstudio::ZoneHVAC_EquipmentConnectionsFields::ZoneAirInletNodeorNodeListName,
                                     openstudio::ZoneHVAC_EquipmentConnectionsFields::ZoneAirExhaustNodeorNodeListName,
                                     openstudio::ZoneHVAC_EquipmentConnectionsFields::ZoneReturnAirNodeorNodeListName}) {
          if (auto target = connections->getTarget(field)) {
            if (auto nodeList = target->optionalCast<openstudio::epmodel::NodeList>()) {
              ownedNodeLists.push_back(*nodeList);
            }
          }
        }
      }

      resetThermostat();
      if (auto sizingZone = optionalSizingZone()) {
        sizingZone->remove();
      }
      if (connections) {
        connections->remove();
      }
      if (equipmentList && equipmentList->sources().empty()) {
        equipmentList->remove();
      }
      for (auto& nodeList : ownedNodeLists) {
        if (nodeList.sources().empty()) {
          nodeList.remove();
        }
      }
    }

    bool ThermalZone_Impl::setSupplyPlenum(const openstudio::epmodel::ThermalZone& plenumZone) {
      return setSupplyPlenum(plenumZone, 0u);
    }

    bool ThermalZone_Impl::setSupplyPlenum(const openstudio::epmodel::ThermalZone& plenumZone, unsigned branchIndex) {
      const auto zone = getObject<openstudio::epmodel::ThermalZone>();
      if ((plenumZone.model() != model()) || (plenumZone == zone)) {
        return false;
      }

      const auto airLoop = airLoopHVAC();
      const auto connections = zoneHVACEquipmentConnections();
      if (!airLoop || !connections) {
        return false;
      }
      const auto airLoopImpl = airLoop->getImpl<openstudio::epmodel::detail::AirLoopHVAC_Impl>();
      OS_ASSERT(airLoopImpl);

      const auto demandInletNodes = airLoop->demandInletNodes();
      if (branchIndex >= demandInletNodes.size()) {
        return false;
      }
      auto zoneSplitter = airLoopImpl->zoneSplitterForDemandInletNode(demandInletNodes[branchIndex]);
      if (!zoneSplitter) {
        return false;
      }

      boost::optional<openstudio::epmodel::AirLoopHVACSupplyPath> selectedSupplyPath;
      for (const auto& supplyPath : model().getConcreteModelObjects<openstudio::epmodel::AirLoopHVACSupplyPath>()) {
        const auto components = supplyPath.components();
        if (std::ranges::find(components, zoneSplitter->cast<openstudio::epmodel::ModelObject>()) == components.end()) {
          continue;
        }
        const auto pathLoop = supplyPath.airLoopHVAC();
        if (!pathLoop || (*pathLoop != *airLoop) || selectedSupplyPath) {
          return false;
        }
        selectedSupplyPath = supplyPath;
      }
      if (!selectedSupplyPath) {
        return false;
      }

      boost::optional<openstudio::epmodel::ModelObject> effectiveBranchStart;
      if (airLoop->isDualDuct()) {
        const auto terminal = airLoopHVACTerminal();
        const auto dualDuctTerminal = terminal ? terminal->optionalCast<openstudio::epmodel::Mixer>() : boost::none;
        const auto terminalLoop = terminal ? terminal->airLoopHVAC() : boost::none;
        if (!dualDuctTerminal || !terminalLoop || (*terminalLoop != *airLoop)) {
          return false;
        }
        effectiveBranchStart = dualDuctTerminal->inletModelObject(branchIndex);
      } else {
        if (branchIndex != 0u) {
          return false;
        }
        effectiveBranchStart = airLoopImpl->effectiveDemandBranchStartForZone(zone);
      }
      if (!effectiveBranchStart) {
        return false;
      }

      boost::optional<openstudio::epmodel::AirLoopHVACSupplyPlenum> currentPlenum;
      boost::optional<openstudio::epmodel::AirLoopHVACSupplyPlenum> targetPlenum;
      for (const auto& candidate : model().getConcreteModelObjects<openstudio::epmodel::AirLoopHVACSupplyPlenum>()) {
        const auto candidateZone = candidate.thermalZone();
        if (candidateZone && (*candidateZone == plenumZone)) {
          if (targetPlenum) {
            return false;
          }
          targetPlenum = candidate;
        }
        const auto candidateOutlets = candidate.outletModelObjects();
        if (std::ranges::find(candidateOutlets, *effectiveBranchStart) != candidateOutlets.end()) {
          if (currentPlenum) {
            return false;
          }
          currentPlenum = candidate;
        }
      }

      const auto selectedSplitterOutlets = zoneSplitter->outletModelObjects();
      const auto selectedPathComponents = selectedSupplyPath->components();
      unsigned currentPathMembershipCount = 0u;
      unsigned targetPathMembershipCount = 0u;
      for (const auto& supplyPath : model().getConcreteModelObjects<openstudio::epmodel::AirLoopHVACSupplyPath>()) {
        const auto components = supplyPath.components();
        if (currentPlenum) {
          currentPathMembershipCount +=
            static_cast<unsigned>(std::ranges::count(components, currentPlenum->cast<openstudio::epmodel::ModelObject>()));
        }
        if (targetPlenum) {
          targetPathMembershipCount += static_cast<unsigned>(std::ranges::count(components, targetPlenum->cast<openstudio::epmodel::ModelObject>()));
        }
      }
      if (currentPlenum) {
        const auto currentInlet = currentPlenum->inletModelObject();
        if (!currentInlet || (std::ranges::count(selectedSplitterOutlets, *currentInlet) != 1)
            || (std::ranges::count(selectedPathComponents, currentPlenum->cast<openstudio::epmodel::ModelObject>()) != 1)
            || (currentPathMembershipCount != 1u)) {
          return false;
        }
      }
      if (targetPlenum) {
        const auto targetLoop = targetPlenum->airLoopHVAC();
        if ((targetLoop && (*targetLoop != *airLoop))
            || (!targetLoop && (targetPlenum->inletModelObject() || !targetPlenum->outletModelObjects().empty()))) {
          return false;
        }
        if (const auto targetInlet = targetPlenum->inletModelObject()) {
          if ((std::ranges::count(selectedSplitterOutlets, *targetInlet) != 1)
              || (std::ranges::count(selectedPathComponents, targetPlenum->cast<openstudio::epmodel::ModelObject>()) != 1)
              || (targetPathMembershipCount != 1u)) {
            // One supply plenum has one inlet and therefore belongs to one
            // selected deck. A second plenum zone may serve the other deck.
            return false;
          }
        } else if (targetPathMembershipCount != 0u) {
          return false;
        }
      }

      if (currentPlenum && targetPlenum && (*currentPlenum == *targetPlenum)) {
        return true;
      }

      auto directBranchNode = effectiveBranchStart->optionalCast<openstudio::epmodel::Node>();
      if (!directBranchNode) {
        return false;
      }

      bool createdPlenum = false;
      bool targetZoneNodeExisted = false;
      boost::optional<openstudio::epmodel::Node> targetZoneNode;
      if (!targetPlenum) {
        const auto plenumZoneImpl = plenumZone.getImpl<openstudio::epmodel::detail::ThermalZone_Impl>();
        OS_ASSERT(plenumZoneImpl);
        targetZoneNodeExisted =
          static_cast<bool>(plenumZoneImpl->zoneHVACEquipmentConnections())
          || static_cast<bool>(model().getConcreteModelObjectByName<openstudio::epmodel::Node>(plenumZone.nameString() + " Air Node"));

        targetPlenum = openstudio::epmodel::AirLoopHVACSupplyPlenum(model());
        auto targetImpl = targetPlenum->getImpl<openstudio::epmodel::detail::AirLoopHVACSupplyPlenum_Impl>();
        OS_ASSERT(targetImpl);
        if (!targetImpl->bindThermalZone(plenumZone)) {
          targetPlenum->remove();
          if (!targetZoneNodeExisted) {
            if (auto node = model().getConcreteModelObjectByName<openstudio::epmodel::Node>(plenumZone.nameString() + " Air Node")) {
              if (node->sources().empty()) {
                node->remove();
              }
            }
          }
          return false;
        }
        createdPlenum = true;
        targetZoneNode = targetPlenum->getModelObjectTarget<openstudio::epmodel::Node>(openstudio::AirLoopHVAC_SupplyPlenumFields::ZoneNodeName);
        OS_ASSERT(targetZoneNode);
      }

      const auto discardCreatedPlenum = [&]() {
        if (!createdPlenum) {
          return;
        }
        targetPlenum->resetThermalZone();
        targetPlenum->remove();
        if (!targetZoneNodeExisted && targetZoneNode && model().getObject(targetZoneNode->handle()) && targetZoneNode->sources().empty()) {
          targetZoneNode->remove();
        }
      };

      if (!currentPlenum) {
        if (!targetPlenum->addToNode(*directBranchNode)) {
          discardCreatedPlenum();
          return false;
        }
        if (createdPlenum) {
          auto targetImpl = targetPlenum->getImpl<openstudio::epmodel::detail::AirLoopHVACSupplyPlenum_Impl>();
          OS_ASSERT(targetImpl);
          targetImpl->clearThermalZoneConditioning();
        }
        return true;
      }

      // Attach the replacement before releasing the current plenum. This
      // preserves a live source for the terminal inlet throughout the move.
      auto targetImpl = targetPlenum->getImpl<openstudio::epmodel::detail::AirLoopHVACSupplyPlenum_Impl>();
      OS_ASSERT(targetImpl);
      const bool targetWasAttached = static_cast<bool>(targetPlenum->inletModelObject());
      const auto targetOutletIndex = targetPlenum->nextBranchIndex();
      boost::optional<openstudio::epmodel::Node> stagedTargetInlet;
      boost::optional<unsigned> stagedTargetSplitterIndex;
      bool targetAddedToSupplyPath = false;

      if (!targetWasAttached) {
        stagedTargetInlet = openstudio::epmodel::Node(model());
        stagedTargetInlet->setName(targetPlenum->nameString() + " Inlet Node");
        if (!targetImpl->setInletModelObject(*stagedTargetInlet)) {
          stagedTargetInlet->remove();
          discardCreatedPlenum();
          return false;
        }
      }
      if (!targetPlenum->setOutletModelObject(targetOutletIndex, *directBranchNode)) {
        if (stagedTargetInlet) {
          targetImpl->resetInletModelObject();
          stagedTargetInlet->remove();
        }
        discardCreatedPlenum();
        return false;
      }
      if (stagedTargetInlet) {
        stagedTargetSplitterIndex = zoneSplitter->nextBranchIndex();
        if (!zoneSplitter->setOutletModelObject(*stagedTargetSplitterIndex, *stagedTargetInlet)) {
          targetPlenum->removePortForBranch(targetOutletIndex);
          targetImpl->resetInletModelObject();
          stagedTargetInlet->remove();
          discardCreatedPlenum();
          return false;
        }
        auto supplyPathImpl = selectedSupplyPath->getImpl<openstudio::epmodel::detail::AirLoopHVACSupplyPath_Impl>();
        OS_ASSERT(supplyPathImpl);
        if (!supplyPathImpl->addComponent(*targetPlenum)) {
          zoneSplitter->removePortForBranch(*stagedTargetSplitterIndex);
          targetPlenum->removePortForBranch(targetOutletIndex);
          targetImpl->resetInletModelObject();
          stagedTargetInlet->remove();
          discardCreatedPlenum();
          return false;
        }
        targetAddedToSupplyPath = true;
      }

      const auto rollbackTargetAttachment = [&]() {
        if (targetAddedToSupplyPath) {
          selectedSupplyPath->removeComponent(*targetPlenum);
        }
        if (stagedTargetSplitterIndex) {
          zoneSplitter->removePortForBranch(*stagedTargetSplitterIndex);
        }
        targetPlenum->removePortForBranch(targetOutletIndex);
        if (stagedTargetInlet) {
          targetImpl->resetInletModelObject();
          if (model().getObject(stagedTargetInlet->handle()) && stagedTargetInlet->sources().empty()) {
            stagedTargetInlet->remove();
          }
        }
        discardCreatedPlenum();
      };

      const auto currentOutlets = currentPlenum->outletModelObjects();
      const auto currentOutlet = std::ranges::find(currentOutlets, *effectiveBranchStart);
      const auto currentInlet = currentPlenum->inletModelObject();
      OS_ASSERT(currentOutlet != currentOutlets.end());
      OS_ASSERT(currentInlet);
      if ((currentOutlet == currentOutlets.end()) || !currentInlet) {
        rollbackTargetAttachment();
        return false;
      }
      const auto currentOutletIndex = static_cast<unsigned>(std::distance(currentOutlets.begin(), currentOutlet));
      if (currentOutlets.size() > 1u) {
        currentPlenum->removePortForBranch(currentOutletIndex);
      } else {
        if (!selectedSupplyPath->removeComponent(*currentPlenum)) {
          rollbackTargetAttachment();
          return false;
        }
        const auto splitterOutlets = zoneSplitter->outletModelObjects();
        const auto currentSplitterOutlet = std::ranges::find(splitterOutlets, *currentInlet);
        OS_ASSERT(currentSplitterOutlet != splitterOutlets.end());
        if (currentSplitterOutlet == splitterOutlets.end()) {
          auto supplyPathImpl = selectedSupplyPath->getImpl<openstudio::epmodel::detail::AirLoopHVACSupplyPath_Impl>();
          OS_ASSERT(supplyPathImpl);
          const bool currentRestored = supplyPathImpl->addComponent(*currentPlenum);
          OS_ASSERT(currentRestored);
          (void)currentRestored;
          rollbackTargetAttachment();
          return false;
        }
        zoneSplitter->removePortForBranch(static_cast<unsigned>(std::distance(splitterOutlets.begin(), currentSplitterOutlet)));
        auto currentInletNode = currentInlet->optionalCast<openstudio::epmodel::Node>();
        currentPlenum->remove();
        if (currentInletNode && model().getObject(currentInletNode->handle()) && currentInletNode->sources().empty()) {
          currentInletNode->remove();
        }
      }

      if (createdPlenum) {
        targetImpl->clearThermalZoneConditioning();
      }
      return true;
    }

    void ThermalZone_Impl::removeSupplyPlenum() {
      removeSupplyPlenum(0u);
    }

    void ThermalZone_Impl::removeSupplyPlenum(const openstudio::epmodel::AirLoopHVAC& airLoop) {
      removeSupplyPlenum(airLoop, 0u);
    }

    void ThermalZone_Impl::removeSupplyPlenum(unsigned branchIndex) {
      const auto airLoop = airLoopHVAC();
      if (!airLoop) {
        return;
      }
      removeSupplyPlenum(*airLoop, branchIndex);
    }

    void ThermalZone_Impl::removeSupplyPlenum(const openstudio::epmodel::AirLoopHVAC& airLoop, unsigned branchIndex) {
      if (airLoop.model() != model()) {
        return;
      }
      const auto zone = getObject<openstudio::epmodel::ThermalZone>();
      const auto currentAirLoop = airLoopHVAC();
      if (!currentAirLoop || (*currentAirLoop != airLoop)) {
        return;
      }

      const auto airLoopImpl = airLoop.getImpl<openstudio::epmodel::detail::AirLoopHVAC_Impl>();
      OS_ASSERT(airLoopImpl);
      const auto demandInletNodes = airLoop.demandInletNodes();
      if (branchIndex >= demandInletNodes.size()) {
        return;
      }
      auto zoneSplitter = airLoopImpl->zoneSplitterForDemandInletNode(demandInletNodes[branchIndex]);
      if (!zoneSplitter) {
        return;
      }

      boost::optional<openstudio::epmodel::ModelObject> effectiveBranchStart;
      if (airLoop.isDualDuct()) {
        const auto terminal = airLoopHVACTerminal();
        const auto dualDuctTerminal = terminal ? terminal->optionalCast<openstudio::epmodel::Mixer>() : boost::none;
        const auto terminalLoop = terminal ? terminal->airLoopHVAC() : boost::none;
        if (!dualDuctTerminal || !terminalLoop || (*terminalLoop != airLoop)) {
          return;
        }
        effectiveBranchStart = dualDuctTerminal->inletModelObject(branchIndex);
      } else {
        if (branchIndex != 0u) {
          return;
        }
        effectiveBranchStart = airLoopImpl->effectiveDemandBranchStartForZone(zone);
      }
      if (!effectiveBranchStart) {
        return;
      }

      boost::optional<openstudio::epmodel::AirLoopHVACSupplyPlenum> supplyPlenum;
      unsigned plenumBranchIndex = 0u;
      openstudio::epmodel::ModelObject branchStart = *effectiveBranchStart;
      for (const auto& candidate : model().getConcreteModelObjects<openstudio::epmodel::AirLoopHVACSupplyPlenum>()) {
        const auto candidateLoop = candidate.airLoopHVAC();
        if (!candidateLoop || (*candidateLoop != airLoop)) {
          continue;
        }
        const auto outlets = candidate.outletModelObjects();
        const auto outlet = std::ranges::find(outlets, *effectiveBranchStart);
        if (outlet != outlets.end()) {
          supplyPlenum = candidate;
          plenumBranchIndex = static_cast<unsigned>(std::distance(outlets.begin(), outlet));
          branchStart = *outlet;
          break;
        }
      }
      if (!supplyPlenum) {
        return;
      }

      const auto plenumOutlets = supplyPlenum->outletModelObjects();
      if (plenumOutlets.size() > 1u) {
        if (zoneSplitter->setOutletModelObject(zoneSplitter->nextBranchIndex(), branchStart)) {
          supplyPlenum->removePortForBranch(plenumBranchIndex);
        }
        return;
      }

      const auto plenumInlet = supplyPlenum->inletModelObject();
      auto inletNode = plenumInlet ? plenumInlet->optionalCast<openstudio::epmodel::Node>() : boost::none;
      if (!plenumInlet || !inletNode) {
        return;
      }
      const auto splitterOutlets = zoneSplitter->outletModelObjects();
      const auto splitterOutlet = std::ranges::find(splitterOutlets, *plenumInlet);
      if (splitterOutlet == splitterOutlets.end()) {
        return;
      }
      const auto splitterBranchIndex = static_cast<unsigned>(std::distance(splitterOutlets.begin(), splitterOutlet));

      boost::optional<openstudio::epmodel::AirLoopHVACSupplyPath> owningSupplyPath;
      for (const auto& supplyPath : model().getConcreteModelObjects<openstudio::epmodel::AirLoopHVACSupplyPath>()) {
        const auto components = supplyPath.components();
        if (std::ranges::find(components, supplyPlenum->cast<openstudio::epmodel::ModelObject>()) == components.end()) {
          continue;
        }
        const auto pathLoop = supplyPath.airLoopHVAC();
        if (!pathLoop || (*pathLoop != airLoop) || owningSupplyPath) {
          return;
        }
        owningSupplyPath = supplyPath;
      }
      if (!owningSupplyPath) {
        return;
      }

      if (!zoneSplitter->setOutletModelObject(splitterBranchIndex, branchStart)) {
        return;
      }

      if (!owningSupplyPath->removeComponent(*supplyPlenum)) {
        zoneSplitter->setOutletModelObject(splitterBranchIndex, *plenumInlet);
        return;
      }
      supplyPlenum->remove();
      if (model().getObject(inletNode->handle()) && inletNode->sources().empty()) {
        inletNode->remove();
      }
    }

    bool ThermalZone_Impl::setReturnPlenum(const openstudio::epmodel::ThermalZone& plenumZone) {
      auto loop = airLoopHVAC();
      if (!loop) {
        return false;
      }
      return setReturnPlenum(plenumZone, *loop);
    }

    bool ThermalZone_Impl::setReturnPlenum(const openstudio::epmodel::ThermalZone& plenumZone, openstudio::epmodel::AirLoopHVAC& airLoop) {
      auto zone = getObject<openstudio::epmodel::ThermalZone>();
      if ((plenumZone.model() != model()) || (airLoop.model() != model()) || (plenumZone == zone)) {
        return false;
      }

      const auto airLoopImpl = airLoop.getImpl<openstudio::epmodel::detail::AirLoopHVAC_Impl>();
      OS_ASSERT(airLoopImpl);
      auto returnNode = airLoopImpl->effectiveDemandReturnNodeForZone(zone);
      if (!returnNode) {
        return false;
      }

      auto zoneMixer = airLoop.zoneMixer();
      const auto returnNodeObject = returnNode->cast<openstudio::epmodel::ModelObject>();
      const auto mixerInlets = zoneMixer.inletModelObjects();
      const auto directReturnCount = static_cast<unsigned>(std::ranges::count(mixerInlets, returnNodeObject));

      // Resolve and validate the complete source and target graph before
      // writing any connector row. The return node identifies the zone branch;
      // raw splitter, mixer, and plenum ordinals are deliberately unrelated.
      const auto mixerMembershipCount = [&](const openstudio::epmodel::ModelObject& object) {
        unsigned count = 0u;
        for (const auto& candidateMixer : model().getConcreteModelObjects<openstudio::epmodel::AirLoopHVACZoneMixer>()) {
          count += static_cast<unsigned>(std::ranges::count(candidateMixer.inletModelObjects(), object));
        }
        return count;
      };
      const auto globalDirectReturnCount = mixerMembershipCount(returnNodeObject);

      boost::optional<openstudio::epmodel::AirLoopHVACReturnPlenum> currentPlenum;
      boost::optional<openstudio::epmodel::AirLoopHVACReturnPlenum> targetPlenum;
      unsigned currentReturnCount = 0u;
      for (const auto& candidate : model().getConcreteModelObjects<openstudio::epmodel::AirLoopHVACReturnPlenum>()) {
        const auto candidateZone = candidate.thermalZone();
        if (candidateZone && (*candidateZone == plenumZone)) {
          if (targetPlenum) {
            return false;
          }
          targetPlenum = candidate;
        }

        const auto candidateInlets = candidate.inletModelObjects();
        const auto candidateReturnCount = static_cast<unsigned>(std::ranges::count(candidateInlets, returnNodeObject));
        if (candidateReturnCount > 0u) {
          currentReturnCount += candidateReturnCount;
          if (currentPlenum && (*currentPlenum != candidate)) {
            return false;
          }
          currentPlenum = candidate;
        }
      }

      if (currentPlenum) {
        if ((currentReturnCount != 1u) || (globalDirectReturnCount != 0u)) {
          return false;
        }
      } else if ((directReturnCount != 1u) || (globalDirectReturnCount != 1u)) {
        return false;
      }

      boost::optional<openstudio::epmodel::AirLoopHVACReturnPath> returnPath;
      for (const auto& candidate : model().getConcreteModelObjects<openstudio::epmodel::AirLoopHVACReturnPath>()) {
        const auto candidateLoop = candidate.airLoopHVAC();
        if (candidateLoop && (*candidateLoop == airLoop)) {
          if (returnPath) {
            return false;
          }
          returnPath = candidate;
        }
      }
      if (!returnPath) {
        return false;
      }
      const auto returnPathComponents = returnPath->components();

      std::set<openstudio::Handle> servedZoneHandles;
      std::vector<openstudio::epmodel::Node> currentBypassNodes;
      if (currentPlenum) {
        const auto currentOutlet = currentPlenum->outletModelObject();
        if (!currentOutlet || (std::ranges::count(mixerInlets, *currentOutlet) != 1) || (mixerMembershipCount(*currentOutlet) != 1u)
            || (std::ranges::count(returnPathComponents, currentPlenum->cast<openstudio::epmodel::ModelObject>()) != 1)) {
          return false;
        }

        std::set<openstudio::Handle> currentInletHandles;
        for (const auto& inlet : currentPlenum->inletModelObjects()) {
          const auto inletNode = inlet.optionalCast<openstudio::epmodel::Node>();
          if (!inletNode || !currentInletHandles.insert(inlet.handle()).second) {
            return false;
          }
          for (const auto& candidateMixer : model().getConcreteModelObjects<openstudio::epmodel::AirLoopHVACZoneMixer>()) {
            const auto candidateInlets = candidateMixer.inletModelObjects();
            if (std::ranges::find(candidateInlets, inlet) != candidateInlets.end()) {
              return false;
            }
          }

          unsigned zoneReturnMatches = 0u;
          boost::optional<openstudio::Handle> servedZoneHandle;
          for (const auto& connections : model().getConcreteModelObjects<openstudio::epmodel::ZoneHVACEquipmentConnections>()) {
            const auto connectionReturns = connections.zoneReturnAirNodes();
            const auto matchCount = static_cast<unsigned>(std::ranges::count(connectionReturns, *inletNode));
            if (matchCount > 0u) {
              zoneReturnMatches += matchCount;
              servedZoneHandle = connections.thermalZone().handle();
            }
          }

          unsigned bypassMatches = 0u;
          for (const auto& unitary : model().getConcreteModelObjects<openstudio::epmodel::AirLoopHVACUnitaryHeatCoolVAVChangeoverBypass>()) {
            const auto unitaryLoop = unitary.airLoopHVAC();
            const auto unitaryMixer = unitary.plenumorMixer();
            if ((unitary.plenumorMixerNode() == *inletNode) && unitaryLoop && (*unitaryLoop == airLoop) && unitaryMixer
                && (unitaryMixer->handle() == currentPlenum->handle())) {
              ++bypassMatches;
            }
          }

          if ((zoneReturnMatches == 1u) && (bypassMatches == 0u) && servedZoneHandle) {
            servedZoneHandles.insert(*servedZoneHandle);
          } else if ((zoneReturnMatches == 0u) && (bypassMatches == 1u)) {
            currentBypassNodes.push_back(*inletNode);
          } else {
            // Reassignment only owns zone-return and changeover-bypass leaves.
            // Unknown or multiply classified rows must remain untouched.
            return false;
          }
        }

        if (servedZoneHandles.empty()) {
          return false;
        }
      }

      const auto componentMembershipCount = [&](const openstudio::epmodel::ModelObject& object) {
        unsigned count = 0u;
        for (const auto& candidatePath : model().getConcreteModelObjects<openstudio::epmodel::AirLoopHVACReturnPath>()) {
          count += static_cast<unsigned>(std::ranges::count(candidatePath.components(), object));
        }
        return count;
      };

      if (targetPlenum) {
        const auto targetInlets = targetPlenum->inletModelObjects();
        const auto targetOutlet = targetPlenum->outletModelObject();
        const auto targetObject = targetPlenum->cast<openstudio::epmodel::ModelObject>();
        if (targetOutlet) {
          const auto targetLoop = targetPlenum->airLoopHVAC();
          if (targetInlets.empty() || !targetLoop || (*targetLoop != airLoop) || (std::ranges::count(mixerInlets, *targetOutlet) != 1)
              || (mixerMembershipCount(*targetOutlet) != 1u) || (componentMembershipCount(targetObject) != 1u)) {
            return false;
          }
        } else if (!targetInlets.empty() || (componentMembershipCount(targetObject) != 0u)) {
          return false;
        }

        if (currentPlenum && (*currentPlenum == *targetPlenum)) {
          return true;
        }
      } else {
        auto plenumZoneImpl = plenumZone.getImpl<openstudio::epmodel::detail::ThermalZone_Impl>();
        OS_ASSERT(plenumZoneImpl);
        const auto connections = plenumZoneImpl->zoneHVACEquipmentConnections();
        if (!plenumZone.equipment().empty() || plenumZone.airLoopHVAC()
            || (connections
                && (!connections->zoneAirInletNodes().empty() || !connections->zoneAirExhaustNodes().empty()
                    || !connections->zoneReturnAirNodes().empty() || !connections->zoneHVACEquipmentList().equipment().empty()))) {
          return false;
        }
        for (const auto& supplyPlenum : model().getConcreteModelObjects<openstudio::epmodel::AirLoopHVACSupplyPlenum>()) {
          const auto candidateZone = supplyPlenum.thermalZone();
          if (candidateZone && (*candidateZone == plenumZone)) {
            return false;
          }
        }
      }

      bool createdPlenum = false;
      bool targetZoneNodeExisted = false;
      boost::optional<openstudio::epmodel::Node> targetZoneNode;
      if (!targetPlenum) {
        const auto plenumZoneImpl = plenumZone.getImpl<openstudio::epmodel::detail::ThermalZone_Impl>();
        OS_ASSERT(plenumZoneImpl);
        targetZoneNodeExisted =
          static_cast<bool>(plenumZoneImpl->zoneHVACEquipmentConnections())
          || static_cast<bool>(model().getConcreteModelObjectByName<openstudio::epmodel::Node>(plenumZone.nameString() + " Air Node"));

        targetPlenum = openstudio::epmodel::AirLoopHVACReturnPlenum(model());
        createdPlenum = true;
        const auto targetImpl = targetPlenum->getImpl<openstudio::epmodel::detail::AirLoopHVACReturnPlenum_Impl>();
        OS_ASSERT(targetImpl);
        // Bind the target zone provisionally. Conditioning objects are only
        // cleared after the topology transaction commits.
        if (!targetImpl->bindThermalZone(plenumZone)) {
          targetPlenum->remove();
          if (!targetZoneNodeExisted) {
            if (auto node = model().getConcreteModelObjectByName<openstudio::epmodel::Node>(plenumZone.nameString() + " Air Node")) {
              if (node->sources().empty()) {
                node->remove();
              }
            }
          }
          return false;
        }
        targetZoneNode = targetPlenum->getModelObjectTarget<openstudio::epmodel::Node>(openstudio::AirLoopHVAC_ReturnPlenumFields::ZoneNodeName);
        OS_ASSERT(targetZoneNode);
      }

      const auto discardCreatedPlenum = [&]() {
        if (!createdPlenum) {
          return;
        }
        targetPlenum->resetThermalZone();
        targetPlenum->remove();
        if (!targetZoneNodeExisted && targetZoneNode && model().getObject(targetZoneNode->handle()) && targetZoneNode->sources().empty()) {
          targetZoneNode->remove();
        }
      };

      std::vector<openstudio::epmodel::ModelObject> stagedMixerInlets;
      const auto removeStagedMixerInlets = [&]() {
        for (auto staged = stagedMixerInlets.rbegin(); staged != stagedMixerInlets.rend(); ++staged) {
          const auto currentMixerInlets = zoneMixer.inletModelObjects();
          const auto row = std::ranges::find(currentMixerInlets, *staged);
          if (row != currentMixerInlets.end()) {
            zoneMixer.removePortForBranch(static_cast<unsigned>(std::distance(currentMixerInlets.begin(), row)));
          }
        }
      };

      if (currentPlenum) {
        // Leave the old plenum intact as the rollback point. The target's
        // normal addToNode path consumes the staged direct return row. Bypass
        // rows are staged only when the old plenum will disappear.
        std::vector<openstudio::epmodel::ModelObject> mixerInletsToStage{returnNodeObject};
        if (servedZoneHandles.size() == 1u) {
          for (const auto& bypassNode : currentBypassNodes) {
            mixerInletsToStage.push_back(bypassNode.cast<openstudio::epmodel::ModelObject>());
          }
        }
        for (const auto& stagedInlet : mixerInletsToStage) {
          if (!zoneMixer.setInletModelObject(zoneMixer.nextBranchIndex(), stagedInlet)) {
            removeStagedMixerInlets();
            discardCreatedPlenum();
            return false;
          }
          stagedMixerInlets.push_back(stagedInlet);
        }
      }

      OS_ASSERT(targetPlenum);
      if (!targetPlenum->addToNode(*returnNode)) {
        removeStagedMixerInlets();
        discardCreatedPlenum();
        return false;
      }

      if (currentPlenum) {
        // The target now owns the return node, so committing the source side
        // cannot strand the zone. Resolve every row again by object identity.
        if (servedZoneHandles.size() > 1u) {
          const auto currentInlets = currentPlenum->inletModelObjects();
          const auto currentRow = std::ranges::find(currentInlets, returnNodeObject);
          OS_ASSERT(currentRow != currentInlets.end());
          currentPlenum->removePortForBranch(static_cast<unsigned>(std::distance(currentInlets.begin(), currentRow)));
        } else {
          const auto currentOutlet = currentPlenum->outletModelObject();
          OS_ASSERT(currentOutlet);
          const auto currentMixerInlets = zoneMixer.inletModelObjects();
          const auto currentRow = std::ranges::find(currentMixerInlets, *currentOutlet);
          OS_ASSERT(currentRow != currentMixerInlets.end());
          zoneMixer.removePortForBranch(static_cast<unsigned>(std::distance(currentMixerInlets.begin(), currentRow)));
          OS_ASSERT(returnPath->removeComponent(*currentPlenum));

          auto outletNode = currentOutlet->optionalCast<openstudio::epmodel::Node>();
          currentPlenum->remove();
          if (outletNode && model().getObject(outletNode->handle()) && outletNode->sources().empty()) {
            outletNode->remove();
          }
        }
      }

      if (createdPlenum) {
        const auto targetImpl = targetPlenum->getImpl<openstudio::epmodel::detail::AirLoopHVACReturnPlenum_Impl>();
        OS_ASSERT(targetImpl);
        targetImpl->clearThermalZoneConditioning();
      }
      return true;
    }

    void ThermalZone_Impl::removeReturnPlenum() {
      auto loop = airLoopHVAC();
      if (loop) {
        removeReturnPlenum(*loop);
      }
    }

    void ThermalZone_Impl::removeReturnPlenum(openstudio::epmodel::AirLoopHVAC& airLoop) {
      if (airLoop.model() != model()) {
        return;
      }

      const auto airLoopImpl = airLoop.getImpl<openstudio::epmodel::detail::AirLoopHVAC_Impl>();
      OS_ASSERT(airLoopImpl);
      const auto returnNode = airLoopImpl->effectiveDemandReturnNodeForZone(getObject<openstudio::epmodel::ThermalZone>());
      if (!returnNode) {
        return;
      }

      auto zoneMixer = airLoop.zoneMixer();
      boost::optional<openstudio::epmodel::AirLoopHVACReturnPlenum> returnPlenum;
      unsigned zoneBranchIndex = 0u;
      for (const auto& candidate : model().getConcreteModelObjects<openstudio::epmodel::AirLoopHVACReturnPlenum>()) {
        const auto candidateLoop = candidate.airLoopHVAC();
        if (!candidateLoop || (*candidateLoop != airLoop)) {
          continue;
        }
        const auto inlets = candidate.inletModelObjects();
        const auto inlet = std::ranges::find(inlets, returnNode->cast<openstudio::epmodel::ModelObject>());
        if (inlet != inlets.end()) {
          returnPlenum = candidate;
          zoneBranchIndex = static_cast<unsigned>(std::distance(inlets.begin(), inlet));
          break;
        }
      }
      if (!returnPlenum) {
        return;
      }

      const auto isZoneReturnNode = [&](const openstudio::epmodel::ModelObject& inlet) {
        const auto node = inlet.optionalCast<openstudio::epmodel::Node>();
        if (!node) {
          return false;
        }
        for (const auto& connections : model().getConcreteModelObjects<openstudio::epmodel::ZoneHVACEquipmentConnections>()) {
          const auto zoneReturns = connections.zoneReturnAirNodes();
          if (std::ranges::find(zoneReturns, *node) != zoneReturns.end()) {
            return true;
          }
        }
        return false;
      };

      const auto plenumInlets = returnPlenum->inletModelObjects();
      const auto servedZoneCount = static_cast<unsigned>(std::ranges::count_if(plenumInlets, isZoneReturnNode));
      if (servedZoneCount > 1u) {
        const auto directBranchIndex = zoneMixer.nextBranchIndex();
        if (zoneMixer.setInletModelObject(directBranchIndex, *returnNode)) {
          returnPlenum->removePortForBranch(zoneBranchIndex);
        }
        return;
      }

      const auto plenumOutlet = returnPlenum->outletModelObject();
      if (!plenumOutlet) {
        return;
      }
      auto mixerInlets = zoneMixer.inletModelObjects();
      auto plenumOutletIt = std::ranges::find(mixerInlets, *plenumOutlet);
      if (plenumOutletIt == mixerInlets.end()) {
        return;
      }

      std::vector<openstudio::epmodel::AirLoopHVACUnitaryHeatCoolVAVChangeoverBypass> bypassUnitaries;
      for (const auto& unitary : model().getConcreteModelObjects<openstudio::epmodel::AirLoopHVACUnitaryHeatCoolVAVChangeoverBypass>()) {
        const auto bypassReturn = unitary.plenumorMixer();
        if (bypassReturn && (bypassReturn->handle() == returnPlenum->handle())) {
          bypassUnitaries.push_back(unitary);
        }
      }
      for (auto& unitary : bypassUnitaries) {
        if (!unitary.setPlenumorMixer(zoneMixer)) {
          return;
        }
      }

      mixerInlets = zoneMixer.inletModelObjects();
      plenumOutletIt = std::ranges::find(mixerInlets, *plenumOutlet);
      if (plenumOutletIt == mixerInlets.end()) {
        return;
      }
      const auto plenumOutletBranchIndex = static_cast<unsigned>(std::distance(mixerInlets.begin(), plenumOutletIt));
      if (!zoneMixer.setInletModelObject(plenumOutletBranchIndex, *returnNode)) {
        return;
      }

      for (auto& returnPath : model().getConcreteModelObjects<openstudio::epmodel::AirLoopHVACReturnPath>()) {
        const auto pathLoop = returnPath.airLoopHVAC();
        if (pathLoop && (*pathLoop == airLoop)) {
          returnPath.removeComponent(*returnPlenum);
          break;
        }
      }

      auto outletNode = plenumOutlet->optionalCast<openstudio::epmodel::Node>();
      returnPlenum->remove();
      if (outletNode && model().getObject(outletNode->handle()) && outletNode->sources().empty()) {
        outletNode->remove();
      }
    }

    // Canonical model::ThermalZone::addEquipment is list-only: air-terminal and zone-branch node wiring is done by
    // addToNode-style paths before they register equipment with the zone list. In epmodel, ordinary ZoneHVACComponent
    // equipment uses addToThermalZone so the equipment list and ZoneHVAC:EquipmentConnections stay aligned. Air terminals
    // and other node-participating equipment should still be attached through addToNode, not this list-style entry point.
    bool ThermalZone_Impl::addEquipment(const openstudio::epmodel::ModelObject& equipment) {
      if (equipment.model() != model()) {
        return false;
      }

      auto thisZone = getObject<openstudio::epmodel::ThermalZone>();

      if (auto zoneHVAC = equipment.optionalCast<openstudio::epmodel::ZoneHVACComponent>()) {
        return zoneHVAC->addToThermalZone(thisZone);
      } else {
        LOG_FREE(Warn, "openstudio.epmodel.ThermalZone",
                 "ThermalZone::addEquipment only attaches ZoneHVACComponent objects directly. Refusing to add "
                   << equipment.briefDescription() << " of type '" << equipment.iddObject().type().valueName() << "' to "
                   << thisZone.briefDescription() << ". Air terminals and other node-participating equipment should be attached with addToNode.");
      }

      return false;
    }

    // Keep direct ZoneHVAC removal symmetric with addEquipment. For air terminals and other node-participating
    // equipment, match canonical ThermalZone::removeEquipment semantics by allowing the zone equipment list entry
    // to be cleared without forcing topology teardown here; the owning topology still performs the actual disconnect.
    bool ThermalZone_Impl::removeEquipment(const openstudio::epmodel::ModelObject& equipment) {
      if (equipment.model() != model()) {
        return false;
      }

      if (auto zoneHVAC = equipment.optionalCast<openstudio::epmodel::ZoneHVACComponent>()) {
        auto thisZone = getObject<openstudio::epmodel::ThermalZone>();
        auto equipmentZone = zoneHVAC->thermalZone();
        if (!equipmentZone || (*equipmentZone != thisZone)) {
          return false;
        }
        zoneHVAC->removeFromThermalZone();
        return !zoneHVAC->thermalZone();
      }

      if (auto equipmentList = zoneHVACEquipmentList()) {
        return equipmentList->removeEquipment(equipment);
      }
      return false;
    }

    std::vector<openstudio::epmodel::ModelObject> ThermalZone_Impl::equipment() const {
      if (auto equipmentList = zoneHVACEquipmentList()) {
        return equipmentList->equipment();
      }
      return {};
    }

    boost::optional<openstudio::epmodel::AirLoopHVAC> ThermalZone_Impl::airLoopHVAC() const {
      const auto zone = getObject<openstudio::epmodel::ThermalZone>();
      for (const auto& airLoop : model().getConcreteModelObjects<openstudio::epmodel::AirLoopHVAC>()) {
        const auto zones = airLoop.thermalZones();
        if (std::ranges::find(zones, zone) != zones.end()) {
          return airLoop;
        }
      }

      return boost::none;
    }

    boost::optional<openstudio::epmodel::HVACComponent> ThermalZone_Impl::airLoopHVACTerminal() const {
      auto terminals = airLoopHVACTerminals();
      if (!terminals.empty()) {
        return terminals.front();
      }
      return boost::none;
    }

    std::vector<openstudio::epmodel::HVACComponent> ThermalZone_Impl::airLoopHVACTerminals() const {
      std::vector<openstudio::epmodel::HVACComponent> result;
      if (auto connections = zoneHVACEquipmentConnections()) {
        for (const auto& node : connections->zoneAirInletNodes()) {
          auto inletObject = node.inletModelObject();
          if (!inletObject || (inletObject->iddObject().type() == openstudio::IddObjectType::AirLoopHVAC_ZoneSplitter)) {
            continue;
          }

          if (auto terminal = inletObject->optionalCast<openstudio::epmodel::HVACComponent>()) {
            result.push_back(*terminal);
          }
        }
      }
      return result;
    }

    std::vector<openstudio::epmodel::Space> ThermalZone_Impl::spaces() const {
      std::vector<openstudio::epmodel::Space> result;
      const auto zone = getObject<openstudio::epmodel::ThermalZone>();
      for (const auto& space : model().getConcreteModelObjects<openstudio::epmodel::Space>()) {
        if (auto zoneForSpace = space.thermalZone()) {
          if (*zoneForSpace == zone) {
            result.emplace_back(space);
          }
        }
      }
      return result;
    }

    boost::optional<openstudio::epmodel::DesignSpecificationOutdoorAir> ThermalZone_Impl::zoneSharedDesignSpecificationOutdoorAir() const {
      boost::optional<openstudio::epmodel::DesignSpecificationOutdoorAir> result;
      bool foundAnyZoneSpace = false;
      for (const auto& space : spaces()) {
        foundAnyZoneSpace = true;
        auto dsoa = space.designSpecificationOutdoorAir();
        if (!dsoa) {
          return boost::none;
        }
        if (!result) {
          result = dsoa;
          continue;
        }
        if (result->handle() != dsoa->handle()) {
          return boost::none;
        }
      }
      if (!foundAnyZoneSpace) {
        return boost::none;
      }
      return result;
    }

    boost::optional<openstudio::epmodel::DesignSpecificationOutdoorAir> ThermalZone_Impl::getOrCreateZoneSharedDesignSpecificationOutdoorAir() {
      auto zoneSpaces = spaces();
      if (zoneSpaces.empty()) {
        return boost::none;
      }

      auto shared = zoneSharedDesignSpecificationOutdoorAir();
      openstudio::epmodel::DesignSpecificationOutdoorAir target = shared ? *shared : openstudio::epmodel::DesignSpecificationOutdoorAir(model());
      if (!shared && !target.name()) {
        target.setName(getObject<openstudio::epmodel::ThermalZone>().nameString() + " DSOA");
      }

      for (auto& space : zoneSpaces) {
        if (!space.setDesignSpecificationOutdoorAir(target)) {
          return boost::none;
        }
      }

      return target;
    }

    std::vector<std::string> ThermalZone_Impl::control1ObjectTypeValues() {
      return zoneControlThermostatControlTypeKeys();
    }

    std::vector<std::string> ThermalZone_Impl::control2ObjectTypeValues() {
      return zoneControlThermostatControlTypeKeys();
    }

    std::vector<std::string> ThermalZone_Impl::control3ObjectTypeValues() {
      return zoneControlThermostatControlTypeKeys();
    }

    std::vector<std::string> ThermalZone_Impl::control4ObjectTypeValues() {
      return zoneControlThermostatControlTypeKeys();
    }

    std::string ThermalZone_Impl::control1ObjectType() const {
      if (auto object = zoneControlThermostatObject()) {
        if (auto value = object->getString(ZoneControl_ThermostatFields::Control1ObjectType, true)) {
          return *value;
        }
      }
      return std::string();
    }

    boost::optional<std::string> ThermalZone_Impl::control2ObjectType() const {
      if (auto object = zoneControlThermostatObject()) {
        if (auto value = object->getString(ZoneControl_ThermostatFields::Control2ObjectType, false, true)) {
          if (!value->empty()) {
            return value;
          }
        }
      }
      return boost::none;
    }

    boost::optional<std::string> ThermalZone_Impl::control3ObjectType() const {
      if (auto object = zoneControlThermostatObject()) {
        if (auto value = object->getString(ZoneControl_ThermostatFields::Control3ObjectType, false, true)) {
          if (!value->empty()) {
            return value;
          }
        }
      }
      return boost::none;
    }

    boost::optional<std::string> ThermalZone_Impl::control4ObjectType() const {
      if (auto object = zoneControlThermostatObject()) {
        if (auto value = object->getString(ZoneControl_ThermostatFields::Control4ObjectType, false, true)) {
          if (!value->empty()) {
            return value;
          }
        }
      }
      return boost::none;
    }

    bool ThermalZone_Impl::setControl1ObjectType(const std::string& control1ObjectType) {
      auto object = getOrCreateZoneControlThermostatObject();
      return object.setString(ZoneControl_ThermostatFields::Control1ObjectType, control1ObjectType);
    }

    bool ThermalZone_Impl::setControl2ObjectType(const std::string& control2ObjectType) {
      auto object = getOrCreateZoneControlThermostatObject();
      return object.setString(ZoneControl_ThermostatFields::Control2ObjectType, control2ObjectType);
    }

    bool ThermalZone_Impl::setControl3ObjectType(const std::string& control3ObjectType) {
      auto object = getOrCreateZoneControlThermostatObject();
      return object.setString(ZoneControl_ThermostatFields::Control3ObjectType, control3ObjectType);
    }

    bool ThermalZone_Impl::setControl4ObjectType(const std::string& control4ObjectType) {
      auto object = getOrCreateZoneControlThermostatObject();
      return object.setString(ZoneControl_ThermostatFields::Control4ObjectType, control4ObjectType);
    }

    void ThermalZone_Impl::resetControl2ObjectType() {
      if (auto object = zoneControlThermostatObject()) {
        const bool result = object->setString(ZoneControl_ThermostatFields::Control2ObjectType, "");
        OS_ASSERT(result);
      }
    }

    void ThermalZone_Impl::resetControl3ObjectType() {
      if (auto object = zoneControlThermostatObject()) {
        const bool result = object->setString(ZoneControl_ThermostatFields::Control3ObjectType, "");
        OS_ASSERT(result);
      }
    }

    void ThermalZone_Impl::resetControl4ObjectType() {
      if (auto object = zoneControlThermostatObject()) {
        const bool result = object->setString(ZoneControl_ThermostatFields::Control4ObjectType, "");
        OS_ASSERT(result);
      }
    }

    double ThermalZone_Impl::temperatureDifferenceBetweenCutoutAndSetpoint() const {
      if (auto object = zoneControlThermostatObject()) {
        if (auto raw = object->getString(ZoneControl_ThermostatFields::TemperatureDifferenceBetweenCutoutAndSetpoint, false, true)) {
          if (!raw->empty()) {
            if (auto value = object->getDouble(ZoneControl_ThermostatFields::TemperatureDifferenceBetweenCutoutAndSetpoint, true)) {
              return *value;
            }
          }
        }
      }
      return 0.0;
    }

    bool ThermalZone_Impl::isTemperatureDifferenceBetweenCutoutAndSetpointDefaulted() const {
      if (auto object = zoneControlThermostatObject()) {
        if (auto raw = object->getString(ZoneControl_ThermostatFields::TemperatureDifferenceBetweenCutoutAndSetpoint, false, true)) {
          return raw->empty();
        }
        return true;
      }
      return true;
    }

    bool ThermalZone_Impl::setTemperatureDifferenceBetweenCutoutAndSetpoint(double temperatureDifferenceBetweenCutoutAndSetpoint) {
      auto object = getOrCreateZoneControlThermostatObject();
      return object.setDouble(ZoneControl_ThermostatFields::TemperatureDifferenceBetweenCutoutAndSetpoint,
                              temperatureDifferenceBetweenCutoutAndSetpoint);
    }

    void ThermalZone_Impl::resetTemperatureDifferenceBetweenCutoutAndSetpoint() {
      if (auto object = zoneControlThermostatObject()) {
        const bool result = object->setString(ZoneControl_ThermostatFields::TemperatureDifferenceBetweenCutoutAndSetpoint, "");
        OS_ASSERT(result);
      }
    }

    boost::optional<openstudio::WorkspaceObject> ThermalZone_Impl::zoneControlThermostatObject() const {
      openstudio::epmodel::ThermalZone zone = getObject<openstudio::epmodel::ThermalZone>();
      const auto zoneObjects = model().getObjectsByType(openstudio::IddObjectType::ZoneControl_Thermostat);
      for (const auto& object : zoneObjects) {
        if (zoneControlThermostatTargetsZone(zone, object)) {
          return object;
        }
      }
      return boost::none;
    }

    openstudio::WorkspaceObject ThermalZone_Impl::getOrCreateZoneControlThermostatObject() {
      if (auto existing = zoneControlThermostatObject()) {
        return *existing;
      }

      const auto zone = getObject<openstudio::epmodel::ThermalZone>();
      openstudio::IdfObject object(openstudio::IddObjectType::ZoneControl_Thermostat);
      object.setString(ZoneControl_ThermostatFields::Name, zone.nameString() + " Thermostat");
      auto added = model().addObject(object);
      OS_ASSERT(added);
      OS_ASSERT(added->setPointer(ZoneControl_ThermostatFields::ZoneorZoneListName, zone.handle()));
      return *added;
    }

    boost::optional<openstudio::WorkspaceObject> ThermalZone_Impl::zoneVentilationObject() const {
      const auto zone = getObject<openstudio::epmodel::ThermalZone>();
      const auto objects = model().getObjectsByType(openstudio::IddObjectType::ZoneVentilation_DesignFlowRate);
      for (const auto& object : objects) {
        if (zoneVentilationTargetsZone(zone, object)) {
          return object;
        }
      }
      return boost::none;
    }

    openstudio::WorkspaceObject ThermalZone_Impl::getOrCreateZoneVentilationObject() {
      if (auto existing = zoneVentilationObject()) {
        return *existing;
      }

      const auto zone = getObject<openstudio::epmodel::ThermalZone>();
      openstudio::IdfObject object(openstudio::IddObjectType::ZoneVentilation_DesignFlowRate);
      object.setString(ZoneVentilation_DesignFlowRateFields::Name, zone.nameString() + " Ventilation");
      auto added = model().addObject(object);
      OS_ASSERT(added);
      auto workspaceObject = *added;
      OS_ASSERT(workspaceObject.setPointer(ZoneVentilation_DesignFlowRateFields::ZoneorZoneListorSpaceorSpaceListName, zone.handle()));
      applyZoneVentilationDefaults(workspaceObject);
      return workspaceObject;
    }

    void ThermalZone_Impl::applyZoneVentilationDefaults(openstudio::WorkspaceObject& zoneVentilation) {
      bool result = zoneVentilation.setString(ZoneVentilation_DesignFlowRateFields::DesignFlowRateCalculationMethod, "AirChanges/Hour");
      OS_ASSERT(result);
      result = zoneVentilation.setDouble(ZoneVentilation_DesignFlowRateFields::AirChangesperHour, 5.0);
      OS_ASSERT(result);
      result = zoneVentilation.setString(ZoneVentilation_DesignFlowRateFields::VentilationType, "Natural");
      OS_ASSERT(result);
      result = zoneVentilation.setDouble(ZoneVentilation_DesignFlowRateFields::FanPressureRise, 0.0);
      OS_ASSERT(result);
      result = zoneVentilation.setDouble(ZoneVentilation_DesignFlowRateFields::FanTotalEfficiency, 1.0);
      OS_ASSERT(result);
      result = zoneVentilation.setDouble(ZoneVentilation_DesignFlowRateFields::ConstantTermCoefficient, 0.606);
      OS_ASSERT(result);
      result = zoneVentilation.setDouble(ZoneVentilation_DesignFlowRateFields::TemperatureTermCoefficient, 0.03636);
      OS_ASSERT(result);
      result = zoneVentilation.setDouble(ZoneVentilation_DesignFlowRateFields::VelocityTermCoefficient, 0.1177);
      OS_ASSERT(result);
      result = zoneVentilation.setDouble(ZoneVentilation_DesignFlowRateFields::VelocitySquaredTermCoefficient, 0.0);
      OS_ASSERT(result);
      result = zoneVentilation.setDouble(ZoneVentilation_DesignFlowRateFields::MinimumIndoorTemperature, 18.0);
      OS_ASSERT(result);
      result = zoneVentilation.setDouble(ZoneVentilation_DesignFlowRateFields::MaximumIndoorTemperature, 100.0);
      OS_ASSERT(result);
      result = zoneVentilation.setDouble(ZoneVentilation_DesignFlowRateFields::DeltaTemperature, 1.0);
      OS_ASSERT(result);
      result = zoneVentilation.setDouble(ZoneVentilation_DesignFlowRateFields::MinimumOutdoorTemperature, -100.0);
      OS_ASSERT(result);
      result = zoneVentilation.setDouble(ZoneVentilation_DesignFlowRateFields::MaximumOutdoorTemperature, 100.0);
      OS_ASSERT(result);
      result = zoneVentilation.setDouble(ZoneVentilation_DesignFlowRateFields::MaximumWindSpeed, 40.0);
      OS_ASSERT(result);
      result = zoneVentilation.setString(ZoneVentilation_DesignFlowRateFields::DensityBasis, "Outdoor");
      OS_ASSERT(result);
    }

    std::string ThermalZone_Impl::outdoorAirMethod() const {
      if (auto dsoa = zoneSharedDesignSpecificationOutdoorAir()) {
        return dsoa->outdoorAirMethod();
      }
      return "Sum";
    }

    bool ThermalZone_Impl::setOutdoorAirMethod(const std::string& outdoorAirMethod) {
      if (auto dsoa = getOrCreateZoneSharedDesignSpecificationOutdoorAir()) {
        return dsoa->setOutdoorAirMethod(outdoorAirMethod);
      }
      return false;
    }

    double ThermalZone_Impl::outdoorAirFlowperPerson() const {
      if (auto dsoa = zoneSharedDesignSpecificationOutdoorAir()) {
        return dsoa->outdoorAirFlowperPerson();
      }
      return 0.0;
    }

    bool ThermalZone_Impl::setOutdoorAirFlowperPerson(double outdoorAirFlowperPerson) {
      if (auto dsoa = getOrCreateZoneSharedDesignSpecificationOutdoorAir()) {
        return dsoa->setOutdoorAirFlowperPerson(outdoorAirFlowperPerson);
      }
      return false;
    }

    double ThermalZone_Impl::outdoorAirFlowperFloorArea() const {
      if (auto dsoa = zoneSharedDesignSpecificationOutdoorAir()) {
        return dsoa->outdoorAirFlowperFloorArea();
      }
      return 0.0;
    }

    bool ThermalZone_Impl::setOutdoorAirFlowperFloorArea(double outdoorAirFlowperFloorArea) {
      if (auto dsoa = getOrCreateZoneSharedDesignSpecificationOutdoorAir()) {
        return dsoa->setOutdoorAirFlowperFloorArea(outdoorAirFlowperFloorArea);
      }
      return false;
    }

    double ThermalZone_Impl::outdoorAirFlowRate() const {
      if (auto dsoa = zoneSharedDesignSpecificationOutdoorAir()) {
        return dsoa->outdoorAirFlowRate();
      }
      return 0.0;
    }

    bool ThermalZone_Impl::setOutdoorAirFlowRate(double outdoorAirFlowRate) {
      if (auto dsoa = getOrCreateZoneSharedDesignSpecificationOutdoorAir()) {
        return dsoa->setOutdoorAirFlowRate(outdoorAirFlowRate);
      }
      return false;
    }

    double ThermalZone_Impl::outdoorAirFlowAirChangesperHour() const {
      if (auto dsoa = zoneSharedDesignSpecificationOutdoorAir()) {
        return dsoa->outdoorAirFlowAirChangesperHour();
      }
      return 0.0;
    }

    bool ThermalZone_Impl::setOutdoorAirFlowAirChangesperHour(double outdoorAirFlowAirChangesperHour) {
      if (auto dsoa = getOrCreateZoneSharedDesignSpecificationOutdoorAir()) {
        return dsoa->setOutdoorAirFlowAirChangesperHour(outdoorAirFlowAirChangesperHour);
      }
      return false;
    }

    double ThermalZone_Impl::designFlowRate() const {
      if (auto object = zoneVentilationObject()) {
        if (auto value = object->getDouble(OS_ZoneVentilation_DesignFlowRateFields::DesignFlowRate, true)) {
          return *value;
        }
      }
      return 0.0;
    }

    bool ThermalZone_Impl::setDesignFlowRate(double designFlowRate) {
      if (designFlowRate < 0.0) {
        return false;
      }
      auto object = getOrCreateZoneVentilationObject();
      bool result = object.setDouble(OS_ZoneVentilation_DesignFlowRateFields::DesignFlowRate, designFlowRate);
      if (result) {
        result = object.setString(OS_ZoneVentilation_DesignFlowRateFields::DesignFlowRateCalculationMethod, "Flow/Zone");
        OS_ASSERT(result);
        result = object.setDouble(OS_ZoneVentilation_DesignFlowRateFields::FlowRateperZoneFloorArea, 0.0);
        OS_ASSERT(result);
        result = object.setDouble(OS_ZoneVentilation_DesignFlowRateFields::FlowRateperPerson, 0.0);
        OS_ASSERT(result);
        result = object.setDouble(OS_ZoneVentilation_DesignFlowRateFields::AirChangesperHour, 0.0);
        OS_ASSERT(result);
      }
      return result;
    }

    double ThermalZone_Impl::flowRateperZoneFloorArea() const {
      if (auto object = zoneVentilationObject()) {
        if (auto value = object->getDouble(OS_ZoneVentilation_DesignFlowRateFields::FlowRateperZoneFloorArea, true)) {
          return *value;
        }
      }
      return 0.0;
    }

    bool ThermalZone_Impl::setFlowRateperZoneFloorArea(double flowRateperZoneFloorArea) {
      if (flowRateperZoneFloorArea < 0.0) {
        return false;
      }
      auto object = getOrCreateZoneVentilationObject();
      bool result = object.setDouble(OS_ZoneVentilation_DesignFlowRateFields::FlowRateperZoneFloorArea, flowRateperZoneFloorArea);
      if (result) {
        result = object.setString(OS_ZoneVentilation_DesignFlowRateFields::DesignFlowRateCalculationMethod, "Flow/Area");
        OS_ASSERT(result);
        result = object.setDouble(OS_ZoneVentilation_DesignFlowRateFields::DesignFlowRate, 0.0);
        OS_ASSERT(result);
        result = object.setDouble(OS_ZoneVentilation_DesignFlowRateFields::FlowRateperPerson, 0.0);
        OS_ASSERT(result);
        result = object.setDouble(OS_ZoneVentilation_DesignFlowRateFields::AirChangesperHour, 0.0);
        OS_ASSERT(result);
      }
      return result;
    }

    double ThermalZone_Impl::flowRateperPerson() const {
      if (auto object = zoneVentilationObject()) {
        if (auto value = object->getDouble(OS_ZoneVentilation_DesignFlowRateFields::FlowRateperPerson, true)) {
          return *value;
        }
      }
      return 0.0;
    }

    bool ThermalZone_Impl::setFlowRateperPerson(double flowRateperPerson) {
      if (flowRateperPerson < 0.0) {
        return false;
      }
      auto object = getOrCreateZoneVentilationObject();
      bool result = object.setDouble(OS_ZoneVentilation_DesignFlowRateFields::FlowRateperPerson, flowRateperPerson);
      if (result) {
        result = object.setString(OS_ZoneVentilation_DesignFlowRateFields::DesignFlowRateCalculationMethod, "Flow/Person");
        OS_ASSERT(result);
        result = object.setDouble(OS_ZoneVentilation_DesignFlowRateFields::DesignFlowRate, 0.0);
        OS_ASSERT(result);
        result = object.setDouble(OS_ZoneVentilation_DesignFlowRateFields::FlowRateperZoneFloorArea, 0.0);
        OS_ASSERT(result);
        result = object.setDouble(OS_ZoneVentilation_DesignFlowRateFields::AirChangesperHour, 0.0);
        OS_ASSERT(result);
      }
      return result;
    }

    double ThermalZone_Impl::airChangesperHour() const {
      if (auto object = zoneVentilationObject()) {
        if (auto value = object->getDouble(OS_ZoneVentilation_DesignFlowRateFields::AirChangesperHour, true)) {
          return *value;
        }
      }
      return 0.0;
    }

    bool ThermalZone_Impl::setAirChangesperHour(double airChangesperHour) {
      if (airChangesperHour < 0.0) {
        return false;
      }
      auto object = getOrCreateZoneVentilationObject();
      bool result = object.setDouble(OS_ZoneVentilation_DesignFlowRateFields::AirChangesperHour, airChangesperHour);
      if (result) {
        result = object.setString(OS_ZoneVentilation_DesignFlowRateFields::DesignFlowRateCalculationMethod, "AirChanges/Hour");
        OS_ASSERT(result);
        result = object.setDouble(OS_ZoneVentilation_DesignFlowRateFields::DesignFlowRate, 0.0);
        OS_ASSERT(result);
        result = object.setDouble(OS_ZoneVentilation_DesignFlowRateFields::FlowRateperZoneFloorArea, 0.0);
        OS_ASSERT(result);
        result = object.setDouble(OS_ZoneVentilation_DesignFlowRateFields::FlowRateperPerson, 0.0);
        OS_ASSERT(result);
      }
      return result;
    }

    std::string ThermalZone_Impl::ventilationType() const {
      if (auto object = zoneVentilationObject()) {
        if (auto value = object->getString(OS_ZoneVentilation_DesignFlowRateFields::VentilationType, true)) {
          return *value;
        }
      }
      return std::string();
    }

    bool ThermalZone_Impl::setVentilationType(const std::string& ventilationType) {
      auto object = getOrCreateZoneVentilationObject();
      return object.setString(OS_ZoneVentilation_DesignFlowRateFields::VentilationType, ventilationType);
    }

    double ThermalZone_Impl::fanPressureRise() const {
      if (auto object = zoneVentilationObject()) {
        if (auto value = object->getDouble(OS_ZoneVentilation_DesignFlowRateFields::FanPressureRise, true)) {
          return *value;
        }
      }
      return 0.0;
    }

    bool ThermalZone_Impl::setFanPressureRise(double fanPressureRise) {
      auto object = getOrCreateZoneVentilationObject();
      return object.setDouble(OS_ZoneVentilation_DesignFlowRateFields::FanPressureRise, fanPressureRise);
    }

    double ThermalZone_Impl::fanTotalEfficiency() const {
      if (auto object = zoneVentilationObject()) {
        if (auto value = object->getDouble(OS_ZoneVentilation_DesignFlowRateFields::FanTotalEfficiency, true)) {
          return *value;
        }
      }
      return 0.0;
    }

    bool ThermalZone_Impl::setFanTotalEfficiency(double fanTotalEfficiency) {
      auto object = getOrCreateZoneVentilationObject();
      return object.setDouble(OS_ZoneVentilation_DesignFlowRateFields::FanTotalEfficiency, fanTotalEfficiency);
    }

    double ThermalZone_Impl::constantTermCoefficient() const {
      if (auto object = zoneVentilationObject()) {
        if (auto value = object->getDouble(OS_ZoneVentilation_DesignFlowRateFields::ConstantTermCoefficient, true)) {
          return *value;
        }
      }
      return 0.0;
    }

    bool ThermalZone_Impl::setConstantTermCoefficient(double constantTermCoefficient) {
      auto object = getOrCreateZoneVentilationObject();
      bool result = object.setDouble(OS_ZoneVentilation_DesignFlowRateFields::ConstantTermCoefficient, constantTermCoefficient);
      return result;
    }

    double ThermalZone_Impl::temperatureTermCoefficient() const {
      if (auto object = zoneVentilationObject()) {
        if (auto value = object->getDouble(OS_ZoneVentilation_DesignFlowRateFields::TemperatureTermCoefficient, true)) {
          return *value;
        }
      }
      return 0.0;
    }

    bool ThermalZone_Impl::setTemperatureTermCoefficient(double temperatureTermCoefficient) {
      auto object = getOrCreateZoneVentilationObject();
      return object.setDouble(OS_ZoneVentilation_DesignFlowRateFields::TemperatureTermCoefficient, temperatureTermCoefficient);
    }

    double ThermalZone_Impl::velocityTermCoefficient() const {
      if (auto object = zoneVentilationObject()) {
        if (auto value = object->getDouble(OS_ZoneVentilation_DesignFlowRateFields::VelocityTermCoefficient, true)) {
          return *value;
        }
      }
      return 0.0;
    }

    bool ThermalZone_Impl::setVelocityTermCoefficient(double velocityTermCoefficient) {
      auto object = getOrCreateZoneVentilationObject();
      return object.setDouble(OS_ZoneVentilation_DesignFlowRateFields::VelocityTermCoefficient, velocityTermCoefficient);
    }

    double ThermalZone_Impl::velocitySquaredTermCoefficient() const {
      if (auto object = zoneVentilationObject()) {
        if (auto value = object->getDouble(OS_ZoneVentilation_DesignFlowRateFields::VelocitySquaredTermCoefficient, true)) {
          return *value;
        }
      }
      return 0.0;
    }

    bool ThermalZone_Impl::setVelocitySquaredTermCoefficient(double velocitySquaredTermCoefficient) {
      auto object = getOrCreateZoneVentilationObject();
      return object.setDouble(OS_ZoneVentilation_DesignFlowRateFields::VelocitySquaredTermCoefficient, velocitySquaredTermCoefficient);
    }

    double ThermalZone_Impl::minimumIndoorTemperature() const {
      if (auto object = zoneVentilationObject()) {
        if (auto value = object->getDouble(OS_ZoneVentilation_DesignFlowRateFields::MinimumIndoorTemperature, true)) {
          return *value;
        }
      }
      return 0.0;
    }

    bool ThermalZone_Impl::setMinimumIndoorTemperature(double minimumIndoorTemperature) {
      auto object = getOrCreateZoneVentilationObject();
      return object.setDouble(OS_ZoneVentilation_DesignFlowRateFields::MinimumIndoorTemperature, minimumIndoorTemperature);
    }

    double ThermalZone_Impl::maximumIndoorTemperature() const {
      if (auto object = zoneVentilationObject()) {
        if (auto value = object->getDouble(OS_ZoneVentilation_DesignFlowRateFields::MaximumIndoorTemperature, true)) {
          return *value;
        }
      }
      return 0.0;
    }

    bool ThermalZone_Impl::setMaximumIndoorTemperature(double maximumIndoorTemperature) {
      auto object = getOrCreateZoneVentilationObject();
      return object.setDouble(OS_ZoneVentilation_DesignFlowRateFields::MaximumIndoorTemperature, maximumIndoorTemperature);
    }

    double ThermalZone_Impl::deltaTemperature() const {
      if (auto object = zoneVentilationObject()) {
        if (auto value = object->getDouble(OS_ZoneVentilation_DesignFlowRateFields::DeltaTemperature, true)) {
          return *value;
        }
      }
      return 0.0;
    }

    bool ThermalZone_Impl::setDeltaTemperature(double deltaTemperature) {
      auto object = getOrCreateZoneVentilationObject();
      return object.setDouble(OS_ZoneVentilation_DesignFlowRateFields::DeltaTemperature, deltaTemperature);
    }

    double ThermalZone_Impl::minimumOutdoorTemperature() const {
      if (auto object = zoneVentilationObject()) {
        if (auto value = object->getDouble(OS_ZoneVentilation_DesignFlowRateFields::MinimumOutdoorTemperature, true)) {
          return *value;
        }
      }
      return 0.0;
    }

    bool ThermalZone_Impl::setMinimumOutdoorTemperature(double minimumOutdoorTemperature) {
      auto object = getOrCreateZoneVentilationObject();
      return object.setDouble(OS_ZoneVentilation_DesignFlowRateFields::MinimumOutdoorTemperature, minimumOutdoorTemperature);
    }

    double ThermalZone_Impl::maximumOutdoorTemperature() const {
      if (auto object = zoneVentilationObject()) {
        if (auto value = object->getDouble(OS_ZoneVentilation_DesignFlowRateFields::MaximumOutdoorTemperature, true)) {
          return *value;
        }
      }
      return 0.0;
    }

    bool ThermalZone_Impl::setMaximumOutdoorTemperature(double maximumOutdoorTemperature) {
      auto object = getOrCreateZoneVentilationObject();
      return object.setDouble(OS_ZoneVentilation_DesignFlowRateFields::MaximumOutdoorTemperature, maximumOutdoorTemperature);
    }

    double ThermalZone_Impl::maximumWindSpeed() const {
      if (auto object = zoneVentilationObject()) {
        if (auto value = object->getDouble(OS_ZoneVentilation_DesignFlowRateFields::MaximumWindSpeed, true)) {
          return *value;
        }
      }
      return 0.0;
    }

    bool ThermalZone_Impl::setMaximumWindSpeed(double maximumWindSpeed) {
      auto object = getOrCreateZoneVentilationObject();
      return object.setDouble(OS_ZoneVentilation_DesignFlowRateFields::MaximumWindSpeed, maximumWindSpeed);
    }

    std::string ThermalZone_Impl::densityBasis() const {
      if (auto object = zoneVentilationObject()) {
        if (auto value = object->getString(OS_ZoneVentilation_DesignFlowRateFields::DensityBasis, true)) {
          return *value;
        }
      }
      return std::string();
    }

    bool ThermalZone_Impl::setDensityBasis(const std::string& densityBasis) {
      auto object = getOrCreateZoneVentilationObject();
      return object.setString(OS_ZoneVentilation_DesignFlowRateFields::DensityBasis, densityBasis);
    }

    boost::optional<double> ThermalZone_Impl::daylightingFraction(unsigned referencePointIndex) const {
      const auto zone = getObject<openstudio::epmodel::ThermalZone>();
      auto daylightingControls = daylightingControlsForZone(zone);
      if (!daylightingControls) {
        return boost::none;
      }

      const auto groups = daylightingControls->extensibleGroups();
      if (referencePointIndex >= groups.size()) {
        return boost::none;
      }

      auto group = groups[referencePointIndex].optionalCast<openstudio::WorkspaceExtensibleGroup>();
      if (!group) {
        return boost::none;
      }

      return group->getDouble(openstudio::Daylighting_ControlsExtensibleFields::FractionofLightsControlledbyReferencePoint, false);
    }

    double ThermalZone_Impl::fractionofZoneControlledbyPrimaryDaylightingControl() const {
      if (auto value = daylightingFraction(kPrimaryDaylightingReferencePointIndex)) {
        return *value;
      }
      return 1.0;
    }

    bool ThermalZone_Impl::isFractionofZoneControlledbyPrimaryDaylightingControlDefaulted() const {
      return !daylightingFraction(kPrimaryDaylightingReferencePointIndex);
    }

    bool ThermalZone_Impl::setFractionofZoneControlledbyPrimaryDaylightingControl(double fractionofZoneControlledbyPrimaryDaylightingControl) {
      if ((fractionofZoneControlledbyPrimaryDaylightingControl + fractionofZoneControlledbySecondaryDaylightingControl()) > 1.0) {
        return false;
      }
      return setDaylightingFraction(kPrimaryDaylightingReferencePointIndex, fractionofZoneControlledbyPrimaryDaylightingControl);
    }

    void ThermalZone_Impl::resetFractionofZoneControlledbyPrimaryDaylightingControl() {
      resetDaylightingFraction(kPrimaryDaylightingReferencePointIndex);
    }

    double ThermalZone_Impl::fractionofZoneControlledbySecondaryDaylightingControl() const {
      if (auto value = daylightingFraction(kSecondaryDaylightingReferencePointIndex)) {
        return *value;
      }
      return 0.0;
    }

    bool ThermalZone_Impl::isFractionofZoneControlledbySecondaryDaylightingControlDefaulted() const {
      return !daylightingFraction(kSecondaryDaylightingReferencePointIndex);
    }

    bool ThermalZone_Impl::setFractionofZoneControlledbySecondaryDaylightingControl(double fractionofZoneControlledbySecondaryDaylightingControl) {
      if ((fractionofZoneControlledbySecondaryDaylightingControl + fractionofZoneControlledbyPrimaryDaylightingControl()) > 1.0) {
        return false;
      }
      return setDaylightingFraction(kSecondaryDaylightingReferencePointIndex, fractionofZoneControlledbySecondaryDaylightingControl);
    }

    void ThermalZone_Impl::resetFractionofZoneControlledbySecondaryDaylightingControl() {
      resetDaylightingFraction(kSecondaryDaylightingReferencePointIndex);
    }

    bool ThermalZone_Impl::setDaylightingFraction(unsigned referencePointIndex, double value) {
      const auto zone = getObject<openstudio::epmodel::ThermalZone>();
      auto daylightingControls = daylightingControlsForZone(zone);
      if (!daylightingControls) {
        return false;
      }

      while (daylightingControls->numExtensibleGroups() <= referencePointIndex) {
        daylightingControls->pushExtensibleGroup();
      }

      auto groups = daylightingControls->extensibleGroups();
      if (referencePointIndex >= groups.size()) {
        return false;
      }

      auto group = groups[referencePointIndex].optionalCast<openstudio::WorkspaceExtensibleGroup>();
      if (!group) {
        return false;
      }

      return group->setDouble(openstudio::Daylighting_ControlsExtensibleFields::FractionofLightsControlledbyReferencePoint, value);
    }

    void ThermalZone_Impl::resetDaylightingFraction(unsigned referencePointIndex) {
      const auto zone = getObject<openstudio::epmodel::ThermalZone>();
      auto daylightingControls = daylightingControlsForZone(zone);
      if (!daylightingControls) {
        return;
      }

      const auto groups = daylightingControls->extensibleGroups();
      if (referencePointIndex >= groups.size()) {
        return;
      }

      auto group = groups[referencePointIndex].optionalCast<openstudio::WorkspaceExtensibleGroup>();
      if (!group) {
        return;
      }

      const bool result = group->setString(openstudio::Daylighting_ControlsExtensibleFields::FractionofLightsControlledbyReferencePoint, "");
      OS_ASSERT(result);
    }

    double ThermalZone_Impl::daylightingReferencePointCoordinate(unsigned referencePointIndex, unsigned fieldIndex) const {
      const auto zone = getObject<openstudio::epmodel::ThermalZone>();
      auto referencePoint = daylightingReferencePointForZone(zone, referencePointIndex);
      OS_ASSERT(referencePoint);
      auto value = referencePoint->getDouble(fieldIndex, true);
      OS_ASSERT(value);
      return *value;
    }

    bool ThermalZone_Impl::setDaylightingReferencePointCoordinate(unsigned referencePointIndex, unsigned fieldIndex, double value) {
      const auto zone = getObject<openstudio::epmodel::ThermalZone>();
      auto referencePoint = daylightingReferencePointForZone(zone, referencePointIndex);
      if (!referencePoint) {
        return false;
      }
      return referencePoint->setDouble(fieldIndex, value);
    }

    double ThermalZone_Impl::primaryDaylightingControlXCoordinate() const {
      return daylightingReferencePointCoordinate(kPrimaryDaylightingReferencePointIndex,
                                                 openstudio::Daylighting_ReferencePointFields::XCoordinateofReferencePoint);
    }

    double ThermalZone_Impl::primaryDaylightingControlYCoordinate() const {
      return daylightingReferencePointCoordinate(kPrimaryDaylightingReferencePointIndex,
                                                 openstudio::Daylighting_ReferencePointFields::YCoordinateofReferencePoint);
    }

    double ThermalZone_Impl::primaryDaylightingControlZCoordinate() const {
      return daylightingReferencePointCoordinate(kPrimaryDaylightingReferencePointIndex,
                                                 openstudio::Daylighting_ReferencePointFields::ZCoordinateofReferencePoint);
    }

    bool ThermalZone_Impl::setPrimaryDaylightingControlXCoordinate(double primaryDaylightingControlXCoordinate) {
      return setDaylightingReferencePointCoordinate(kPrimaryDaylightingReferencePointIndex,
                                                    openstudio::Daylighting_ReferencePointFields::XCoordinateofReferencePoint,
                                                    primaryDaylightingControlXCoordinate);
    }

    bool ThermalZone_Impl::setPrimaryDaylightingControlYCoordinate(double primaryDaylightingControlYCoordinate) {
      return setDaylightingReferencePointCoordinate(kPrimaryDaylightingReferencePointIndex,
                                                    openstudio::Daylighting_ReferencePointFields::YCoordinateofReferencePoint,
                                                    primaryDaylightingControlYCoordinate);
    }

    bool ThermalZone_Impl::setPrimaryDaylightingControlZCoordinate(double primaryDaylightingControlZCoordinate) {
      return setDaylightingReferencePointCoordinate(kPrimaryDaylightingReferencePointIndex,
                                                    openstudio::Daylighting_ReferencePointFields::ZCoordinateofReferencePoint,
                                                    primaryDaylightingControlZCoordinate);
    }

    double ThermalZone_Impl::secondaryDaylightingControlXCoordinate() const {
      return daylightingReferencePointCoordinate(kSecondaryDaylightingReferencePointIndex,
                                                 openstudio::Daylighting_ReferencePointFields::XCoordinateofReferencePoint);
    }

    double ThermalZone_Impl::secondaryDaylightingControlYCoordinate() const {
      return daylightingReferencePointCoordinate(kSecondaryDaylightingReferencePointIndex,
                                                 openstudio::Daylighting_ReferencePointFields::YCoordinateofReferencePoint);
    }

    double ThermalZone_Impl::secondaryDaylightingControlZCoordinate() const {
      return daylightingReferencePointCoordinate(kSecondaryDaylightingReferencePointIndex,
                                                 openstudio::Daylighting_ReferencePointFields::ZCoordinateofReferencePoint);
    }

    bool ThermalZone_Impl::setSecondaryDaylightingControlXCoordinate(double secondaryDaylightingControlXCoordinate) {
      return setDaylightingReferencePointCoordinate(kSecondaryDaylightingReferencePointIndex,
                                                    openstudio::Daylighting_ReferencePointFields::XCoordinateofReferencePoint,
                                                    secondaryDaylightingControlXCoordinate);
    }

    bool ThermalZone_Impl::setSecondaryDaylightingControlYCoordinate(double secondaryDaylightingControlYCoordinate) {
      return setDaylightingReferencePointCoordinate(kSecondaryDaylightingReferencePointIndex,
                                                    openstudio::Daylighting_ReferencePointFields::YCoordinateofReferencePoint,
                                                    secondaryDaylightingControlYCoordinate);
    }

    bool ThermalZone_Impl::setSecondaryDaylightingControlZCoordinate(double secondaryDaylightingControlZCoordinate) {
      return setDaylightingReferencePointCoordinate(kSecondaryDaylightingReferencePointIndex,
                                                    openstudio::Daylighting_ReferencePointFields::ZCoordinateofReferencePoint,
                                                    secondaryDaylightingControlZCoordinate);
    }

    double ThermalZone_Impl::illuminanceMapOriginXCoordinate() const {
      const auto zone = getObject<openstudio::epmodel::ThermalZone>();
      auto object = outputIlluminanceMapForZone(zone);
      OS_ASSERT(object);
      auto value = object->getDouble(openstudio::Output_IlluminanceMapFields::XMinimumCoordinate, true);
      OS_ASSERT(value);
      return *value;
    }

    bool ThermalZone_Impl::setIlluminanceMapOriginXCoordinate(double illuminanceMapOriginXCoordinate) {
      const auto zone = getObject<openstudio::epmodel::ThermalZone>();
      auto object = outputIlluminanceMapForZone(zone);
      if (!object) {
        return false;
      }

      auto xMin = object->getDouble(openstudio::Output_IlluminanceMapFields::XMinimumCoordinate, true);
      auto xMax = object->getDouble(openstudio::Output_IlluminanceMapFields::XMaximumCoordinate, true);
      if (!xMin || !xMax) {
        return false;
      }

      const double xLength = *xMax - *xMin;
      if (!object->setDouble(openstudio::Output_IlluminanceMapFields::XMinimumCoordinate, illuminanceMapOriginXCoordinate)) {
        return false;
      }
      return object->setDouble(openstudio::Output_IlluminanceMapFields::XMaximumCoordinate, illuminanceMapOriginXCoordinate + xLength);
    }

    double ThermalZone_Impl::illuminanceMapOriginYCoordinate() const {
      const auto zone = getObject<openstudio::epmodel::ThermalZone>();
      auto object = outputIlluminanceMapForZone(zone);
      OS_ASSERT(object);
      auto value = object->getDouble(openstudio::Output_IlluminanceMapFields::YMinimumCoordinate, true);
      OS_ASSERT(value);
      return *value;
    }

    bool ThermalZone_Impl::setIlluminanceMapOriginYCoordinate(double illuminanceMapOriginYCoordinate) {
      const auto zone = getObject<openstudio::epmodel::ThermalZone>();
      auto object = outputIlluminanceMapForZone(zone);
      if (!object) {
        return false;
      }

      auto yMin = object->getDouble(openstudio::Output_IlluminanceMapFields::YMinimumCoordinate, true);
      auto yMax = object->getDouble(openstudio::Output_IlluminanceMapFields::YMaximumCoordinate, true);
      if (!yMin || !yMax) {
        return false;
      }

      const double yLength = *yMax - *yMin;
      if (!object->setDouble(openstudio::Output_IlluminanceMapFields::YMinimumCoordinate, illuminanceMapOriginYCoordinate)) {
        return false;
      }
      return object->setDouble(openstudio::Output_IlluminanceMapFields::YMaximumCoordinate, illuminanceMapOriginYCoordinate + yLength);
    }

    double ThermalZone_Impl::illuminanceMapOriginZCoordinate() const {
      const auto zone = getObject<openstudio::epmodel::ThermalZone>();
      auto object = outputIlluminanceMapForZone(zone);
      OS_ASSERT(object);
      auto value = object->getDouble(openstudio::Output_IlluminanceMapFields::Zheight, true);
      OS_ASSERT(value);
      return *value;
    }

    bool ThermalZone_Impl::setIlluminanceMapOriginZCoordinate(double illuminanceMapOriginZCoordinate) {
      const auto zone = getObject<openstudio::epmodel::ThermalZone>();
      auto object = outputIlluminanceMapForZone(zone);
      if (!object) {
        return false;
      }
      return object->setDouble(openstudio::Output_IlluminanceMapFields::Zheight, illuminanceMapOriginZCoordinate);
    }

    double ThermalZone_Impl::illuminanceMapXLength() const {
      const auto zone = getObject<openstudio::epmodel::ThermalZone>();
      auto object = outputIlluminanceMapForZone(zone);
      OS_ASSERT(object);
      auto xMin = object->getDouble(openstudio::Output_IlluminanceMapFields::XMinimumCoordinate, true);
      auto xMax = object->getDouble(openstudio::Output_IlluminanceMapFields::XMaximumCoordinate, true);
      OS_ASSERT(xMin);
      OS_ASSERT(xMax);
      return *xMax - *xMin;
    }

    bool ThermalZone_Impl::setIlluminanceMapXLength(double illuminanceMapXLength) {
      const auto zone = getObject<openstudio::epmodel::ThermalZone>();
      auto object = outputIlluminanceMapForZone(zone);
      if (!object) {
        return false;
      }
      auto xMin = object->getDouble(openstudio::Output_IlluminanceMapFields::XMinimumCoordinate, true);
      if (!xMin) {
        return false;
      }
      return object->setDouble(openstudio::Output_IlluminanceMapFields::XMaximumCoordinate, *xMin + illuminanceMapXLength);
    }

    int ThermalZone_Impl::illuminanceMapNumberofXGridPoints() const {
      const auto zone = getObject<openstudio::epmodel::ThermalZone>();
      auto object = outputIlluminanceMapForZone(zone);
      OS_ASSERT(object);
      auto value = object->getInt(openstudio::Output_IlluminanceMapFields::NumberofXGridPoints, true);
      OS_ASSERT(value);
      return *value;
    }

    bool ThermalZone_Impl::setIlluminanceMapNumberofXGridPoints(int illuminanceMapNumberofXGridPoints) {
      const auto zone = getObject<openstudio::epmodel::ThermalZone>();
      auto object = outputIlluminanceMapForZone(zone);
      if (!object) {
        return false;
      }
      return object->setInt(openstudio::Output_IlluminanceMapFields::NumberofXGridPoints, illuminanceMapNumberofXGridPoints);
    }

    double ThermalZone_Impl::illuminanceMapYLength() const {
      const auto zone = getObject<openstudio::epmodel::ThermalZone>();
      auto object = outputIlluminanceMapForZone(zone);
      OS_ASSERT(object);
      auto yMin = object->getDouble(openstudio::Output_IlluminanceMapFields::YMinimumCoordinate, true);
      auto yMax = object->getDouble(openstudio::Output_IlluminanceMapFields::YMaximumCoordinate, true);
      OS_ASSERT(yMin);
      OS_ASSERT(yMax);
      return *yMax - *yMin;
    }

    bool ThermalZone_Impl::setIlluminanceMapYLength(double illuminanceMapYLength) {
      const auto zone = getObject<openstudio::epmodel::ThermalZone>();
      auto object = outputIlluminanceMapForZone(zone);
      if (!object) {
        return false;
      }
      auto yMin = object->getDouble(openstudio::Output_IlluminanceMapFields::YMinimumCoordinate, true);
      if (!yMin) {
        return false;
      }
      return object->setDouble(openstudio::Output_IlluminanceMapFields::YMaximumCoordinate, *yMin + illuminanceMapYLength);
    }

    int ThermalZone_Impl::illuminanceMapNumberofYGridPoints() const {
      const auto zone = getObject<openstudio::epmodel::ThermalZone>();
      auto object = outputIlluminanceMapForZone(zone);
      OS_ASSERT(object);
      auto value = object->getInt(openstudio::Output_IlluminanceMapFields::NumberofYGridPoints, true);
      OS_ASSERT(value);
      return *value;
    }

    bool ThermalZone_Impl::setIlluminanceMapNumberofYGridPoints(int illuminanceMapNumberofYGridPoints) {
      const auto zone = getObject<openstudio::epmodel::ThermalZone>();
      auto object = outputIlluminanceMapForZone(zone);
      if (!object) {
        return false;
      }
      return object->setInt(openstudio::Output_IlluminanceMapFields::NumberofYGridPoints, illuminanceMapNumberofYGridPoints);
    }

    void ThermalZone_Impl::doCanonicalize(LoadContext& context) {
      const auto zone = getObject<openstudio::epmodel::ThermalZone>();
      for (const auto& plenum : model().getConcreteModelObjects<openstudio::epmodel::AirLoopHVACReturnPlenum>()) {
        const auto plenumZone = plenum.thermalZone();
        if (plenumZone && (*plenumZone == zone)) {
          if (auto sz = optionalSizingZone()) {
            sz->remove();
          }
          return;
        }
      }
      for (const auto& plenum : model().getConcreteModelObjects<openstudio::epmodel::AirLoopHVACSupplyPlenum>()) {
        const auto plenumZone = plenum.thermalZone();
        if (plenumZone && (*plenumZone == zone)) {
          if (auto sz = optionalSizingZone()) {
            sz->remove();
          }
          return;
        }
      }

      if (auto currentThermostat = thermostat()) {
        if (auto controlValue = thermostatControlValue(*currentThermostat)) {
          std::vector<openstudio::WorkspaceObject> zoneControls;
          for (const auto& candidate : model().getObjectsByType(openstudio::IddObjectType::ZoneControl_Thermostat)) {
            if (zoneControlThermostatTargetsZone(zone, candidate)) {
              zoneControls.push_back(candidate);
            }
          }
          if (zoneControls.size() != 1u) {
            detail::addLoadWarning(context, "Preserved ambiguous ZoneControl:Thermostat ownership for ThermalZone '" + zone.nameString() + "'.");
          } else {
            auto& zoneControl = zoneControls.front();
            const auto evidence = thermostatControlScheduleEvidence(zoneControl, zone);
            if (!evidence.exact) {
              if (!evidence.managed && !evidence.raw.empty() && evidence.candidates.size() == 1u) {
                if (context.repairEnabled()) {
                  OS_ASSERT(
                    zoneControl.setPointer(openstudio::ZoneControl_ThermostatFields::ControlTypeScheduleName, evidence.candidates.front().handle()));
                  detail::addLoadInfo(context, "Reattached the thermostat control-type schedule for ThermalZone '" + zone.nameString() + "'.");
                } else {
                  detail::addLoadWarning(context, "ThermalZone '" + zone.nameString() + "' has a detached thermostat control-type schedule.");
                }
              } else if (evidence.managed || !evidence.raw.empty()) {
                detail::addLoadWarning(context, "Preserved malformed or ambiguous thermostat control-type schedule evidence for ThermalZone '"
                                                  + zone.nameString() + "'.");
              } else if (context.repairEnabled()) {
                OS_ASSERT(ensureThermostatControlSchedule(zoneControl, zone, *controlValue));
                detail::addLoadInfo(context, "Created the thermostat control-type schedule for ThermalZone '" + zone.nameString() + "'.");
              } else {
                detail::addLoadWarning(context, "ThermalZone '" + zone.nameString() + "' is missing its thermostat control-type schedule.");
              }
            }
          }
        }
      }

      auto sz = sizingZone();
      sz.getImpl<openstudio::epmodel::detail::SizingZone_Impl>()->canonicalize(context);
    }

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio
