/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include <gtest/gtest.h>

#include "EPModelFixture.hpp"
#include "../ModelObject/EnergyManagementSystemGlobalVariable_Impl.hpp"
#include "../ModelObject/EnergyManagementSystemGlobalVariable.hpp"

#include <utilities/idd/EnergyManagementSystem_GlobalVariable_FieldEnums.hxx>
#include <utilities/idf/IdfExtensibleGroup.hpp>
#include <utilities/idf/IdfFile.hpp>
#include <utilities/idf/WorkspaceObject.hpp>

#include <stdexcept>

using namespace openstudio::epmodel;

TEST_F(EPModelFixture, EnergyManagementSystemGlobalVariable_DefaultConstructor) {
  Model model;
  EnergyManagementSystemGlobalVariable globalVariable(model, "glob_var");
  EXPECT_EQ(EnergyManagementSystemGlobalVariable::iddObjectType(), globalVariable.iddObject().type());

  ASSERT_EQ(1u, globalVariable.numExtensibleGroups());
  const auto groups = globalVariable.extensibleGroups();
  ASSERT_FALSE(groups.empty());
  const auto value = groups.front().getString(openstudio::EnergyManagementSystem_GlobalVariableExtensibleFields::ErlVariableName, true);
  ASSERT_TRUE(value);
  EXPECT_EQ("glob_var", *value);
}

TEST_F(EPModelFixture, EnergyManagementSystemGlobalVariable_ScalarAccessors_RoundTrip) {
  Model model;
  EnergyManagementSystemGlobalVariable globalVariable(model, "glob_var");

  ASSERT_EQ(1u, globalVariable.numExtensibleGroups());
  auto groups = globalVariable.extensibleGroups();
  ASSERT_FALSE(groups.empty());

  EXPECT_TRUE(groups.front().setString(openstudio::EnergyManagementSystem_GlobalVariableExtensibleFields::ErlVariableName, "glob_var_2"));

  const auto value = groups.front().getString(openstudio::EnergyManagementSystem_GlobalVariableExtensibleFields::ErlVariableName, true);
  ASSERT_TRUE(value);
  EXPECT_EQ("glob_var_2", *value);
}

TEST_F(EPModelFixture, EnergyManagementSystemGlobalVariable_Name) {
  Model model;
  EnergyManagementSystemGlobalVariable globalVariable(model, "glob_var");
  ASSERT_TRUE(globalVariable.name());
  EXPECT_EQ("glob_var", *globalVariable.name());
  EXPECT_EQ("glob_var", globalVariable.nameString());

  // setName writes the Erl variable name and, like every EMS name, replaces spaces with underscores.
  ASSERT_TRUE(globalVariable.setName("my global var"));
  EXPECT_EQ("my_global_var", globalVariable.nameString());
  ASSERT_EQ(1u, globalVariable.numExtensibleGroups());
  EXPECT_EQ("my_global_var",
            globalVariable.extensibleGroups().front().getString(openstudio::EnergyManagementSystem_GlobalVariableExtensibleFields::ErlVariableName).value_or(""));

  // The Erl variable name is required.
  EXPECT_FALSE(globalVariable.setName(""));
  EXPECT_EQ("my_global_var", globalVariable.nameString());
}

TEST_F(EPModelFixture, EnergyManagementSystemGlobalVariable_Constructor_RejectsInvalidName) {
  Model model;
  EXPECT_THROW(EnergyManagementSystemGlobalVariable(model, "has space"), std::runtime_error);
  EXPECT_THROW(EnergyManagementSystemGlobalVariable(model, ""), std::runtime_error);
  EXPECT_TRUE(model.getConcreteModelObjects<EnergyManagementSystemGlobalVariable>().empty());
}

TEST_F(EPModelFixture, EnergyManagementSystemGlobalVariable_GenericSetName) {
  Model model;
  EnergyManagementSystemGlobalVariable globalVariable(model, "glob_var");

  // Objects from the generic workspace getters are typed global variables underneath, so setName through a generic
  // wrapper writes the Erl variable name. Reading the name needs the typed wrapper.
  auto objects = model.getObjectsByType(EnergyManagementSystemGlobalVariable::iddObjectType());
  ASSERT_EQ(1u, objects.size());
  openstudio::WorkspaceObject generic = objects.front();
  auto typed = generic.optionalCast<EnergyManagementSystemGlobalVariable>();
  ASSERT_TRUE(typed);
  EXPECT_EQ("glob_var", typed->nameString());
  ASSERT_TRUE(generic.setName("renamed var"));
  EXPECT_EQ("renamed_var", globalVariable.nameString());

  auto byHandle = model.getObject(globalVariable.handle());
  ASSERT_TRUE(byHandle);
  ASSERT_TRUE(byHandle->setName("by_handle_var"));
  EXPECT_EQ("by_handle_var", globalVariable.nameString());

  ModelObject asModelObject = globalVariable;
  ASSERT_TRUE(asModelObject.setName("model_object_var"));
  EXPECT_EQ("model_object_var", globalVariable.nameString());
}

TEST_F(EPModelFixture, EnergyManagementSystemGlobalVariable_Name_AfterLoad) {
  Model model;
  EnergyManagementSystemGlobalVariable globalVariable(model, "glob_var");

  Model reloaded(model.toIdfFile());
  for (const auto& object : reloaded.getObjectsByType(EnergyManagementSystemGlobalVariable::iddObjectType())) {
    auto typed = object.optionalCast<EnergyManagementSystemGlobalVariable>();
    ASSERT_TRUE(typed);
    EXPECT_EQ("glob_var", typed->nameString());
  }
  const auto globals = reloaded.getConcreteModelObjects<EnergyManagementSystemGlobalVariable>();
  ASSERT_EQ(1u, globals.size());
  EXPECT_EQ("glob_var", globals.front().nameString());

  // A copy into another model keeps the name.
  Model cloned = reloaded.clone();
  const auto clonedGlobals = cloned.getConcreteModelObjects<EnergyManagementSystemGlobalVariable>();
  ASSERT_EQ(1u, clonedGlobals.size());
  EXPECT_EQ("glob_var", clonedGlobals.front().nameString());
}
