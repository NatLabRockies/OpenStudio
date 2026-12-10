/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include <gtest/gtest.h>

#include "EPModelFixture.hpp"
#include "../PlanarSurface/SubSurface.hpp"

#include <utilities/core/StringHelpers.hpp>
#include <utilities/geometry/Point3d.hpp>
#include <utilities/idd/FenestrationSurface_Detailed_FieldEnums.hxx>

#include <algorithm>

using namespace openstudio::epmodel;

TEST_F(EPModelFixture, SubSurface_DefaultConstructor) {
  Model model;

  SubSurface subSurface({{0, 0, 1}, {0, 0, 0}, {1, 0, 0}, {1, 0, 1}}, model);
  EXPECT_EQ(SubSurface::iddObjectType(), subSurface.iddObject().type());
  EXPECT_EQ("Sub Surface 1", subSurface.nameString());

  SubSurface subSurface2({{0, 0, 1}, {0, 0, 0}, {1, 0, 0}, {1, 0, 1}}, model);
  EXPECT_EQ("Sub Surface 2", subSurface2.nameString());
}

TEST_F(EPModelFixture, SubSurface_ScalarAccessors_RoundTrip) {
  Model model;
  SubSurface subSurface({{0, 0, 1}, {0, 0, 0}, {1, 0, 0}, {1, 0, 1}}, model);

  EXPECT_TRUE(subSurface.setSubSurfaceType("OperableWindow"));
  EXPECT_EQ("OperableWindow", subSurface.subSurfaceType());
  EXPECT_FALSE(subSurface.isSubSurfaceTypeDefaulted());
  subSurface.resetSubSurfaceType();
  EXPECT_TRUE(subSurface.isSubSurfaceTypeDefaulted());

  EXPECT_TRUE(subSurface.setViewFactortoGround(0.37));
  ASSERT_TRUE(subSurface.viewFactortoGround());
  EXPECT_DOUBLE_EQ(0.37, *subSurface.viewFactortoGround());
  EXPECT_FALSE(subSurface.isViewFactortoGroundAutocalculated());
  subSurface.autocalculateViewFactortoGround();
  EXPECT_TRUE(subSurface.isViewFactortoGroundAutocalculated());
  subSurface.resetViewFactortoGround();
  EXPECT_TRUE(subSurface.isViewFactortoGroundDefaulted());

  EXPECT_TRUE(subSurface.setMultiplier(1.25));
  EXPECT_DOUBLE_EQ(1.25, subSurface.multiplier());
  EXPECT_FALSE(subSurface.isMultiplierDefaulted());
  subSurface.resetMultiplier();
  EXPECT_TRUE(subSurface.isMultiplierDefaulted());

  EXPECT_TRUE(subSurface.setNumberofVertices(4));
  EXPECT_EQ(4u, subSurface.numberofVertices());
  EXPECT_FALSE(subSurface.isNumberofVerticesAutocalculated());
  subSurface.autocalculateNumberofVertices();
  EXPECT_TRUE(subSurface.isNumberofVerticesAutocalculated());
  subSurface.resetNumberofVertices();
  EXPECT_TRUE(subSurface.isNumberofVerticesDefaulted());
}

TEST_F(EPModelFixture, SubSurface_LegacyWindowType) {
  Model model;
  SubSurface vertical({{0, 0, 1}, {0, 0, 0}, {1, 0, 0}, {1, 0, 1}}, model);
  SubSurface horizontal({{0, 1, 3}, {0, 0, 3}, {1, 0, 3}, {1, 1, 3}}, model);
  EXPECT_EQ("FixedWindow", vertical.subSurfaceType());
  EXPECT_EQ("Skylight", horizontal.subSurfaceType());

  // Window is the legacy EnergyPlus key: not offered, and rejected by the setter
  const auto validValues = SubSurface::validSubSurfaceTypeValues();
  EXPECT_TRUE(std::none_of(validValues.cbegin(), validValues.cend(), [](const auto& v) { return openstudio::istringEqual(v, "Window"); }));
  EXPECT_FALSE(vertical.setSubSurfaceType("Window"));
  EXPECT_EQ("FixedWindow", vertical.subSurfaceType());

  // As if loaded from a file: canonicalization resolves it by tilt
  ASSERT_TRUE(vertical.setString(openstudio::FenestrationSurface_DetailedFields::SurfaceType, "Window"));
  ASSERT_TRUE(horizontal.setString(openstudio::FenestrationSurface_DetailedFields::SurfaceType, "Window"));
  model.canonicalize();
  EXPECT_EQ("FixedWindow", vertical.subSurfaceType());
  EXPECT_FALSE(vertical.isSkylight());
  EXPECT_EQ("Skylight", horizontal.subSurfaceType());
  EXPECT_TRUE(horizontal.isSkylight());
}
