/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include <gtest/gtest.h>

#include "EPModelFixture.hpp"
#include "../AvailabilityManager/AvailabilityManagerScheduled.hpp"
#include "../ResourceObject/ScheduleTypeLimits.hpp"
#include "../Schedule/ScheduleCompact.hpp"
#include "../Schedule/ScheduleConstant.hpp"
#include "../Schedule/ScheduleConstant_Impl.hpp"
#include "../Schedule/ScheduleYear.hpp"

#include <utilities/idd/AvailabilityManager_Scheduled_FieldEnums.hxx>

using namespace openstudio::epmodel;

TEST_F(EPModelFixture, AvailabilityManagerScheduled_DefaultConstructor) {
  Model model;
  AvailabilityManagerScheduled availabilityManagerScheduled(model);
  EXPECT_EQ(AvailabilityManagerScheduled::iddObjectType(), availabilityManagerScheduled.iddObject().type());
}

TEST_F(EPModelFixture, AvailabilityManagerScheduled_ScalarAccessors_RoundTrip) {
  Model model;
  AvailabilityManagerScheduled availabilityManagerScheduled(model);

  EXPECT_TRUE(availabilityManagerScheduled.setName("AvailabilityManager Scheduled 1"));
  EXPECT_EQ("AvailabilityManager Scheduled 1", availabilityManagerScheduled.nameString());
}

TEST_F(EPModelFixture, AvailabilityManagerScheduled_ScheduleRelationship_RoundTrip) {
  Model model;
  AvailabilityManagerScheduled availabilityManagerScheduled(model);

  auto defaultSchedule = availabilityManagerScheduled.schedule();
  EXPECT_EQ(model.alwaysOnDiscreteSchedule(), defaultSchedule);
  auto defaultConstant = defaultSchedule.optionalCast<ScheduleConstant>();
  ASSERT_TRUE(defaultConstant);
  EXPECT_DOUBLE_EQ(1.0, defaultConstant->value());

  // A second manager shares the same schedule
  AvailabilityManagerScheduled secondManager(model);
  EXPECT_EQ(defaultSchedule, secondManager.schedule());

  ScheduleCompact compactSchedule(model);
  ASSERT_TRUE(compactSchedule.setToConstantValue(0.5));
  EXPECT_TRUE(availabilityManagerScheduled.setSchedule(compactSchedule));
  EXPECT_EQ(compactSchedule.cast<ModelObject>(), availabilityManagerScheduled.schedule().cast<ModelObject>());
  ASSERT_TRUE(compactSchedule.scheduleTypeLimits());
  EXPECT_EQ("Availability", compactSchedule.scheduleTypeLimits()->unitType());

  ScheduleYear yearSchedule(model);
  EXPECT_TRUE(availabilityManagerScheduled.setSchedule(yearSchedule));
  EXPECT_EQ(yearSchedule.cast<ModelObject>(), availabilityManagerScheduled.schedule().cast<ModelObject>());
  ASSERT_TRUE(yearSchedule.scheduleTypeLimits());
  EXPECT_EQ("Availability", yearSchedule.scheduleTypeLimits()->unitType());
}

TEST_F(EPModelFixture, AvailabilityManagerScheduled_ScheduleRelationship_RejectsIncompatibleScheduleTypeLimits) {
  Model model;
  AvailabilityManagerScheduled availabilityManagerScheduled(model);
  ScheduleConstant wrongSchedule(model);
  ASSERT_TRUE(wrongSchedule.setValue(21.0));
  ScheduleTypeLimits temperatureLimits(model);
  ASSERT_TRUE(temperatureLimits.setUnitType("Temperature"));
  ASSERT_TRUE(wrongSchedule.setScheduleTypeLimits(temperatureLimits));

  EXPECT_FALSE(availabilityManagerScheduled.setSchedule(wrongSchedule));
}

TEST_F(EPModelFixture, AvailabilityManagerScheduled_CanonicalizeReattachesNamedSchedule) {
  Model model;
  ScheduleCompact compactSchedule(model);
  ASSERT_TRUE(compactSchedule.setName("Loop Availability"));
  ASSERT_TRUE(compactSchedule.setToConstantValue(0.5));

  AvailabilityManagerScheduled availabilityManagerScheduled(model);
  ASSERT_TRUE(availabilityManagerScheduled.setString(openstudio::AvailabilityManager_ScheduledFields::ScheduleName, compactSchedule.nameString()));

  auto report = model.canonicalize(SanitizationPolicy::Repair);
  EXPECT_EQ(0u, report.errorCount);
  EXPECT_EQ(compactSchedule.cast<ModelObject>(), availabilityManagerScheduled.schedule().cast<ModelObject>());
}
