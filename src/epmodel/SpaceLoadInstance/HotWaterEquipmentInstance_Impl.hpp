/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_HOTWATEREQUIPMENTINSTANCE_IMPL_HPP
#define EPMODEL_HOTWATEREQUIPMENTINSTANCE_IMPL_HPP

#include "EPModelAPI.hpp"
#include "SpaceLoadInstance_Impl.hpp"

#include <boost/optional.hpp>

#include <string>

namespace openstudio {
namespace epmodel {

  class HotWaterEquipmentDefinition;
  class Schedule;

  namespace detail {

    struct LoadContext;

    class EPMODEL_API HotWaterEquipmentInstance_Impl : public SpaceLoadInstance_Impl
    {
     public:
      using SpaceLoadInstance_Impl::SpaceLoadInstance_Impl;
      virtual ~HotWaterEquipmentInstance_Impl() override = default;

      HotWaterEquipmentDefinition hotWaterEquipmentDefinition() const;
      bool setHotWaterEquipmentDefinition(const HotWaterEquipmentDefinition& definition);
      bool setDefinition(const SpaceLoadDefinition& definition) override;

      boost::optional<Schedule> schedule() const;
      bool isScheduleDefaulted() const;
      bool setSchedule(Schedule& schedule);
      void resetSchedule();

      bool setMultiplier(double multiplier);
      void resetMultiplier();

      std::string endUseSubcategory() const;
      bool isEndUseSubcategoryDefaulted() const;
      bool setEndUseSubcategory(const std::string& endUseSubcategory);
      void resetEndUseSubcategory();

      boost::optional<double> designLevel() const;
      boost::optional<double> powerPerFloorArea() const;
      boost::optional<double> powerPerPerson() const;

      double getDesignLevel(double floorArea, double numPeople) const;
      double getPowerPerFloorArea(double floorArea, double numPeople) const;
      double getPowerPerPerson(double floorArea, double numPeople) const;

     protected:
      unsigned parentIndex() const override;
      unsigned definitionIndex() const override;
      unsigned multiplierIndex() const override;

      void doCanonicalize(LoadContext& context) override;
    };

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio

#endif
