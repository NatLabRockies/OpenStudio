/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "Generator/Generator.hpp"
#include "Generator/Generator_Impl.hpp"

#include "Model.hpp"
#include "ParentObject/ElectricLoadCenterDistribution.hpp"
#include "ParentObject/ElectricLoadCenterDistribution_Impl.hpp"
#include "Schedule/Schedule.hpp"
#include "Schedule/Schedule_Impl.hpp"

#include <utilities/idd/IddEnums.hxx>
#include <utilities/idd/IddObject.hpp>

namespace openstudio {
namespace epmodel {

  namespace detail {

    std::string Generator_Impl::generatorObjectType() const {
      return iddObject().name();
    }

    boost::optional<double> Generator_Impl::ratedElectricPowerOutput() const {
      return boost::none;
    }

    boost::optional<Schedule> Generator_Impl::availabilitySchedule() const {
      return boost::none;
    }

    boost::optional<double> Generator_Impl::ratedThermaltoElectricalPowerRatio() const {
      // EnergyPlus stores this ratio only on the ElectricLoadCenter:Generators list
      return boost::none;
    }

    boost::optional<ElectricLoadCenterDistribution> Generator_Impl::electricLoadCenterDistribution() const {
      // A load center references its generators through an ElectricLoadCenter:Generators list. Like OpenStudio Model,
      // return nothing unless exactly one load center references the list.
      for (const auto& list : getSources(IddObjectType::ElectricLoadCenter_Generators)) {
        auto elcds = list.getSources(ElectricLoadCenterDistribution::iddObjectType());
        if (elcds.size() == 1u) {
          return elcds[0].optionalCast<ElectricLoadCenterDistribution>();
        }
      }
      return boost::none;
    }

  }  // namespace detail

  Generator::Generator(IddObjectType type, const Model& model) : ParentObject(type, model) {}

  Generator::Generator(std::shared_ptr<ImplType> impl) : ParentObject(std::move(impl)) {}

  std::string Generator::generatorObjectType() const {
    return getImpl<detail::Generator_Impl>()->generatorObjectType();
  }

  boost::optional<double> Generator::ratedElectricPowerOutput() const {
    return getImpl<detail::Generator_Impl>()->ratedElectricPowerOutput();
  }

  boost::optional<Schedule> Generator::availabilitySchedule() const {
    return getImpl<detail::Generator_Impl>()->availabilitySchedule();
  }

  boost::optional<double> Generator::ratedThermaltoElectricalPowerRatio() const {
    return getImpl<detail::Generator_Impl>()->ratedThermaltoElectricalPowerRatio();
  }

  boost::optional<ElectricLoadCenterDistribution> Generator::electricLoadCenterDistribution() const {
    return getImpl<detail::Generator_Impl>()->electricLoadCenterDistribution();
  }

}  // namespace epmodel
}  // namespace openstudio
