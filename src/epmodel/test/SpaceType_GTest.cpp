/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include <gtest/gtest.h>

#include "EPModelFixture.hpp"
#include "../ModelObject/SpaceList.hpp"
#include "../ModelObject/SpaceList_Impl.hpp"
#include "../ModelObject/SpaceType.hpp"
#include "../ModelObject/SpaceType_Impl.hpp"
#include "../PlanarSurfaceGroup/Space.hpp"
#include "../PlanarSurfaceGroup/Space_Impl.hpp"

#include <utilities/idd/IddEnums.hxx>
#include <utilities/idf/IdfFile.hpp>
#include <utilities/idf/IdfObject.hpp>

using namespace openstudio::epmodel;

TEST_F(EPModelFixture, SpaceType_IsASpaceList) {
  Model model;
  SpaceType spaceType(model);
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
