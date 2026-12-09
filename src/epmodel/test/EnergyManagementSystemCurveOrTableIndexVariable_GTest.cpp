/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include <gtest/gtest.h>

#include "EPModelFixture.hpp"
#include "../Curve/CurveLinear_Impl.hpp"
#include "../ModelObject/EnergyManagementSystemCurveOrTableIndexVariable.hpp"
#include "../Curve/CurveLinear.hpp"
#include "../Curve/CurveQuadratic.hpp"

using namespace openstudio::epmodel;

TEST_F(EPModelFixture, EnergyManagementSystemCurveOrTableIndexVariable_DefaultConstructor) {
  Model model;
  EnergyManagementSystemCurveOrTableIndexVariable emsCurveOrTableIndexVariable(model);
  EXPECT_EQ(EnergyManagementSystemCurveOrTableIndexVariable::iddObjectType(), emsCurveOrTableIndexVariable.iddObject().type());
}

TEST_F(EPModelFixture, EnergyManagementSystemCurveOrTableIndexVariable_ScalarAccessors_RoundTrip) {
  Model model;
  EnergyManagementSystemCurveOrTableIndexVariable emsCurveOrTableIndexVariable(model);

  EXPECT_TRUE(emsCurveOrTableIndexVariable.setName("EMS Curve Or Table Index"));
  EXPECT_EQ("EMS_Curve_Or_Table_Index", emsCurveOrTableIndexVariable.nameString());
}

TEST_F(EPModelFixture, EnergyManagementSystemCurveOrTableIndexVariable_CurveOrTableObject) {
  Model model;

  // Like OpenStudio Model, the model-only constructor refers to a new linear curve.
  EnergyManagementSystemCurveOrTableIndexVariable defaulted(model);
  ASSERT_EQ(1u, model.getConcreteModelObjects<CurveLinear>().size());
  EXPECT_EQ(model.getConcreteModelObjects<CurveLinear>().front().handle(), defaulted.curveOrTableObject().handle());

  CurveQuadratic curve(model);
  ASSERT_TRUE(curve.setName("My Curve"));
  EnergyManagementSystemCurveOrTableIndexVariable variable(model, curve);
  EXPECT_EQ(curve.handle(), variable.curveOrTableObject().handle());

  // The field is an object reference, so it follows a rename.
  ASSERT_TRUE(curve.setName("Renamed Curve"));
  EXPECT_EQ(curve.handle(), variable.curveOrTableObject().handle());
  EXPECT_EQ("Renamed Curve", variable.curveOrTableObject().nameString());

  CurveLinear otherCurve(model);
  EXPECT_TRUE(variable.setCurveOrTableObject(otherCurve));
  EXPECT_EQ(otherCurve.handle(), variable.curveOrTableObject().handle());
}
