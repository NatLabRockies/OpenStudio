/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_OTHEREQUIPMENTINSTANCE_IMPL_HPP
#define EPMODEL_OTHEREQUIPMENTINSTANCE_IMPL_HPP

#include "EPModelAPI.hpp"
#include "SpaceLoadInstance_Impl.hpp"

#include <boost/optional.hpp>

#include <string>

namespace openstudio {

class FuelType;

namespace epmodel {

  class OtherEquipmentDefinition;
  class Schedule;

  namespace detail {

    struct LoadContext;

    class EPMODEL_API OtherEquipmentInstance_Impl : public SpaceLoadInstance_Impl
    {
     public:
      using SpaceLoadInstance_Impl::SpaceLoadInstance_Impl;
      virtual ~OtherEquipmentInstance_Impl() override = default;

      OtherEquipmentDefinition otherEquipmentDefinition() const;
      bool setOtherEquipmentDefinition(const OtherEquipmentDefinition& definition);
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

      std::string fuelType() const;
      bool isFuelTypeDefaulted() const;
      bool setFuelType(const FuelType& fuelType);
      bool setFuelType(const std::string& fuelType);
      void resetFuelType();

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
