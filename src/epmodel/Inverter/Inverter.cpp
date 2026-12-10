/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "Inverter/Inverter.hpp"
#include "Inverter/Inverter_Impl.hpp"

#include "HVACComponent/ThermalZone.hpp"
#include "HVACComponent/ThermalZone_Impl.hpp"
#include "Model.hpp"
#include "ParentObject/ElectricLoadCenterDistribution.hpp"
#include "ParentObject/ElectricLoadCenterDistribution_Impl.hpp"

namespace openstudio {
namespace epmodel {

  namespace detail {

    boost::optional<ElectricLoadCenterDistribution> Inverter_Impl::electricLoadCenterDistribution() const {
      // Like OpenStudio Model, return nothing unless exactly one load center references this object.
      auto elcds = getObject<ModelObject>().getModelObjectSources<ElectricLoadCenterDistribution>(ElectricLoadCenterDistribution::iddObjectType());
      if (elcds.size() == 1u) {
        return elcds[0];
      }
      return boost::none;
    }

    boost::optional<ThermalZone> Inverter_Impl::thermalZone() const {
      return boost::none;
    }

    bool Inverter_Impl::setThermalZone(const ThermalZone& /*thermalZone*/) {
      return false;
    }

    void Inverter_Impl::resetThermalZone() {}

  }  // namespace detail

  Inverter::Inverter(IddObjectType type, const Model& model) : ParentObject(type, model) {}

  Inverter::Inverter(std::shared_ptr<ImplType> impl) : ParentObject(std::move(impl)) {}

  boost::optional<ElectricLoadCenterDistribution> Inverter::electricLoadCenterDistribution() const {
    return getImpl<detail::Inverter_Impl>()->electricLoadCenterDistribution();
  }

  boost::optional<ThermalZone> Inverter::thermalZone() const {
    return getImpl<detail::Inverter_Impl>()->thermalZone();
  }

  bool Inverter::setThermalZone(const ThermalZone& thermalZone) {
    return getImpl<detail::Inverter_Impl>()->setThermalZone(thermalZone);
  }

  void Inverter::resetThermalZone() {
    getImpl<detail::Inverter_Impl>()->resetThermalZone();
  }

}  // namespace epmodel
}  // namespace openstudio
