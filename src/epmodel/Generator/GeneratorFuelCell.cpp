/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "GeneratorFuelCell.hpp"
#include "GeneratorFuelCell_Impl.hpp"

#include "Model.hpp"
#include "ModelObject/GeneratorFuelCellPowerModule.hpp"
#include "ModelObject/GeneratorFuelCellPowerModule_Impl.hpp"

#include <utilities/idd/Generator_FuelCell_FieldEnums.hxx>
#include <utilities/idd/Generator_FuelCell_PowerModule_FieldEnums.hxx>
#include <utilities/idd/IddEnums.hxx>

namespace openstudio {
namespace epmodel {

  GeneratorFuelCell::GeneratorFuelCell(const Model& model) : Generator(GeneratorFuelCell::iddObjectType(), model) {}

  GeneratorFuelCell::GeneratorFuelCell(std::shared_ptr<detail::GeneratorFuelCell_Impl> impl) : Generator(std::move(impl)) {}

  IddObjectType GeneratorFuelCell::iddObjectType() {
    return IddObjectType::Generator_FuelCell;
  }

  namespace detail {

    boost::optional<double> GeneratorFuelCell_Impl::ratedElectricPowerOutput() const {
      // Like OpenStudio Model, report the power module's nominal electrical power
      if (auto powerModule = getObject<ModelObject>().getModelObjectTarget<GeneratorFuelCellPowerModule>(
            openstudio::Generator_FuelCellFields::PowerModuleName)) {
        return powerModule->getDouble(openstudio::Generator_FuelCell_PowerModuleFields::NominalElectricalPower, true);
      }
      return boost::none;
    }

  }  // namespace detail

}  // namespace epmodel
}  // namespace openstudio
