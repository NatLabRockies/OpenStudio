/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_GENERATOR_HPP
#define EPMODEL_GENERATOR_HPP

#include "EPModelAPI.hpp"
#include "ParentObject/ParentObject.hpp"

#include <utilities/idd/IddEnums.hxx>

#include <memory>
#include <vector>

namespace openstudio {
namespace epmodel {

  class Model;
  class Schedule;
  class ElectricLoadCenterDistribution;

  namespace detail {
    class Generator_Impl;
  }

  /** \brief Provides common access to the EnergyPlus generator objects that an electric load center can dispatch.
   *
   * \par EnergyPlus object
   * No single EnergyPlus object. This is the abstract base for the concrete
   * <code>Generator:*</code> object types that EPModel wraps:
   * <code>Generator:FuelCell</code>, <code>Generator:MicroTurbine</code>,
   * <code>Generator:Photovoltaic</code>, <code>Generator:PVWatts</code>, and
   * <code>Generator:WindTurbine</code>. An
   * <code>ElectricLoadCenter:Generators</code> list can also reference generator
   * types that EPModel does not wrap yet.
   *
   * \par Important behavior
   * <code>electricLoadCenterDistribution()</code> returns the load center whose
   * <code>ElectricLoadCenter:Generators</code> list references this generator,
   * and is empty unless exactly one load center references that list.
   * <code>remove()</code> first takes the generator off that load center.
   *
   * EnergyPlus reads a generator's rated power and availability schedule from
   * its row in a load center's <code>ElectricLoadCenter:Generators</code> list.
   * <code>GeneratorPVWatts::setDCSystemCapacity(...)</code>,
   * <code>GeneratorMicroTurbine::setReferenceElectricalPowerOutput(...)</code>,
   * <code>GeneratorWindTurbine::setRatedPower(...)</code>,
   * <code>GeneratorWindTurbine::setAvailabilitySchedule(...)</code>, and
   * <code>GeneratorFuelCellPowerModule::setNominalElectricalPower(...)</code> and
   * <code>resetNominalElectricalPower()</code> rewrite those rows.
   *
   * \par OpenStudio Model API
   * The corresponding OpenStudio Model class is
   * <code>openstudio::model::Generator</code>.
   *
   * - <b>Changed:</b> OpenStudio Model keeps the availability schedule, the
   *   rated thermal-to-electrical power ratio, and the photovoltaic rated power
   *   in OpenStudio-only generator fields that the ForwardTranslator copies to
   *   the <code>ElectricLoadCenter:Generators</code> list. EnergyPlus stores them
   *   only on that list, so <code>availabilitySchedule()</code> is empty for
   *   every generator except <code>GeneratorWindTurbine</code>,
   *   <code>ratedThermaltoElectricalPowerRatio()</code> is always empty, and
   *   <code>ratedElectricPowerOutput()</code> is empty for
   *   <code>GeneratorPhotovoltaic</code>.
   *
   * \par Known limitations
   * Load center rows are rewritten only by the setters listed above and by
   * <code>ElectricLoadCenterDistribution::addGenerator(...)</code>. Rows read from an IDF keep their values until one
   * of those runs, and edits through lower-level field setters, or pointing a fuel cell at a different power module,
   * do not update them.
   */
  class EPMODEL_API Generator : public ParentObject
  {
   public:
    virtual ~Generator() override = default;
    Generator(const Generator& other) = default;
    Generator(Generator&& other) = default;
    Generator& operator=(const Generator&) = default;
    Generator& operator=(Generator&&) = default;

    std::string generatorObjectType() const;

    boost::optional<double> ratedElectricPowerOutput() const;

    boost::optional<Schedule> availabilitySchedule() const;

    boost::optional<double> ratedThermaltoElectricalPowerRatio() const;

    boost::optional<ElectricLoadCenterDistribution> electricLoadCenterDistribution() const;

   protected:
    using ImplType = detail::Generator_Impl;

    friend class Model;
    friend class openstudio::IdfObject;
    friend class openstudio::detail::IdfObject_Impl;
    friend class detail::Generator_Impl;

    Generator(IddObjectType type, const Model& model);
    explicit Generator(std::shared_ptr<ImplType> impl);

   private:
    REGISTER_LOGGER("openstudio.epmodel.Generator");
  };

  using OptionalGenerator = boost::optional<Generator>;
  using GeneratorVector = std::vector<Generator>;

}  // namespace epmodel
}  // namespace openstudio

#endif
