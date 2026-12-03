/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_AIRLOOPHVAC_IMPL_HPP
#define EPMODEL_AIRLOOPHVAC_IMPL_HPP

#include "Loop/Loop_Impl.hpp"
#include "BranchList.hpp"
#include "HVACComponent/HVACComponent.hpp"
#include "ModelObject.hpp"
#include "Node.hpp"

#include <memory>
#include <vector>

namespace openstudio {
namespace epmodel {
  class AirLoopHVACReturnPath;
  class AirLoopHVACSupplyPath;
  class AvailabilityManager;
  class AvailabilityManagerScheduled;
  class AvailabilityManagerAssignmentList;
  class AirLoopHVACDedicatedOutdoorAirSystem;
  class AirLoopHVACOutdoorAirSystem;
  class Schedule;
  class ThermalZone;
  class AirLoopHVACZoneMixer;
  class Mixer;
  class AirLoopHVACZoneSplitter;
  class Splitter;
  class SizingSystem;
  class Node;
  class StraightComponent;
  class ZoneHVACEquipmentConnections;
}  // namespace epmodel
namespace epmodel {
  namespace detail {
    struct LoadContext;

    class EPMODEL_API AirLoopHVAC_Impl : public Loop_Impl
    {
     public:
      using Loop_Impl::Loop_Impl;
      virtual ~AirLoopHVAC_Impl() override = default;

      const std::vector<std::string>& outputVariableNames() const override;
      boost::optional<double> designSupplyAirFlowRate() const;
      bool isDesignSupplyAirFlowRateAutosized() const;
      bool setDesignSupplyAirFlowRate(double designSupplyAirFlowRate);
      void resetDesignSupplyAirFlowRate();
      void autosizeDesignSupplyAirFlowRate();
      double designReturnAirFlowFractionofSupplyAirFlow() const;
      bool setDesignReturnAirFlowFractionofSupplyAirFlow(double designReturnAirFlowFractionofSupplyAirFlow);
      openstudio::epmodel::Node supplyInletNode() const override;
      openstudio::epmodel::Node supplyOutletNode() const override;
      std::vector<openstudio::epmodel::Node> supplyOutletNodes() const override;
      openstudio::epmodel::Node demandInletNode() const override;
      openstudio::epmodel::Node demandOutletNode() const override;
      std::vector<openstudio::epmodel::Node> demandInletNodes() const override;
      openstudio::epmodel::BranchList branchList() const;
      bool isDualDuct() const;
      boost::optional<openstudio::epmodel::Splitter> supplySplitter() const;
      boost::optional<openstudio::epmodel::Node> supplySplitterInletNode() const;
      std::vector<openstudio::epmodel::Node> supplySplitterOutletNodes() const;
      bool makeDualDuct();
      boost::optional<openstudio::epmodel::Branch> branchForSupplyNode(const openstudio::epmodel::Node& node) const;
      static bool addDualDuctTerminalToNode(openstudio::epmodel::Mixer& terminal, openstudio::epmodel::Node& node);
      static bool removeDualDuctTerminalFromAirLoopHVAC(openstudio::epmodel::Mixer& terminal);
      std::vector<openstudio::epmodel::ModelObject> supplyComponents(const openstudio::epmodel::HVACComponent& inletComp,
                                                                     const openstudio::epmodel::HVACComponent& outletComp,
                                                                     openstudio::IddObjectType type) const override;
      std::vector<openstudio::epmodel::ModelObject> supplyComponents(openstudio::IddObjectType type) const override;
      std::vector<openstudio::epmodel::ModelObject> demandComponents(const openstudio::epmodel::HVACComponent& inletComp,
                                                                     const openstudio::epmodel::HVACComponent& outletComp,
                                                                     openstudio::IddObjectType type) const override;
      std::vector<openstudio::epmodel::ModelObject> demandComponents(openstudio::IddObjectType type) const override;
      std::vector<openstudio::IdfObject> remove() override;
      std::vector<openstudio::epmodel::ModelObject> oaComponents(openstudio::IddObjectType type) const;
      boost::optional<openstudio::epmodel::Node> outdoorAirNode() const;
      boost::optional<openstudio::epmodel::Node> reliefAirNode() const;
      boost::optional<openstudio::epmodel::Node> mixedAirNode() const;
      boost::optional<openstudio::epmodel::Node> returnAirNode() const;
      boost::optional<openstudio::epmodel::AirLoopHVACOutdoorAirSystem> airLoopHVACOutdoorAirSystem() const;
      boost::optional<openstudio::epmodel::AirLoopHVACDedicatedOutdoorAirSystem> airLoopHVACDedicatedOutdoorAirSystem() const;
      boost::optional<openstudio::epmodel::HVACComponent> supplyFan() const;
      boost::optional<openstudio::epmodel::HVACComponent> returnFan() const;
      boost::optional<openstudio::epmodel::HVACComponent> reliefFan() const;
      openstudio::epmodel::SizingSystem sizingSystem() const;
      openstudio::epmodel::Schedule availabilitySchedule() const;
      bool setAvailabilitySchedule(openstudio::epmodel::Schedule& schedule);
      std::vector<openstudio::epmodel::ThermalZone> thermalZones() const;
      std::vector<openstudio::epmodel::ModelObject> children() const override;
      // Schema Alignment Notes:
      // - Field Mapping: AirLoopHVAC::AvailabilityManagerListName stores a relationship target.
      // - API: preserve model-style availability manager list operations via AvailabilityManagerAssignmentList object API.
      openstudio::epmodel::AvailabilityManagerAssignmentList availabilityManagerAssignmentList() const;
      std::vector<openstudio::epmodel::AvailabilityManager> availabilityManagers() const;
      bool addAvailabilityManager(const openstudio::epmodel::AvailabilityManager& availabilityManager);
      bool addAvailabilityManager(const openstudio::epmodel::AvailabilityManager& availabilityManager, unsigned priority);
      bool setAvailabilityManagers(const std::vector<openstudio::epmodel::AvailabilityManager>& availabilityManagers);
      void resetAvailabilityManagers();
      bool removeAvailabilityManager(const openstudio::epmodel::AvailabilityManager& availabilityManager);
      bool removeAvailabilityManager(unsigned priority);
      bool setAvailabilityManagerPriority(const openstudio::epmodel::AvailabilityManager& availabilityManager, unsigned priority);
      unsigned availabilityManagerPriority(const openstudio::epmodel::AvailabilityManager& availabilityManager) const;
      bool setNightCycleControlType(const std::string& controlType);
      std::string nightCycleControlType() const;
      class DemandBranchStartReservation
      {
       public:
        DemandBranchStartReservation(const DemandBranchStartReservation&) = delete;
        DemandBranchStartReservation& operator=(const DemandBranchStartReservation&) = delete;
        DemandBranchStartReservation(DemandBranchStartReservation&&) = delete;
        DemandBranchStartReservation& operator=(DemandBranchStartReservation&&) = delete;
        ~DemandBranchStartReservation();

        boost::optional<openstudio::epmodel::ThermalZone> thermalZone() const;
        bool replaceWith(const openstudio::epmodel::Node& node);
        bool restore();
        void commit();

       private:
        friend class AirLoopHVAC_Impl;

        enum class ConnectorKind
        {
          ZoneSplitter,
          SupplyPlenum,
        };

        DemandBranchStartReservation(openstudio::epmodel::ModelObject connector, ConnectorKind connectorKind, unsigned connectorOrdinal,
                                     openstudio::epmodel::ModelObject originalTarget, boost::optional<openstudio::epmodel::ModelObject> thermalZone);
        enum class State
        {
          Prepared,
          RewireAttempted,
          Rewired,
          Restored,
          Committed,
        };

        bool setConnectorTarget(const openstudio::epmodel::ModelObject& target);
        boost::optional<openstudio::epmodel::ModelObject> connectorTarget() const;

        State m_state = State::Prepared;
        openstudio::epmodel::ModelObject m_connector;
        ConnectorKind m_connectorKind;
        unsigned m_connectorOrdinal;
        openstudio::epmodel::ModelObject m_originalTarget;
        boost::optional<openstudio::epmodel::ModelObject> m_replacementTarget;
        boost::optional<openstudio::epmodel::ModelObject> m_thermalZone;
      };

      // Owns the common AirLoopHVAC topology transaction used when inserting
      // one single-duct terminal. Terminal-specific contained equipment is
      // prepared by the caller between apply() and commit().
      class SingleDuctTerminalInsertionPlan
      {
       public:
        static std::unique_ptr<SingleDuctTerminalInsertionPlan> prepare(openstudio::epmodel::StraightComponent& terminal,
                                                                        openstudio::epmodel::Node& outletNode);

        SingleDuctTerminalInsertionPlan(const SingleDuctTerminalInsertionPlan&) = delete;
        SingleDuctTerminalInsertionPlan& operator=(const SingleDuctTerminalInsertionPlan&) = delete;
        SingleDuctTerminalInsertionPlan(SingleDuctTerminalInsertionPlan&&) = delete;
        SingleDuctTerminalInsertionPlan& operator=(SingleDuctTerminalInsertionPlan&&) = delete;
        ~SingleDuctTerminalInsertionPlan();

        bool apply();
        void commit();

       private:
        SingleDuctTerminalInsertionPlan(openstudio::epmodel::ModelObject terminal, std::unique_ptr<DemandBranchStartReservation> branchReservation,
                                        openstudio::epmodel::ModelObject outletNode, openstudio::epmodel::ModelObject inletNode,
                                        bool createdInletNode, unsigned inletPort, unsigned outletPort,
                                        boost::optional<openstudio::epmodel::ModelObject> airDistributionUnit,
                                        boost::optional<openstudio::epmodel::ModelObject> equipmentList,
                                        boost::optional<openstudio::epmodel::ModelObject> previousAirDistributionUnitOutletTarget,
                                        boost::optional<std::string> previousAirDistributionUnitOutletNodeName, bool assignedTerminalName);

        bool setTerminalPointer(unsigned fieldIndex, const Handle& targetHandle);
        void rollback();

        openstudio::epmodel::ModelObject m_terminal;
        std::unique_ptr<DemandBranchStartReservation> m_branchReservation;
        openstudio::epmodel::ModelObject m_outletNode;
        openstudio::epmodel::ModelObject m_inletNode;
        unsigned m_inletPort;
        unsigned m_outletPort;
        boost::optional<openstudio::epmodel::ModelObject> m_airDistributionUnit;
        boost::optional<openstudio::epmodel::ModelObject> m_equipmentList;
        boost::optional<openstudio::epmodel::ModelObject> m_previousAirDistributionUnitOutletTarget;
        boost::optional<std::string> m_previousAirDistributionUnitOutletNodeName;
        bool m_createdInletNode = false;
        bool m_assignedTerminalName = false;
        bool m_applyAttempted = false;
        bool m_applySucceeded = false;
        bool m_inletAssignmentAttempted = false;
        bool m_outletAssignmentAttempted = false;
        bool m_airDistributionUnitUpdateAttempted = false;
        bool m_zoneRegistered = false;
        bool m_committed = false;
      };

      // Preflights the common AirLoopHVAC topology transaction used when
      // removing one single-duct terminal. Compound terminals prepare their
      // contained and plant topology beside this plan.
      class SingleDuctTerminalRemovalPlan
      {
       public:
        static bool hasTopology(const openstudio::epmodel::StraightComponent& terminal);
        static std::unique_ptr<SingleDuctTerminalRemovalPlan>
          prepare(openstudio::epmodel::StraightComponent& terminal, const std::vector<openstudio::epmodel::ModelObject>& containedInletSources = {},
                  const boost::optional<openstudio::epmodel::Node>& authoritativeOutlet = boost::none, bool allowMissingZoneRegistration = false);

        SingleDuctTerminalRemovalPlan(const SingleDuctTerminalRemovalPlan&) = delete;
        SingleDuctTerminalRemovalPlan& operator=(const SingleDuctTerminalRemovalPlan&) = delete;
        SingleDuctTerminalRemovalPlan(SingleDuctTerminalRemovalPlan&&) = delete;
        SingleDuctTerminalRemovalPlan& operator=(SingleDuctTerminalRemovalPlan&&) = delete;

        void commit();

       private:
        enum class State
        {
          Prepared,
          Committed,
        };

        SingleDuctTerminalRemovalPlan(openstudio::epmodel::ModelObject terminal, unsigned inletPort, unsigned outletPort,
                                      std::unique_ptr<DemandBranchStartReservation> branchReservation,
                                      boost::optional<openstudio::epmodel::ModelObject> inletNode,
                                      boost::optional<openstudio::epmodel::ModelObject> outletNode,
                                      boost::optional<openstudio::epmodel::ModelObject> equipmentList,
                                      boost::optional<openstudio::epmodel::ModelObject> airDistributionUnit);

        openstudio::epmodel::ModelObject m_terminal;
        unsigned m_inletPort;
        unsigned m_outletPort;
        std::unique_ptr<DemandBranchStartReservation> m_branchReservation;
        boost::optional<openstudio::epmodel::ModelObject> m_inletNode;
        boost::optional<openstudio::epmodel::ModelObject> m_outletNode;
        boost::optional<openstudio::epmodel::ModelObject> m_equipmentList;
        boost::optional<openstudio::epmodel::ModelObject> m_airDistributionUnit;
        State m_state = State::Prepared;
      };

      bool addBranchForZone(openstudio::epmodel::ThermalZone& thermalZone);
      bool addBranchForZone(openstudio::epmodel::ThermalZone& thermalZone, openstudio::epmodel::HVACComponent& airTerminal);
      bool addBranchForHVACComponent(openstudio::epmodel::HVACComponent& hvacComponent);
      bool removeBranchForZone(openstudio::epmodel::ThermalZone& thermalZone);
      boost::optional<openstudio::epmodel::Node> effectiveDemandReturnNodeForBranchStart(const openstudio::epmodel::Node& branchStartNode) const;
      static boost::optional<openstudio::epmodel::Node> resolveSingleDuctTerminalAttachmentNode(const openstudio::epmodel::Node& requestedNode);
      std::unique_ptr<DemandBranchStartReservation> reserveDemandBranchStart(const openstudio::epmodel::Node& branchStartNode) const;
      std::unique_ptr<DemandBranchStartReservation> reserveDemandBranchStartBypass(const openstudio::epmodel::StraightComponent& component) const;
      std::unique_ptr<DemandBranchStartReservation>
        reserveDemandBranchStartBypass(const openstudio::epmodel::StraightComponent& component,
                                       const openstudio::epmodel::Node& authoritativeBranchEnd,
                                       const boost::optional<openstudio::epmodel::Node>& declaredBranchEnd) const;
      bool isDemandBranchStartComponent(const openstudio::epmodel::StraightComponent& component) const;
      bool bypassDemandBranchStartComponent(const openstudio::epmodel::StraightComponent& component);
      void syncControllerMechanicalVentilationZoneOutdoorAirEntries();
      void syncSetpointManagerMixedAirFanNodes();
      void syncSupplyWaterCoilControllers();

      openstudio::epmodel::AirLoopHVACReturnPath airLoopHVACReturnPath() const;
      openstudio::epmodel::AirLoopHVACSupplyPath airLoopHVACSupplyPath() const;
      openstudio::epmodel::AirLoopHVACZoneSplitter zoneSplitter() const;
      openstudio::epmodel::AirLoopHVACZoneMixer zoneMixer() const;
      openstudio::epmodel::Node demandBranchNode() const;
      void doCanonicalize(LoadContext& context) override;

     private:
      friend class ThermalZone_Impl;
      class DemandBranchAttachmentPlan;
      class TerminalFirstZoneAttachmentPlan;
      class SingleDuctTerminalClonePlan;
      class DualDuctZoneAttachment;
      class DualDuctTerminalInsertionPlan;
      class DualDuctPlenumRemovalPlan;
      class DemandTopologySnapshot;
      class DemandBranchComponentLocation;
      bool addSingleDuctBranchForZone(openstudio::epmodel::ThermalZone& thermalZone);
      static boost::optional<openstudio::epmodel::ModelObject> resolveTerminalOnDemandBranchNodes(const openstudio::epmodel::Node& splitterOutletNode,
                                                                                                  const openstudio::epmodel::Node& mixerInletNode);
      static boost::optional<openstudio::epmodel::ModelObject> resolveTerminalOutletObject(const openstudio::epmodel::ModelObject& terminalObject);
      static boost::optional<openstudio::epmodel::ThermalZone> resolveZoneServedByInletNode(const openstudio::epmodel::Node& zoneInletNode);
      static boost::optional<openstudio::epmodel::ThermalZone> resolveZoneServedByReturnNode(const openstudio::epmodel::Node& zoneReturnNode);
      bool isTerminalTypeValid(const openstudio::epmodel::HVACComponent& airTerminal) const;
      boost::optional<openstudio::epmodel::HVACComponent> reusableSingleDuctTerminalForZone() const;
      boost::optional<openstudio::epmodel::StraightComponent> lastSingleDuctTerminalForClone() const;
      boost::optional<openstudio::epmodel::HVACComponent> cloneLastDualDuctTerminalForBranch() const;
      DemandTopologySnapshot demandTopologySnapshot() const;
      std::unique_ptr<DemandBranchComponentLocation> demandBranchComponentLocation(const openstudio::epmodel::StraightComponent& component) const;
      std::unique_ptr<DemandBranchComponentLocation>
        demandBranchComponentLocation(const openstudio::epmodel::StraightComponent& component,
                                      const boost::optional<openstudio::epmodel::Node>& authoritativeBranchEnd,
                                      const boost::optional<openstudio::epmodel::Node>& declaredBranchEnd) const;
      boost::optional<openstudio::epmodel::ModelObject> effectiveDemandBranchStartForZone(const openstudio::epmodel::ThermalZone& thermalZone) const;
      boost::optional<openstudio::epmodel::Node> effectiveDemandReturnNodeForZone(const openstudio::epmodel::ThermalZone& thermalZone) const;
      bool removeDemandBranch(const openstudio::epmodel::ModelObject& splitterOutlet, const openstudio::epmodel::ModelObject& mixerInlet);
      bool collapseSecondaryDemandPathIfEmpty(openstudio::epmodel::Node secondaryDemandInletNode,
                                              openstudio::epmodel::AirLoopHVACZoneSplitter secondarySplitter);
      boost::optional<openstudio::epmodel::Mixer> reusableDualDuctTerminalForZone() const;
      bool detachZoneFromDemandNodes(openstudio::epmodel::ZoneHVACEquipmentConnections& connections);
      boost::optional<openstudio::epmodel::AirLoopHVACZoneSplitter>
        zoneSplitterForDemandInletNode(const openstudio::epmodel::Node& demandInletNode) const;
      static bool isSupportedMixedAirFanType(openstudio::IddObjectType objectType);
      static boost::optional<openstudio::epmodel::HVACComponent> lastSupportedFan(const std::vector<openstudio::epmodel::ModelObject>& components);
      // AirLoopHVAC availability-schedule APIs are mapped onto one canonical
      // AvailabilityManager:Scheduled entry in the loop assignment list.
      // These helpers centralize that policy so public APIs and availability
      // manager mutators preserve the same invariant.
      boost::optional<openstudio::epmodel::AvailabilityManagerScheduled> availabilityScheduleManager() const;
      openstudio::epmodel::AvailabilityManagerScheduled ensureAvailabilityScheduleManager();
      // Schema Alignment Notes:
      // - Field Mapping: AirLoopHVAC::ConnectorListName stores branch connector relationships, not scalar data.
      // - API: AirLoopHVAC exposes Connector:Splitter behavior through zoneSplitter()/zoneMixer() and demand topology traversal.
      // - Field Mapping: Connector:Splitter Inlet/Outlet Branch rows are represented by branch node wiring and
      //   AirLoopHVAC:ZoneSplitter/AirLoopHVAC:ZoneMixer relationships, not scalar accessors.
      static boost::optional<std::vector<openstudio::epmodel::StraightComponent>>
        resolveDemandBranchChain(const openstudio::epmodel::Node& branchStartNode, const openstudio::epmodel::Node& branchEndNode);
    };

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio

#endif
