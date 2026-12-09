/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include <gtest/gtest.h>

#include "EPModelFixture.hpp"
#include "../ModelObject/FoundationKiva.hpp"
#include "../ModelObject/FoundationKiva_Impl.hpp"
#include "../ModelObject/FoundationKivaSettings.hpp"
#include "../ModelObject/FoundationKivaSettings_Impl.hpp"
#include "../ModelObject/SurfacePropertyExposedFoundationPerimeter.hpp"
#include "../ModelObject/SurfacePropertyExposedFoundationPerimeter_Impl.hpp"
#include "../LayeredConstruction/Construction.hpp"
#include "../LayeredConstruction/Construction_Impl.hpp"
#include "../OpaqueMaterial/StandardOpaqueMaterial.hpp"
#include "../OpaqueMaterial/StandardOpaqueMaterial_Impl.hpp"
#include "../PlanarSurface/Surface.hpp"
#include "../PlanarSurface/Surface_Impl.hpp"

#include <utilities/core/Exception.hpp>
#include <utilities/idd/IddEnums.hxx>
#include <utilities/idf/IdfFile.hpp>
#include <utilities/idf/IdfObject.hpp>

#include <sstream>

using namespace openstudio::epmodel;

TEST_F(EPModelFixture, FoundationKiva_DefaultConstructor) {
  Model model;
  FoundationKiva foundationKiva(model);
  EXPECT_EQ(FoundationKiva::iddObjectType(), foundationKiva.iddObject().type());
}

TEST_F(EPModelFixture, FoundationKiva_ScalarAccessors_RoundTrip) {
  Model model;
  FoundationKiva foundationKiva(model);

  EXPECT_TRUE(foundationKiva.setInitialIndoorAirTemperature(21.25));
  ASSERT_TRUE(foundationKiva.initialIndoorAirTemperature());
  EXPECT_DOUBLE_EQ(21.25, *foundationKiva.initialIndoorAirTemperature());

  EXPECT_TRUE(foundationKiva.setInteriorHorizontalInsulationDepth(0.31));
  EXPECT_DOUBLE_EQ(0.31, foundationKiva.interiorHorizontalInsulationDepth());
  EXPECT_FALSE(foundationKiva.isInteriorHorizontalInsulationDepthDefaulted());
  foundationKiva.resetInteriorHorizontalInsulationDepth();
  EXPECT_TRUE(foundationKiva.isInteriorHorizontalInsulationDepthDefaulted());

  EXPECT_TRUE(foundationKiva.setInteriorHorizontalInsulationWidth(1.23));
  ASSERT_TRUE(foundationKiva.interiorHorizontalInsulationWidth());
  EXPECT_DOUBLE_EQ(1.23, *foundationKiva.interiorHorizontalInsulationWidth());

  EXPECT_TRUE(foundationKiva.setInteriorVerticalInsulationDepth(0.12));
  ASSERT_TRUE(foundationKiva.interiorVerticalInsulationDepth());
  EXPECT_DOUBLE_EQ(0.12, *foundationKiva.interiorVerticalInsulationDepth());

  EXPECT_TRUE(foundationKiva.setExteriorHorizontalInsulationDepth(0.22));
  ASSERT_TRUE(foundationKiva.exteriorHorizontalInsulationDepth());
  EXPECT_DOUBLE_EQ(0.22, *foundationKiva.exteriorHorizontalInsulationDepth());

  EXPECT_TRUE(foundationKiva.setExteriorHorizontalInsulationWidth(1.5));
  EXPECT_DOUBLE_EQ(1.5, foundationKiva.exteriorHorizontalInsulationWidth());
  EXPECT_FALSE(foundationKiva.isExteriorHorizontalInsulationWidthDefaulted());
  foundationKiva.resetExteriorHorizontalInsulationWidth();
  EXPECT_TRUE(foundationKiva.isExteriorHorizontalInsulationWidthDefaulted());

  EXPECT_TRUE(foundationKiva.setExteriorVerticalInsulationDepth(0.19));
  ASSERT_TRUE(foundationKiva.exteriorVerticalInsulationDepth());
  EXPECT_DOUBLE_EQ(0.19, *foundationKiva.exteriorVerticalInsulationDepth());

  EXPECT_TRUE(foundationKiva.setWallHeightAboveGrade(0.45));
  EXPECT_DOUBLE_EQ(0.45, foundationKiva.wallHeightAboveGrade());
  EXPECT_FALSE(foundationKiva.isWallHeightAboveGradeDefaulted());
  foundationKiva.resetWallHeightAboveGrade();
  EXPECT_TRUE(foundationKiva.isWallHeightAboveGradeDefaulted());

  EXPECT_TRUE(foundationKiva.setWallDepthBelowSlab(0.52));
  EXPECT_DOUBLE_EQ(0.52, foundationKiva.wallDepthBelowSlab());
  EXPECT_FALSE(foundationKiva.isWallDepthBelowSlabDefaulted());
  foundationKiva.resetWallDepthBelowSlab();
  EXPECT_TRUE(foundationKiva.isWallDepthBelowSlabDefaulted());

  EXPECT_TRUE(foundationKiva.setFootingDepth(0.41));
  EXPECT_DOUBLE_EQ(0.41, foundationKiva.footingDepth());
  EXPECT_FALSE(foundationKiva.isFootingDepthDefaulted());
  foundationKiva.resetFootingDepth();
  EXPECT_TRUE(foundationKiva.isFootingDepthDefaulted());
}

TEST_F(EPModelFixture, FoundationKivaSettings_DefaultConstructor) {
  Model model;
  auto foundationKivaSettings = model.getUniqueModelObject<FoundationKivaSettings>();
  EXPECT_EQ(FoundationKivaSettings::iddObjectType(), foundationKivaSettings.iddObject().type());
}

TEST_F(EPModelFixture, FoundationKivaSettings_ScalarAccessors_RoundTrip) {
  Model model;
  auto foundationKivaSettings = model.getUniqueModelObject<FoundationKivaSettings>();

  EXPECT_TRUE(foundationKivaSettings.setSoilConductivity(1.75));
  EXPECT_DOUBLE_EQ(1.75, foundationKivaSettings.soilConductivity());
  EXPECT_FALSE(foundationKivaSettings.isSoilConductivityDefaulted());
  foundationKivaSettings.resetSoilConductivity();
  EXPECT_TRUE(foundationKivaSettings.isSoilConductivityDefaulted());

  EXPECT_TRUE(foundationKivaSettings.setSoilDensity(1850.0));
  EXPECT_DOUBLE_EQ(1850.0, foundationKivaSettings.soilDensity());
  EXPECT_FALSE(foundationKivaSettings.isSoilDensityDefaulted());
  foundationKivaSettings.resetSoilDensity();
  EXPECT_TRUE(foundationKivaSettings.isSoilDensityDefaulted());

  EXPECT_TRUE(foundationKivaSettings.setSoilSpecificHeat(400.0));
  EXPECT_DOUBLE_EQ(400.0, foundationKivaSettings.soilSpecificHeat());
  EXPECT_FALSE(foundationKivaSettings.isSoilSpecificHeatDefaulted());
  foundationKivaSettings.resetSoilSpecificHeat();
  EXPECT_TRUE(foundationKivaSettings.isSoilSpecificHeatDefaulted());

  EXPECT_TRUE(foundationKivaSettings.setGroundSolarAbsorptivity(0.95));
  EXPECT_DOUBLE_EQ(0.95, foundationKivaSettings.groundSolarAbsorptivity());
  EXPECT_FALSE(foundationKivaSettings.isGroundSolarAbsorptivityDefaulted());
  foundationKivaSettings.resetGroundSolarAbsorptivity();
  EXPECT_TRUE(foundationKivaSettings.isGroundSolarAbsorptivityDefaulted());

  EXPECT_TRUE(foundationKivaSettings.setGroundThermalAbsorptivity(0.85));
  EXPECT_DOUBLE_EQ(0.85, foundationKivaSettings.groundThermalAbsorptivity());
  EXPECT_FALSE(foundationKivaSettings.isGroundThermalAbsorptivityDefaulted());
  foundationKivaSettings.resetGroundThermalAbsorptivity();
  EXPECT_TRUE(foundationKivaSettings.isGroundThermalAbsorptivityDefaulted());

  EXPECT_TRUE(foundationKivaSettings.setGroundSurfaceRoughness(0.06));
  EXPECT_DOUBLE_EQ(0.06, foundationKivaSettings.groundSurfaceRoughness());
  EXPECT_FALSE(foundationKivaSettings.isGroundSurfaceRoughnessDefaulted());
  foundationKivaSettings.resetGroundSurfaceRoughness();
  EXPECT_TRUE(foundationKivaSettings.isGroundSurfaceRoughnessDefaulted());

  EXPECT_TRUE(foundationKivaSettings.setFarFieldWidth(50.0));
  EXPECT_DOUBLE_EQ(50.0, foundationKivaSettings.farFieldWidth());
  EXPECT_FALSE(foundationKivaSettings.isFarFieldWidthDefaulted());
  foundationKivaSettings.resetFarFieldWidth();
  EXPECT_TRUE(foundationKivaSettings.isFarFieldWidthDefaulted());

  EXPECT_TRUE(foundationKivaSettings.setDeepGroundBoundaryCondition("GroundWater"));
  EXPECT_EQ("GroundWater", foundationKivaSettings.deepGroundBoundaryCondition());
  EXPECT_FALSE(foundationKivaSettings.isDeepGroundBoundaryConditionAutoselected());
  foundationKivaSettings.resetDeepGroundBoundaryCondition();
  EXPECT_TRUE(foundationKivaSettings.isDeepGroundBoundaryConditionAutoselected());

  EXPECT_TRUE(foundationKivaSettings.setDeepGroundDepth(45.0));
  ASSERT_TRUE(foundationKivaSettings.deepGroundDepth());
  EXPECT_DOUBLE_EQ(45.0, *foundationKivaSettings.deepGroundDepth());
  EXPECT_FALSE(foundationKivaSettings.isDeepGroundDepthAutocalculated());
  foundationKivaSettings.autocalculateDeepGroundDepth();
  EXPECT_TRUE(foundationKivaSettings.isDeepGroundDepthAutocalculated());

  EXPECT_TRUE(foundationKivaSettings.setMinimumCellDimension(0.03));
  EXPECT_DOUBLE_EQ(0.03, foundationKivaSettings.minimumCellDimension());
  EXPECT_FALSE(foundationKivaSettings.isMinimumCellDimensionDefaulted());
  foundationKivaSettings.resetMinimumCellDimension();
  EXPECT_TRUE(foundationKivaSettings.isMinimumCellDimensionDefaulted());

  EXPECT_TRUE(foundationKivaSettings.setMaximumCellGrowthCoefficient(1.3));
  EXPECT_DOUBLE_EQ(1.3, foundationKivaSettings.maximumCellGrowthCoefficient());
  EXPECT_FALSE(foundationKivaSettings.isMaximumCellGrowthCoefficientDefaulted());
  foundationKivaSettings.resetMaximumCellGrowthCoefficient();
  EXPECT_TRUE(foundationKivaSettings.isMaximumCellGrowthCoefficientDefaulted());

  EXPECT_TRUE(foundationKivaSettings.setSimulationTimestep("Timestep"));
  EXPECT_EQ("Timestep", foundationKivaSettings.simulationTimestep());
  EXPECT_FALSE(foundationKivaSettings.isSimulationTimestepDefaulted());
  foundationKivaSettings.resetSimulationTimestep();
  EXPECT_TRUE(foundationKivaSettings.isSimulationTimestepDefaulted());
}

TEST_F(EPModelFixture, FoundationKiva_MaterialAccessors) {
  Model model;
  FoundationKiva kiva(model);
  StandardOpaqueMaterial interiorHorizontal(model);
  StandardOpaqueMaterial interiorVertical(model);
  StandardOpaqueMaterial exteriorHorizontal(model);
  StandardOpaqueMaterial exteriorVertical(model);
  StandardOpaqueMaterial footing(model);
  Construction footingWall(model);

  EXPECT_FALSE(kiva.interiorHorizontalInsulationMaterial());
  EXPECT_TRUE(kiva.setInteriorHorizontalInsulationMaterial(interiorHorizontal));
  ASSERT_TRUE(kiva.interiorHorizontalInsulationMaterial());
  EXPECT_EQ(interiorHorizontal, *kiva.interiorHorizontalInsulationMaterial());
  kiva.resetInteriorHorizontalInsulationMaterial();
  EXPECT_FALSE(kiva.interiorHorizontalInsulationMaterial());

  EXPECT_FALSE(kiva.interiorVerticalInsulationMaterial());
  EXPECT_TRUE(kiva.setInteriorVerticalInsulationMaterial(interiorVertical));
  ASSERT_TRUE(kiva.interiorVerticalInsulationMaterial());
  EXPECT_EQ(interiorVertical, *kiva.interiorVerticalInsulationMaterial());
  kiva.resetInteriorVerticalInsulationMaterial();
  EXPECT_FALSE(kiva.interiorVerticalInsulationMaterial());

  EXPECT_FALSE(kiva.exteriorHorizontalInsulationMaterial());
  EXPECT_TRUE(kiva.setExteriorHorizontalInsulationMaterial(exteriorHorizontal));
  ASSERT_TRUE(kiva.exteriorHorizontalInsulationMaterial());
  EXPECT_EQ(exteriorHorizontal, *kiva.exteriorHorizontalInsulationMaterial());
  kiva.resetExteriorHorizontalInsulationMaterial();
  EXPECT_FALSE(kiva.exteriorHorizontalInsulationMaterial());

  EXPECT_FALSE(kiva.exteriorVerticalInsulationMaterial());
  EXPECT_TRUE(kiva.setExteriorVerticalInsulationMaterial(exteriorVertical));
  ASSERT_TRUE(kiva.exteriorVerticalInsulationMaterial());
  EXPECT_EQ(exteriorVertical, *kiva.exteriorVerticalInsulationMaterial());
  kiva.resetExteriorVerticalInsulationMaterial();
  EXPECT_FALSE(kiva.exteriorVerticalInsulationMaterial());

  EXPECT_FALSE(kiva.footingMaterial());
  EXPECT_TRUE(kiva.setFootingMaterial(footing));
  ASSERT_TRUE(kiva.footingMaterial());
  EXPECT_EQ(footing, *kiva.footingMaterial());
  kiva.resetFootingMaterial();
  EXPECT_FALSE(kiva.footingMaterial());

  EXPECT_FALSE(kiva.footingWallConstruction());
  EXPECT_TRUE(kiva.setFootingWallConstruction(footingWall));
  ASSERT_TRUE(kiva.footingWallConstruction());
  EXPECT_EQ(footingWall, *kiva.footingWallConstruction());
  kiva.resetFootingWallConstruction();
  EXPECT_FALSE(kiva.footingWallConstruction());

  // A Material from another model is rejected and leaves the field unset
  Model otherModel;
  StandardOpaqueMaterial otherMaterial(otherModel);
  EXPECT_FALSE(kiva.setInteriorHorizontalInsulationMaterial(otherMaterial));
  EXPECT_FALSE(kiva.interiorHorizontalInsulationMaterial());
}

TEST_F(EPModelFixture, FoundationKiva_CustomBlocks) {
  Model model;
  FoundationKiva kiva(model);
  StandardOpaqueMaterial material(model);

  EXPECT_EQ(0u, kiva.numberofCustomBlocks());
  EXPECT_TRUE(kiva.customBlocks().empty());

  const std::vector<double> depths{0.5, 1, 1.5, 2.5, 3.5, 4, 10, 20, 25.000001, 99.99999};
  for (unsigned i = 0; i < depths.size(); ++i) {
    EXPECT_TRUE(kiva.addCustomBlock(material, depths[i], i + 0.25, -1.0 * i));
    EXPECT_EQ(i + 1, kiva.numberofCustomBlocks());
  }

  // Only 10 custom blocks are allowed
  EXPECT_FALSE(kiva.addCustomBlock(material, 1, 1, 1));
  EXPECT_EQ(10u, kiva.numberofCustomBlocks());

  kiva.removeCustomBlock(8);
  kiva.removeCustomBlock(3);
  EXPECT_EQ(8u, kiva.numberofCustomBlocks());

  // The remaining blocks keep their order and values
  std::vector<CustomBlock> customBlocks = kiva.customBlocks();
  ASSERT_EQ(8u, customBlocks.size());
  const std::vector<double> remainingDepths{0.5, 1, 1.5, 3.5, 4, 10, 20, 99.99999};
  for (unsigned i = 0; i < remainingDepths.size(); ++i) {
    EXPECT_DOUBLE_EQ(remainingDepths[i], customBlocks[i].depth());
    EXPECT_EQ(material, customBlocks[i].material());
  }
  EXPECT_DOUBLE_EQ(4.25, customBlocks[3].xPosition());
  EXPECT_DOUBLE_EQ(-4.0, customBlocks[3].zPosition());

  // Out of range removal does nothing
  kiva.removeCustomBlock(8);
  kiva.removeCustomBlock(-1);
  EXPECT_EQ(8u, kiva.numberofCustomBlocks());

  kiva.removeAllCustomBlocks();
  EXPECT_EQ(0u, kiva.numberofCustomBlocks());
  kiva.removeCustomBlock(0);
  EXPECT_EQ(0u, kiva.numberofCustomBlocks());

  CustomBlock customBlock(material, 0.5, 1, -1);
  EXPECT_TRUE(kiva.addCustomBlock(customBlock));
  EXPECT_EQ(1u, kiva.numberofCustomBlocks());

  std::stringstream ss;
  ss << customBlock;
  EXPECT_EQ("material name=" + material.nameString() + ", depth=0.5, x position=1, z position=-1", ss.str());

  // addCustomBlocks adds all of them, or none if that would make more than 10
  std::vector<CustomBlock> nine(9, customBlock);
  EXPECT_TRUE(kiva.addCustomBlocks(nine));
  EXPECT_EQ(10u, kiva.numberofCustomBlocks());
  kiva.removeAllCustomBlocks();
  EXPECT_TRUE(kiva.addCustomBlocks(nine));
  EXPECT_FALSE(kiva.addCustomBlocks({customBlock, customBlock}));
  EXPECT_EQ(9u, kiva.numberofCustomBlocks());

  // A negative depth throws
  EXPECT_THROW(CustomBlock(material, -0.1, 0, 0), openstudio::Exception);
  EXPECT_THROW(kiva.addCustomBlock(material, -0.1, 0, 0), openstudio::Exception);
  EXPECT_EQ(9u, kiva.numberofCustomBlocks());

  // A depth of 0, which the IDD rejects, fails without leaving a row behind
  EXPECT_FALSE(kiva.addCustomBlock(material, 0.0, 0, 0));
  EXPECT_EQ(9u, kiva.numberofCustomBlocks());
  EXPECT_EQ(9u, kiva.customBlocks().size());

  // A Material from another model is rejected without leaving a row behind
  Model otherModel;
  StandardOpaqueMaterial otherMaterial(otherModel);
  EXPECT_FALSE(kiva.addCustomBlock(otherMaterial, 0.5, 1, -1));
  EXPECT_EQ(9u, kiva.numberofCustomBlocks());

  // addCustomBlocks adds none of the blocks if one of them fails
  kiva.removeAllCustomBlocks();
  EXPECT_FALSE(kiva.addCustomBlocks({customBlock, CustomBlock(otherMaterial, 0.5, 1, -1), customBlock}));
  EXPECT_EQ(0u, kiva.numberofCustomBlocks());
}

TEST_F(EPModelFixture, FoundationKiva_AdjacentFoundation) {
  Model model;
  Surface surface({{0, 2, 0}, {0, 0, 0}, {1, 0, 0}}, model);
  FoundationKiva kiva(model);
  EXPECT_TRUE(kiva.surfaces().empty());
  EXPECT_FALSE(surface.adjacentFoundation());

  EXPECT_TRUE(surface.setAdjacentFoundation(kiva));
  EXPECT_EQ("Foundation", surface.outsideBoundaryCondition());
  EXPECT_EQ("NoSun", surface.sunExposure());
  EXPECT_EQ("NoWind", surface.windExposure());
  ASSERT_TRUE(surface.adjacentFoundation());
  EXPECT_EQ(kiva, *surface.adjacentFoundation());
  ASSERT_EQ(1u, kiva.surfaces().size());
  EXPECT_EQ(surface, kiva.surfaces().front());

  // A boundary condition that is not valid fails and keeps the foundation
  EXPECT_FALSE(surface.setOutsideBoundaryCondition("NotABoundaryCondition"));
  EXPECT_EQ("Foundation", surface.outsideBoundaryCondition());
  EXPECT_TRUE(surface.adjacentFoundation());

  // Like Model, resetting assigns the default boundary condition
  surface.resetAdjacentFoundation();
  EXPECT_EQ("Outdoors", surface.outsideBoundaryCondition());
  EXPECT_FALSE(surface.adjacentFoundation());
  EXPECT_TRUE(kiva.surfaces().empty());

  // Another boundary condition clears the foundation, which EnergyPlus would otherwise read as the boundary object
  EXPECT_TRUE(surface.setAdjacentFoundation(kiva));
  EXPECT_TRUE(surface.setOutsideBoundaryCondition("Outdoors"));
  EXPECT_FALSE(surface.adjacentFoundation());
  EXPECT_TRUE(kiva.surfaces().empty());

  // A foundation from another model is rejected
  Model otherModel;
  FoundationKiva otherKiva(otherModel);
  EXPECT_FALSE(surface.setAdjacentFoundation(otherKiva));
  EXPECT_EQ("Outdoors", surface.outsideBoundaryCondition());
  EXPECT_FALSE(surface.adjacentFoundation());
}

TEST_F(EPModelFixture, FoundationKiva_AdjacentFoundationUnmatchesAdjacentSurface) {
  Model model;
  Surface surface({{0, 0, 1}, {0, 0, 0}, {1, 0, 0}, {1, 0, 1}}, model);
  Surface otherSurface({{1, 0, 1}, {1, 0, 0}, {0, 0, 0}, {0, 0, 1}}, model);
  ASSERT_TRUE(surface.setAdjacentSurface(otherSurface));
  ASSERT_TRUE(otherSurface.adjacentSurface());

  FoundationKiva kiva(model);
  EXPECT_TRUE(surface.setAdjacentFoundation(kiva));
  EXPECT_FALSE(surface.adjacentSurface());
  EXPECT_FALSE(otherSurface.adjacentSurface());
  EXPECT_NE("Surface", otherSurface.outsideBoundaryCondition());
  ASSERT_TRUE(surface.adjacentFoundation());
  EXPECT_EQ(kiva, *surface.adjacentFoundation());
}

TEST_F(EPModelFixture, FoundationKiva_ExposedFoundationPerimeter) {
  Model model;
  Surface surface({{1, 0, 0}, {0, 0, 0}, {0, 2, 0}}, model);
  EXPECT_FALSE(surface.surfacePropertyExposedFoundationPerimeter());

  auto perimeter = surface.createSurfacePropertyExposedFoundationPerimeter("TotalExposedPerimeter", 12.5);
  ASSERT_TRUE(perimeter);
  EXPECT_EQ(surface, perimeter->surface());
  EXPECT_EQ("TotalExposedPerimeter", perimeter->exposedPerimeterCalculationMethod());
  ASSERT_TRUE(perimeter->totalExposedPerimeter());
  EXPECT_DOUBLE_EQ(12.5, *perimeter->totalExposedPerimeter());
  ASSERT_TRUE(surface.surfacePropertyExposedFoundationPerimeter());
  EXPECT_EQ(*perimeter, *surface.surfacePropertyExposedFoundationPerimeter());

  // Only one per surface
  EXPECT_FALSE(surface.createSurfacePropertyExposedFoundationPerimeter("TotalExposedPerimeter", 1.0));
  const auto numPerimeters = model.getConcreteModelObjects<SurfacePropertyExposedFoundationPerimeter>().size();
  EXPECT_THROW(SurfacePropertyExposedFoundationPerimeter(surface, "TotalExposedPerimeter", 1.0), openstudio::Exception);
  EXPECT_EQ(numPerimeters, model.getConcreteModelObjects<SurfacePropertyExposedFoundationPerimeter>().size());

  surface.resetSurfacePropertyExposedFoundationPerimeter();
  EXPECT_FALSE(surface.surfacePropertyExposedFoundationPerimeter());
  EXPECT_TRUE(model.getConcreteModelObjects<SurfacePropertyExposedFoundationPerimeter>().empty());

  SurfacePropertyExposedFoundationPerimeter fraction(surface, "ExposedPerimeterFraction", 0.75);
  EXPECT_EQ("ExposedPerimeterFraction", fraction.exposedPerimeterCalculationMethod());
  EXPECT_DOUBLE_EQ(0.75, fraction.exposedPerimeterFraction());
  EXPECT_EQ(surface, fraction.surface());

  // The model-only constructor leaves the Surface unset
  SurfacePropertyExposedFoundationPerimeter unattached(model);
  EXPECT_THROW(unattached.surface(), openstudio::Exception);
}

TEST_F(EPModelFixture, FoundationKiva_SaveLoad) {
  Model model;
  Surface surface({{1, 0, 0}, {0, 0, 0}, {0, 2, 0}}, model);
  surface.setName("Slab");
  FoundationKiva kiva(model);
  kiva.setName("Kiva");
  StandardOpaqueMaterial insulation(model);
  insulation.setName("Insulation");
  StandardOpaqueMaterial block(model);
  block.setName("Block");
  EXPECT_TRUE(kiva.setInteriorHorizontalInsulationMaterial(insulation));
  EXPECT_TRUE(kiva.addCustomBlock(block, 0.2, 0.1, -0.3));
  EXPECT_TRUE(surface.setAdjacentFoundation(kiva));
  EXPECT_TRUE(surface.createSurfacePropertyExposedFoundationPerimeter("TotalExposedPerimeter", 8.0));

  Model loaded(model.toIdfFile());
  auto loadedSurface = loaded.getConcreteModelObjectByName<Surface>("Slab");
  auto loadedKiva = loaded.getConcreteModelObjectByName<FoundationKiva>("Kiva");
  ASSERT_TRUE(loadedSurface);
  ASSERT_TRUE(loadedKiva);

  EXPECT_EQ("Foundation", loadedSurface->outsideBoundaryCondition());
  ASSERT_TRUE(loadedSurface->adjacentFoundation());
  EXPECT_EQ(*loadedKiva, *loadedSurface->adjacentFoundation());
  ASSERT_TRUE(loadedSurface->surfacePropertyExposedFoundationPerimeter());
  EXPECT_EQ(*loadedSurface, loadedSurface->surfacePropertyExposedFoundationPerimeter()->surface());

  ASSERT_TRUE(loadedKiva->interiorHorizontalInsulationMaterial());
  EXPECT_EQ("Insulation", loadedKiva->interiorHorizontalInsulationMaterial()->nameString());
  std::vector<CustomBlock> customBlocks = loadedKiva->customBlocks();
  ASSERT_EQ(1u, customBlocks.size());
  EXPECT_EQ("Block", customBlocks.front().material().nameString());
  EXPECT_DOUBLE_EQ(0.2, customBlocks.front().depth());
  EXPECT_DOUBLE_EQ(0.1, customBlocks.front().xPosition());
  EXPECT_DOUBLE_EQ(-0.3, customBlocks.front().zPosition());
}
