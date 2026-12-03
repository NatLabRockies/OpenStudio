/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include <gtest/gtest.h>

#include "EPModelFixture.hpp"
#include "../HVACComponent/ThermalZone.hpp"
#include "../HVACComponent/ThermalZone_Impl.hpp"
#include "../ModelObject/IlluminanceMap.hpp"
#include "../ModelObject/IlluminanceMap_Impl.hpp"
#include "../PlanarSurfaceGroup/Space.hpp"
#include "../PlanarSurfaceGroup/Space_Impl.hpp"

#include <utilities/geometry/Point3d.hpp>
#include <utilities/geometry/Transformation.hpp>
#include <utilities/idf/IdfFile.hpp>

using namespace openstudio::epmodel;

TEST_F(EPModelFixture, IlluminanceMap_DefaultConstructor) {
  Model model;
  IlluminanceMap illuminanceMap(model);
  EXPECT_EQ(IlluminanceMap::iddObjectType(), illuminanceMap.iddObject().type());
  EXPECT_EQ("Illuminance Map 1", illuminanceMap.nameString());

  // Same defaults as Model's IlluminanceMap
  EXPECT_FALSE(illuminanceMap.space());
  EXPECT_FALSE(illuminanceMap.thermalZone());
  EXPECT_DOUBLE_EQ(0.0, illuminanceMap.originXCoordinate());
  EXPECT_DOUBLE_EQ(0.0, illuminanceMap.originYCoordinate());
  EXPECT_DOUBLE_EQ(0.0, illuminanceMap.originZCoordinate());
  EXPECT_TRUE(illuminanceMap.isXLengthDefaulted());
  EXPECT_DOUBLE_EQ(1.0, illuminanceMap.xLength());
  EXPECT_TRUE(illuminanceMap.isYLengthDefaulted());
  EXPECT_DOUBLE_EQ(1.0, illuminanceMap.yLength());
  EXPECT_FALSE(illuminanceMap.isNumberofXGridPointsDefaulted());
  EXPECT_EQ(10, illuminanceMap.numberofXGridPoints());
  EXPECT_FALSE(illuminanceMap.isNumberofYGridPointsDefaulted());
  EXPECT_EQ(10, illuminanceMap.numberofYGridPoints());
  EXPECT_EQ(100, illuminanceMap.referencePoints().size());
}

TEST_F(EPModelFixture, IlluminanceMap_Geometry) {
  Model model;
  IlluminanceMap illuminanceMap(model);

  EXPECT_TRUE(illuminanceMap.setOriginXCoordinate(11.0));
  EXPECT_TRUE(illuminanceMap.setXLength(8.0));
  EXPECT_TRUE(illuminanceMap.setOriginYCoordinate(1.0));
  EXPECT_TRUE(illuminanceMap.setYLength(6.0));
  EXPECT_TRUE(illuminanceMap.setOriginZCoordinate(1.1));
  EXPECT_DOUBLE_EQ(8.0, illuminanceMap.xLength());
  EXPECT_DOUBLE_EQ(6.0, illuminanceMap.yLength());
  EXPECT_FALSE(illuminanceMap.isXLengthDefaulted());

  // Moving the origin keeps the size of the map
  EXPECT_TRUE(illuminanceMap.setOriginXCoordinate(12.0));
  EXPECT_DOUBLE_EQ(12.0, illuminanceMap.originXCoordinate());
  EXPECT_DOUBLE_EQ(8.0, illuminanceMap.xLength());

  // EnergyPlus rejects a maximum coordinate below the minimum
  EXPECT_FALSE(illuminanceMap.setXLength(-1.0));
  EXPECT_DOUBLE_EQ(8.0, illuminanceMap.xLength());

  const auto origin = illuminanceMap.transformation() * openstudio::Point3d(0, 0, 0);
  EXPECT_DOUBLE_EQ(12.0, origin.x());
  EXPECT_DOUBLE_EQ(1.0, origin.y());
  EXPECT_DOUBLE_EQ(1.1, origin.z());

  const auto corners = illuminanceMap.corners();
  ASSERT_EQ(4, corners.size());
  EXPECT_DOUBLE_EQ(8.0, corners[2].x());
  EXPECT_DOUBLE_EQ(6.0, corners[3].y());

  illuminanceMap.resetXLength();
  EXPECT_TRUE(illuminanceMap.isXLengthDefaulted());
  EXPECT_DOUBLE_EQ(1.0, illuminanceMap.xLength());

  // The length is the difference of two coordinates: 1.1 - 0.1 is not exactly 1.0
  EXPECT_TRUE(illuminanceMap.setOriginYCoordinate(0.1));
  illuminanceMap.resetYLength();
  EXPECT_TRUE(illuminanceMap.isYLengthDefaulted());
  EXPECT_DOUBLE_EQ(1.0, illuminanceMap.yLength());

  EXPECT_TRUE(illuminanceMap.setNumberofXGridPoints(5));
  EXPECT_FALSE(illuminanceMap.setNumberofXGridPoints(0));
  EXPECT_EQ(5, illuminanceMap.numberofXGridPoints());
  // A blank field is EnergyPlus's 2 points, not Model's 10
  illuminanceMap.resetNumberofXGridPoints();
  EXPECT_TRUE(illuminanceMap.isNumberofXGridPointsDefaulted());
  EXPECT_EQ(2, illuminanceMap.numberofXGridPoints());
}

TEST_F(EPModelFixture, IlluminanceMap_SpaceAndThermalZone) {
  Model model;
  ThermalZone zone(model);
  Space space(model);
  ASSERT_TRUE(space.setThermalZone(zone));
  ThermalZone otherZone(model);

  IlluminanceMap illuminanceMap(model);
  EXPECT_FALSE(zone.setIlluminanceMap(illuminanceMap));

  // On a space, the map belongs to its zone, but the zone does not link it yet
  ASSERT_TRUE(illuminanceMap.setSpace(space));
  ASSERT_TRUE(illuminanceMap.space());
  EXPECT_EQ(space, *illuminanceMap.space());
  ASSERT_TRUE(illuminanceMap.thermalZone());
  EXPECT_EQ(zone, *illuminanceMap.thermalZone());
  EXPECT_FALSE(zone.illuminanceMap());
  EXPECT_FALSE(otherZone.setIlluminanceMap(illuminanceMap));

  // Linking it moves it to the zone, as Model's ForwardTranslator writes it
  EXPECT_TRUE(zone.setIlluminanceMap(illuminanceMap));
  EXPECT_FALSE(illuminanceMap.space());
  ASSERT_TRUE(illuminanceMap.thermalZone());
  EXPECT_EQ(zone, *illuminanceMap.thermalZone());
  ASSERT_TRUE(zone.illuminanceMap());
  EXPECT_EQ(illuminanceMap, *zone.illuminanceMap());

  EXPECT_TRUE(illuminanceMap.setXLength(4.0));
  EXPECT_DOUBLE_EQ(4.0, zone.illuminanceMapXLength());

  EXPECT_TRUE(illuminanceMap.setThermalZone(otherZone));
  EXPECT_FALSE(zone.illuminanceMap());
  ASSERT_TRUE(otherZone.illuminanceMap());
  EXPECT_EQ(illuminanceMap, *otherZone.illuminanceMap());
}

TEST_F(EPModelFixture, IlluminanceMap_ReloadKeepsSpaceAndValues) {
  Model model;
  ThermalZone zone(model);
  Space space(model);
  ASSERT_TRUE(space.setThermalZone(zone));

  IlluminanceMap illuminanceMap(model);
  ASSERT_TRUE(illuminanceMap.setSpace(space));
  ASSERT_TRUE(illuminanceMap.setOriginXCoordinate(1.0));
  ASSERT_TRUE(illuminanceMap.setXLength(8.0));
  ASSERT_TRUE(illuminanceMap.setNumberofYGridPoints(4));

  Model loadedModel(model.toIdfFile());
  const auto illuminanceMaps = loadedModel.getConcreteModelObjects<IlluminanceMap>();
  ASSERT_EQ(1, illuminanceMaps.size());
  const auto& loaded = illuminanceMaps.front();
  EXPECT_EQ("Illuminance Map 1", loaded.nameString());
  ASSERT_TRUE(loaded.space());
  EXPECT_EQ(space.nameString(), loaded.space()->nameString());
  EXPECT_DOUBLE_EQ(1.0, loaded.originXCoordinate());
  EXPECT_DOUBLE_EQ(8.0, loaded.xLength());
  EXPECT_EQ(10, loaded.numberofXGridPoints());
  EXPECT_EQ(4, loaded.numberofYGridPoints());
}

TEST_F(EPModelFixture, IlluminanceMap_OneMapPerZone) {
  Model model;
  ThermalZone zone(model);
  Space space(model);
  ASSERT_TRUE(space.setThermalZone(zone));

  IlluminanceMap illuminanceMap(model);
  ASSERT_TRUE(illuminanceMap.setSpace(space));
  ASSERT_TRUE(zone.setIlluminanceMap(illuminanceMap));
  // Setting the same map again is fine
  EXPECT_TRUE(zone.setIlluminanceMap(illuminanceMap));
  EXPECT_TRUE(illuminanceMap.setThermalZone(zone));

  // Model would replace the map, but EnergyPlus would report both: reject the second one
  IlluminanceMap otherMap(model);
  ASSERT_TRUE(otherMap.setSpace(space));
  EXPECT_FALSE(zone.setIlluminanceMap(otherMap));
  EXPECT_FALSE(otherMap.setThermalZone(zone));
  ASSERT_TRUE(otherMap.space());
  EXPECT_EQ(space, *otherMap.space());
  ASSERT_TRUE(zone.illuminanceMap());
  EXPECT_EQ(illuminanceMap, *zone.illuminanceMap());

  // Once the first map is removed, the second one can be linked
  illuminanceMap.remove();
  EXPECT_TRUE(zone.setIlluminanceMap(otherMap));
  ASSERT_TRUE(zone.illuminanceMap());
  EXPECT_EQ(otherMap, *zone.illuminanceMap());
}

TEST_F(EPModelFixture, IlluminanceMap_RemovedWithSpaceOrThermalZone) {
  Model model;
  ThermalZone zone(model);
  Space space(model);
  ASSERT_TRUE(space.setThermalZone(zone));
  Space otherSpace(model);
  ASSERT_TRUE(otherSpace.setThermalZone(zone));

  // EnergyPlus rejects a map without a zone or space
  IlluminanceMap spaceMap(model);
  ASSERT_TRUE(spaceMap.setSpace(space));
  IlluminanceMap otherSpaceMap(model);
  ASSERT_TRUE(otherSpaceMap.setSpace(otherSpace));
  space.remove();
  EXPECT_TRUE(spaceMap.handle().isNull());
  EXPECT_FALSE(otherSpaceMap.handle().isNull());
  EXPECT_EQ(1, model.getConcreteModelObjects<IlluminanceMap>().size());

  IlluminanceMap zoneMap(model);
  ASSERT_TRUE(zoneMap.setThermalZone(zone));
  zone.remove();
  EXPECT_TRUE(zoneMap.handle().isNull());
  // A map on a space is not removed with the zone of the space
  EXPECT_FALSE(otherSpaceMap.handle().isNull());
  EXPECT_EQ(1, model.getConcreteModelObjects<IlluminanceMap>().size());
}
