/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_INVERTER_HPP
#define EPMODEL_INVERTER_HPP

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
    class Inverter_Impl;
  }

  /** \brief Provides common access to the EnergyPlus inverter objects that an electric load center can use.
   *
   * \par EnergyPlus object
   * No single EnergyPlus object. This is the abstract base for the concrete
   * <code>ElectricLoadCenter:Inverter:*</code> object types that an
   * <code>ElectricLoadCenter:Distribution</code> can reference:
   * <code>ElectricLoadCenter:Inverter:LookUpTable</code>,
   * <code>ElectricLoadCenter:Inverter:PVWatts</code>, and
   * <code>ElectricLoadCenter:Inverter:Simple</code>.
   *
   * \par Important behavior
   * <code>electricLoadCenterDistribution()</code> returns the load center whose
   * <code>Inverter Name</code> field references this inverter, and is empty
   * unless exactly one load center references it.
   *
   * \par OpenStudio Model API
   * The corresponding OpenStudio Model class is
   * <code>openstudio::model::Inverter</code>.
   * No known public API differences.
   *
   * \par Known limitations
   * No known EPModel-specific limitations.
   */
  class EPMODEL_API Inverter : public ParentObject
  {
   public:
    virtual ~Inverter() override = default;
    Inverter(const Inverter& other) = default;
    Inverter(Inverter&& other) = default;
    Inverter& operator=(const Inverter&) = default;
    Inverter& operator=(Inverter&&) = default;

    boost::optional<ElectricLoadCenterDistribution> electricLoadCenterDistribution() const;

    boost::optional<ThermalZone> thermalZone() const;
    bool setThermalZone(const ThermalZone& thermalZone);
    void resetThermalZone();

   protected:
    using ImplType = detail::Inverter_Impl;

    friend class Model;
    friend class openstudio::IdfObject;
    friend class openstudio::detail::IdfObject_Impl;
    friend class detail::Inverter_Impl;

    Inverter(IddObjectType type, const Model& model);
    explicit Inverter(std::shared_ptr<ImplType> impl);

   private:
    REGISTER_LOGGER("openstudio.epmodel.Inverter");
  };

  using OptionalInverter = boost::optional<Inverter>;
  using InverterVector = std::vector<Inverter>;

}  // namespace epmodel
}  // namespace openstudio

#endif
