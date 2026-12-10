/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include <gtest/gtest.h>
#include "EnergyPlusFixture.hpp"

#include "../ForwardTranslator.hpp"
#include "../ReverseTranslator.hpp"

#include "../../model/Model.hpp"
#include "../../model/AirTerminalSingleDuctConstantVolumeNoReheat.hpp"
#include "../../model/AirTerminalSingleDuctConstantVolumeNoReheat_Impl.hpp"
#include "../../model/AirLoopHVAC.hpp"
#include "../../model/DesignSpecificationOutdoorAir.hpp"
#include "../../model/Lights.hpp"
#include "../../model/LightsDefinition.hpp"
#include "../../model/Node.hpp"
#include "../../model/Schedule.hpp"
#include "../../model/Space.hpp"
#include "../../model/ThermalZone.hpp"

#include <utilities/idd/AirTerminal_SingleDuct_ConstantVolume_NoReheat_FieldEnums.hxx>
#include <utilities/idd/ZoneHVAC_AirDistributionUnit_FieldEnums.hxx>
#include <utilities/idd/IddEnums.hxx>

#include <algorithm>

using namespace openstudio::energyplus;
using namespace openstudio::model;
using namespace openstudio;

TEST_F(EnergyPlusFixture, ForwardTranslator_AirTerminalSingleDuctConstantVolumeNoReheat) {

  ForwardTranslator ft;

  Model m;

  ThermalZone z(m);
  Space s(m);
  s.setThermalZone(z);

  LightsDefinition ld(m);
  Lights l(ld);
  l.setSpace(s);

  Schedule sch = m.alwaysOnDiscreteSchedule();
  AirTerminalSingleDuctConstantVolumeNoReheat atu(m, sch);
  EXPECT_TRUE(atu.setMaximumAirFlowRate(0.5));

  AirLoopHVAC a(m);
  EXPECT_TRUE(a.addBranchForZone(z, atu));
  atu.inletModelObject()->setName("ATU Inlet Node");
  atu.outletModelObject()->setName("ATU Outlet Node");

  auto translateAndGetATU = [&ft, &m]() {
    const Workspace w = ft.translateModel(m);
    auto idfObjs = w.getObjectsByType(IddObjectType::AirTerminal_SingleDuct_ConstantVolume_NoReheat);
    EXPECT_EQ(1u, idfObjs.size());
    return idfObjs.at(0);
  };

  auto numDSOAWarnings = [&ft]() {
    const auto warnings = ft.warnings();
    return std::count_if(warnings.cbegin(), warnings.cend(),
                         [](const auto& msg) { return msg.logMessage().find("Design Specification Outdoor Air") != std::string::npos; });
  };

  // Control For Outdoor Air = Yes, but there is no DSOA: we warn
  EXPECT_TRUE(atu.setControlForOutdoorAir(true));
  {
    const WorkspaceObject idf_atu = translateAndGetATU();
    EXPECT_TRUE(idf_atu.isEmpty(AirTerminal_SingleDuct_ConstantVolume_NoReheatFields::DesignSpecificationOutdoorAirObjectName));
    EXPECT_EQ(1, numDSOAWarnings());
  }

  DesignSpecificationOutdoorAir dsoa(m);
  dsoa.setName("Space DSOA");
  EXPECT_TRUE(dsoa.setOutdoorAirFlowperPerson(0.01));
  EXPECT_TRUE(s.setDesignSpecificationOutdoorAir(dsoa));
  EXPECT_TRUE(atu.setPerPersonVentilationRateMode("DesignOccupancy"));
  {
    const Workspace w = ft.translateModel(m);
    EXPECT_EQ(0, numDSOAWarnings());

    auto idfObjs = w.getObjectsByType(IddObjectType::AirTerminal_SingleDuct_ConstantVolume_NoReheat);
    ASSERT_EQ(1u, idfObjs.size());
    const WorkspaceObject& idf_atu = idfObjs[0];

    EXPECT_EQ(atu.nameString(), idf_atu.nameString());
    EXPECT_EQ(sch.nameString(), idf_atu.getString(AirTerminal_SingleDuct_ConstantVolume_NoReheatFields::AvailabilityScheduleName).get());
    EXPECT_EQ("ATU Inlet Node", idf_atu.getString(AirTerminal_SingleDuct_ConstantVolume_NoReheatFields::AirInletNodeName).get());
    EXPECT_EQ("ATU Outlet Node", idf_atu.getString(AirTerminal_SingleDuct_ConstantVolume_NoReheatFields::AirOutletNodeName).get());
    EXPECT_EQ(0.5, idf_atu.getDouble(AirTerminal_SingleDuct_ConstantVolume_NoReheatFields::MaximumAirFlowRate).get());

    auto target_dsoa_ = idf_atu.getTarget(AirTerminal_SingleDuct_ConstantVolume_NoReheatFields::DesignSpecificationOutdoorAirObjectName);
    ASSERT_TRUE(target_dsoa_);
    EXPECT_EQ(dsoa.nameString(), target_dsoa_->nameString());
    EXPECT_EQ("DesignOccupancy", idf_atu.getString(AirTerminal_SingleDuct_ConstantVolume_NoReheatFields::PerPersonVentilationRateMode).get());

    auto idfObjs2 = w.getObjectsByType(IddObjectType::ZoneHVAC_AirDistributionUnit);
    ASSERT_EQ(1u, idfObjs2.size());
    const WorkspaceObject& idf_adu = idfObjs2[0];
    EXPECT_EQ("ATU Outlet Node", idf_adu.getString(ZoneHVAC_AirDistributionUnitFields::AirDistributionUnitOutletNodeName).get());
    EXPECT_EQ("AirTerminal:SingleDuct:ConstantVolume:NoReheat", idf_adu.getString(ZoneHVAC_AirDistributionUnitFields::AirTerminalObjectType).get());
    EXPECT_EQ(idf_atu.nameString(), idf_adu.getString(ZoneHVAC_AirDistributionUnitFields::AirTerminalName).get());
  }

  // Control For Outdoor Air = No: DSOA isn't assigned to the ATU even though the zone has one
  EXPECT_TRUE(atu.setControlForOutdoorAir(false));
  EXPECT_TRUE(atu.setPerPersonVentilationRateMode("CurrentOccupancy"));
  {
    const WorkspaceObject idf_atu = translateAndGetATU();
    EXPECT_EQ(0, numDSOAWarnings());
    EXPECT_TRUE(idf_atu.isEmpty(AirTerminal_SingleDuct_ConstantVolume_NoReheatFields::DesignSpecificationOutdoorAirObjectName));
    EXPECT_EQ("CurrentOccupancy", idf_atu.getString(AirTerminal_SingleDuct_ConstantVolume_NoReheatFields::PerPersonVentilationRateMode).get());
  }
}

TEST_F(EnergyPlusFixture, ReverseTranslator_AirTerminalSingleDuctConstantVolumeNoReheat) {

  Workspace w(StrictnessLevel::Minimal, IddFileType::EnergyPlus);

  auto i_sch = w.addObject(IdfObject(IddObjectType::Schedule_Constant)).get();
  i_sch.setName("Always On");

  auto i_dsoa = w.addObject(IdfObject(IddObjectType::DesignSpecification_OutdoorAir)).get();
  i_dsoa.setName("DSOA");

  auto i_atu = w.addObject(IdfObject(IddObjectType::AirTerminal_SingleDuct_ConstantVolume_NoReheat)).get();
  i_atu.setName("ATU");
  EXPECT_TRUE(i_atu.setPointer(AirTerminal_SingleDuct_ConstantVolume_NoReheatFields::AvailabilityScheduleName, i_sch.handle()));
  EXPECT_TRUE(i_atu.setDouble(AirTerminal_SingleDuct_ConstantVolume_NoReheatFields::MaximumAirFlowRate, 0.5));

  // Optional fields omitted
  {
    ReverseTranslator rt;
    const Model m = rt.translateWorkspace(w);
    auto atus = m.getConcreteModelObjects<AirTerminalSingleDuctConstantVolumeNoReheat>();
    ASSERT_EQ(1u, atus.size());
    EXPECT_EQ("ATU", atus[0].nameString());
    EXPECT_EQ(0.5, atus[0].maximumAirFlowRate().get());
    EXPECT_FALSE(atus[0].controlForOutdoorAir());
    EXPECT_EQ("CurrentOccupancy", atus[0].perPersonVentilationRateMode());
  }

  EXPECT_TRUE(i_atu.setPointer(AirTerminal_SingleDuct_ConstantVolume_NoReheatFields::DesignSpecificationOutdoorAirObjectName, i_dsoa.handle()));
  EXPECT_TRUE(i_atu.setString(AirTerminal_SingleDuct_ConstantVolume_NoReheatFields::PerPersonVentilationRateMode, "DesignOccupancy"));
  {
    ReverseTranslator rt;
    const Model m = rt.translateWorkspace(w);
    auto atus = m.getConcreteModelObjects<AirTerminalSingleDuctConstantVolumeNoReheat>();
    ASSERT_EQ(1u, atus.size());
    EXPECT_TRUE(atus[0].controlForOutdoorAir());
    EXPECT_EQ("DesignOccupancy", atus[0].perPersonVentilationRateMode());
  }
}
