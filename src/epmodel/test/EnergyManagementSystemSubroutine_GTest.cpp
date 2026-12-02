/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include <gtest/gtest.h>

#include "EPModelFixture.hpp"
#include "../ModelObject/EnergyManagementSystemSubroutine_Impl.hpp"
#include "../ModelObject/EnergyManagementSystemSubroutine.hpp"
#include "../ModelObject/EnergyManagementSystemMeteredOutputVariable.hpp"

#include <string>
#include <vector>

#include <utilities/idf/IdfFile.hpp>

using namespace openstudio::epmodel;

TEST_F(EPModelFixture, EnergyManagementSystemSubroutine_DefaultConstructor) {
  Model model;
  EnergyManagementSystemSubroutine emsSubroutine(model);
  EXPECT_EQ(EnergyManagementSystemSubroutine::iddObjectType(), emsSubroutine.iddObject().type());
}

TEST_F(EPModelFixture, EnergyManagementSystemSubroutine_ScalarAccessors_RoundTrip) {
  Model model;
  EnergyManagementSystemSubroutine emsSubroutine(model);

  EXPECT_TRUE(emsSubroutine.setName("EMS Subroutine"));
  EXPECT_EQ("EMS_Subroutine", emsSubroutine.nameString());
}

TEST_F(EPModelFixture, EnergyManagementSystemSubroutine_AddLine) {
  Model model;
  EnergyManagementSystemSubroutine emsSubroutine(model);
  EXPECT_TRUE(emsSubroutine.lines().empty());

  // Leading/trailing whitespace, commas and CR/LF are removed; the text after '!' is kept as the comment.
  EXPECT_TRUE(emsSubroutine.addLine("   SET mult = OATdb_Sensor / 15.0, !- This is nonsense\r\n"));
  EXPECT_TRUE(emsSubroutine.addLine("   SET Fan_Actuator = 250 * mult, !- More nonsense\r\n"));
  EXPECT_TRUE(emsSubroutine.addLine("SET a = 1"));

  const std::vector<std::string> expected{
    "SET mult = OATdb_Sensor / 15.0 !- This is nonsense\n",
    "SET Fan_Actuator = 250 * mult !- More nonsense\n",
    "SET a = 1\n",
  };
  EXPECT_EQ(expected, emsSubroutine.lines());
  EXPECT_EQ(expected[0] + expected[1] + expected[2], emsSubroutine.body());

  // The lines survive an IDF round trip, comments included.
  Model reloaded(model.toIdfFile());
  const auto reloadedSubroutines = reloaded.getConcreteModelObjects<EnergyManagementSystemSubroutine>();
  ASSERT_EQ(1u, reloadedSubroutines.size());
  EXPECT_EQ(expected, reloadedSubroutines.front().lines());
}

TEST_F(EPModelFixture, EnergyManagementSystemSubroutine_SetLines) {
  Model model;
  EnergyManagementSystemSubroutine emsSubroutine(model);
  EXPECT_TRUE(emsSubroutine.addLine("SET old = 0"));

  EXPECT_FALSE(emsSubroutine.setLines({}));
  EXPECT_EQ(1u, emsSubroutine.lines().size());

  // setLines replaces the existing lines, and each line goes through addLine.
  EXPECT_TRUE(emsSubroutine.setLines({"SET mult = OATdb_Sensor / 15.0 !- This is nonsense\r\n", "SET Fan_Actuator = 250 * mult\n"}));
  const std::vector<std::string> expected{
    "SET mult = OATdb_Sensor / 15.0 !- This is nonsense\n",
    "SET Fan_Actuator = 250 * mult\n",
  };
  EXPECT_EQ(expected, emsSubroutine.lines());

  // Lines returned by lines() can be fed back unchanged.
  EXPECT_TRUE(emsSubroutine.setLines(emsSubroutine.lines()));
  EXPECT_EQ(expected, emsSubroutine.lines());
}

TEST_F(EPModelFixture, EnergyManagementSystemSubroutine_Body) {
  Model model;
  EnergyManagementSystemSubroutine emsSubroutine(model);
  EXPECT_EQ("", emsSubroutine.body());
  EXPECT_FALSE(emsSubroutine.setBody(""));
  EXPECT_FALSE(emsSubroutine.resetBody());

  // Like OpenStudio Model: CR/LF line ends, indentation, commas and blank lines are dropped; comments are kept.
  EXPECT_TRUE(emsSubroutine.setBody("    SET mult = OATdb_Sensor / 15.0, !- This is nonsense\r\n\r\n    SET Fan_Actuator = 250 * mult !- More nonsense"));
  EXPECT_EQ("SET mult = OATdb_Sensor / 15.0 !- This is nonsense\nSET Fan_Actuator = 250 * mult !- More nonsense\n", emsSubroutine.body());
  EXPECT_EQ(2u, emsSubroutine.lines().size());

  // setBody replaces the existing body.
  EXPECT_TRUE(emsSubroutine.setBody("SET a = 1"));
  EXPECT_EQ("SET a = 1\n", emsSubroutine.body());

  EXPECT_TRUE(emsSubroutine.resetBody());
  EXPECT_EQ("", emsSubroutine.body());
  EXPECT_TRUE(emsSubroutine.lines().empty());
}

TEST_F(EPModelFixture, EnergyManagementSystemSubroutine_MeteredOutputVariables) {
  Model model;
  EnergyManagementSystemSubroutine emsSubroutine(model);
  ASSERT_TRUE(emsSubroutine.setName("my_subroutine"));
  EnergyManagementSystemSubroutine otherSubroutine(model);
  ASSERT_TRUE(otherSubroutine.setName("other_subroutine"));

  EnergyManagementSystemMeteredOutputVariable linked(model, "my_var");
  EXPECT_TRUE(linked.setEMSProgramOrSubroutineName(emsSubroutine));
  EnergyManagementSystemMeteredOutputVariable unlinked(model, "my_var");

  const auto variables = emsSubroutine.energyManagementSystemMeteredOutputVariables();
  ASSERT_EQ(1u, variables.size());
  EXPECT_EQ(linked, variables.front());
  EXPECT_TRUE(otherSubroutine.energyManagementSystemMeteredOutputVariables().empty());
}
