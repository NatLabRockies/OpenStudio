/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include <gtest/gtest.h>

#include "EPModelFixture.hpp"
#include "../PlanarSurface/ShadingSurface.hpp"
#include "../PlanarSurface/ShadingSurface_Impl.hpp"
#include "../PlanarSurface/Surface.hpp"
#include "../PlanarSurfaceGroup/ShadingSurfaceGroup.hpp"
#include "../PlanarSurfaceGroup/ShadingSurfaceGroup_Impl.hpp"
#include "../PlanarSurfaceGroup/Space.hpp"
#include "../Schedule/ScheduleConstant.hpp"

#include <utilities/core/Filesystem.hpp>

using namespace openstudio::epmodel;

namespace {
const std::vector<openstudio::Point3d> overhang{{0, 0, 3}, {0, 1, 3}, {1, 1, 3}, {1, 0, 3}};
}

TEST_F(EPModelFixture, ShadingSurface_DefaultIsBuildingDetailed) {
  Model model;
  ShadingSurface shadingSurface(overhang, model);
  EXPECT_EQ(shadingSurface.iddObject().type(), openstudio::IddObjectType::Shading_Building_Detailed);
  EXPECT_EQ("Shading Surface 1", shadingSurface.nameString());
  EXPECT_EQ(4, shadingSurface.vertices().size());
  EXPECT_DOUBLE_EQ(1.0, shadingSurface.grossArea());
  EXPECT_FALSE(shadingSurface.space());
  EXPECT_FALSE(shadingSurface.construction());

  EXPECT_THROW(ShadingSurface({{0, 0, 0}, {1, 0, 0}, {2, 0, 0}}, model), openstudio::Exception);
  EXPECT_EQ(1, model.getObjectsByType(openstudio::IddObjectType::Shading_Building_Detailed).size());
}

TEST_F(EPModelFixture, ShadingSurface_TransmittanceSchedule) {
  Model model;
  ShadingSurface shadingSurface(overhang, model);
  EXPECT_FALSE(shadingSurface.transmittanceSchedule());

  ScheduleConstant schedule(model);
  ASSERT_TRUE(shadingSurface.setTransmittanceSchedule(schedule));
  ASSERT_TRUE(shadingSurface.transmittanceSchedule());
  EXPECT_EQ(schedule.handle(), shadingSurface.transmittanceSchedule()->handle());

  shadingSurface.resetTransmittanceSchedule();
  EXPECT_FALSE(shadingSurface.transmittanceSchedule());
}

TEST_F(EPModelFixture, ShadingSurfaceGroup_TypesAndMembership) {
  Model model;
  ShadingSurfaceGroup siteGroup(model);
  EXPECT_EQ("Building", siteGroup.shadingSurfaceType());
  EXPECT_FALSE(siteGroup.setShadingSurfaceType("Space"));
  ASSERT_TRUE(siteGroup.setShadingSurfaceType("Site"));

  ShadingSurface siteSurface(overhang, siteGroup);
  EXPECT_EQ(siteSurface.iddObject().type(), openstudio::IddObjectType::Shading_Site_Detailed);
  ASSERT_TRUE(siteSurface.shadingSurfaceGroup());
  EXPECT_EQ(siteGroup.handle(), siteSurface.shadingSurfaceGroup()->handle());
  EXPECT_EQ(1, siteGroup.shadingSurfaces().size());

  ShadingSurfaceGroup buildingGroup(model);
  EXPECT_TRUE(buildingGroup.shadingSurfaces().empty());
  ShadingSurface buildingSurface(overhang, buildingGroup);
  EXPECT_EQ(buildingSurface.iddObject().type(), openstudio::IddObjectType::Shading_Building_Detailed);
  EXPECT_EQ(1, buildingGroup.shadingSurfaces().size());

  // The EnergyPlus object type cannot change
  EXPECT_FALSE(buildingSurface.setShadingSurfaceGroup(siteGroup));
  EXPECT_TRUE(buildingSurface.setShadingSurfaceGroup(buildingGroup));
}

TEST_F(EPModelFixture, ShadingSurface_SpaceGroupAttachesToOutdoorSurface) {
  Model model;
  Space space(model);
  Surface wall({{0, 0, 3}, {0, 0, 0}, {5, 0, 0}, {5, 0, 3}}, model);
  ASSERT_TRUE(wall.setSpace(space));
  ASSERT_TRUE(wall.setOutsideBoundaryCondition("Outdoors"));

  ShadingSurfaceGroup group(model);
  ASSERT_TRUE(group.setSpace(space));
  EXPECT_EQ("Space", group.shadingSurfaceType());

  ShadingSurface fin({{0, 0, 3}, {0, -1, 3}, {5, -1, 3}, {5, 0, 3}}, group);
  EXPECT_EQ(fin.iddObject().type(), openstudio::IddObjectType::Shading_Zone_Detailed);
  ASSERT_TRUE(fin.space());
  EXPECT_EQ(space.handle(), fin.space()->handle());
  ASSERT_TRUE(fin.shadingSurfaceGroup());
  EXPECT_EQ(group.handle(), fin.shadingSurfaceGroup()->handle());
  EXPECT_EQ(1, group.shadingSurfaces().size());

  group.resetSpace();
  EXPECT_EQ("Building", group.shadingSurfaceType());

  Space emptySpace(model);
  ShadingSurfaceGroup emptyGroup(model);
  ASSERT_TRUE(emptyGroup.setSpace(emptySpace));
  EXPECT_THROW(ShadingSurface(overhang, emptyGroup), openstudio::Exception);
}

TEST_F(EPModelFixture, ShadingSurface_GroupsAreRebuiltOnLoad) {
  const auto idfPath = openstudio::tempDir() / openstudio::toPath("epmodel-shading-surface-groups.idf");

  Model model;
  Space space(model);
  Surface wall({{0, 0, 3}, {0, 0, 0}, {5, 0, 0}, {5, 0, 3}}, model);
  ASSERT_TRUE(wall.setSpace(space));
  ASSERT_TRUE(wall.setOutsideBoundaryCondition("Outdoors"));
  ShadingSurfaceGroup siteGroup(model);
  ASSERT_TRUE(siteGroup.setShadingSurfaceType("Site"));
  ShadingSurfaceGroup spaceGroup(model);
  ASSERT_TRUE(spaceGroup.setSpace(space));
  ShadingSurface site(overhang, siteGroup);
  ASSERT_TRUE(site.setName("Tree"));
  ShadingSurface fin({{0, 0, 3}, {0, -1, 3}, {5, -1, 3}, {5, 0, 3}}, spaceGroup);
  ASSERT_TRUE(fin.setName("Fin"));
  ShadingSurface building(overhang, model);
  ASSERT_TRUE(building.setName("Neighbor"));
  ASSERT_TRUE(model.save(idfPath, true));

  auto loaded = Model::load(idfPath);
  ASSERT_TRUE(loaded);
  EXPECT_EQ(3, loaded->getConcreteModelObjects<ShadingSurfaceGroup>().size());
  for (const auto* name : {"Tree", "Fin", "Neighbor"}) {
    auto loadedSurface = loaded->getObjectsByName(name);
    ASSERT_EQ(1, loadedSurface.size()) << name;
    auto shadingSurface = loadedSurface.front().cast<ShadingSurface>();
    ASSERT_TRUE(shadingSurface.shadingSurfaceGroup()) << name;
    EXPECT_EQ(1, shadingSurface.shadingSurfaceGroup()->shadingSurfaces().size()) << name;
  }
}
