/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include <gtest/gtest.h>

#include "EPModelFixture.hpp"
#include "../ParentObject/ElectricLoadCenterStorageConverter.hpp"
#include "../ParentObject/ElectricLoadCenterDistribution.hpp"
#include "../Curve/CurveBiquadratic.hpp"
#include "../Curve/CurveQuadratic.hpp"
#include "../HVACComponent/ThermalZone.hpp"
#include "../Schedule/ScheduleConstant.hpp"
#include "../Schedule/Schedule.hpp"
#include "../Curve/Curve.hpp"

using namespace openstudio::epmodel;

TEST_F(EPModelFixture, ElectricLoadCenterStorageConverter_DefaultConstructor) {
  Model model;
  ElectricLoadCenterStorageConverter converter(model);
  EXPECT_EQ(ElectricLoadCenterStorageConverter::iddObjectType(), converter.iddObject().type());

  // Blank fields without EnergyPlus IDD defaults report Model's IDD defaults
  EXPECT_DOUBLE_EQ(0.0, converter.ancillaryPowerConsumedInStandby());
  EXPECT_DOUBLE_EQ(0.0, converter.radiativeFraction());
}

TEST_F(EPModelFixture, ElectricLoadCenterStorageConverter_ScalarAccessors_RoundTrip) {
  Model model;
  ElectricLoadCenterStorageConverter converter(model);

  const auto methodValues = ElectricLoadCenterStorageConverter::powerConversionEfficiencyMethodValues();
  ASSERT_FALSE(methodValues.empty());

  ASSERT_TRUE(converter.simpleFixedEfficiency());
  EXPECT_DOUBLE_EQ(0.95, *converter.simpleFixedEfficiency());
  EXPECT_EQ("SimpleFixed", converter.powerConversionEfficiencyMethod());

  ASSERT_TRUE(converter.setSimpleFixedEfficiency(0.90));
  ASSERT_TRUE(converter.simpleFixedEfficiency());
  EXPECT_DOUBLE_EQ(0.90, *converter.simpleFixedEfficiency());
  EXPECT_EQ("SimpleFixed", converter.powerConversionEfficiencyMethod());
  EXPECT_FALSE(converter.designMaximumContinuousInputPower());

  ASSERT_TRUE(converter.setDesignMaximumContinuousInputPower(7500.0));
  ASSERT_TRUE(converter.designMaximumContinuousInputPower());
  EXPECT_DOUBLE_EQ(7500.0, *converter.designMaximumContinuousInputPower());
  EXPECT_EQ("FunctionOfPower", converter.powerConversionEfficiencyMethod());
  EXPECT_FALSE(converter.simpleFixedEfficiency());

  EXPECT_TRUE(converter.isAncillaryPowerConsumedInStandbyDefaulted());
  ASSERT_TRUE(converter.setAncillaryPowerConsumedInStandby(120.0));
  EXPECT_FALSE(converter.isAncillaryPowerConsumedInStandbyDefaulted());
  EXPECT_DOUBLE_EQ(120.0, converter.ancillaryPowerConsumedInStandby());
  converter.resetAncillaryPowerConsumedInStandby();
  EXPECT_TRUE(converter.isAncillaryPowerConsumedInStandbyDefaulted());

  EXPECT_TRUE(converter.isRadiativeFractionDefaulted());
  ASSERT_TRUE(converter.setRadiativeFraction(0.15));
  EXPECT_FALSE(converter.isRadiativeFractionDefaulted());
  EXPECT_DOUBLE_EQ(0.15, converter.radiativeFraction());
  converter.resetRadiativeFraction();
  EXPECT_TRUE(converter.isRadiativeFractionDefaulted());
}

TEST_F(EPModelFixture, ElectricLoadCenterStorageConverter_AvailabilitySchedule) {
  Model model;
  ElectricLoadCenterStorageConverter converter(model);

  // A blank field means always on
  EXPECT_TRUE(converter.isAvailabilityScheduleDefaulted());
  EXPECT_EQ(model.alwaysOnDiscreteSchedule(), converter.availabilitySchedule());

  ScheduleConstant schedule(model);
  EXPECT_TRUE(converter.setAvailabilitySchedule(schedule));
  EXPECT_FALSE(converter.isAvailabilityScheduleDefaulted());
  EXPECT_EQ(schedule, converter.availabilitySchedule());

  converter.resetAvailabilitySchedule();
  EXPECT_TRUE(converter.isAvailabilityScheduleDefaulted());
}

TEST_F(EPModelFixture, ElectricLoadCenterStorageConverter_EfficiencyFunctionofPowerCurve) {
  Model model;
  ElectricLoadCenterStorageConverter converter(model);
  EXPECT_FALSE(converter.efficiencyFunctionofPowerCurve());

  // Like Model, the curve switches the method and clears the fixed efficiency
  CurveQuadratic quadratic(model);
  EXPECT_TRUE(converter.setEfficiencyFunctionofPowerCurve(quadratic));
  ASSERT_TRUE(converter.efficiencyFunctionofPowerCurve());
  EXPECT_EQ(quadratic, converter.efficiencyFunctionofPowerCurve().get());
  EXPECT_EQ("FunctionOfPower", converter.powerConversionEfficiencyMethod());
  EXPECT_FALSE(converter.simpleFixedEfficiency());

  // The field takes a curve of one variable
  CurveBiquadratic biquadratic(model);
  EXPECT_FALSE(converter.setEfficiencyFunctionofPowerCurve(biquadratic));
  EXPECT_EQ(quadratic, converter.efficiencyFunctionofPowerCurve().get());

  Model otherModel;
  CurveQuadratic otherQuadratic(otherModel);
  EXPECT_FALSE(converter.setEfficiencyFunctionofPowerCurve(otherQuadratic));
  EXPECT_EQ(quadratic, converter.efficiencyFunctionofPowerCurve().get());

  // Switching back to SimpleFixed clears the curve
  EXPECT_TRUE(converter.setSimpleFixedEfficiency(0.9));
  EXPECT_EQ("SimpleFixed", converter.powerConversionEfficiencyMethod());
  EXPECT_FALSE(converter.efficiencyFunctionofPowerCurve());
}

TEST_F(EPModelFixture, ElectricLoadCenterStorageConverter_ThermalZone) {
  Model model;
  ElectricLoadCenterStorageConverter converter(model);
  EXPECT_FALSE(converter.thermalZone());

  ThermalZone zone(model);
  EXPECT_TRUE(converter.setThermalZone(zone));
  ASSERT_TRUE(converter.thermalZone());
  EXPECT_EQ(zone, converter.thermalZone().get());

  Model otherModel;
  ThermalZone otherZone(otherModel);
  EXPECT_FALSE(converter.setThermalZone(otherZone));
  EXPECT_EQ(zone, converter.thermalZone().get());

  converter.resetThermalZone();
  EXPECT_FALSE(converter.thermalZone());
}

TEST_F(EPModelFixture, ElectricLoadCenterStorageConverter_ElectricLoadCenterDistribution) {
  Model model;
  ElectricLoadCenterStorageConverter converter(model);
  EXPECT_FALSE(converter.electricLoadCenterDistribution());

  ElectricLoadCenterDistribution elcd(model);
  ASSERT_TRUE(elcd.setStorageConverter(converter));
  ASSERT_TRUE(converter.electricLoadCenterDistribution());
  EXPECT_EQ(elcd, converter.electricLoadCenterDistribution().get());

  // Like Model, a converter that two load centers reference has no single load center
  ElectricLoadCenterDistribution other(model);
  ASSERT_TRUE(other.setStorageConverter(converter));
  EXPECT_FALSE(converter.electricLoadCenterDistribution());
}
