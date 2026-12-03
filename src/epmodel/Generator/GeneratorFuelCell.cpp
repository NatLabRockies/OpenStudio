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
        "Generator Fuel Consumption Rate LHV Basis", "FuelCell Heat Loss Rate to Zone", "FuelCell Heat Loss Energy to Zone",
        "FuelCell Convection Heat Loss Rate to Zone", "FuelCell Radiation Heat Loss Rate to Zone",

        // From FuelSupply object
        "Generator Fuel Compressor Electricity Rate", "Generator Fuel Compressor Electricity Energy", "Generator Fuel Compressor Skin Heat Loss Rate"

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
