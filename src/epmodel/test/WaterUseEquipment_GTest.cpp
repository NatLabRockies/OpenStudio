/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include <gtest/gtest.h>

#include "EPModelFixture.hpp"
#include "../ResourceObject/ScheduleTypeLimits.hpp"
#include "../Schedule/ScheduleConstant.hpp"
#include "../SpaceLoadInstance/WaterUseEquipment.hpp"

#include <utilities/idd/WaterUse_Equipment_FieldEnums.hxx>

using namespace openstudio::epmodel;

TEST_F(EPModelFixture, WaterUseEquipment_DefaultConstructor) {
  Model model;
  WaterUseEquipment object(model);
  EXPECT_EQ(WaterUseEquipment::iddObjectType(), object.iddObject().type());
  EXPECT_FALSE(object.nameString().empty());
}

TEST_F(EPModelFixture, WaterUseEquipment_ScalarAccessors_RoundTrip) {
  Model model;
  WaterUseEquipment object(model);

  EXPECT_TRUE(object.setEndUseSubcategory("Process"));
  EXPECT_EQ("Process", object.endUseSubcategory());
  object.resetEndUseSubcategory();
  EXPECT_TRUE(object.isEndUseSubcategoryDefaulted());
  EXPECT_EQ("General", object.endUseSubcategory());

  EXPECT_TRUE(object.setPeakFlowRate(0.001));
  EXPECT_DOUBLE_EQ(0.001, object.peakFlowRate());
}

TEST_F(EPModelFixture, WaterUseEquipment_FlowRateFractionSchedule) {
  Model model;
  WaterUseEquipment object(model);
  EXPECT_FALSE(object.flowRateFractionSchedule());

  ScheduleConstant schedule(model);
  ASSERT_TRUE(schedule.setValue(0.5));
  EXPECT_TRUE(object.setFlowRateFractionSchedule(schedule));
  ASSERT_TRUE(object.flowRateFractionSchedule());
  EXPECT_EQ(schedule.handle(), object.flowRateFractionSchedule()->handle());
  ASSERT_TRUE(object.getTarget(openstudio::WaterUse_EquipmentFields::FlowRateFractionScheduleName));
  EXPECT_EQ(schedule.handle(), object.getTarget(openstudio::WaterUse_EquipmentFields::FlowRateFractionScheduleName)->handle());

  // Schedule had no limits: it gets the registry's default ones
  auto limits_ = schedule.scheduleTypeLimits();
  ASSERT_TRUE(limits_);
  EXPECT_EQ("Fractional", limits_->nameString());
  ASSERT_TRUE(limits_->numericType());
  EXPECT_EQ("Continuous", limits_->numericType().get());
  ASSERT_TRUE(limits_->lowerLimitValue());
  EXPECT_DOUBLE_EQ(0.0, limits_->lowerLimitValue().get());
  ASSERT_TRUE(limits_->upperLimitValue());
  EXPECT_DOUBLE_EQ(1.0, limits_->upperLimitValue().get());

  // Incompatible schedule is rejected and leaves the existing one in place
  ScheduleConstant temperatureSchedule(model);
  ScheduleTypeLimits temperatureLimits(model);
  ASSERT_TRUE(temperatureLimits.setUnitType("Temperature"));
  ASSERT_TRUE(temperatureSchedule.setScheduleTypeLimits(temperatureLimits));
  EXPECT_FALSE(object.setFlowRateFractionSchedule(temperatureSchedule));
  ASSERT_TRUE(object.flowRateFractionSchedule());
  EXPECT_EQ(schedule.handle(), object.flowRateFractionSchedule()->handle());

  object.resetFlowRateFractionSchedule();
  EXPECT_FALSE(object.flowRateFractionSchedule());
}
