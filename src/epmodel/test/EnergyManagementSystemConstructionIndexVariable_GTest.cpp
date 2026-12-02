/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include <gtest/gtest.h>

#include "EPModelFixture.hpp"
#include "../ModelObject/EnergyManagementSystemConstructionIndexVariable_Impl.hpp"
#include "../LayeredConstruction/Construction_Impl.hpp"
#include "../ModelObject/EnergyManagementSystemConstructionIndexVariable.hpp"
#include "../LayeredConstruction/Construction.hpp"

#include <utilities/idd/EnergyManagementSystem_ConstructionIndexVariable_FieldEnums.hxx>
#include <utilities/idf/IdfFile.hpp>
#include <utilities/idf/IdfObject.hpp>

using namespace openstudio::epmodel;

TEST_F(EPModelFixture, EnergyManagementSystemConstructionIndexVariable_DefaultConstructor) {
  Model model;
  EnergyManagementSystemConstructionIndexVariable emsConstructionIndexVariable(model);
  EXPECT_EQ(EnergyManagementSystemConstructionIndexVariable::iddObjectType(), emsConstructionIndexVariable.iddObject().type());
}

TEST_F(EPModelFixture, EnergyManagementSystemConstructionIndexVariable_ScalarAccessors_RoundTrip) {
  Model model;
  EnergyManagementSystemConstructionIndexVariable emsConstructionIndexVariable(model);

  EXPECT_TRUE(emsConstructionIndexVariable.setName("EMS Construction Index"));
  EXPECT_EQ("EMS_Construction_Index", emsConstructionIndexVariable.nameString());
}

TEST_F(EPModelFixture, EnergyManagementSystemConstructionIndexVariable_ConstructionObject) {
  Model model;

  // Like OpenStudio Model, the model-only constructor refers to a new construction.
  EnergyManagementSystemConstructionIndexVariable defaulted(model);
  EXPECT_EQ(1u, model.getConcreteModelObjects<Construction>().size());
  EXPECT_EQ(model.getConcreteModelObjects<Construction>().front().handle(), defaulted.constructionObject().handle());

  Construction construction(model);
  ASSERT_TRUE(construction.setName("My Construction"));
  EnergyManagementSystemConstructionIndexVariable variable(model, construction);
  EXPECT_EQ(construction.handle(), variable.constructionObject().handle());

  // The field is an object reference, so it follows a rename.
  ASSERT_TRUE(construction.setName("Renamed Construction"));
  EXPECT_EQ(construction.handle(), variable.constructionObject().handle());
  const auto idf = model.toIdfFile();
  bool found = false;
  for (const auto& object : idf.getObjectsByType(EnergyManagementSystemConstructionIndexVariable::iddObjectType())) {
    if (object.getString(openstudio::EnergyManagementSystem_ConstructionIndexVariableFields::ConstructionObjectName).value_or("")
        == "Renamed Construction") {
      found = true;
    }
  }
  EXPECT_TRUE(found);

  // A copy into another model keeps the reference to the copied construction.
  Model cloned = model.clone();
  for (const auto& clonedVariable : cloned.getConcreteModelObjects<EnergyManagementSystemConstructionIndexVariable>()) {
    EXPECT_EQ(cloned, clonedVariable.constructionObject().model());
  }

  // The reference accepts only constructions.
  EXPECT_FALSE(variable.setConstructionObject(defaulted));
  EXPECT_EQ(construction.handle(), variable.constructionObject().handle());
}
