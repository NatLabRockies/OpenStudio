/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "ExampleModel.hpp"
#include "Model.hpp"

// Used in getUniqueModelObject / getConcreteModelObjects / getModelObjectByName / cast: public + _Impl
#include "ConstructionBase/ConstructionAirBoundary.hpp"
#include "ConstructionBase/ConstructionAirBoundary_Impl.hpp"
#include "ModelObject/ConvergenceLimits.hpp"
#include "ModelObject/ConvergenceLimits_Impl.hpp"
#include "ModelObject/GlobalGeometryRules.hpp"
#include "ModelObject/GlobalGeometryRules_Impl.hpp"
#include "ModelObject/HeatBalanceAlgorithm.hpp"
#include "ModelObject/HeatBalanceAlgorithm_Impl.hpp"
#include "ModelObject/InsideSurfaceConvectionAlgorithm.hpp"
#include "ModelObject/InsideSurfaceConvectionAlgorithm_Impl.hpp"
#include "ModelObject/OutsideSurfaceConvectionAlgorithm.hpp"
#include "ModelObject/OutsideSurfaceConvectionAlgorithm_Impl.hpp"
#include "ModelObject/ShadowCalculation.hpp"
#include "ModelObject/ShadowCalculation_Impl.hpp"
#include "ModelObject/SiteGroundTemperatureBuildingSurface.hpp"
#include "ModelObject/SiteGroundTemperatureBuildingSurface_Impl.hpp"
#include "ModelObject/SiteGroundTemperatureDeep.hpp"
#include "ModelObject/SiteGroundTemperatureDeep_Impl.hpp"
#include "ModelObject/SiteWaterMainsTemperature.hpp"
#include "ModelObject/SiteWaterMainsTemperature_Impl.hpp"
#include "ModelObject/SizingParameters.hpp"
#include "ModelObject/SizingParameters_Impl.hpp"
#include "ModelObject/Timestep.hpp"
#include "ModelObject/Timestep_Impl.hpp"
#include "ModelObject/Version.hpp"
#include "ModelObject/Version_Impl.hpp"
#include "ModelObject/ZoneAirHeatBalanceAlgorithm.hpp"
#include "ModelObject/ZoneAirHeatBalanceAlgorithm_Impl.hpp"
#include "ParentObject/Building.hpp"
#include "ParentObject/Building_Impl.hpp"
#include "ParentObject/RunPeriod.hpp"
#include "ParentObject/RunPeriod_Impl.hpp"
#include "ParentObject/SimulationControl.hpp"
#include "ParentObject/SimulationControl_Impl.hpp"
#include "ParentObject/Site.hpp"
#include "ParentObject/Site_Impl.hpp"
#include "PlanarSurface/Surface.hpp"
#include "PlanarSurface/Surface_Impl.hpp"
#include "PlanarSurfaceGroup/Space.hpp"
#include "PlanarSurfaceGroup/Space_Impl.hpp"
#include "ResourceObject/ConstructionAssignmentSet.hpp"
#include "ResourceObject/ConstructionAssignmentSet_Impl.hpp"
#include "Schedule/Schedule.hpp"
#include "Schedule/Schedule_Impl.hpp"
#include "Schedule/ScheduleRuleset.hpp"
#include "Schedule/ScheduleRuleset_Impl.hpp"
#include "StraightComponent/Node.hpp"
#include "StraightComponent/Node_Impl.hpp"

// Constructed / used directly: public only
#include "Curve/CurveBiquadratic.hpp"
#include "Curve/CurveQuadratic.hpp"
#include "FenestrationMaterial/FenestrationMaterial.hpp"
#include "GasLayer/Gas.hpp"
#include "Glazing/SimpleGlazing.hpp"
#include "Glazing/StandardGlazing.hpp"
#include "HVACComponent/AirLoopHVACOutdoorAirSystem.hpp"
#include "HVACComponent/ThermalZone.hpp"
#include "LayeredConstruction/Construction.hpp"
#include "Loop/AirLoopHVAC.hpp"
#include "ModelObject/BuildingStory.hpp"
#include "ModelObject/OutputVariable.hpp"
#include "ModelObject/SpaceType.hpp"
#include "OpaqueMaterial/AirGap.hpp"
#include "OpaqueMaterial/MasslessOpaqueMaterial.hpp"
#include "OpaqueMaterial/OpaqueMaterial.hpp"
#include "OpaqueMaterial/StandardOpaqueMaterial.hpp"
#include "ParentObject/ControllerOutdoorAir.hpp"
#include "PlanarSurface/InteriorPartitionSurface.hpp"
#include "PlanarSurface/SubSurface.hpp"
#include "ResourceObject/ScheduleTypeLimits.hpp"
#include "ResourceObject/SubSurfaceConstructionAssignments.hpp"
#include "ResourceObject/SurfaceConstructionAssignments.hpp"
#include "Schedule/ScheduleCompact.hpp"
#include "Schedule/ScheduleRule.hpp"
#include "ScheduleBase/ScheduleDay.hpp"
#include "SetpointManager/SetpointManagerMixedAir.hpp"
#include "SetpointManager/SetpointManagerSingleZoneReheat.hpp"
#include "SizingPeriod/DesignDay.hpp"
#include "SpaceLoadDefinition/ElectricEquipmentDefinition.hpp"
#include "SpaceLoadDefinition/LightsDefinition.hpp"
#include "SpaceLoadDefinition/PeopleDefinition.hpp"
#include "SpaceLoadInstance/ElectricEquipmentInstance.hpp"
#include "SpaceLoadInstance/LightsInstance.hpp"
#include "SpaceLoadInstance/PeopleInstance.hpp"
#include "StraightComponent/AirTerminalSingleDuctConstantVolumeNoReheat.hpp"
#include "StraightComponent/CoilCoolingDXSingleSpeed.hpp"
#include "StraightComponent/CoilHeatingGas.hpp"
#include "StraightComponent/EvaporativeCoolerDirectResearchSpecial.hpp"
#include "StraightComponent/FanConstantVolume.hpp"
#include "Thermostat/ThermostatSetpointDualSetpoint.hpp"
#include "scaffolds/OutputMeter.hpp"
#include "scaffolds/ShadingBuildingDetailed.hpp"
#include "scaffolds/ShadingSiteDetailed.hpp"
#include "scaffolds/ShadingZoneDetailed.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/core/String.hpp>
#include <utilities/data/DataEnums.hpp>
#include <utilities/geometry/Point3d.hpp>
#include <utilities/idf/IdfExtensibleGroup.hpp>
#include <utilities/idf/IdfObject.hpp>
#include <utilities/idf/WorkspaceExtensibleGroup.hpp>
#include <utilities/idd/Daylighting_Controls_FieldEnums.hxx>
#include <utilities/idd/Daylighting_ReferencePoint_FieldEnums.hxx>
#include <utilities/idd/Output_IlluminanceMap_FieldEnums.hxx>
#include <utilities/idd/Shading_Zone_Detailed_FieldEnums.hxx>
#include <utilities/sql/SqlFileEnums.hpp>
#include <utilities/time/Time.hpp>

namespace openstudio {
namespace epmodel {

  Model exampleModel() {
    Model model;
    addExampleModelObjects(model);
    return model;
  }

  void addExampleModelObjects(Model& model) {
    std::vector<Surface> searchResults;

    // add Version
    auto version = model.getUniqueModelObject<Version>();

    // add SimulationControl
    auto simulationControl = model.getUniqueModelObject<SimulationControl>();
    simulationControl.setDoZoneSizingCalculation(true);
    simulationControl.setDoSystemSizingCalculation(true);
    simulationControl.setRunSimulationforSizingPeriods(false);
    simulationControl.setRunSimulationforWeatherFileRunPeriods(true);

    // add Timestep
    auto timestep = model.getUniqueModelObject<Timestep>();

    // add RunPeriod
    auto runPeriod = model.getUniqueModelObject<RunPeriod>();
    runPeriod.setBeginMonth(1);
    runPeriod.setBeginDayOfMonth(1);
    runPeriod.setEndMonth(12);
    runPeriod.setEndDayOfMonth(31);
    runPeriod.setUseWeatherFileHolidays(false);
    runPeriod.setUseWeatherFileDaylightSavings(false);
    runPeriod.setApplyWeekendHolidayRule(false);
    runPeriod.setUseWeatherFileRainInd(true);
    runPeriod.setUseWeatherFileSnowInd(true);
    runPeriod.setNumTimePeriodRepeats(1);

    // add SurfaceConvectionAlgorithmInside
    auto insideSurfaceConvectionAlgorithm = model.getUniqueModelObject<InsideSurfaceConvectionAlgorithm>();

    // add SurfaceConvectionAlgorithmOutside
    auto outsideSurfaceConvectionAlgorithm = model.getUniqueModelObject<OutsideSurfaceConvectionAlgorithm>();

    // add HeatBalanceAlgorithm
    auto heatBalanceAlgorithm = model.getUniqueModelObject<HeatBalanceAlgorithm>();

    // add ZoneAirHeatBalanceAlgorithm
    auto zoneAirHeatBalanceAlgorithm = model.getUniqueModelObject<ZoneAirHeatBalanceAlgorithm>();

    // add ConvergenceLimits
    auto convergenceLimits = model.getUniqueModelObject<ConvergenceLimits>();

    // add ShadowCalculation
    auto shadowCalculation = model.getUniqueModelObject<ShadowCalculation>();

    // add SizingParameters: Model's ForwardTranslator always writes it
    auto sizingParameters = model.getUniqueModelObject<SizingParameters>();
    sizingParameters.setHeatingSizingFactor(1.25);
    sizingParameters.setCoolingSizingFactor(1.15);

    // add GlobalGeometryRules: Model has none, the ForwardTranslator writes it with the same values
    auto globalGeometryRules = model.getUniqueModelObject<GlobalGeometryRules>();

    // add Site
    Site site = model.getUniqueModelObject<Site>();
    site.setLatitude(41.77);
    site.setLongitude(-87.75);
    site.setTimeZone(-6.0);
    site.setElevation(190.0);

    // add SiteGroundTemperatureBuildingSurface
    auto groundTemp = model.getUniqueModelObject<SiteGroundTemperatureBuildingSurface>();
    groundTemp.setJanuaryGroundTemperature(19.527);
    groundTemp.setFebruaryGroundTemperature(19.502);
    groundTemp.setMarchGroundTemperature(19.536);
    groundTemp.setAprilGroundTemperature(19.598);
    groundTemp.setMayGroundTemperature(20.002);
    groundTemp.setJuneGroundTemperature(21.640);
    groundTemp.setJulyGroundTemperature(22.225);
    groundTemp.setAugustGroundTemperature(22.375);
    groundTemp.setSeptemberGroundTemperature(21.449);
    groundTemp.setOctoberGroundTemperature(20.121);
    groundTemp.setNovemberGroundTemperature(19.802);
    groundTemp.setDecemberGroundTemperature(19.633);

    // add SiteGroundTemperatureDeep
    auto groundTempDeep = model.getUniqueModelObject<SiteGroundTemperatureDeep>();
    groundTempDeep.setJanuaryDeepGroundTemperature(19.527);
    groundTempDeep.setFebruaryDeepGroundTemperature(19.502);
    groundTempDeep.setMarchDeepGroundTemperature(19.536);
    groundTempDeep.setAprilDeepGroundTemperature(19.598);
    groundTempDeep.setMayDeepGroundTemperature(20.002);
    groundTempDeep.setJuneDeepGroundTemperature(21.640);
    groundTempDeep.setJulyDeepGroundTemperature(22.225);
    groundTempDeep.setAugustDeepGroundTemperature(22.375);
    groundTempDeep.setSeptemberDeepGroundTemperature(21.449);
    groundTempDeep.setOctoberDeepGroundTemperature(20.121);
    groundTempDeep.setNovemberDeepGroundTemperature(19.802);
    groundTempDeep.setDecemberDeepGroundTemperature(19.633);

    // add SiteWaterMainsTemperature
    auto waterTemp = model.getUniqueModelObject<SiteWaterMainsTemperature>();
    waterTemp.setAnnualAverageOutdoorAirTemperature(9.69);
    waterTemp.setMaximumDifferenceInMonthlyAverageOutdoorAirTemperatures(28.10);

    // add DesignDay
    DesignDay designDay1(model);
    designDay1.setMaximumDryBulbTemperature(-20.6);
    designDay1.setDailyDryBulbTemperatureRange(0.0);
    designDay1.setWetBulbOrDewPointAtMaximumDryBulb(-20.6);
    designDay1.setBarometricPressure(99063.0);
    designDay1.setWindSpeed(4.9);
    designDay1.setWindDirection(270);
    designDay1.setSkyClearness(0.0);
    designDay1.setRainIndicator(false);
    designDay1.setSnowIndicator(false);
    designDay1.setDayOfMonth(21);
    designDay1.setMonth(1);
    designDay1.setDayType("WinterDesignDay");
    designDay1.setDaylightSavingTimeIndicator(false);
    designDay1.setHumidityConditionType("WetBulb");

    DesignDay designDay2(model);
    designDay2.setMaximumDryBulbTemperature(33.2);
    designDay2.setDailyDryBulbTemperatureRange(10.7);
    designDay2.setWetBulbOrDewPointAtMaximumDryBulb(23.8);
    designDay2.setBarometricPressure(99063.0);
    designDay2.setWindSpeed(5.3);
    designDay2.setWindDirection(230);
    designDay2.setSkyClearness(1.0);
    designDay2.setRainIndicator(false);
    designDay2.setSnowIndicator(false);
    designDay2.setDayOfMonth(21);
    designDay2.setMonth(7);
    designDay2.setDayType("SummerDesignDay");
    designDay2.setDaylightSavingTimeIndicator(false);
    designDay2.setHumidityConditionType("WetBulb");

    // add schedules
    addExampleSchedules(model);
#if 0
    OS_ASSERT(!model.getConcreteModelObjects<DefaultScheduleSet>().empty());
    DefaultScheduleSet defaultScheduleSet = model.getConcreteModelObjects<DefaultScheduleSet>()[0];
#endif

    // add constructions
    addExampleConstructions(model);
    OS_ASSERT(!model.getConcreteModelObjects<ConstructionAssignmentSet>().empty());
    ConstructionAssignmentSet defaultConstructionSet = model.getConcreteModelObjects<ConstructionAssignmentSet>()[0];

    // add a space type
    // TODO: Note that this is a SpaceList
    SpaceType spaceType(model);

    // add some lights to the space type
    LightsDefinition lightsDefinition(model);
    lightsDefinition.setWattsperSpaceFloorArea(10.0);
    LightsInstance lights(lightsDefinition);
    lights.setSpaceType(spaceType);

    // add some electric equipment to the space type
    ElectricEquipmentDefinition electricEquipmentDefinition(model);
    electricEquipmentDefinition.setWattsperSpaceFloorArea(5.0);
    ElectricEquipmentInstance electricEquipment(electricEquipmentDefinition);
    electricEquipment.setSpaceType(spaceType);

    // add some people to the space type
    PeopleDefinition peopleDefinition(model);
    peopleDefinition.setPeopleperSpaceFloorArea(0.05);
    PeopleInstance people(peopleDefinition);
    people.setSpaceType(spaceType);

#if 0
    // create the facility
    auto facility = model.getUniqueModelObject<Facility>();
#endif

    // create the building
    auto building = model.getUniqueModelObject<Building>();
#if 0
    building.setSpaceType(spaceType);
#endif
    building.setConstructionAssignmentSet(defaultConstructionSet);
#if 0
    building.setDefaultScheduleSet(defaultScheduleSet);
#endif

    // create a thermal zone
    ThermalZone thermalZone(model);

    ThermostatSetpointDualSetpoint thermostat(model);
    thermalZone.setThermostatSetpointDualSetpoint(thermostat);

    Schedule heatingSchedule = model.getModelObjectByName<Schedule>("Medium Office Heating Setpoint Schedule").get();
    Schedule coolingSchedule = model.getModelObjectByName<Schedule>("Medium Office Cooling Setpoint Schedule").get();

    thermostat.setHeatingSchedule(heatingSchedule);
    thermostat.setCoolingSchedule(coolingSchedule);

    // create a building story
    BuildingStory buildingStory(model);
    buildingStory.setNominalZCoordinate(0);
    buildingStory.setNominalFloortoFloorHeight(3);

    // create spaces from floor print
    // GG 10/26/21 - Change the spac egeneration to use fromFloorPrint instead of using Clone
    // don't know the underlying workins of Clone but each time this method was called in a different
    // session the order and type of surfaces was different, sometimes a surface was a roof and other
    // times a wall. To test for deterministic gbxml export I need to be sure that the model used is
    // idemntical every single time it this method is run. If these chanegs are aproblem I can refactor
    // so both Clone and fromFloorProint could be used
    //
    //            y (=North)
    //  Site      ▲
    //  Shading   │                  building height = 3m
    //   ║      20├────────┬────────┐
    //   ║        │        │        │
    //   ║        │        │        │
    //   ║        │ Space 3│ Space 4│
    //   ║        │        │        │
    //   ║      10├────────┼────────┤
    //   ║        │        │        │
    //   ║        │        │        ├
    //   ║        │ Space 1│ Space 2│◄─── window + space shading
    //   ║        │        │        ├
    //   ║        └──┬─┬───┴────────┴──────► x
    //           0    ▲    10       20
    //                └─ door+building shading

    std::vector<Point3d> floorPrint{
      {0, 0, 0},
      {0, 10, 0},
      {10, 10, 0},
      {10, 0, 0},
    };

    // make spaces
    // boost::optional<Space> space1 = Space::fromFloorPrint(floorPrint, 3, model, "Space 1");
    // OS_ASSERT(space1);
    // space1->setThermalZone(thermalZone);
    // space1->setBuildingStory(buildingStory);
    //
    // auto space2 = space1->clone(model).cast<Space>();
    // space2.setXOrigin(10);
    auto make_space = [&model, &thermalZone, &buildingStory, &floorPrint](double xOrigin, double yOrigin, const std::string& name) {
      Transformation translation = Transformation::translation({xOrigin, yOrigin, 0.0});
      boost::optional<Space> space = Space::fromFloorPrint(translation * floorPrint, 3, model, name);
      OS_ASSERT(space);
      space->setThermalZone(thermalZone);
      space->setBuildingStory(buildingStory);
      return *space;
    };
    auto space1 = make_space(0.0, 0.0, "Space 1");
    auto space2 = make_space(10.0, 0.0, "Space 2");
    auto space3 = make_space(0.0, 10.0, "Space 3");
    auto space4 = make_space(10.0, 10.0, "Space 4");

    for (auto space : {space1, space2, space3, space4}) {  // NOLINT(performance-for-range-copy)
      space.setSpaceType(spaceType);
    }

    // add a door to south wall of space1
    std::vector<Point3d> doorPoints{
      {2, 0, 2},
      {2, 0, 0},
      {4, 0, 0},
      {4, 0, 2},
    };

    // find south wall
    searchResults = space1.findSurfaces(180.0, 180.0, 90.0, 90.0);
    OS_ASSERT(!searchResults.empty());

    // add door
    SubSurface door(doorPoints, model);
    door.setName("Space 1 South Door");
    door.setSurface(searchResults[0]);

    // add a window to east wall of space2
    // Space 2 is built in absolute coordinates (Model uses space coordinates with an X origin of 10)
    std::vector<Point3d> windowPoints{
      {20, 2, 2},
      {20, 2, 1},
      {20, 8, 1},
      {20, 8, 2},
    };

    // find east wall
    searchResults = space2.findSurfaces(90.0, 90.0, 90.0, 90.0);
    OS_ASSERT(!searchResults.empty());

    // add window
    SubSurface window(windowPoints, model);
    window.setName("Space 2 East Window");
    window.setSurface(searchResults[0]);

    // add overhang to the window
    // TODO: use window.addOverhangByProjectionFactor(0.5, 0.1) once ShadingSurface is implemented, see #5725
    // Meanwhile, these are the vertices and base surface Model's ForwardTranslator writes: projection 0.5 * (1 + 0.1), offset 0.1 beyond the window on each side
    std::vector<Point3d> overhangPoints{
      {20, 8.1, 2.1},
      {20, 1.9, 2.1},
      {20.55, 1.9, 2.1},
      {20.55, 8.1, 2.1},
    };
    ShadingZoneDetailed overhang(model);
    overhang.setName("Shading Surface 1");
    auto space2Roof = model.getConcreteModelObjectByName<Surface>("Space 2 RoofCeiling");
    OS_ASSERT(space2Roof);
    OS_ASSERT(overhang.setPointer(openstudio::Shading_Zone_DetailedFields::BaseSurfaceName, space2Roof->handle()));
    for (const Point3d& point : overhangPoints) {
      OS_ASSERT(!overhang.pushExtensibleGroup({toString(point.x()), toString(point.y()), toString(point.z())}).empty());
    }

    // TODO: no DaylightingControl / IlluminanceMap / GlareSensor wrappers yet. Meanwhile, create the objects Model's ForwardTranslator writes for
    //   DaylightingControl daylightingControl(model); setSpace(space2); setPosition(Point3d(5, 5, 1.1));
    //   thermalZone.setPrimaryDaylightingControl(daylightingControl); thermalZone.setFractionofZoneControlledbyPrimaryDaylightingControl(0.25);
    //   IlluminanceMap illuminanceMap(model); setSpace(space2); origin (1, 1, 1.1), X / Y length 8; thermalZone.setIlluminanceMap(illuminanceMap);
    // and set them through the ThermalZone projections. Space 2 has an X origin of 10, so its coordinates are shifted by 10 in the zone.
    // The GlareSensor is only used by Radiance, the ForwardTranslator does not write it.
#if 0
    bool test = false;

    // add daylighting control point to center of space2
    DaylightingControl daylightingControl(model);
    daylightingControl.setSpace(space2);
    daylightingControl.setPosition(Point3d(5, 5, 1.1));

    // hook daylighting control up to zone
    test = thermalZone.setPrimaryDaylightingControl(daylightingControl);
    OS_ASSERT(test);
    thermalZone.setFractionofZoneControlledbyPrimaryDaylightingControl(0.25);

    // add illuminance map to space2
    IlluminanceMap illuminanceMap(model);
    illuminanceMap.setSpace(space2);
    illuminanceMap.setOriginXCoordinate(1);
    illuminanceMap.setXLength(8);
    illuminanceMap.setOriginYCoordinate(1);
    illuminanceMap.setYLength(8);
    illuminanceMap.setOriginZCoordinate(1.1);

    // hook illuminanceMap up to zone
    test = thermalZone.setIlluminanceMap(illuminanceMap);
    OS_ASSERT(test);

    // add a glare sensor to center of space2
    GlareSensor glareSensor(model);
    glareSensor.setSpace(space2);
    glareSensor.setPosition(Point3d(5, 5, 1.1));
#else
    {
      // add daylighting control point to center of space2
      openstudio::IdfObject referencePointObject(openstudio::IddObjectType::Daylighting_ReferencePoint);
      OS_ASSERT(referencePointObject.setName("Daylighting Control 1"));
      auto referencePoint = model.addObject(referencePointObject);
      OS_ASSERT(referencePoint);
      OS_ASSERT(referencePoint->setPointer(openstudio::Daylighting_ReferencePointFields::ZoneorSpaceName, thermalZone.handle()));

      // hook daylighting control up to zone
      openstudio::IdfObject daylightingControlsObject(openstudio::IddObjectType::Daylighting_Controls);
      OS_ASSERT(daylightingControlsObject.setName(thermalZone.nameString() + " DaylightingControls"));
      auto daylightingControls = model.addObject(daylightingControlsObject);
      OS_ASSERT(daylightingControls);
      OS_ASSERT(daylightingControls->setPointer(openstudio::Daylighting_ControlsFields::ZoneorSpaceName, thermalZone.handle()));
      OS_ASSERT(daylightingControls->setPointer(openstudio::Daylighting_ControlsFields::GlareCalculationDaylightingReferencePointName,
                                                referencePoint->handle()));
      auto group = daylightingControls->pushExtensibleGroup().cast<openstudio::WorkspaceExtensibleGroup>();
      OS_ASSERT(group.setPointer(openstudio::Daylighting_ControlsExtensibleFields::DaylightingReferencePointName, referencePoint->handle()));

      OS_ASSERT(thermalZone.setPrimaryDaylightingControlXCoordinate(15));
      OS_ASSERT(thermalZone.setPrimaryDaylightingControlYCoordinate(5));
      OS_ASSERT(thermalZone.setPrimaryDaylightingControlZCoordinate(1.1));
      OS_ASSERT(thermalZone.setFractionofZoneControlledbyPrimaryDaylightingControl(0.25));

      // add illuminance map to space2
      openstudio::IdfObject illuminanceMapObject(openstudio::IddObjectType::Output_IlluminanceMap);
      OS_ASSERT(illuminanceMapObject.setName("Illuminance Map 1"));
      auto illuminanceMap = model.addObject(illuminanceMapObject);
      OS_ASSERT(illuminanceMap);
      OS_ASSERT(illuminanceMap->setPointer(openstudio::Output_IlluminanceMapFields::ZoneorSpaceName, thermalZone.handle()));

      OS_ASSERT(thermalZone.setIlluminanceMapOriginXCoordinate(11));
      OS_ASSERT(thermalZone.setIlluminanceMapXLength(8));
      OS_ASSERT(thermalZone.setIlluminanceMapOriginYCoordinate(1));
      OS_ASSERT(thermalZone.setIlluminanceMapYLength(8));
      OS_ASSERT(thermalZone.setIlluminanceMapOriginZCoordinate(1.1));
      // Model's IlluminanceMap defaults to 10 grid points, E+ to 2
      OS_ASSERT(thermalZone.setIlluminanceMapNumberofXGridPoints(10));
      OS_ASSERT(thermalZone.setIlluminanceMapNumberofYGridPoints(10));
    }
#endif

    // add a desk to space 2
#if 0
    InteriorPartitionSurfaceGroup deskGroup(model);
    deskGroup.setSpace(space2);
#endif
    std::vector<Point3d> deskPoints{
      {5, 8, 1},
      {5, 6, 1},
      {8, 6, 1},
      {8, 8, 1},
    };
    InteriorPartitionSurface desk(deskPoints, model);
    desk.setName("Space 2 Desk");
    // desk.setInteriorPartitionSurfaceGroup(deskGroup);
    desk.setSpace(space2);

    // add a printer to space4
    ElectricEquipmentDefinition printerDefinition(model);
    printerDefinition.setName("Printer Definition");
    printerDefinition.setDesignLevel(200.0);
    ElectricEquipmentInstance printer(printerDefinition);
    printer.setName("Printer");
    printer.setSpace(space4);

    // add a building shading device: Model's Building ShadingSurfaceGroup is a Shading:Building:Detailed
    std::vector<Point3d> canopyPoints{
      {2, 0, 2},
      {2, -1, 2},
      {4, -1, 2},
      {4, 0, 2},
    };
    // TODO: use ShadingSurface once implemented (#5725), the scaffold has no vertex API
    ShadingBuildingDetailed canopy(model);
    canopy.setName("Shading Surface 2");
    for (const Point3d& point : canopyPoints) {
      OS_ASSERT(!canopy.pushExtensibleGroup({toString(point.x()), toString(point.y()), toString(point.z())}).empty());
    }

    // add a neighboring building: Model's Site ShadingSurfaceGroup is a Shading:Site:Detailed
    std::vector<Point3d> neighboringBuildingPoints{
      {-30, 0, 20},
      {-30, 0, 0},
      {-30, 20, 0},
      {-30, 20, 20},
    };
    ShadingSiteDetailed neighboringBuilding(model);
    neighboringBuilding.setName("Shading Surface 3");
    for (const Point3d& point : neighboringBuildingPoints) {
      OS_ASSERT(!neighboringBuilding.pushExtensibleGroup({toString(point.x()), toString(point.y()), toString(point.z())}).empty());
    }

    // match surfaces
    std::vector<Space> spaces = model.getConcreteModelObjects<Space>();
    matchSurfaces(spaces);

    // TODO: remove once https://github.com/NatLabRockies/EnergyPlus/issues/11981 is fixed. EnergyPlus resolves ConstructionAssignmentSets
    // after grouping air boundary surfaces, so a matched surface that inherits a Construction:AirBoundary stays in its space's heat transfer
    // surfaces with no radiant enclosure: EnergyPlus reads EnclRadInfo(0) and, depending on what is in memory, the zone loads can turn into
    // NaN. Name the air boundary on these surfaces instead, as Model's ForwardTranslator does.
    for (auto& surface : model.getConcreteModelObjects<Surface>()) {
      if (!surface.adjacentSurface() || !surface.isConstructionDefaulted()) {
        continue;
      }
      if (auto construction = surface.construction(); construction && construction->optionalCast<ConstructionAirBoundary>()) {
        OS_ASSERT(surface.setConstruction(*construction));
      }
    }

    // Add an air loop
    ScheduleCompact alwaysOnSchedule(model);
    alwaysOnSchedule.setName("ALWAYS_ON");
    alwaysOnSchedule.setToConstantValue(1.0);

    FanConstantVolume fan(model, alwaysOnSchedule);
    fan.setName("Standard Fan");
    CoilHeatingGas coilHeatingGas(model, alwaysOnSchedule);
    coilHeatingGas.setName("Coil Heating Gas 1");

    CurveBiquadratic coolingCurveFofTemp(model);
    coolingCurveFofTemp.setCoefficient1Constant(0.42415);
    coolingCurveFofTemp.setCoefficient2x(0.04426);
    coolingCurveFofTemp.setCoefficient3xPOW2(-0.00042);
    coolingCurveFofTemp.setCoefficient4y(0.00333);
    coolingCurveFofTemp.setCoefficient5yPOW2(-0.00008);
    coolingCurveFofTemp.setCoefficient6xTIMESY(-0.00021);
    coolingCurveFofTemp.setMinimumValueofx(17.0);
    coolingCurveFofTemp.setMaximumValueofx(22.0);
    coolingCurveFofTemp.setMinimumValueofy(13.0);
    coolingCurveFofTemp.setMaximumValueofy(46.0);
    coolingCurveFofTemp.setMinimumCurveOutput(-1000);
    coolingCurveFofTemp.setMaximumCurveOutput(1000);

    CurveQuadratic coolingCurveFofFlow(model);
    coolingCurveFofFlow.setCoefficient1Constant(0.77136);
    coolingCurveFofFlow.setCoefficient2x(0.34053);
    coolingCurveFofFlow.setCoefficient3xPOW2(-0.11088);
    coolingCurveFofFlow.setMinimumValueofx(0.75918);
    coolingCurveFofFlow.setMaximumValueofx(1.13877);
    coolingCurveFofFlow.setMinimumCurveOutput(-1000);
    coolingCurveFofFlow.setMaximumCurveOutput(1000);

    CurveBiquadratic energyInputRatioFofTemp(model);
    energyInputRatioFofTemp.setCoefficient1Constant(1.23649);
    energyInputRatioFofTemp.setCoefficient2x(-0.02431);
    energyInputRatioFofTemp.setCoefficient3xPOW2(0.00057);
    energyInputRatioFofTemp.setCoefficient4y(-0.01434);
    energyInputRatioFofTemp.setCoefficient5yPOW2(0.00063);
    energyInputRatioFofTemp.setCoefficient6xTIMESY(-0.00038);
    energyInputRatioFofTemp.setMinimumValueofx(17.0);
    energyInputRatioFofTemp.setMaximumValueofx(22.0);
    energyInputRatioFofTemp.setMaximumValueofy(13.0);
    energyInputRatioFofTemp.setMaximumValueofy(46.0);
    energyInputRatioFofTemp.setMinimumCurveOutput(-1000);
    energyInputRatioFofTemp.setMaximumCurveOutput(1000);

    CurveQuadratic energyInputRatioFofFlow(model);
    energyInputRatioFofFlow.setCoefficient1Constant(1.20550);
    energyInputRatioFofFlow.setCoefficient2x(-0.32953);
    energyInputRatioFofFlow.setCoefficient3xPOW2(0.12308);
    energyInputRatioFofFlow.setMinimumValueofx(0.75918);
    energyInputRatioFofFlow.setMaximumValueofx(1.13877);
    energyInputRatioFofFlow.setMinimumCurveOutput(-1000);
    energyInputRatioFofFlow.setMaximumCurveOutput(1000);

    CurveQuadratic partLoadFraction(model);
    partLoadFraction.setCoefficient1Constant(0.77100);
    partLoadFraction.setCoefficient2x(0.22900);
    partLoadFraction.setCoefficient3xPOW2(0.0);
    partLoadFraction.setMinimumValueofx(0.0);
    partLoadFraction.setMaximumValueofx(1.0);
    partLoadFraction.setMinimumCurveOutput(0.71);
    partLoadFraction.setMaximumCurveOutput(1.0);

    CoilCoolingDXSingleSpeed coilCooling(model, alwaysOnSchedule, coolingCurveFofTemp, coolingCurveFofFlow, energyInputRatioFofTemp,
                                         energyInputRatioFofFlow, partLoadFraction);
    EvaporativeCoolerDirectResearchSpecial evaporativeCoolerDirectResearchSpecial(model, alwaysOnSchedule);

    AirTerminalSingleDuctConstantVolumeNoReheat airTerminalSingleDuctConstantVolumeNoReheat(model, alwaysOnSchedule);

    ControllerOutdoorAir controller(model);

    AirLoopHVACOutdoorAirSystem outdoorAirSystem(model, controller);

    AirLoopHVAC airLoopHVAC(model);

    airLoopHVAC.addBranchForZone(thermalZone, airTerminalSingleDuctConstantVolumeNoReheat);

    Node supplyInletNode = airLoopHVAC.supplyInletNode();
    Node supplyOutletNode = airLoopHVAC.supplyOutletNode();

    fan.addToNode(supplyInletNode);

    coilHeatingGas.addToNode(supplyInletNode);

    coilCooling.addToNode(supplyInletNode);

    outdoorAirSystem.addToNode(supplyInletNode);

    Node mixedAirNode = outdoorAirSystem.mixedAirModelObject()->cast<Node>();
    Node coolCoilOutletNode = coilCooling.outletModelObject()->cast<Node>();
    Node heatingCoilOutletNode = coilHeatingGas.outletModelObject()->cast<Node>();
    Node oaNode = outdoorAirSystem.outdoorAirModelObject()->cast<Node>();

    evaporativeCoolerDirectResearchSpecial.addToNode(oaNode);

    Node evapOutletNode = evaporativeCoolerDirectResearchSpecial.outletModelObject()->cast<Node>();

    SetpointManagerMixedAir setpointMMA1(model);
    SetpointManagerMixedAir setpointMMA2(model);
    SetpointManagerMixedAir setpointMMA3(model);
    SetpointManagerMixedAir setpointMMA4(model);
    SetpointManagerSingleZoneReheat setpointMSZR(model);
    setpointMSZR.setName("Supply Outlet Single Zone Reheat Setpoint Manager");
    setpointMMA1.setName("Mixed Air Setpoint Manager");
    setpointMMA2.setName("Cooling Coil Outlet Mixed Air Setpoint Manager");
    setpointMMA3.setName("Heating Coil Outlet Mixed Air Setpoint Manager");
    setpointMMA4.setName("Evaporative Cooler Outlet Mixed Air Setpoint Manager");

    setpointMSZR.addToNode(supplyOutletNode);
    setpointMMA1.addToNode(mixedAirNode);
    setpointMMA2.addToNode(coolCoilOutletNode);
    setpointMMA3.addToNode(heatingCoilOutletNode);
    setpointMMA4.addToNode(evapOutletNode);

    // TODO: outputVariableNames not wrapped
    // TODO: OutputMeter interface not finished at all

#if 0
    // add some example variables
    for (const std::string& variableName : thermalZone.outputVariableNames()) {
      OutputVariable(variableName, model);
      break;
    }

    // add some example variables
    for (const Surface& surface : model.getConcreteModelObjects<Surface>()) {
      for (const std::string& variableName : surface.outputVariableNames()) {
        OutputVariable(variableName, model);
        break;
      }
      break;
    }

    // add some meters
    OutputMeter electricityMeter(model);
    electricityMeter.setFuelType(FuelType(FuelType::Electricity));
    electricityMeter.setReportingFrequency(ReportingFrequency(ReportingFrequency::Hourly).valueName());
    electricityMeter.setInstallLocationType(InstallLocationType(InstallLocationType::Facility));

    OutputMeter gasMeter(model);
    gasMeter.setFuelType(FuelType(FuelType::Gas));
    gasMeter.setReportingFrequency(ReportingFrequency(ReportingFrequency::Hourly).valueName());
    gasMeter.setInstallLocationType(InstallLocationType(InstallLocationType::Facility));

    OutputMeter propaneMeter(model);
    propaneMeter.setFuelType(FuelType(FuelType::Propane));
    propaneMeter.setReportingFrequency(ReportingFrequency(ReportingFrequency::Hourly).valueName());
    propaneMeter.setInstallLocationType(InstallLocationType(InstallLocationType::Facility));
#endif

#if 0
#else
    // We don't have DefaultScheduleSet, so we need to assign the schedules directly to the loads
    lights.setSchedule(model.getConcreteModelObjectByName<ScheduleRuleset>("Medium Office Lighting Schedule").get());
    electricEquipment.setSchedule(model.getConcreteModelObjectByName<ScheduleRuleset>("Medium Office Electric Equipment Schedule").get());
    printer.setSchedule(model.getConcreteModelObjectByName<ScheduleRuleset>("Medium Office Electric Equipment Schedule").get());
    people.setNumberofPeopleSchedule(model.getConcreteModelObjectByName<ScheduleRuleset>("Medium Office Number of People Schedule").get());
    people.setActivityLevelSchedule(model.getConcreteModelObjectByName<ScheduleRuleset>("Medium Office People Activity Level Schedule").get());
#endif
  }

  void addExampleSchedules(Model& model) {

    // nice to pre-define Temperature limits because default limits do not provide bounds
    ScheduleTypeLimits temperatureLimits(model);
    temperatureLimits.setName("Temperature");
    temperatureLimits.setLowerLimitValue(-60.0);
    temperatureLimits.setUpperLimitValue(200.0);
    temperatureLimits.setNumericType("CONTINUOUS");
    temperatureLimits.setUnitType("Temperature");

    // TODO: not wrapped...
#if 0
    DefaultScheduleSet defaultScheduleSet(model);
    defaultScheduleSet.setName("Default Schedules");
#endif

    ScheduleRuleset numberOfPeopleSchedule(model);
    numberOfPeopleSchedule.setName("Medium Office Number of People Schedule");
    numberOfPeopleSchedule.defaultDaySchedule().setName("Medium Office Number of People All Other Days Schedule");
    ScheduleDay numberOfPeopleSummerDesignDay(model);
    numberOfPeopleSummerDesignDay.setName("Medium Office Number of People Summer Design Day Schedule");
    numberOfPeopleSummerDesignDay.clearValues();
    numberOfPeopleSummerDesignDay.addValue(Time(0, 6, 0, 0), 0.0);
    numberOfPeopleSummerDesignDay.addValue(Time(0, 22, 0, 0), 1.0);
    numberOfPeopleSummerDesignDay.addValue(Time(0, 24, 0, 0), 0.05);
    numberOfPeopleSchedule.setSummerDesignDaySchedule(numberOfPeopleSummerDesignDay);
    ScheduleRule numberOfPeopleWeekdaysRule(numberOfPeopleSchedule);
    numberOfPeopleWeekdaysRule.setName("Medium Office Number of People Schedule Weekdays Rule");
    numberOfPeopleWeekdaysRule.setApplyMonday(true);
    numberOfPeopleWeekdaysRule.setApplyTuesday(true);
    numberOfPeopleWeekdaysRule.setApplyWednesday(true);
    numberOfPeopleWeekdaysRule.setApplyThursday(true);
    numberOfPeopleWeekdaysRule.setApplyFriday(true);
    numberOfPeopleWeekdaysRule.daySchedule().setName("Medium Office Number of People Weekdays Schedule");
    numberOfPeopleWeekdaysRule.daySchedule().clearValues();
    numberOfPeopleWeekdaysRule.daySchedule().addValue(Time(0, 6, 0, 0), 0.0);
    numberOfPeopleWeekdaysRule.daySchedule().addValue(Time(0, 7, 0, 0), 0.1);
    numberOfPeopleWeekdaysRule.daySchedule().addValue(Time(0, 8, 0, 0), 0.2);
    numberOfPeopleWeekdaysRule.daySchedule().addValue(Time(0, 12, 0, 0), 0.95);
    numberOfPeopleWeekdaysRule.daySchedule().addValue(Time(0, 13, 0, 0), 0.5);
    numberOfPeopleWeekdaysRule.daySchedule().addValue(Time(0, 17, 0, 0), 0.95);
    numberOfPeopleWeekdaysRule.daySchedule().addValue(Time(0, 18, 0, 0), 0.7);
    numberOfPeopleWeekdaysRule.daySchedule().addValue(Time(0, 20, 0, 0), 0.4);
    numberOfPeopleWeekdaysRule.daySchedule().addValue(Time(0, 22, 0, 0), 0.1);
    numberOfPeopleWeekdaysRule.daySchedule().addValue(Time(0, 24, 0, 0), 0.05);
    ScheduleRule numberOfPeopleSaturdayRule(numberOfPeopleSchedule);
    numberOfPeopleSaturdayRule.setName("Medium Office Number of People Schedule Saturday Rule");
    numberOfPeopleSaturdayRule.setApplySaturday(true);
    numberOfPeopleSaturdayRule.daySchedule().setName("Medium Office Number of People Saturday Schedule");
    numberOfPeopleSaturdayRule.daySchedule().clearValues();
    numberOfPeopleSaturdayRule.daySchedule().addValue(Time(0, 6, 0, 0), 0.0);
    numberOfPeopleSaturdayRule.daySchedule().addValue(Time(0, 8, 0, 0), 0.1);
    numberOfPeopleSaturdayRule.daySchedule().addValue(Time(0, 14, 0, 0), 0.5);
    numberOfPeopleSaturdayRule.daySchedule().addValue(Time(0, 17, 0, 0), 0.1);
    numberOfPeopleSaturdayRule.daySchedule().addValue(Time(0, 24, 0, 0), 0.0);

#if 0
    defaultScheduleSet.setNumberofPeopleSchedule(numberOfPeopleSchedule);
#endif

    ScheduleRuleset peopleActivityLevelSchedule(model);
    peopleActivityLevelSchedule.setName("Medium Office People Activity Level Schedule");
    peopleActivityLevelSchedule.defaultDaySchedule().setName("Medium Office People Activity Level All Days Schedule");
    peopleActivityLevelSchedule.defaultDaySchedule().clearValues();
    peopleActivityLevelSchedule.defaultDaySchedule().addValue(Time(0, 24, 0, 0), 120.0);

#if 0
    defaultScheduleSet.setPeopleActivityLevelSchedule(peopleActivityLevelSchedule);
#endif

    ScheduleRuleset lightingSchedule(model);
    lightingSchedule.setName("Medium Office Lighting Schedule");
    lightingSchedule.defaultDaySchedule().setName("Medium Office Lighting All Other Days Schedule");
    lightingSchedule.defaultDaySchedule().clearValues();
    lightingSchedule.defaultDaySchedule().addValue(Time(0, 24, 0, 0), 0.05);
    ScheduleDay lightingSummerDesignDay(model);
    lightingSummerDesignDay.setName("Medium Office Lighting Summer Design Day Schedule");
    lightingSummerDesignDay.clearValues();
    lightingSummerDesignDay.addValue(Time(0, 6, 0, 0), 1.0);
    lightingSchedule.setSummerDesignDaySchedule(lightingSummerDesignDay);
    ScheduleDay lightingWinterDesignDay(model);
    lightingWinterDesignDay.setName("Medium Office Lighting Winter Design Day Schedule");
    lightingSchedule.setWinterDesignDaySchedule(lightingWinterDesignDay);
    ScheduleRule lightingWeekdaysRule(lightingSchedule);
    lightingWeekdaysRule.setName("Medium Office Lighting Schedule Weekdays Rule");
    lightingWeekdaysRule.setApplyMonday(true);
    lightingWeekdaysRule.setApplyTuesday(true);
    lightingWeekdaysRule.setApplyWednesday(true);
    lightingWeekdaysRule.setApplyThursday(true);
    lightingWeekdaysRule.setApplyFriday(true);
    lightingWeekdaysRule.daySchedule().setName("Medium Office Lighting Weekdays Schedule");
    lightingWeekdaysRule.daySchedule().clearValues();
    lightingWeekdaysRule.daySchedule().addValue(Time(0, 5, 0, 0), 0.05);
    lightingWeekdaysRule.daySchedule().addValue(Time(0, 7, 0, 0), 0.1);
    lightingWeekdaysRule.daySchedule().addValue(Time(0, 8, 0, 0), 0.3);
    lightingWeekdaysRule.daySchedule().addValue(Time(0, 17, 0, 0), 0.9);
    lightingWeekdaysRule.daySchedule().addValue(Time(0, 18, 0, 0), 0.7);
    lightingWeekdaysRule.daySchedule().addValue(Time(0, 20, 0, 0), 0.5);
    lightingWeekdaysRule.daySchedule().addValue(Time(0, 22, 0, 0), 0.3);
    lightingWeekdaysRule.daySchedule().addValue(Time(0, 23, 0, 0), 0.1);
    lightingWeekdaysRule.daySchedule().addValue(Time(0, 24, 0, 0), 0.05);
    ScheduleRule lightingSaturdayRule(lightingSchedule);
    lightingSaturdayRule.setName("Medium Office Lighting Schedule Saturday Rule");
    lightingSaturdayRule.setApplySaturday(true);
    lightingSaturdayRule.daySchedule().setName("Medium Office Lighting Saturday Schedule");
    lightingSaturdayRule.daySchedule().clearValues();
    lightingSaturdayRule.daySchedule().addValue(Time(0, 6, 0, 0), 0.05);
    lightingSaturdayRule.daySchedule().addValue(Time(0, 8, 0, 0), 0.1);
    lightingSaturdayRule.daySchedule().addValue(Time(0, 14, 0, 0), 0.5);
    lightingSaturdayRule.daySchedule().addValue(Time(0, 17, 0, 0), 0.15);
    lightingSaturdayRule.daySchedule().addValue(Time(0, 24, 0, 0), 0.05);

#if 0
    defaultScheduleSet.setLightingSchedule(lightingSchedule);
#endif

    ScheduleRuleset electricEquipmentSchedule(model);
    electricEquipmentSchedule.setName("Medium Office Electric Equipment Schedule");
    electricEquipmentSchedule.defaultDaySchedule().setName("Medium Office Electric Equipment All Other Days Schedule");
    electricEquipmentSchedule.defaultDaySchedule().clearValues();
    electricEquipmentSchedule.defaultDaySchedule().addValue(Time(0, 24, 0, 0), 0.3);
    ScheduleDay electricEquipmentSummerDesignDay(model);
    electricEquipmentSummerDesignDay.setName("Medium Office Electric Equipment Summer Design Day Schedule");
    electricEquipmentSummerDesignDay.clearValues();
    electricEquipmentSummerDesignDay.addValue(Time(0, 6, 0, 0), 1.0);
    electricEquipmentSchedule.setSummerDesignDaySchedule(electricEquipmentSummerDesignDay);
    ScheduleDay electricEquipmentWinterDesignDay(model);
    electricEquipmentWinterDesignDay.setName("Medium Office Electric Equipment Winter Design Day Schedule");
    electricEquipmentSchedule.setWinterDesignDaySchedule(electricEquipmentWinterDesignDay);
    ScheduleRule electricEquipmentWeekdaysRule(electricEquipmentSchedule);
    electricEquipmentWeekdaysRule.setName("Medium Office Electric Equipment Schedule Weekdays Rule");
    electricEquipmentWeekdaysRule.setApplyMonday(true);
    electricEquipmentWeekdaysRule.setApplyTuesday(true);
    electricEquipmentWeekdaysRule.setApplyWednesday(true);
    electricEquipmentWeekdaysRule.setApplyThursday(true);
    electricEquipmentWeekdaysRule.setApplyFriday(true);
    electricEquipmentWeekdaysRule.daySchedule().setName("Medium Office Electric Equipment Weekdays Schedule");
    electricEquipmentWeekdaysRule.daySchedule().clearValues();
    electricEquipmentWeekdaysRule.daySchedule().addValue(Time(0, 8, 0, 0), 0.4);
    electricEquipmentWeekdaysRule.daySchedule().addValue(Time(0, 12, 0, 0), 0.9);
    electricEquipmentWeekdaysRule.daySchedule().addValue(Time(0, 13, 0, 0), 0.8);
    electricEquipmentWeekdaysRule.daySchedule().addValue(Time(0, 17, 0, 0), 0.9);
    electricEquipmentWeekdaysRule.daySchedule().addValue(Time(0, 18, 0, 0), 0.8);
    electricEquipmentWeekdaysRule.daySchedule().addValue(Time(0, 20, 0, 0), 0.6);
    electricEquipmentWeekdaysRule.daySchedule().addValue(Time(0, 22, 0, 0), 0.5);
    electricEquipmentWeekdaysRule.daySchedule().addValue(Time(0, 24, 0, 0), 0.4);
    ScheduleRule electricEquipmentSaturdayRule(electricEquipmentSchedule);
    electricEquipmentSaturdayRule.setName("Medium Office Electric Equipment Schedule Saturday Rule");
    electricEquipmentSaturdayRule.setApplySaturday(true);
    electricEquipmentSaturdayRule.daySchedule().setName("Medium Office Electric Equipment Saturday Schedule");
    electricEquipmentSaturdayRule.daySchedule().clearValues();
    electricEquipmentSaturdayRule.daySchedule().addValue(Time(0, 6, 0, 0), 0.3);
    electricEquipmentSaturdayRule.daySchedule().addValue(Time(0, 8, 0, 0), 0.4);
    electricEquipmentSaturdayRule.daySchedule().addValue(Time(0, 14, 0, 0), 0.5);
    electricEquipmentSaturdayRule.daySchedule().addValue(Time(0, 17, 0, 0), 0.35);
    electricEquipmentSaturdayRule.daySchedule().addValue(Time(0, 24, 0, 0), 0.3);

#if 0
    defaultScheduleSet.setElectricEquipmentSchedule(electricEquipmentSchedule);
#endif

    ScheduleRuleset gasEquipmentSchedule(model);
    gasEquipmentSchedule.setName("Medium Office Gas Equipment Schedule");
    gasEquipmentSchedule.defaultDaySchedule().setName("Medium Office Gas Equipment All Other Days Schedule");
    gasEquipmentSchedule.defaultDaySchedule().clearValues();
    gasEquipmentSchedule.defaultDaySchedule().addValue(Time(0, 24, 0, 0), 0.3);
    ScheduleDay gasEquipmentSummerDesignDay(model);
    gasEquipmentSummerDesignDay.setName("Medium Office Gas Equipment Summer Design Day Schedule");
    gasEquipmentSummerDesignDay.clearValues();
    gasEquipmentSummerDesignDay.addValue(Time(0, 6, 0, 0), 1.0);
    gasEquipmentSchedule.setSummerDesignDaySchedule(gasEquipmentSummerDesignDay);
    ScheduleDay gasEquipmentWinterDesignDay(model);
    gasEquipmentWinterDesignDay.setName("Medium Office Gas Equipment Winter Design Day Schedule");
    gasEquipmentSchedule.setWinterDesignDaySchedule(gasEquipmentWinterDesignDay);
    ScheduleRule gasEquipmentWeekdaysRule(gasEquipmentSchedule);
    gasEquipmentWeekdaysRule.setName("Medium Office Gas Equipment Schedule Weekdays Rule");
    gasEquipmentWeekdaysRule.setApplyMonday(true);
    gasEquipmentWeekdaysRule.setApplyTuesday(true);
    gasEquipmentWeekdaysRule.setApplyWednesday(true);
    gasEquipmentWeekdaysRule.setApplyThursday(true);
    gasEquipmentWeekdaysRule.setApplyFriday(true);
    gasEquipmentWeekdaysRule.daySchedule().setName("Medium Office Gas Equipment Weekdays Schedule");
    gasEquipmentWeekdaysRule.daySchedule().clearValues();
    gasEquipmentWeekdaysRule.daySchedule().addValue(Time(0, 8, 0, 0), 0.4);
    gasEquipmentWeekdaysRule.daySchedule().addValue(Time(0, 12, 0, 0), 0.9);
    gasEquipmentWeekdaysRule.daySchedule().addValue(Time(0, 13, 0, 0), 0.8);
    gasEquipmentWeekdaysRule.daySchedule().addValue(Time(0, 17, 0, 0), 0.9);
    gasEquipmentWeekdaysRule.daySchedule().addValue(Time(0, 18, 0, 0), 0.8);
    gasEquipmentWeekdaysRule.daySchedule().addValue(Time(0, 20, 0, 0), 0.6);
    gasEquipmentWeekdaysRule.daySchedule().addValue(Time(0, 22, 0, 0), 0.5);
    gasEquipmentWeekdaysRule.daySchedule().addValue(Time(0, 24, 0, 0), 0.4);
    ScheduleRule gasEquipmentSaturdayRule(gasEquipmentSchedule);
    gasEquipmentSaturdayRule.setName("Medium Office Gas Equipment Schedule Saturday Rule");
    gasEquipmentSaturdayRule.setApplySaturday(true);
    gasEquipmentSaturdayRule.daySchedule().setName("Medium Office Gas Equipment Saturday Schedule");
    gasEquipmentSaturdayRule.daySchedule().clearValues();
    gasEquipmentSaturdayRule.daySchedule().addValue(Time(0, 6, 0, 0), 0.3);
    gasEquipmentSaturdayRule.daySchedule().addValue(Time(0, 8, 0, 0), 0.4);
    gasEquipmentSaturdayRule.daySchedule().addValue(Time(0, 14, 0, 0), 0.5);
    gasEquipmentSaturdayRule.daySchedule().addValue(Time(0, 17, 0, 0), 0.35);
    gasEquipmentSaturdayRule.daySchedule().addValue(Time(0, 24, 0, 0), 0.3);

#if 0
    defaultScheduleSet.setGasEquipmentSchedule(gasEquipmentSchedule);
#endif

    ScheduleRuleset hotWaterEquipmentSchedule(model);
    hotWaterEquipmentSchedule.setName("Medium Office Hot Water Equipment Schedule");
    hotWaterEquipmentSchedule.defaultDaySchedule().setName("Medium Office Hot Water Equipment Default Schedule");
    hotWaterEquipmentSchedule.defaultDaySchedule().clearValues();
    hotWaterEquipmentSchedule.defaultDaySchedule().addValue(Time(0, 5, 0, 0), 0.04);
    hotWaterEquipmentSchedule.defaultDaySchedule().addValue(Time(0, 6, 0, 0), 0.07);
    hotWaterEquipmentSchedule.defaultDaySchedule().addValue(Time(0, 11, 0, 0), 0.04);
    hotWaterEquipmentSchedule.defaultDaySchedule().addValue(Time(0, 13, 0, 0), 0.06);
    hotWaterEquipmentSchedule.defaultDaySchedule().addValue(Time(0, 14, 0, 0), 0.09);
    hotWaterEquipmentSchedule.defaultDaySchedule().addValue(Time(0, 15, 0, 0), 0.06);
    hotWaterEquipmentSchedule.defaultDaySchedule().addValue(Time(0, 21, 0, 0), 0.04);
    hotWaterEquipmentSchedule.defaultDaySchedule().addValue(Time(0, 22, 0, 0), 0.07);
    hotWaterEquipmentSchedule.defaultDaySchedule().addValue(Time(0, 24, 0, 0), 0.04);
    ScheduleDay hotWaterEquipmentSummerDesignDay(model);
    hotWaterEquipmentSummerDesignDay.setName("Medium Office Hot Water Equipment Summer Design Day Schedule");
    hotWaterEquipmentSummerDesignDay.clearValues();
    hotWaterEquipmentSummerDesignDay.addValue(Time(0, 5, 0, 0), 0.05);
    hotWaterEquipmentSummerDesignDay.addValue(Time(0, 6, 0, 0), 0.08);
    hotWaterEquipmentSummerDesignDay.addValue(Time(0, 7, 0, 0), 0.07);
    hotWaterEquipmentSummerDesignDay.addValue(Time(0, 8, 0, 0), 0.19);
    hotWaterEquipmentSummerDesignDay.addValue(Time(0, 9, 0, 0), 0.35);
    hotWaterEquipmentSummerDesignDay.addValue(Time(0, 10, 0, 0), 0.38);
    hotWaterEquipmentSummerDesignDay.addValue(Time(0, 11, 0, 0), 0.39);
    hotWaterEquipmentSummerDesignDay.addValue(Time(0, 12, 0, 0), 0.47);
    hotWaterEquipmentSummerDesignDay.addValue(Time(0, 13, 0, 0), 0.57);
    hotWaterEquipmentSummerDesignDay.addValue(Time(0, 14, 0, 0), 0.54);
    hotWaterEquipmentSummerDesignDay.addValue(Time(0, 15, 0, 0), 0.34);
    hotWaterEquipmentSummerDesignDay.addValue(Time(0, 16, 0, 0), 0.33);
    hotWaterEquipmentSummerDesignDay.addValue(Time(0, 17, 0, 0), 0.44);
    hotWaterEquipmentSummerDesignDay.addValue(Time(0, 18, 0, 0), 0.26);
    hotWaterEquipmentSummerDesignDay.addValue(Time(0, 19, 0, 0), 0.21);
    hotWaterEquipmentSummerDesignDay.addValue(Time(0, 20, 0, 0), 0.15);
    hotWaterEquipmentSummerDesignDay.addValue(Time(0, 21, 0, 0), 0.17);
    hotWaterEquipmentSummerDesignDay.addValue(Time(0, 22, 0, 0), 0.08);
    hotWaterEquipmentSummerDesignDay.addValue(Time(0, 24, 0, 0), 0.05);
    hotWaterEquipmentSchedule.setSummerDesignDaySchedule(hotWaterEquipmentSummerDesignDay);
    ScheduleRule hotWaterEquipmentWeekdaysRule(hotWaterEquipmentSchedule, hotWaterEquipmentSummerDesignDay);
    hotWaterEquipmentWeekdaysRule.setName("Medium Office Hot Water Schedule Weekdays Rule");
    hotWaterEquipmentWeekdaysRule.setApplyMonday(true);
    hotWaterEquipmentWeekdaysRule.setApplyTuesday(true);
    hotWaterEquipmentWeekdaysRule.setApplyWednesday(true);
    hotWaterEquipmentWeekdaysRule.setApplyThursday(true);
    hotWaterEquipmentWeekdaysRule.setApplyFriday(true);
    hotWaterEquipmentWeekdaysRule.daySchedule().setName("Medium Office Hot Water Equipment Weekdays Schedule");
    ScheduleDay hotWaterEquipmentWinterDesignDay(model);
    hotWaterEquipmentWinterDesignDay.setName("Medium Office Hot Water Equipment Winter Design Day Schedule");
    hotWaterEquipmentWinterDesignDay.clearValues();
    hotWaterEquipmentWinterDesignDay.addValue(Time(0, 5, 0, 0), 0.05);
    hotWaterEquipmentWinterDesignDay.addValue(Time(0, 6, 0, 0), 0.08);
    hotWaterEquipmentWinterDesignDay.addValue(Time(0, 7, 0, 0), 0.07);
    hotWaterEquipmentWinterDesignDay.addValue(Time(0, 8, 0, 0), 0.11);
    hotWaterEquipmentWinterDesignDay.addValue(Time(0, 9, 0, 0), 0.15);
    hotWaterEquipmentWinterDesignDay.addValue(Time(0, 10, 0, 0), 0.21);
    hotWaterEquipmentWinterDesignDay.addValue(Time(0, 11, 0, 0), 0.19);
    hotWaterEquipmentWinterDesignDay.addValue(Time(0, 12, 0, 0), 0.23);
    hotWaterEquipmentWinterDesignDay.addValue(Time(0, 13, 0, 0), 0.20);
    hotWaterEquipmentWinterDesignDay.addValue(Time(0, 14, 0, 0), 0.19);
    hotWaterEquipmentWinterDesignDay.addValue(Time(0, 15, 0, 0), 0.15);
    hotWaterEquipmentWinterDesignDay.addValue(Time(0, 16, 0, 0), 0.13);
    hotWaterEquipmentWinterDesignDay.addValue(Time(0, 17, 0, 0), 0.14);
    hotWaterEquipmentWinterDesignDay.addValue(Time(0, 21, 0, 0), 0.07);
    hotWaterEquipmentWinterDesignDay.addValue(Time(0, 22, 0, 0), 0.09);
    hotWaterEquipmentWinterDesignDay.addValue(Time(0, 24, 0, 0), 0.05);
    hotWaterEquipmentSchedule.setWinterDesignDaySchedule(hotWaterEquipmentWinterDesignDay);
    ScheduleRule hotWaterEquipmentSaturdayRule(hotWaterEquipmentSchedule, hotWaterEquipmentWinterDesignDay);
    hotWaterEquipmentSaturdayRule.setName("Medium Office Hot Water Schedule Saturday Rule");
    hotWaterEquipmentSaturdayRule.setApplySaturday(true);
    hotWaterEquipmentSaturdayRule.daySchedule().setName("Medium Office Hot Water Equipment Saturday Schedule");

#if 0
    defaultScheduleSet.setHotWaterEquipmentSchedule(hotWaterEquipmentSchedule);
#endif

    ScheduleRuleset infiltrationSchedule(model);
    infiltrationSchedule.setName("Medium Office Infiltration Schedule");
    infiltrationSchedule.defaultDaySchedule().setName("Medium Office Infiltration Default Schedule");
    infiltrationSchedule.defaultDaySchedule().clearValues();
    infiltrationSchedule.defaultDaySchedule().addValue(Time(0, 24, 0, 0), 1.0);
    ScheduleDay infiltrationSummerDesignDay(model);
    infiltrationSummerDesignDay.setName("Medium Office Infiltration Summer Design Day Schedule");
    infiltrationSummerDesignDay.clearValues();
    infiltrationSummerDesignDay.addValue(Time(0, 6, 0, 0), 1.0);
    infiltrationSummerDesignDay.addValue(Time(0, 22, 0, 0), 0.25);
    infiltrationSummerDesignDay.addValue(Time(0, 24, 0, 0), 1.0);
    infiltrationSchedule.setSummerDesignDaySchedule(infiltrationSummerDesignDay);
    ScheduleRule infiltrationWeekdaysRule(infiltrationSchedule, infiltrationSummerDesignDay);
    infiltrationWeekdaysRule.setName("Medium Office Infiltration Schedule Weekdays Rule");
    infiltrationWeekdaysRule.setApplyMonday(true);
    infiltrationWeekdaysRule.setApplyTuesday(true);
    infiltrationWeekdaysRule.setApplyWednesday(true);
    infiltrationWeekdaysRule.setApplyThursday(true);
    infiltrationWeekdaysRule.setApplyFriday(true);
    infiltrationWeekdaysRule.daySchedule().setName("Medium Office Infiltration Weekdays Schedule");
    ScheduleDay infiltrationWinterDesignDay(model);
    infiltrationWinterDesignDay.setName("Medium Office Infiltration Winter Design Day Schedule");
    infiltrationWinterDesignDay.clearValues();
    infiltrationWinterDesignDay.addValue(Time(0, 6, 0, 0), 1.0);
    infiltrationWinterDesignDay.addValue(Time(0, 18, 0, 0), 0.25);
    infiltrationWinterDesignDay.addValue(Time(0, 24, 0, 0), 1.0);
    infiltrationSchedule.setWinterDesignDaySchedule(infiltrationWinterDesignDay);
    ScheduleRule infiltrationSaturdayRule(infiltrationSchedule, infiltrationWinterDesignDay);
    infiltrationSaturdayRule.setName("Medium Office Infiltration Schedule Saturday Rule");
    infiltrationSaturdayRule.setApplySaturday(true);
    infiltrationSaturdayRule.daySchedule().setName("Medium Office Infiltration Saturday Schedule");

#if 0
    defaultScheduleSet.setInfiltrationSchedule(infiltrationSchedule);
#else
    // We don't have DefaultScheduleSet, which gives these their Fractional limits in Model
    auto fractionalLimits = model.alwaysOnContinuousSchedule().scheduleTypeLimits().get();
    gasEquipmentSchedule.setScheduleTypeLimits(fractionalLimits);
    hotWaterEquipmentSchedule.setScheduleTypeLimits(fractionalLimits);
    infiltrationSchedule.setScheduleTypeLimits(fractionalLimits);
#endif

    ScheduleRuleset coolingSetpointSchedule(model);
    coolingSetpointSchedule.setName("Medium Office Cooling Setpoint Schedule");
    coolingSetpointSchedule.setScheduleTypeLimits(temperatureLimits);
    coolingSetpointSchedule.defaultDaySchedule().setName("Medium Office Cooling Setpoint All Other Days Schedule");
    coolingSetpointSchedule.defaultDaySchedule().clearValues();
    coolingSetpointSchedule.defaultDaySchedule().addValue(Time(0, 24, 0, 0), 26.7);
    ScheduleDay coolingSetpointSummerDesignDay(model);
    coolingSetpointSummerDesignDay.setName("Medium Office Cooling Setpoint Summer Design Day Schedule");
    coolingSetpointSummerDesignDay.setScheduleTypeLimits(temperatureLimits);
    coolingSetpointSummerDesignDay.clearValues();
    coolingSetpointSummerDesignDay.addValue(Time(0, 6, 0, 0), 26.7);
    coolingSetpointSummerDesignDay.addValue(Time(0, 22, 0, 0), 24.0);
    coolingSetpointSummerDesignDay.addValue(Time(0, 24, 0, 0), 26.7);
    coolingSetpointSchedule.setSummerDesignDaySchedule(coolingSetpointSummerDesignDay);
    ScheduleRule coolingSetpointWeekdaysRule(coolingSetpointSchedule, coolingSetpointSummerDesignDay);
    coolingSetpointWeekdaysRule.setName("Medium Office Cooling Setpoint Schedule Weekdays Rule");
    coolingSetpointWeekdaysRule.setApplyMonday(true);
    coolingSetpointWeekdaysRule.setApplyTuesday(true);
    coolingSetpointWeekdaysRule.setApplyWednesday(true);
    coolingSetpointWeekdaysRule.setApplyThursday(true);
    coolingSetpointWeekdaysRule.setApplyFriday(true);
    coolingSetpointWeekdaysRule.daySchedule().setName("Medium Office Cooling Setpoint Weekdays Schedule");
    ScheduleRule coolingSetpointSaturdayRule(coolingSetpointSchedule);
    coolingSetpointSaturdayRule.setName("Medium Office Cooling Setpoint Schedule Saturday Rule");
    coolingSetpointSaturdayRule.setApplySaturday(true);
    coolingSetpointSaturdayRule.daySchedule().setName("Medium Office Cooling Setpoint Saturday Schedule");
    coolingSetpointSaturdayRule.daySchedule().clearValues();
    coolingSetpointSaturdayRule.daySchedule().addValue(Time(0, 6, 0, 0), 26.7);
    coolingSetpointSaturdayRule.daySchedule().addValue(Time(0, 18, 0, 0), 24.0);
    coolingSetpointSaturdayRule.daySchedule().addValue(Time(0, 24, 0, 0), 26.7);

    ScheduleRuleset heatingSetpointSchedule(model);
    heatingSetpointSchedule.setName("Medium Office Heating Setpoint Schedule");
    heatingSetpointSchedule.setScheduleTypeLimits(temperatureLimits);
    heatingSetpointSchedule.defaultDaySchedule().setName("Medium Office Heating Setpoint All Other Days Schedule");
    heatingSetpointSchedule.defaultDaySchedule().clearValues();
    heatingSetpointSchedule.defaultDaySchedule().addValue(Time(0, 24, 0, 0), 15.6);
    ScheduleDay heatingSetpointWinterDesignDay(model);
    heatingSetpointWinterDesignDay.setName("Medium Office Heating Setpoint Winter Design Day Schedule");
    heatingSetpointWinterDesignDay.setScheduleTypeLimits(temperatureLimits);
    heatingSetpointWinterDesignDay.clearValues();
    heatingSetpointWinterDesignDay.addValue(Time(0, 24, 0, 0), 21.0);
    heatingSetpointSchedule.setWinterDesignDaySchedule(heatingSetpointWinterDesignDay);
    ScheduleRule heatingSetpointWeekdaysRule(heatingSetpointSchedule);
    heatingSetpointWeekdaysRule.setName("Medium Office Heating Setpoint Schedule Weekdays Rule");
    heatingSetpointWeekdaysRule.setApplyMonday(true);
    heatingSetpointWeekdaysRule.setApplyTuesday(true);
    heatingSetpointWeekdaysRule.setApplyWednesday(true);
    heatingSetpointWeekdaysRule.setApplyThursday(true);
    heatingSetpointWeekdaysRule.setApplyFriday(true);
    heatingSetpointWeekdaysRule.daySchedule().setName("Medium Office Heating Setpoint Weekdays Schedule");
    heatingSetpointWeekdaysRule.daySchedule().clearValues();
    heatingSetpointWeekdaysRule.daySchedule().addValue(Time(0, 6, 0, 0), 15.6);
    heatingSetpointWeekdaysRule.daySchedule().addValue(Time(0, 22, 0, 0), 21.0);
    heatingSetpointWeekdaysRule.daySchedule().addValue(Time(0, 24, 0, 0), 15.6);
    ScheduleRule heatingSetpointSaturdayRule(heatingSetpointSchedule);
    heatingSetpointSaturdayRule.setName("Medium Office Heating Setpoint Schedule Saturday Rule");
    heatingSetpointSaturdayRule.setApplySaturday(true);
    heatingSetpointSaturdayRule.daySchedule().setName("Medium Office Heating Setpoint Saturday Schedule");
    heatingSetpointSaturdayRule.daySchedule().clearValues();
    heatingSetpointSaturdayRule.daySchedule().addValue(Time(0, 6, 0, 0), 15.6);
    heatingSetpointSaturdayRule.daySchedule().addValue(Time(0, 18, 0, 0), 21.0);
    heatingSetpointSaturdayRule.daySchedule().addValue(Time(0, 24, 0, 0), 15.6);
  }

  void addExampleConstructions(Model& model) {

    ConstructionAssignmentSet defaultConstructions(model);
    defaultConstructions.setName("Default Constructions");

    SurfaceConstructionAssignments exteriorSurfaceConstructions(model);
    exteriorSurfaceConstructions.setName("Exterior Surface Constructions");
    defaultConstructions.setExteriorSurfaceConstructionAssignments(exteriorSurfaceConstructions);

    SurfaceConstructionAssignments interiorSurfaceConstructions(model);
    interiorSurfaceConstructions.setName("Interior Surface Constructions");
    defaultConstructions.setInteriorSurfaceConstructionAssignments(interiorSurfaceConstructions);

    SurfaceConstructionAssignments groundContactSurfaceConstructions(model);
    groundContactSurfaceConstructions.setName("Ground Contact Surface Constructions");
    defaultConstructions.setGroundContactSurfaceConstructionAssignments(groundContactSurfaceConstructions);

    SubSurfaceConstructionAssignments exteriorSubSurfaceConstructions(model);
    exteriorSubSurfaceConstructions.setName("Exterior SubSurface Constructions");
    defaultConstructions.setExteriorSubSurfaceConstructionAssignments(exteriorSubSurfaceConstructions);

    SubSurfaceConstructionAssignments interiorSubSurfaceConstructions(model);
    interiorSubSurfaceConstructions.setName("Interior SubSurface Constructions");
    defaultConstructions.setInteriorSubSurfaceConstructionAssignments(interiorSubSurfaceConstructions);

    OpaqueMaterialVector opaqueMaterials;

    // Exterior Wall

    StandardOpaqueMaterial m01_100mm_brick(model);
    m01_100mm_brick.setName("M01 100mm brick");
    m01_100mm_brick.setRoughness("MediumRough");
    m01_100mm_brick.setThickness(0.1016);
    m01_100mm_brick.setThermalConductivity(0.89);
    m01_100mm_brick.setDensity(1920.0);
    m01_100mm_brick.setSpecificHeat(790.0);

    opaqueMaterials.push_back(m01_100mm_brick);

    StandardOpaqueMaterial m15_200mm_heavyweight_concrete(model);
    m15_200mm_heavyweight_concrete.setName("M15 200mm heavyweight concrete");
    m15_200mm_heavyweight_concrete.setRoughness("MediumRough");
    m15_200mm_heavyweight_concrete.setThickness(0.2032);
    m15_200mm_heavyweight_concrete.setThermalConductivity(1.95);
    m15_200mm_heavyweight_concrete.setDensity(2240.0);
    m15_200mm_heavyweight_concrete.setSpecificHeat(900.0);

    opaqueMaterials.push_back(m15_200mm_heavyweight_concrete);

    StandardOpaqueMaterial i02_50mm_insulation_board(model);
    i02_50mm_insulation_board.setName("I02 50mm insulation board");
    i02_50mm_insulation_board.setRoughness("MediumRough");
    i02_50mm_insulation_board.setThickness(0.0508);
    i02_50mm_insulation_board.setThermalConductivity(0.03);
    i02_50mm_insulation_board.setDensity(43.0);
    i02_50mm_insulation_board.setSpecificHeat(1210.0);

    opaqueMaterials.push_back(i02_50mm_insulation_board);

    AirGap f04_wall_air_space_resistance(model);
    f04_wall_air_space_resistance.setName("F04 Wall air space resistance");
    f04_wall_air_space_resistance.setThermalResistance(0.15);

    opaqueMaterials.push_back(f04_wall_air_space_resistance);

    StandardOpaqueMaterial g01a_19mm_gypsum_board(model);
    g01a_19mm_gypsum_board.setName("G01a 19mm gypsum board");
    g01a_19mm_gypsum_board.setRoughness("MediumSmooth");
    g01a_19mm_gypsum_board.setThickness(0.019);
    g01a_19mm_gypsum_board.setThermalConductivity(0.16);
    g01a_19mm_gypsum_board.setDensity(800.0);
    g01a_19mm_gypsum_board.setSpecificHeat(1090.0);

    opaqueMaterials.push_back(g01a_19mm_gypsum_board);

    Construction exteriorWall(opaqueMaterials);
    exteriorWall.setName("Exterior Wall");
#if 0
    exteriorWall.setInsulation(i02_50mm_insulation_board);
#endif
    exteriorSurfaceConstructions.setWallConstruction(exteriorWall);
    opaqueMaterials.clear();

    // Exterior Roof

    StandardOpaqueMaterial m11_100mm_lightweight_concrete(model);
    m11_100mm_lightweight_concrete.setName("M11 100mm lightweight concrete");
    m11_100mm_lightweight_concrete.setRoughness("MediumRough");
    m11_100mm_lightweight_concrete.setThickness(0.1016);
    m11_100mm_lightweight_concrete.setThermalConductivity(0.53);
    m11_100mm_lightweight_concrete.setDensity(1280.0);
    m11_100mm_lightweight_concrete.setSpecificHeat(840.0);

    opaqueMaterials.push_back(m11_100mm_lightweight_concrete);

    AirGap f05_ceiling_air_space_resistance(model);
    f05_ceiling_air_space_resistance.setName("F05 Ceiling air space resistance");
    f05_ceiling_air_space_resistance.setThermalResistance(0.18);

    opaqueMaterials.push_back(f05_ceiling_air_space_resistance);

    StandardOpaqueMaterial f16_acoustic_tile(model);
    f16_acoustic_tile.setName("F16 Acoustic tile");
    f16_acoustic_tile.setRoughness("MediumSmooth");
    f16_acoustic_tile.setThickness(0.0191);
    f16_acoustic_tile.setThermalConductivity(0.06);
    f16_acoustic_tile.setDensity(368.0);
    f16_acoustic_tile.setSpecificHeat(590.0);

    opaqueMaterials.push_back(f16_acoustic_tile);

    Construction exteriorRoof(opaqueMaterials);
    exteriorRoof.setName("Exterior Roof");
    exteriorSurfaceConstructions.setRoofCeilingConstruction(exteriorRoof);
    opaqueMaterials.clear();

    // Interior Floor

    opaqueMaterials.push_back(f16_acoustic_tile);
    opaqueMaterials.push_back(f05_ceiling_air_space_resistance);
    opaqueMaterials.push_back(m11_100mm_lightweight_concrete);

    Construction interiorFloor(opaqueMaterials);
    interiorFloor.setName("Interior Floor");
    interiorSurfaceConstructions.setFloorConstruction(interiorFloor);
    opaqueMaterials.clear();

    // Air Wall

    ConstructionAirBoundary airWall(model);
    airWall.setName("Air Wall");
    interiorSurfaceConstructions.setWallConstruction(airWall);

    // Interior Ceiling

    opaqueMaterials.push_back(m11_100mm_lightweight_concrete);
    opaqueMaterials.push_back(f05_ceiling_air_space_resistance);
    opaqueMaterials.push_back(f16_acoustic_tile);

    Construction interiorCeiling(opaqueMaterials);
    interiorCeiling.setName("Interior Ceiling");
    interiorSurfaceConstructions.setRoofCeilingConstruction(interiorCeiling);
    opaqueMaterials.clear();

    // Slab

    StandardOpaqueMaterial mat_cc05_8_hw_concrete(model);
    mat_cc05_8_hw_concrete.setName("MAT-CC05 8 HW CONCRETE");
    mat_cc05_8_hw_concrete.setRoughness("Rough");
    mat_cc05_8_hw_concrete.setThickness(0.2032);
    mat_cc05_8_hw_concrete.setThermalConductivity(1.3110);
    mat_cc05_8_hw_concrete.setDensity(2240.0);
    mat_cc05_8_hw_concrete.setSpecificHeat(836.8);
    mat_cc05_8_hw_concrete.setThermalAbsorptance(0.9);
    mat_cc05_8_hw_concrete.setSolarAbsorptance(0.7);
    mat_cc05_8_hw_concrete.setVisibleAbsorptance(0.7);

    opaqueMaterials.push_back(mat_cc05_8_hw_concrete);

    MasslessOpaqueMaterial cp02_carpet_pad(model);
    cp02_carpet_pad.setName("CP02 CARPET PAD");
    cp02_carpet_pad.setRoughness("VeryRough");
    cp02_carpet_pad.setThermalResistance(0.2165);
    cp02_carpet_pad.setThermalAbsorptance(0.9);
    cp02_carpet_pad.setSolarAbsorptance(0.7);
    cp02_carpet_pad.setVisibleAbsorptance(0.8);

    opaqueMaterials.push_back(cp02_carpet_pad);

    Construction slab(opaqueMaterials);
    slab.setName("Slab");
    groundContactSurfaceConstructions.setFloorConstruction(slab);
    opaqueMaterials.clear();

    FenestrationMaterialVector fenestrationMaterials;

    // Exterior Window

    SimpleGlazing simple_glazing(model);
    simple_glazing.setName("Simple Glazing");
    simple_glazing.setUFactor(3.23646);
    simple_glazing.setSolarHeatGainCoefficient(0.39);
    simple_glazing.setVisibleTransmittance(0.6);

    StandardGlazing clear_3mm(model);
    clear_3mm.setName("Clear 3mm");
    clear_3mm.setOpticalDataType("SpectralAverage");
    clear_3mm.setThickness(0.003);
    clear_3mm.setSolarTransmittance(0.837);
    clear_3mm.setFrontSideSolarReflectanceatNormalIncidence(0.075);
    clear_3mm.setBackSideSolarReflectanceatNormalIncidence(0.075);
    clear_3mm.setVisibleTransmittance(0.898);
    clear_3mm.setFrontSideVisibleReflectanceatNormalIncidence(0.081);
    clear_3mm.setBackSideVisibleReflectanceatNormalIncidence(0.081);
    clear_3mm.setInfraredTransmittance(0.0);
    clear_3mm.setFrontSideInfraredHemisphericalEmissivity(0.084);
    clear_3mm.setBackSideInfraredHemisphericalEmissivity(0.084);
    clear_3mm.setThermalConductivity(0.9);

    Gas air_13mm(model);
    air_13mm.setName("Air 13mm");
    air_13mm.setGasType("Air");
    air_13mm.setThickness(0.0127);

    //fenestrationMaterials.push_back(clear_3mm);
    //fenestrationMaterials.push_back(air_13mm);
    //fenestrationMaterials.push_back(clear_3mm);

    // DLM: use simple glazing so we can know window properties without requiring E+ run
    fenestrationMaterials.push_back(simple_glazing);

    Construction exteriorWindow(fenestrationMaterials);
    exteriorWindow.setName("Exterior Window");
    exteriorSubSurfaceConstructions.setFixedWindowConstruction(exteriorWindow);
    exteriorSubSurfaceConstructions.setOperableWindowConstruction(exteriorWindow);
    exteriorSubSurfaceConstructions.setGlassDoorConstruction(exteriorWindow);
    exteriorSubSurfaceConstructions.setSkylightConstruction(exteriorWindow);
    exteriorSubSurfaceConstructions.setTubularDaylightDomeConstruction(exteriorWindow);
    exteriorSubSurfaceConstructions.setTubularDaylightDiffuserConstruction(exteriorWindow);
    fenestrationMaterials.clear();

    // Exterior Door

    StandardOpaqueMaterial f08_metal_surface(model);
    f08_metal_surface.setName("F08 Metal surface");
    f08_metal_surface.setRoughness("Smooth");
    f08_metal_surface.setThickness(0.0008);
    f08_metal_surface.setThermalConductivity(45.28);
    f08_metal_surface.setDensity(7824.0);
    f08_metal_surface.setSpecificHeat(500.0);

    opaqueMaterials.push_back(f08_metal_surface);

    StandardOpaqueMaterial i01_25mm_insulation_board(model);
    i01_25mm_insulation_board.setName("I02 25mm insulation board");
    i01_25mm_insulation_board.setRoughness("MediumRough");
    i01_25mm_insulation_board.setThickness(0.0254);
    i01_25mm_insulation_board.setThermalConductivity(0.03);
    i01_25mm_insulation_board.setDensity(43.0);
    i01_25mm_insulation_board.setSpecificHeat(1210.0);

    opaqueMaterials.push_back(i01_25mm_insulation_board);

    Construction exteriorDoor(opaqueMaterials);
    exteriorDoor.setName("Exterior Door");
#if 0
    exteriorDoor.setInsulation(i01_25mm_insulation_board);
#endif
    exteriorSubSurfaceConstructions.setDoorConstruction(exteriorDoor);
    exteriorSubSurfaceConstructions.setOverheadDoorConstruction(exteriorDoor);
    opaqueMaterials.clear();

    // Interior Window

    //fenestrationMaterials.push_back(clear_3mm);

    // DLM: use simple glazing so we can know window properties without requiring E+ run
    fenestrationMaterials.push_back(simple_glazing);

    Construction interiorWindow(fenestrationMaterials);
    interiorWindow.setName("Interior Window");
    interiorSubSurfaceConstructions.setFixedWindowConstruction(interiorWindow);
    interiorSubSurfaceConstructions.setOperableWindowConstruction(interiorWindow);
    interiorSubSurfaceConstructions.setGlassDoorConstruction(interiorWindow);
    interiorSubSurfaceConstructions.setSkylightConstruction(interiorWindow);
    interiorSubSurfaceConstructions.setTubularDaylightDomeConstruction(interiorWindow);
    interiorSubSurfaceConstructions.setTubularDaylightDiffuserConstruction(interiorWindow);
    fenestrationMaterials.clear();

    // Interior Door

    StandardOpaqueMaterial g05_25mm_wood(model);
    g05_25mm_wood.setName("G05 25mm wood");
    g05_25mm_wood.setRoughness("MediumSmooth");
    g05_25mm_wood.setThickness(0.0254);
    g05_25mm_wood.setThermalConductivity(0.15);
    g05_25mm_wood.setDensity(608.0);
    g05_25mm_wood.setSpecificHeat(1630.0);

    opaqueMaterials.push_back(g05_25mm_wood);

    Construction interiorDoor(opaqueMaterials);
    interiorDoor.setName("Interior Door");
    interiorSubSurfaceConstructions.setDoorConstruction(interiorDoor);
    interiorSubSurfaceConstructions.setOverheadDoorConstruction(interiorDoor);
    opaqueMaterials.clear();

    // Interior Partition

    opaqueMaterials.push_back(g05_25mm_wood);

    Construction interiorPartition(opaqueMaterials);
    interiorPartition.setName("Interior Partition");
    defaultConstructions.setInteriorPartitionConstruction(interiorPartition);
    opaqueMaterials.clear();
  }

}  // namespace epmodel
}  // namespace openstudio
