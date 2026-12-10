/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_GENERATOR_IMPL_HPP
#define EPMODEL_GENERATOR_IMPL_HPP

#include "EPModelAPI.hpp"
#include "ParentObject/ParentObject_Impl.hpp"

namespace openstudio {
namespace epmodel {

  class Schedule;
  class ElectricLoadCenterDistribution;

  namespace detail {

    class EPMODEL_API Generator_Impl : public ParentObject_Impl
    {
     public:
      using ParentObject_Impl::ParentObject_Impl;
      virtual ~Generator_Impl() override = default;

      // Also takes the generator off its load center's ElectricLoadCenter:Generators list
      virtual std::vector<IdfObject> remove() override;

      std::string generatorObjectType() const;

      // Concrete generators override these when their EnergyPlus object has the corresponding field.
      virtual boost::optional<double> ratedElectricPowerOutput() const;
      virtual boost::optional<Schedule> availabilitySchedule() const;
      virtual boost::optional<double> ratedThermaltoElectricalPowerRatio() const;

      boost::optional<ElectricLoadCenterDistribution> electricLoadCenterDistribution() const;

      // EnergyPlus reads the rated power and availability schedule from the generator's row in each load center's
      // ElectricLoadCenter:Generators list. Setters that change those values call this to rewrite the rows.
      void updateElectricLoadCenterRows();
    };

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio

#endif
