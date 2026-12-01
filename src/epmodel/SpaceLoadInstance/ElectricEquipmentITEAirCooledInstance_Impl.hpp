/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_ELECTRICEQUIPMENTITEAIRCOOLEDINSTANCE_IMPL_HPP
#define EPMODEL_ELECTRICEQUIPMENTITEAIRCOOLEDINSTANCE_IMPL_HPP

#include "EPModelAPI.hpp"
#include "SpaceLoadInstance_Impl.hpp"

#include <boost/optional.hpp>

#include <string>

namespace openstudio {
namespace epmodel {

  class ElectricEquipmentITEAirCooledDefinition;
  class Node;
  class Schedule;

  namespace detail {

    struct LoadContext;

    class EPMODEL_API ElectricEquipmentITEAirCooledInstance_Impl : public SpaceLoadInstance_Impl
    {
     public:
      using SpaceLoadInstance_Impl::SpaceLoadInstance_Impl;
      virtual ~ElectricEquipmentITEAirCooledInstance_Impl() override = default;

      ElectricEquipmentITEAirCooledDefinition electricEquipmentITEAirCooledDefinition() const;
      bool setElectricEquipmentITEAirCooledDefinition(const ElectricEquipmentITEAirCooledDefinition& electricEquipmentITEAirCooledDefinition);
      bool setDefinition(const SpaceLoadDefinition& definition) override;

      boost::optional<Schedule> designPowerInputSchedule() const;
      bool isDesignPowerInputScheduleDefaulted() const;
      bool setDesignPowerInputSchedule(Schedule& schedule);
      void resetDesignPowerInputSchedule();

      boost::optional<Schedule> cPULoadingSchedule() const;
      bool isCPULoadingScheduleDefaulted() const;
      bool setCPULoadingSchedule(Schedule& schedule);
      void resetCPULoadingSchedule();

      bool setMultiplier(double multiplier);
      void resetMultiplier();

      boost::optional<Node> supplyAirNode() const;
      bool setSupplyAirNode(const Node& node);
      void resetSupplyAirNode();

      std::string cPUEndUseSubcategory() const;
      bool isCPUEndUseSubcategoryDefaulted() const;
      bool setCPUEndUseSubcategory(const std::string& cPUEndUseSubcategory);
      void resetCPUEndUseSubcategory();

      std::string fanEndUseSubcategory() const;
      bool isFanEndUseSubcategoryDefaulted() const;
      bool setFanEndUseSubcategory(const std::string& fanEndUseSubcategory);
      void resetFanEndUseSubcategory();

      std::string electricPowerSupplyEndUseSubcategory() const;
      bool isElectricPowerSupplyEndUseSubcategoryDefaulted() const;
      bool setElectricPowerSupplyEndUseSubcategory(const std::string& electricPowerSupplyEndUseSubcategory);
      void resetElectricPowerSupplyEndUseSubcategory();

      boost::optional<double> designLevel() const;
      boost::optional<double> powerPerFloorArea() const;

      double getDesignLevel(double floorArea) const;
      double getPowerPerFloorArea(double floorArea) const;

     protected:
      unsigned parentIndex() const override;
      unsigned definitionIndex() const override;
      unsigned multiplierIndex() const override;
    };

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio

#endif
