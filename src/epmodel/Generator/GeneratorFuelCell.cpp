/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "GeneratorFuelCell.hpp"
#include "GeneratorFuelCell_Impl.hpp"

#include "Model.hpp"

#include <utilities/idd/IddEnums.hxx>

namespace openstudio {
namespace epmodel {

  namespace detail {

    const std::vector<std::string>& GeneratorFuelCell_Impl::outputVariableNames() const {
      static const std::vector<std::string> result{
        "Generator Produced AC Electricity Rate", "Generator Produced AC Electricity Energy", "Generator Produced Thermal Rate",
        "Generator Produced Thermal Energy", "Generator Fuel HHV Basis Energy", "Generator Fuel HHV Basis Rate", "Generator Fuel LHV Basis Energy",
        "Generator Fuel Consumption Rate LHV Basis", "Generator Zone Sensible Heat Transfer Rate", "Generator Zone Sensible Heat Transfer Energy",
        "Generator Zone Convection Heat Transfer Rate", "Generator Zone Radiation Heat Transfer Rate",

        // From FuelSupply object
        "Generator Fuel Compressor Electricity Rate", "Generator Fuel Compressor Electricity Energy", "Generator Fuel Compressor Skin Heat Loss Rate",
        "Generator Air Inlet Temperature", "Generator Air Molar Flow Rate", "Generator Ancillary AC Electricity Energy",
        "Generator Ancillary AC Electricity Rate", "Generator Blower Electricity Energy", "Generator Blower Electricity Rate",
        "Generator Blower Skin Heat Loss Rate", "Generator DC Power Efficiency", "Generator DC Storage Charging Energy",
        "Generator DC Storage Discharging Energy", "Generator DC Storage Discharging Power", "Generator Electric Storage Charge State",
        "Generator Fuel Cell Model Iteration Count", "Generator Fuel Inlet Temperature", "Generator Fuel Molar Flow Rate",
        "Generator Fuel Reformer Water Inlet Temperature", "Generator Fuel Reformer Water Molar Flow Rate",
        "Generator Fuel Reformer Water Pump Electricity Energy", "Generator Fuel Reformer Water Pump Electricity Rate",
        "Generator Heat Recovery Exit Gas H2O Vapor Fraction", "Generator Heat Recovery Exit Gas Temperature",
        "Generator Heat Recovery Water Condensate Molar Flow Rate", "Generator Inverter Loss Power", "Generator Number of Cycles",
        "Generator Power Module Entering Air Enthalpy", "Generator Power Module Entering Air Temperature",
        "Generator Power Module Entering Fuel Enthalpy", "Generator Power Module Entering Fuel Temperature",
        "Generator Power Module Entering Reforming Water Enthalpy", "Generator Power Module Entering Reforming Water Temperature",
        "Generator Power Module Skin Heat Loss Rate", "Generator Produced DC Electricity Rate", "Generator Product Gas Ar Molar Flow Rate",
        "Generator Product Gas CO2 Molar Flow Rate", "Generator Product Gas Enthalpy", "Generator Product Gas H2O Vapor Molar Flow Rate",
        "Generator Product Gas Molar Flow Rate", "Generator Product Gas N2 Molar Flow Rate", "Generator Product Gas O2 Molar Flow Rate",
        "Generator Product Gas Temperature", "Generator Root Solver Iteration Count", "Generator Produced DC Electricity Energy"

      };
      return result;
    }

  }  // namespace detail

  GeneratorFuelCell::GeneratorFuelCell(const Model& model) : ModelObject(GeneratorFuelCell::iddObjectType(), model) {}

  GeneratorFuelCell::GeneratorFuelCell(std::shared_ptr<detail::GeneratorFuelCell_Impl> impl) : ModelObject(std::move(impl)) {}

  IddObjectType GeneratorFuelCell::iddObjectType() {
    return IddObjectType::Generator_FuelCell;
  }

}  // namespace epmodel
}  // namespace openstudio
