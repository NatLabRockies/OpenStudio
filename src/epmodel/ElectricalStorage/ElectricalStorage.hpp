/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_ELECTRICALSTORAGE_HPP
#define EPMODEL_ELECTRICALSTORAGE_HPP

#include "EPModelAPI.hpp"
#include "ParentObject/ParentObject.hpp"

#include <utilities/idd/IddEnums.hxx>

#include <memory>
#include <vector>

namespace openstudio {
namespace epmodel {

  class Model;
  class ThermalZone;
  class ElectricLoadCenterDistribution;

  namespace detail {
    class ElectricalStorage_Impl;
  }

  /** \brief Provides common access to the EnergyPlus electrical storage objects that an electric load center can use.
   *
   * \par EnergyPlus object
   * No single EnergyPlus object. This is the abstract base for the concrete
   * <code>ElectricLoadCenter:Storage:*</code> object types that an
   * <code>ElectricLoadCenter:Distribution</code> can reference:
   * <code>ElectricLoadCenter:Storage:LiIonNMCBattery</code> and
   * <code>ElectricLoadCenter:Storage:Simple</code>.
   *
   * \par Important behavior
   * <code>electricLoadCenterDistribution()</code> returns the load center whose
   * <code>Electrical Storage Object Name</code> field references this storage,
   * and is empty unless exactly one load center references it.
   *
   * \par OpenStudio Model API
   * The corresponding OpenStudio Model class is
   * <code>openstudio::model::ElectricalStorage</code>.
   * No known public API differences.
   *
   * \par Known limitations
   * No known EPModel-specific limitations.
   */
  class EPMODEL_API ElectricalStorage : public ParentObject
  {
   public:
    virtual ~ElectricalStorage() override = default;
    ElectricalStorage(const ElectricalStorage& other) = default;
    ElectricalStorage(ElectricalStorage&& other) = default;
    ElectricalStorage& operator=(const ElectricalStorage&) = default;
    ElectricalStorage& operator=(ElectricalStorage&&) = default;

    boost::optional<ElectricLoadCenterDistribution> electricLoadCenterDistribution() const;

    boost::optional<ThermalZone> thermalZone() const;
    bool setThermalZone(const ThermalZone& thermalZone);
    void resetThermalZone();

   protected:
    using ImplType = detail::ElectricalStorage_Impl;

    friend class Model;
    friend class openstudio::IdfObject;
    friend class openstudio::detail::IdfObject_Impl;
    friend class detail::ElectricalStorage_Impl;

    ElectricalStorage(IddObjectType type, const Model& model);
    explicit ElectricalStorage(std::shared_ptr<ImplType> impl);

   private:
    REGISTER_LOGGER("openstudio.epmodel.ElectricalStorage");
  };

  using OptionalElectricalStorage = boost::optional<ElectricalStorage>;
  using ElectricalStorageVector = std::vector<ElectricalStorage>;

}  // namespace epmodel
}  // namespace openstudio

#endif
