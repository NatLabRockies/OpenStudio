/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include <gtest/gtest.h>

#include "EPModelFixture.hpp"
#include "../ModelObject/EnergyManagementSystemProgram_Impl.hpp"
#include "../ModelObject/EnergyManagementSystemProgram.hpp"
#include "../ModelObject/EnergyManagementSystemMeteredOutputVariable.hpp"

#include <string>
#include <vector>

#include <utilities/idf/IdfFile.hpp>

using namespace openstudio::epmodel;

TEST_F(EPModelFixture, EnergyManagementSystemProgram_DefaultConstructor) {
  Model model;
  EnergyManagementSystemProgram emsProgram(model);
  EXPECT_EQ(EnergyManagementSystemProgram::iddObjectType(), emsProgram.iddObject().type());
}

TEST_F(EPModelFixture, EnergyManagementSystemProgram_ScalarAccessors_RoundTrip) {
  Model model;
  EnergyManagementSystemProgram emsProgram(model);

  EXPECT_TRUE(emsProgram.setName("EMS Program"));
  EXPECT_EQ("EMS_Program", emsProgram.nameString());
}

TEST_F(EPModelFixture, EnergyManagementSystemProgram_AddLine) {
  Model model;
  EnergyManagementSystemProgram emsProgram(model);
  EXPECT_TRUE(emsProgram.lines().empty());

  // Leading/trailing whitespace, commas and CR/LF are removed; the text after '!' is kept as the comment.
  EXPECT_TRUE(emsProgram.addLine("   SET mult = OATdb_Sensor / 15.0, !- This is nonsense\r\n"));
  EXPECT_TRUE(emsProgram.addLine("   SET Fan_Actuator = 250 * mult, !- More nonsense\r\n"));
  EXPECT_TRUE(emsProgram.addLine("SET a = 1"));

  const std::vector<std::string> expected{
    "SET mult = OATdb_Sensor / 15.0 !- This is nonsense\n",
    "SET Fan_Actuator = 250 * mult !- More nonsense\n",
    "SET a = 1\n",
  };
  EXPECT_EQ(expected, emsProgram.lines());
  EXPECT_EQ(expected[0] + expected[1] + expected[2], emsProgram.body());

  // The lines survive an IDF round trip, comments included.
  Model reloaded(model.toIdfFile());
  const auto reloadedPrograms = reloaded.getConcreteModelObjects<EnergyManagementSystemProgram>();
  ASSERT_EQ(1u, reloadedPrograms.size());
  EXPECT_EQ(expected, reloadedPrograms.front().lines());
}

TEST_F(EPModelFixture, EnergyManagementSystemProgram_SetLines) {
  Model model;
  EnergyManagementSystemProgram emsProgram(model);
  EXPECT_TRUE(emsProgram.addLine("SET old = 0"));

  EXPECT_FALSE(emsProgram.setLines({}));
  EXPECT_EQ(1u, emsProgram.lines().size());

  // setLines replaces the existing lines, and each line goes through addLine.
  EXPECT_TRUE(emsProgram.setLines({"SET mult = OATdb_Sensor / 15.0 !- This is nonsense\r\n", "SET Fan_Actuator = 250 * mult\n"}));
  const std::vector<std::string> expected{
    "SET mult = OATdb_Sensor / 15.0 !- This is nonsense\n",
    "SET Fan_Actuator = 250 * mult\n",
  };
  EXPECT_EQ(expected, emsProgram.lines());

  // Lines returned by lines() can be fed back unchanged.
  EXPECT_TRUE(emsProgram.setLines(emsProgram.lines()));
  EXPECT_EQ(expected, emsProgram.lines());
}

TEST_F(EPModelFixture, EnergyManagementSystemProgram_Body) {
  Model model;
  EnergyManagementSystemProgram emsProgram(model);
  EXPECT_EQ("", emsProgram.body());
  EXPECT_FALSE(emsProgram.setBody(""));
  EXPECT_FALSE(emsProgram.resetBody());

  // Like OpenStudio Model: CR/LF line ends, indentation, commas and blank lines are dropped; comments are kept.
  EXPECT_TRUE(emsProgram.setBody("    SET mult = OATdb_Sensor / 15.0, !- This is nonsense\r\n\r\n    SET Fan_Actuator = 250 * mult !- More nonsense"));
  EXPECT_EQ("SET mult = OATdb_Sensor / 15.0 !- This is nonsense\nSET Fan_Actuator = 250 * mult !- More nonsense\n", emsProgram.body());
  EXPECT_EQ(2u, emsProgram.lines().size());

  // setBody replaces the existing body.
  EXPECT_TRUE(emsProgram.setBody("SET a = 1"));
  EXPECT_EQ("SET a = 1\n", emsProgram.body());

  EXPECT_TRUE(emsProgram.resetBody());
  EXPECT_EQ("", emsProgram.body());
  EXPECT_TRUE(emsProgram.lines().empty());
}

TEST_F(EPModelFixture, EnergyManagementSystemProgram_MeteredOutputVariables) {
  Model model;
  EnergyManagementSystemProgram emsProgram(model);
  ASSERT_TRUE(emsProgram.setName("my_program"));
  EnergyManagementSystemProgram otherProgram(model);
  ASSERT_TRUE(otherProgram.setName("other_program"));

  EnergyManagementSystemMeteredOutputVariable linked(model, "my_var");
  EXPECT_TRUE(linked.setEMSProgramOrSubroutineName(emsProgram));
  EnergyManagementSystemMeteredOutputVariable unlinked(model, "my_var");

  const auto variables = emsProgram.energyManagementSystemMeteredOutputVariables();
  ASSERT_EQ(1u, variables.size());
  EXPECT_EQ(linked, variables.front());
  EXPECT_TRUE(otherProgram.energyManagementSystemMeteredOutputVariables().empty());
}
