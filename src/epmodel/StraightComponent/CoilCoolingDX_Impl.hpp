/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_COILCOOLINGDX_IMPL_HPP
#define EPMODEL_COILCOOLINGDX_IMPL_HPP

#include "StraightComponent/StraightComponent_Impl.hpp"

namespace openstudio {
namespace epmodel {

  class CoilSystemCoolingDX;
  class Schedule;
  class ThermalZone;
  class CoilCoolingDXCurveFitPerformance;
  class Node;

  namespace detail {

    class EPMODEL_API CoilCoolingDX_Impl : public StraightComponent_Impl
    {
     public:
      using StraightComponent_Impl::StraightComponent_Impl;
      virtual ~CoilCoolingDX_Impl() override = default;

      const std::vector<std::string>& outputVariableNames() const override;

      unsigned inletPort() const override;
      unsigned outletPort() const override;
      boost::optional<std::string> setName(const std::string& newName, bool checkValidity) override;
      bool addToNode(Node& node) override;
      bool removeFromLoop() override;
      void disconnect() override;
      std::vector<IdfObject> remove() override;
      std::vector<ModelObject> children() const override;
      boost::optional<CoilSystemCoolingDX> coilSystemCoolingDX() const;

      Schedule availabilitySchedule() const;
      bool setAvailabilitySchedule(Schedule& schedule);

      boost::optional<ThermalZone> condenserZone() const;
      bool setCondenserZone(const ThermalZone& thermalZone);
      void resetCondenserZone();

      CoilCoolingDXCurveFitPerformance performanceObject() const;
      bool setPerformanceObject(const CoilCoolingDXCurveFitPerformance& coilCoolingDXCurveFitPerformance);

      std::string condenserInletNodeName() const;
      bool setCondenserInletNodeName(const std::string& condenserInletNodeName);

      std::string condenserOutletNodeName() const;
      bool setCondenserOutletNodeName(const std::string& condenserOutletNodeName);

     protected:
      void doCanonicalize(LoadContext& context) override;

     private:
      bool maintainCondenserOutdoorAirNode(const std::string& previousNodeName = {});
      unsigned removeCondenserOutdoorAirNodeListEntries(const std::string& nodeName);
      void removeUnusedCondenserOutdoorAirNode(const std::string& nodeName);
    };

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio

#endif
