/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include <gtest/gtest.h>

#include "EPModelFixture.hpp"
#include "../Generator/GeneratorPhotovoltaic.hpp"
#include "../PlanarSurface/SubSurface.hpp"
#include "../PlanarSurface/Surface.hpp"
#include "../PlanarSurface/PlanarSurface.hpp"

using namespace openstudio::epmodel;

TEST_F(EPModelFixture, GeneratorPhotovoltaic_DefaultConstructor) {
  Model model;
  GeneratorPhotovoltaic generator(model);
  EXPECT_EQ(GeneratorPhotovoltaic::iddObjectType(), generator.iddObject().type());
}

TEST_F(EPModelFixture, GeneratorPhotovoltaic_ScalarAccessors_RoundTrip) {
  Model model;
  GeneratorPhotovoltaic generator(model);

  const auto modes = GeneratorPhotovoltaic::heatTransferIntegrationModeValues();
  ASSERT_FALSE(modes.empty());

  EXPECT_TRUE(generator.isHeatTransferIntegrationModeDefaulted());
  EXPECT_EQ("Decoupled", generator.heatTransferIntegrationMode());
  EXPECT_TRUE(generator.setHeatTransferIntegrationMode("IntegratedSurfaceOutsideFace"));
  EXPECT_EQ("IntegratedSurfaceOutsideFace", generator.heatTransferIntegrationMode());
  EXPECT_FALSE(generator.isHeatTransferIntegrationModeDefaulted());
  generator.resetHeatTransferIntegrationMode();
  EXPECT_TRUE(generator.isHeatTransferIntegrationModeDefaulted());
  EXPECT_EQ("Decoupled", generator.heatTransferIntegrationMode());

  EXPECT_TRUE(generator.isNumberOfModulesInParallelDefaulted());
  EXPECT_DOUBLE_EQ(1.0, generator.numberOfModulesInParallel());
  EXPECT_TRUE(generator.setNumberOfModulesInParallel(2.0));
  EXPECT_DOUBLE_EQ(2.0, generator.numberOfModulesInParallel());
  EXPECT_FALSE(generator.isNumberOfModulesInParallelDefaulted());
  generator.resetNumberOfModulesInParallel();
  EXPECT_TRUE(generator.isNumberOfModulesInParallelDefaulted());
  EXPECT_DOUBLE_EQ(1.0, generator.numberOfModulesInParallel());

  EXPECT_TRUE(generator.isNumberOfModulesInSeriesDefaulted());
  EXPECT_DOUBLE_EQ(1.0, generator.numberOfModulesInSeries());
  EXPECT_TRUE(generator.setNumberOfModulesInSeries(3.0));
  EXPECT_DOUBLE_EQ(3.0, generator.numberOfModulesInSeries());
  EXPECT_FALSE(generator.isNumberOfModulesInSeriesDefaulted());
  generator.resetNumberOfModulesInSeries();
  EXPECT_TRUE(generator.isNumberOfModulesInSeriesDefaulted());
  EXPECT_DOUBLE_EQ(1.0, generator.numberOfModulesInSeries());
}

namespace {

const std::vector<openstudio::Point3d> roofVertices{{0.0, 0.0, 3.0}, {10.0, 0.0, 3.0}, {10.0, 10.0, 3.0}, {0.0, 10.0, 3.0}};
const std::vector<openstudio::Point3d> skylightVertices{{2.0, 2.0, 3.0}, {4.0, 2.0, 3.0}, {4.0, 4.0, 3.0}, {2.0, 4.0, 3.0}};

}  // namespace

TEST_F(EPModelFixture, GeneratorPhotovoltaic_Surface) {
  Model model;
  GeneratorPhotovoltaic generator(model);
  EXPECT_FALSE(generator.surface());

  SubSurface skylight(skylightVertices, model);
  EXPECT_FALSE(generator.setSurface(skylight));
  EXPECT_FALSE(generator.surface());

  Surface roof(roofVertices, model);
  EXPECT_TRUE(generator.setSurface(roof));
  ASSERT_TRUE(generator.surface());
  EXPECT_EQ(roof, generator.surface().get());

  Model otherModel;
  Surface otherRoof(roofVertices, otherModel);
  EXPECT_FALSE(generator.setSurface(otherRoof));
  EXPECT_EQ(roof, generator.surface().get());

  generator.resetSurface();
  EXPECT_FALSE(generator.surface());
}
