/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "ElectricalStorage/ElectricalStorage.hpp"
#include "ElectricalStorage/ElectricalStorage_Impl.hpp"

#include "HVACComponent/ThermalZone.hpp"
#include "HVACComponent/ThermalZone_Impl.hpp"
#include "Model.hpp"
#include "ParentObject/ElectricLoadCenterDistribution.hpp"
#include "ParentObject/ElectricLoadCenterDistribution_Impl.hpp"

namespace openstudio {
namespace epmodel {

  namespace detail {

    boost::optional<ElectricLoadCenterDistribution> ElectricalStorage_Impl::electricLoadCenterDistribution() const {
      // Like OpenStudio Model, return nothing unless exactly one load center references this object.
      auto elcds = getObject<ModelObject>().getModelObjectSources<ElectricLoadCenterDistribution>(ElectricLoadCenterDistribution::iddObjectType());
      if (elcds.size() == 1u) {
        return elcds[0];
      }
      return boost::none;
    }

    boost::optional<ThermalZone> ElectricalStorage_Impl::thermalZone() const {
      return boost::none;
    }

    bool ElectricalStorage_Impl::setThermalZone(const ThermalZone& /*thermalZone*/) {
      return false;
    }

    void ElectricalStorage_Impl::resetThermalZone() {}

  }  // namespace detail

  ElectricalStorage::ElectricalStorage(IddObjectType type, const Model& model) : ParentObject(type, model) {}

  ElectricalStorage::ElectricalStorage(std::shared_ptr<ImplType> impl) : ParentObject(std::move(impl)) {}

  boost::optional<ElectricLoadCenterDistribution> ElectricalStorage::electricLoadCenterDistribution() const {
    return getImpl<detail::ElectricalStorage_Impl>()->electricLoadCenterDistribution();
  }

  boost::optional<ThermalZone> ElectricalStorage::thermalZone() const {
    return getImpl<detail::ElectricalStorage_Impl>()->thermalZone();
  }

  bool ElectricalStorage::setThermalZone(const ThermalZone& thermalZone) {
    return getImpl<detail::ElectricalStorage_Impl>()->setThermalZone(thermalZone);
  }

  void ElectricalStorage::resetThermalZone() {
    getImpl<detail::ElectricalStorage_Impl>()->resetThermalZone();
  }

}  // namespace epmodel
}  // namespace openstudio
