/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include <gtest/gtest.h>

#include "EPModelFixture.hpp"
#include "../PlanarSurfaceGroup/Space.hpp"
#include "../PlanarSurfaceGroup/Space_Impl.hpp"
#include "../ModelObject/SpaceType.hpp"
#include "../ModelObject/SpaceType_Impl.hpp"
#include "../SpaceLoad/Lights.hpp"
#include "../SpaceLoad/SpaceInfiltrationDesignFlowRate.hpp"
#include "../SpaceLoad/SpaceInfiltrationEffectiveLeakageArea.hpp"
#include "../SpaceLoadDefinition/ElectricEquipmentITEAirCooledDefinition.hpp"
#include "../SpaceLoadDefinition/LightsDefinition.hpp"
#include "../SpaceLoadInstance/ElectricEquipmentITEAirCooledInstance.hpp"
#include "../SpaceLoadInstance/LightsInstance.hpp"
#include "../SpaceLoadInstance/LightsInstance_Impl.hpp"

#include <utilities/core/Filesystem.hpp>
#include <utilities/core/UUID.hpp>

#include <utility>

using namespace openstudio::epmodel;

namespace {

class ScopedFileRemoval
{
 public:
  explicit ScopedFileRemoval(openstudio::path path) : m_path(std::move(path)) {}

  ~ScopedFileRemoval() {
    boost::system::error_code error;
    boost::filesystem::remove(m_path, error);
  }

 private:
  openstudio::path m_path;
};

}  // namespace

TEST_F(EPModelFixture, SpaceLoad_SpaceTypeReplacesSpace) {
  Model model;
  Space space(model);
  SpaceType spaceType(model);
  LightsDefinition definition(model);
  LightsInstance instance(definition);

  EXPECT_FALSE(instance.spaceType());

  EXPECT_TRUE(instance.setSpaceType(spaceType));
  ASSERT_TRUE(instance.spaceType());
  EXPECT_EQ(spaceType, instance.spaceType().get());
  EXPECT_FALSE(instance.space());

  // A load has a single parent: setting one replaces the other.
  EXPECT_TRUE(instance.setSpace(space));
  EXPECT_EQ(space, instance.space().get());
  EXPECT_FALSE(instance.spaceType());

  EXPECT_TRUE(instance.setSpaceType(spaceType));
  EXPECT_FALSE(instance.space());
  instance.resetSpaceType();
  EXPECT_FALSE(instance.spaceType());
  EXPECT_FALSE(instance.space());

  Model otherModel;
  SpaceType otherSpaceType(otherModel);
  EXPECT_FALSE(instance.setSpaceType(otherSpaceType));
  EXPECT_FALSE(instance.spaceType());
}

TEST_F(EPModelFixture, SpaceLoad_SpaceTypeOnlyWhereSpaceListIsAccepted) {
  Model model;
  SpaceType spaceType(model);

  // Zone or ZoneList or Space or SpaceList Name
  Lights legacyLights(model);
  EXPECT_TRUE(legacyLights.setSpaceType(spaceType));
  SpaceInfiltrationDesignFlowRate designFlowRate(model);
  EXPECT_TRUE(designFlowRate.setSpaceType(spaceType));

  // Zone or Space Name
  SpaceInfiltrationEffectiveLeakageArea leakageArea(model);
  EXPECT_FALSE(leakageArea.setSpaceType(spaceType));
  EXPECT_FALSE(leakageArea.spaceType());
  ElectricEquipmentITEAirCooledDefinition iteDefinition(model);
  ElectricEquipmentITEAirCooledInstance ite(iteDefinition);
  EXPECT_FALSE(ite.setSpaceType(spaceType));
  EXPECT_FALSE(ite.spaceType());
}

TEST_F(EPModelFixture, SpaceLoad_SpaceTypeSurvivesSaveLoad) {
  const auto idfPath =
    openstudio::tempDir() / openstudio::toPath("epmodel-spaceload-spacetype-" + openstudio::removeBraces(openstudio::createUUID()) + ".idf");
  const ScopedFileRemoval removeIdf(idfPath);

  Model model;
  SpaceType spaceType(model);
  ASSERT_TRUE(spaceType.setName("Office Spaces"));
  LightsDefinition definition(model);
  LightsInstance instance(definition);
  ASSERT_TRUE(instance.setName("Office Lights"));
  ASSERT_TRUE(instance.setSpaceType(spaceType));
  ASSERT_TRUE(model.save(idfPath, true));

  auto loadedModel = Model::load(idfPath);
  ASSERT_TRUE(loadedModel);
  auto loadedInstance = loadedModel->getConcreteModelObjectByName<LightsInstance>("Office Lights");
  ASSERT_TRUE(loadedInstance);
  ASSERT_TRUE(loadedInstance->spaceType());
  EXPECT_EQ("Office Spaces", loadedInstance->spaceType()->nameString());
}
