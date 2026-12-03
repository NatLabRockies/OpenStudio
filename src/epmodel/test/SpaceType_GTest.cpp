/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include <gtest/gtest.h>

#include "EPModelFixture.hpp"
#include "../ModelObject/BuildingStory.hpp"
#include "../ModelObject/BuildingStory_Impl.hpp"
#include "../ModelObject/SpaceList.hpp"
#include "../ModelObject/SpaceList_Impl.hpp"
#include "../ModelObject/SpaceType.hpp"
#include "../ModelObject/SpaceType_Impl.hpp"
#include "../PlanarSurfaceGroup/Space.hpp"
#include "../PlanarSurfaceGroup/Space_Impl.hpp"

#include <utilities/idd/IddEnums.hxx>
#include <utilities/idd/Space_FieldEnums.hxx>
#include <utilities/idf/IdfFile.hpp>
#include <utilities/idf/IdfObject.hpp>

using namespace openstudio::epmodel;

TEST_F(EPModelFixture, SpaceType_IsASpaceList) {
  Model model;
  SpaceType spaceType(model);
  EXPECT_EQ("Space Type 1", spaceType.nameString());
  ASSERT_TRUE(spaceType.setName("Office"));
  EXPECT_EQ(openstudio::IddObjectType(openstudio::IddObjectType::SpaceList), spaceType.iddObject().type());
  EXPECT_TRUE(spaceType.optionalCast<SpaceList>());

  Space space(model);
  EXPECT_TRUE(spaceType.addSpace(space));
  ASSERT_EQ(1u, spaceType.spaces().size());
  EXPECT_EQ(space, spaceType.spaces().front());
}

TEST_F(EPModelFixture, SpaceType_EverySpaceListIsASpaceType) {
  Model model;
  SpaceList spaceList(model);
  ASSERT_TRUE(spaceList.setName("Plain List"));
  EXPECT_TRUE(spaceList.optionalCast<SpaceType>());

  SpaceType spaceType(model);
  EXPECT_EQ(2u, model.getConcreteModelObjects<SpaceList>().size());
  EXPECT_EQ(2u, model.getConcreteModelObjects<SpaceType>().size());

  openstudio::IdfFile idf(openstudio::IddFileType::EnergyPlus);
  openstudio::IdfObject zone(openstudio::IddObjectType::Zone);
  ASSERT_TRUE(zone.setName("Loaded Zone"));
  idf.addObject(zone);
  openstudio::IdfObject space(openstudio::IddObjectType::Space);
  ASSERT_TRUE(space.setName("Loaded Space"));
  ASSERT_TRUE(space.setString(1, "Loaded Zone"));
  idf.addObject(space);
  openstudio::IdfObject loadedList(openstudio::IddObjectType::SpaceList);
  ASSERT_TRUE(loadedList.setName("Loaded List"));
  ASSERT_TRUE(loadedList.setString(1, "Loaded Space"));
  idf.addObject(loadedList);

  Model loadedModel(idf);
  auto loaded = loadedModel.getConcreteModelObjectByName<SpaceType>("Loaded List");
  ASSERT_TRUE(loaded);
  EXPECT_EQ(1u, loaded->spaces().size());
}

TEST_F(EPModelFixture, SpaceType_SpaceSetSpaceType) {
  Model model;
  Space space(model);
  SpaceType office(model);
  ASSERT_TRUE(office.setName("Office"));
  SpaceType storage(model);
  ASSERT_TRUE(storage.setName("Storage"));

  EXPECT_FALSE(space.spaceType());
  EXPECT_EQ("General", space.getString(openstudio::SpaceFields::SpaceType, true).get());

  EXPECT_TRUE(space.setSpaceType(office));
  ASSERT_TRUE(space.spaceType());
  EXPECT_EQ(office, space.spaceType().get());
  EXPECT_EQ("Office", space.getString(openstudio::SpaceFields::SpaceType, true).get());
  ASSERT_EQ(1u, office.spaces().size());

  // Setting it again doesn't duplicate the entry.
  EXPECT_TRUE(space.setSpaceType(office));
  EXPECT_EQ(1u, office.spaces().size());

  // A Space has a single SpaceType: it moves out of the previous one.
  EXPECT_TRUE(space.setSpaceType(storage));
  EXPECT_EQ(storage, space.spaceType().get());
  EXPECT_TRUE(office.spaces().empty());
  EXPECT_EQ("Storage", space.getString(openstudio::SpaceFields::SpaceType, true).get());

  space.resetSpaceType();
  EXPECT_FALSE(space.spaceType());
  EXPECT_TRUE(storage.spaces().empty());
  EXPECT_EQ("General", space.getString(openstudio::SpaceFields::SpaceType, true).get());

  Model otherModel;
  SpaceType otherSpaceType(otherModel);
  EXPECT_FALSE(space.setSpaceType(otherSpaceType));
}

TEST_F(EPModelFixture, SpaceType_BuildingStoryListsAreNotSpaceTypes) {
  Model model;
  Space space(model);
  BuildingStory story(model);
  ASSERT_TRUE(space.setBuildingStory(story));
  EXPECT_FALSE(space.spaceType());

  SpaceType office(model);
  EXPECT_TRUE(space.setSpaceType(office));
  EXPECT_EQ(office, space.spaceType().get());
  // The story keeps the space.
  ASSERT_TRUE(space.buildingStory());
  EXPECT_EQ(1u, story.spaces().size());

  auto storyList = story.spaceList().cast<SpaceType>();
  EXPECT_FALSE(space.setSpaceType(storyList));
  EXPECT_EQ(office, space.spaceType().get());

  space.resetSpaceType();
  EXPECT_FALSE(space.spaceType());
  EXPECT_EQ(1u, story.spaces().size());
}

TEST_F(EPModelFixture, SpaceType_QueriesDoNotAddBuildingStories) {
  Model model;
  Space space(model);
  BuildingStory story(model);
  ASSERT_TRUE(space.setBuildingStory(story));
  ASSERT_EQ(1, model.getConcreteModelObjects<BuildingStory>().size());

  // Filtering the story's SpaceList out of the SpaceTypes must not create transient BuildingStory objects
  for (int i = 0; i < 3; ++i) {
    EXPECT_FALSE(space.spaceType());
  }
  SpaceType storyList = story.spaceList().cast<SpaceType>();
  EXPECT_FALSE(space.setSpaceType(storyList));
  EXPECT_EQ(1, model.getConcreteModelObjects<BuildingStory>().size());

  // Looking up the story reuses the existing one
  for (int i = 0; i < 3; ++i) {
    auto found = space.buildingStory();
    ASSERT_TRUE(found);
    EXPECT_EQ(story, found.get());
  }
  EXPECT_EQ(1, model.getConcreteModelObjects<BuildingStory>().size());
}

TEST_F(EPModelFixture, SpaceType_TagDisambiguatesSeveralSpaceTypes) {
  Model model;
  Space space(model);
  SpaceType office(model);
  ASSERT_TRUE(office.setName("Office"));
  SpaceType storage(model);
  ASSERT_TRUE(storage.setName("Storage"));

  // Raw IDF-like state: listed in both, tagged with the second one.
  ASSERT_TRUE(office.addSpace(space));
  ASSERT_TRUE(storage.addSpace(space));
  ASSERT_TRUE(space.setString(openstudio::SpaceFields::SpaceType, "Storage"));
  ASSERT_TRUE(space.spaceType());
  EXPECT_EQ(storage, space.spaceType().get());

  EXPECT_TRUE(office.removeSpace(space));
  EXPECT_FALSE(office.removeSpace(space));
  EXPECT_TRUE(office.spaces().empty());
}

TEST_F(EPModelFixture, SpaceType_SetSpaceTypeKeepsOtherSpaceLists) {
  Model model;
  Space space(model);
  // Ordinary SpaceLists, e.g. targeted by Lights and People: memberships, not the type of the space
  SpaceList lightsList(model);
  ASSERT_TRUE(lightsList.setName("Lights List"));
  ASSERT_TRUE(lightsList.addSpace(space));
  SpaceList peopleList(model);
  ASSERT_TRUE(peopleList.setName("People List"));
  ASSERT_TRUE(peopleList.addSpace(space));

  // The tag ("General" by default) names none of them
  EXPECT_FALSE(space.spaceType());

  SpaceType office(model);
  ASSERT_TRUE(office.setName("Office"));
  EXPECT_TRUE(space.setSpaceType(office));
  EXPECT_EQ(office, space.spaceType().get());
  EXPECT_EQ(1u, lightsList.spaces().size());
  EXPECT_EQ(1u, peopleList.spaces().size());

  SpaceType storage(model);
  ASSERT_TRUE(storage.setName("Storage"));
  EXPECT_TRUE(space.setSpaceType(storage));
  EXPECT_EQ(storage, space.spaceType().get());
  EXPECT_TRUE(office.spaces().empty());
  EXPECT_EQ(1u, lightsList.spaces().size());
  EXPECT_EQ(1u, peopleList.spaces().size());

  space.resetSpaceType();
  EXPECT_FALSE(space.spaceType());
  EXPECT_TRUE(storage.spaces().empty());
  EXPECT_EQ(1u, lightsList.spaces().size());
  EXPECT_EQ(1u, peopleList.spaces().size());

  // An existing membership can become the SpaceType, and resetting it only removes that one
  EXPECT_TRUE(space.setSpaceType(lightsList.cast<SpaceType>()));
  EXPECT_EQ(lightsList.cast<SpaceType>(), space.spaceType().get());
  EXPECT_EQ(1u, lightsList.spaces().size());
  space.resetSpaceType();
  EXPECT_TRUE(lightsList.spaces().empty());
  EXPECT_EQ(1u, peopleList.spaces().size());
}

TEST_F(EPModelFixture, SpaceType_BuildingStoryNameIsItsSpaceListName) {
  Model model;
  BuildingStory story(model);
  EXPECT_EQ("Building Story 1", story.nameString());
  EXPECT_EQ("Building Story 1", story.spaceList().nameString());

  BuildingStory story2(model);
  EXPECT_EQ("Building Story 2", story2.nameString());
  EXPECT_EQ("Building Story 2", story2.spaceList().nameString());

  // setName renames the SpaceList, which is what EnergyPlus sees
  ASSERT_TRUE(story.setName("Level 1"));
  EXPECT_EQ("Level 1", story.nameString());
  EXPECT_EQ("Level 1", story.spaceList().nameString());

  // A story found from its SpaceList takes the SpaceList name, without renaming it
  Space space(model);
  ASSERT_TRUE(space.setBuildingStory(story));
  auto found = space.buildingStory();
  ASSERT_TRUE(found);
  EXPECT_EQ("Level 1", found->nameString());
  EXPECT_EQ("Level 1", story.spaceList().nameString());
}
