/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include <gtest/gtest.h>

#include "EPModelFixture.hpp"
#include "../ModelObject/ElectricLoadCenterTransformer.hpp"
#include "../ModelObject/ElectricLoadCenterTransformer_Impl.hpp"
#include "../ParentObject/ElectricLoadCenterDistribution.hpp"
#include "../HVACComponent/ThermalZone.hpp"
#include "../Schedule/ScheduleConstant.hpp"
#include "../Schedule/Schedule.hpp"

using namespace openstudio::epmodel;

TEST_F(EPModelFixture, ElectricLoadCenterTransformer_DefaultConstructor) {
  Model model;
  ElectricLoadCenterTransformer transformer(model);
  EXPECT_EQ(ElectricLoadCenterTransformer::iddObjectType(), transformer.iddObject().type());

  // Model's defaults, which differ from EnergyPlus's
  ASSERT_TRUE(transformer.availabilitySchedule());
  EXPECT_EQ(model.alwaysOnDiscreteSchedule(), transformer.availabilitySchedule().get());
  EXPECT_EQ("PowerOutToGrid", transformer.transformerUsage());
  ASSERT_TRUE(transformer.ratedCapacity());
  EXPECT_DOUBLE_EQ(15000.0, *transformer.ratedCapacity());
  EXPECT_EQ("NominalEfficiency", transformer.performanceInputMethod());

  // Each transformer shares the model's always-on schedule
  ElectricLoadCenterTransformer other(model);
  EXPECT_EQ(transformer.availabilitySchedule().get(), other.availabilitySchedule().get());
}

TEST_F(EPModelFixture, ElectricLoadCenterTransformer_ScalarAccessors_RoundTrip) {
  Model model;
  ElectricLoadCenterTransformer transformer(model);

  const auto transformerUsageValues = ElectricLoadCenterTransformer::transformerUsageValues();
  ASSERT_FALSE(transformerUsageValues.empty());
  EXPECT_TRUE(transformer.setTransformerUsage(transformerUsageValues.front()));
  EXPECT_EQ(transformerUsageValues.front(), transformer.transformerUsage());
  transformer.resetTransformerUsage();
  EXPECT_TRUE(transformer.isTransformerUsageDefaulted());

  EXPECT_TRUE(transformer.setRadiativeFraction(0.35));
  EXPECT_DOUBLE_EQ(0.35, transformer.radiativeFraction());
  transformer.resetRadiativeFraction();
  EXPECT_TRUE(transformer.isRadiativeFractionDefaulted());

  EXPECT_TRUE(transformer.setRatedCapacity(25000.0));
  ASSERT_TRUE(transformer.ratedCapacity());
  EXPECT_DOUBLE_EQ(25000.0, *transformer.ratedCapacity());
  transformer.resetRatedCapacity();
  EXPECT_FALSE(transformer.ratedCapacity());

  const auto phaseValues = ElectricLoadCenterTransformer::phaseValues();
  ASSERT_FALSE(phaseValues.empty());
  EXPECT_TRUE(transformer.setPhase(phaseValues.front()));
  EXPECT_EQ(phaseValues.front(), transformer.phase());
  transformer.resetPhase();
  EXPECT_TRUE(transformer.isPhaseDefaulted());

  const auto conductorMaterialValues = ElectricLoadCenterTransformer::conductorMaterialValues();
  ASSERT_FALSE(conductorMaterialValues.empty());
  EXPECT_TRUE(transformer.setConductorMaterial(conductorMaterialValues.front()));
  EXPECT_EQ(conductorMaterialValues.front(), transformer.conductorMaterial());
  transformer.resetConductorMaterial();
  EXPECT_TRUE(transformer.isConductorMaterialDefaulted());

  EXPECT_TRUE(transformer.setFullLoadTemperatureRise(140.0));
  EXPECT_DOUBLE_EQ(140.0, transformer.fullLoadTemperatureRise());
  transformer.resetFullLoadTemperatureRise();
  EXPECT_TRUE(transformer.isFullLoadTemperatureRiseDefaulted());

  EXPECT_TRUE(transformer.setFractionofEddyCurrentLosses(0.08));
  EXPECT_DOUBLE_EQ(0.08, transformer.fractionofEddyCurrentLosses());
  transformer.resetFractionofEddyCurrentLosses();
  EXPECT_TRUE(transformer.isFractionofEddyCurrentLossesDefaulted());

  const auto performanceInputMethodValues = ElectricLoadCenterTransformer::performanceInputMethodValues();
  ASSERT_FALSE(performanceInputMethodValues.empty());
  EXPECT_TRUE(transformer.setPerformanceInputMethod(performanceInputMethodValues.front()));
  EXPECT_EQ(performanceInputMethodValues.front(), transformer.performanceInputMethod());
  transformer.resetPerformanceInputMethod();
  EXPECT_TRUE(transformer.isPerformanceInputMethodDefaulted());

  EXPECT_TRUE(transformer.setRatedNoLoadLoss(400.0));
  ASSERT_TRUE(transformer.ratedNoLoadLoss());
  EXPECT_DOUBLE_EQ(400.0, *transformer.ratedNoLoadLoss());
  transformer.resetRatedNoLoadLoss();
  EXPECT_FALSE(transformer.ratedNoLoadLoss());

  EXPECT_TRUE(transformer.setRatedLoadLoss(850.0));
  ASSERT_TRUE(transformer.ratedLoadLoss());
  EXPECT_DOUBLE_EQ(850.0, *transformer.ratedLoadLoss());
  transformer.resetRatedLoadLoss();
  EXPECT_FALSE(transformer.ratedLoadLoss());

  EXPECT_TRUE(transformer.setNameplateEfficiency(0.985));
  EXPECT_DOUBLE_EQ(0.985, transformer.nameplateEfficiency());
  transformer.resetNameplateEfficiency();
  EXPECT_TRUE(transformer.isNameplateEfficiencyDefaulted());

  EXPECT_TRUE(transformer.setPerUnitLoadforNameplateEfficiency(0.50));
  EXPECT_DOUBLE_EQ(0.50, transformer.perUnitLoadforNameplateEfficiency());
  transformer.resetPerUnitLoadforNameplateEfficiency();
  EXPECT_TRUE(transformer.isPerUnitLoadforNameplateEfficiencyDefaulted());

  EXPECT_TRUE(transformer.setReferenceTemperatureforNameplateEfficiency(75.0));
  EXPECT_DOUBLE_EQ(75.0, transformer.referenceTemperatureforNameplateEfficiency());
  transformer.resetReferenceTemperatureforNameplateEfficiency();
  EXPECT_TRUE(transformer.isReferenceTemperatureforNameplateEfficiencyDefaulted());

  EXPECT_TRUE(transformer.setPerUnitLoadforMaximumEfficiency(0.60));
  ASSERT_TRUE(transformer.perUnitLoadforMaximumEfficiency());
  EXPECT_DOUBLE_EQ(0.60, *transformer.perUnitLoadforMaximumEfficiency());
  transformer.resetPerUnitLoadforMaximumEfficiency();
  EXPECT_FALSE(transformer.perUnitLoadforMaximumEfficiency());

  EXPECT_TRUE(transformer.setConsiderTransformerLossforUtilityCost(true));
  EXPECT_TRUE(transformer.considerTransformerLossforUtilityCost());
  EXPECT_TRUE(transformer.setConsiderTransformerLossforUtilityCost(false));
  EXPECT_FALSE(transformer.considerTransformerLossforUtilityCost());
  transformer.resetConsiderTransformerLossforUtilityCost();
  EXPECT_TRUE(transformer.isConsiderTransformerLossforUtilityCostDefaulted());
}

TEST_F(EPModelFixture, ElectricLoadCenterTransformer_AvailabilityScheduleAndZone) {
  Model model;
  ElectricLoadCenterTransformer transformer(model);
  EXPECT_FALSE(transformer.zone());

  ScheduleConstant schedule(model);
  EXPECT_TRUE(transformer.setAvailabilitySchedule(schedule));
  ASSERT_TRUE(transformer.availabilitySchedule());
  EXPECT_EQ(schedule, transformer.availabilitySchedule().get());
  transformer.resetAvailabilitySchedule();
  EXPECT_FALSE(transformer.availabilitySchedule());

  ThermalZone zone(model);
  EXPECT_TRUE(transformer.setZone(zone));
  ASSERT_TRUE(transformer.zone());
  EXPECT_EQ(zone, transformer.zone().get());

  Model otherModel;
  ThermalZone otherZone(otherModel);
  EXPECT_FALSE(transformer.setZone(otherZone));
  EXPECT_EQ(zone, transformer.zone().get());

  transformer.resetZone();
  EXPECT_FALSE(transformer.zone());
}

TEST_F(EPModelFixture, ElectricLoadCenterTransformer_Meters) {
  Model model;
  ElectricLoadCenterTransformer transformer(model);
  EXPECT_TRUE(transformer.meters().empty());
  EXPECT_FALSE(transformer.getMeter(0));

  EXPECT_TRUE(transformer.addMeter("Electricity:Facility"));
  EXPECT_TRUE(transformer.addMeter("ElectricityPurchased:Facility"));

  // Like Model, setMeter inserts at the index, which may be one past the end
  EXPECT_TRUE(transformer.setMeter("InteriorLights:Electricity", 1));
  EXPECT_TRUE(transformer.setMeter("ExteriorLights:Electricity", 3));
  EXPECT_FALSE(transformer.setMeter("Fans:Electricity", 5));
  const std::vector<std::string> expected{"Electricity:Facility", "InteriorLights:Electricity", "ElectricityPurchased:Facility",
                                          "ExteriorLights:Electricity"};
  EXPECT_EQ(expected, transformer.meters());
  ASSERT_TRUE(transformer.getMeter(1));
  EXPECT_EQ("InteriorLights:Electricity", transformer.getMeter(1).get());
  EXPECT_FALSE(transformer.getMeter(4));

  EXPECT_TRUE(transformer.eraseMeter(0));
  EXPECT_FALSE(transformer.eraseMeter(3));
  ASSERT_EQ(3u, transformer.meters().size());
  EXPECT_EQ("InteriorLights:Electricity", transformer.meters().front());

  transformer.eraseMeters();
  EXPECT_TRUE(transformer.meters().empty());
}

TEST_F(EPModelFixture, ElectricLoadCenterTransformer_LoadCenter) {
  Model model;
  ElectricLoadCenterTransformer transformer(model);
  ElectricLoadCenterDistribution elcd(model);
  EXPECT_FALSE(elcd.transformer());

  EXPECT_TRUE(elcd.setTransformer(transformer));
  ASSERT_TRUE(elcd.transformer());
  EXPECT_EQ(transformer, elcd.transformer().get());

  Model otherModel;
  ElectricLoadCenterTransformer otherTransformer(otherModel);
  EXPECT_FALSE(elcd.setTransformer(otherTransformer));
  EXPECT_EQ(transformer, elcd.transformer().get());

  // Removing the load center keeps the transformer
  elcd.resetTransformer();
  EXPECT_FALSE(elcd.transformer());
  ASSERT_TRUE(elcd.setTransformer(transformer));
  elcd.remove();
  EXPECT_EQ(1u, model.getConcreteModelObjects<ElectricLoadCenterTransformer>().size());
}
