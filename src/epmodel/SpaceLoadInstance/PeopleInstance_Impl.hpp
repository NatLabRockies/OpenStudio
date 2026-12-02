/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_PEOPLEINSTANCE_IMPL_HPP
#define EPMODEL_PEOPLEINSTANCE_IMPL_HPP

#include "EPModelAPI.hpp"
#include "SpaceLoadInstance_Impl.hpp"

#include <boost/optional.hpp>

#include <string>

namespace openstudio {
namespace epmodel {

  class ModelObject;
  class PeopleDefinition;
  class Schedule;

  namespace detail {

    struct LoadContext;

    class EPMODEL_API PeopleInstance_Impl : public SpaceLoadInstance_Impl
    {
     public:
      using SpaceLoadInstance_Impl::SpaceLoadInstance_Impl;
      virtual ~PeopleInstance_Impl() override = default;

      PeopleDefinition peopleDefinition() const;
      bool setPeopleDefinition(const PeopleDefinition& definition);
      bool setDefinition(const SpaceLoadDefinition& definition) override;

      boost::optional<Schedule> numberofPeopleSchedule() const;
      bool isNumberofPeopleScheduleDefaulted() const;
      bool setNumberofPeopleSchedule(Schedule& schedule);
      void resetNumberofPeopleSchedule();

      boost::optional<Schedule> activityLevelSchedule() const;
      bool isActivityLevelScheduleDefaulted() const;
      bool setActivityLevelSchedule(Schedule& schedule);
      void resetActivityLevelSchedule();

      boost::optional<Schedule> workEfficiencySchedule() const;
      bool setWorkEfficiencySchedule(Schedule& schedule);
      void resetWorkEfficiencySchedule();

      std::string clothingInsulationCalculationMethod() const;
      bool setClothingInsulationCalculationMethod(const std::string& clothingInsulationCalculationMethod);

      boost::optional<Schedule> clothingInsulationCalculationMethodSchedule() const;
      bool setClothingInsulationCalculationMethodSchedule(Schedule& schedule);
      void resetClothingInsulationCalculationMethodSchedule();

      boost::optional<Schedule> clothingInsulationSchedule() const;
      bool setClothingInsulationSchedule(Schedule& schedule);
      void resetClothingInsulationSchedule();

      boost::optional<Schedule> airVelocitySchedule() const;
      bool setAirVelocitySchedule(Schedule& schedule);
      void resetAirVelocitySchedule();

      boost::optional<Schedule> ankleLevelAirVelocitySchedule() const;
      bool setAnkleLevelAirVelocitySchedule(Schedule& schedule);
      void resetAnkleLevelAirVelocitySchedule();

      boost::optional<ModelObject> surfaceNameAngleFactorListName() const;
      bool setSurfaceNameAngleFactorListName(const ModelObject& modelObject);
      void resetSurfaceNameAngleFactorListName();

      bool setMultiplier(double multiplier);
      void resetMultiplier();

      double coldStressTemperatureThreshold() const;
      bool isColdStressTemperatureThresholdDefaulted() const;
      bool setColdStressTemperatureThreshold(double coldStressTemperatureThreshold);
      void resetColdStressTemperatureThreshold();

      double heatStressTemperatureThreshold() const;
      bool isHeatStressTemperatureThresholdDefaulted() const;
      bool setHeatStressTemperatureThreshold(double heatStressTemperatureThreshold);
      void resetHeatStressTemperatureThreshold();

      boost::optional<double> numberOfPeople() const;
      boost::optional<double> peoplePerFloorArea() const;
      boost::optional<double> spaceFloorAreaPerPerson() const;

      double getNumberOfPeople(double floorArea) const;
      double getPeoplePerFloorArea(double floorArea) const;
      double getFloorAreaPerPerson(double floorArea) const;

      /** Assigns the shared 120 W/person activity level schedule, creating it if needed. */
      bool assignDefaultActivityLevelSchedule();

     protected:
      unsigned parentIndex() const override;
      unsigned definitionIndex() const override;
      unsigned multiplierIndex() const override;

      void doCanonicalize(LoadContext& context) override;

     private:
      REGISTER_LOGGER("openstudio.epmodel.PeopleInstance");
    };

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio

#endif
