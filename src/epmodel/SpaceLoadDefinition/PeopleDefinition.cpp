/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "PeopleDefinition.hpp"
#include "PeopleDefinition_Impl.hpp"

#include "Model.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/core/Compare.hpp>
#include <utilities/math/FloatCompare.hpp>
#include <utilities/idd/People_Definition_FieldEnums.hxx>
#include <utilities/idd/IddEnums.hxx>
#include <utilities/idd/IddFactory.hxx>
#include <utilities/idd/IddObject.hpp>

namespace openstudio {
namespace epmodel {

  PeopleDefinition::PeopleDefinition(const Model& model) : SpaceLoadDefinition(PeopleDefinition::iddObjectType(), model) {
    OS_ASSERT(setNumberofPeople(0.0));
    OS_ASSERT(setFractionRadiant(0.3));
  }

  PeopleDefinition::PeopleDefinition(std::shared_ptr<detail::PeopleDefinition_Impl> impl) : SpaceLoadDefinition(std::move(impl)) {}

  IddObjectType PeopleDefinition::iddObjectType() {
    return IddObjectType::People_Definition;
  }

  std::vector<std::string> PeopleDefinition::numberofPeopleCalculationMethodValues() {
    return getIddKeyNames(IddFactory::instance().getObject(iddObjectType()).get(),
                          openstudio::People_DefinitionFields::NumberofPeopleCalculationMethod);
  }

  std::vector<std::string> PeopleDefinition::meanRadiantTemperatureCalculationTypeValues() {
    return getIddKeyNames(IddFactory::instance().getObject(iddObjectType()).get(),
                          openstudio::People_DefinitionFields::MeanRadiantTemperatureCalculationType);
  }

  std::vector<std::string> PeopleDefinition::thermalComfortModelTypeValues() {
    return getIddKeyNames(IddFactory::instance().getObject(iddObjectType()).get(), openstudio::People_DefinitionFields::ThermalComfortModel1Type);
  }

  std::string PeopleDefinition::numberofPeopleCalculationMethod() const {
    return getImpl<detail::PeopleDefinition_Impl>()->numberofPeopleCalculationMethod();
  }

  bool PeopleDefinition::setNumberOfPeopleCalculationMethod(const std::string& method, double floorArea) {
    return getImpl<detail::PeopleDefinition_Impl>()->setNumberOfPeopleCalculationMethod(method, floorArea);
  }

  boost::optional<double> PeopleDefinition::numberofPeople() const {
    return getImpl<detail::PeopleDefinition_Impl>()->numberofPeople();
  }

  bool PeopleDefinition::setNumberofPeople(double numberofPeople) {
    return getImpl<detail::PeopleDefinition_Impl>()->setNumberofPeople(numberofPeople);
  }

  boost::optional<double> PeopleDefinition::peopleperSpaceFloorArea() const {
    return getImpl<detail::PeopleDefinition_Impl>()->peopleperSpaceFloorArea();
  }

  bool PeopleDefinition::setPeopleperSpaceFloorArea(double peopleperSpaceFloorArea) {
    return getImpl<detail::PeopleDefinition_Impl>()->setPeopleperSpaceFloorArea(peopleperSpaceFloorArea);
  }

  boost::optional<double> PeopleDefinition::spaceFloorAreaperPerson() const {
    return getImpl<detail::PeopleDefinition_Impl>()->spaceFloorAreaperPerson();
  }

  bool PeopleDefinition::setSpaceFloorAreaperPerson(double spaceFloorAreaperPerson) {
    return getImpl<detail::PeopleDefinition_Impl>()->setSpaceFloorAreaperPerson(spaceFloorAreaperPerson);
  }

  double PeopleDefinition::fractionRadiant() const {
    return getImpl<detail::PeopleDefinition_Impl>()->fractionRadiant();
  }

  bool PeopleDefinition::setFractionRadiant(double fractionRadiant) {
    return getImpl<detail::PeopleDefinition_Impl>()->setFractionRadiant(fractionRadiant);
  }

  boost::optional<double> PeopleDefinition::sensibleHeatFraction() const {
    return getImpl<detail::PeopleDefinition_Impl>()->sensibleHeatFraction();
  }

  bool PeopleDefinition::isSensibleHeatFractionDefaulted() const {
    return getImpl<detail::PeopleDefinition_Impl>()->isSensibleHeatFractionDefaulted();
  }

  bool PeopleDefinition::isSensibleHeatFractionAutocalculated() const {
    return getImpl<detail::PeopleDefinition_Impl>()->isSensibleHeatFractionAutocalculated();
  }

  bool PeopleDefinition::setSensibleHeatFraction(double sensibleHeatFraction) {
    return getImpl<detail::PeopleDefinition_Impl>()->setSensibleHeatFraction(sensibleHeatFraction);
  }

  void PeopleDefinition::resetSensibleHeatFraction() {
    getImpl<detail::PeopleDefinition_Impl>()->resetSensibleHeatFraction();
  }

  void PeopleDefinition::autocalculateSensibleHeatFraction() {
    getImpl<detail::PeopleDefinition_Impl>()->autocalculateSensibleHeatFraction();
  }

  double PeopleDefinition::carbonDioxideGenerationRate() const {
    return getImpl<detail::PeopleDefinition_Impl>()->carbonDioxideGenerationRate();
  }

  bool PeopleDefinition::isCarbonDioxideGenerationRateDefaulted() const {
    return getImpl<detail::PeopleDefinition_Impl>()->isCarbonDioxideGenerationRateDefaulted();
  }

  bool PeopleDefinition::setCarbonDioxideGenerationRate(double carbonDioxideGenerationRate) {
    return getImpl<detail::PeopleDefinition_Impl>()->setCarbonDioxideGenerationRate(carbonDioxideGenerationRate);
  }

  void PeopleDefinition::resetCarbonDioxideGenerationRate() {
    getImpl<detail::PeopleDefinition_Impl>()->resetCarbonDioxideGenerationRate();
  }

  bool PeopleDefinition::enableASHRAE55ComfortWarnings() const {
    return getImpl<detail::PeopleDefinition_Impl>()->enableASHRAE55ComfortWarnings();
  }

  bool PeopleDefinition::isEnableASHRAE55ComfortWarningsDefaulted() const {
    return getImpl<detail::PeopleDefinition_Impl>()->isEnableASHRAE55ComfortWarningsDefaulted();
  }

  bool PeopleDefinition::setEnableASHRAE55ComfortWarnings(bool enableASHRAE55ComfortWarnings) {
    return getImpl<detail::PeopleDefinition_Impl>()->setEnableASHRAE55ComfortWarnings(enableASHRAE55ComfortWarnings);
  }

  void PeopleDefinition::resetEnableASHRAE55ComfortWarnings() {
    getImpl<detail::PeopleDefinition_Impl>()->resetEnableASHRAE55ComfortWarnings();
  }

  std::string PeopleDefinition::meanRadiantTemperatureCalculationType() const {
    return getImpl<detail::PeopleDefinition_Impl>()->meanRadiantTemperatureCalculationType();
  }

  bool PeopleDefinition::isMeanRadiantTemperatureCalculationTypeDefaulted() const {
    return getImpl<detail::PeopleDefinition_Impl>()->isMeanRadiantTemperatureCalculationTypeDefaulted();
  }

  bool PeopleDefinition::setMeanRadiantTemperatureCalculationType(const std::string& meanRadiantTemperatureCalculationType) {
    return getImpl<detail::PeopleDefinition_Impl>()->setMeanRadiantTemperatureCalculationType(meanRadiantTemperatureCalculationType);
  }

  void PeopleDefinition::resetMeanRadiantTemperatureCalculationType() {
    getImpl<detail::PeopleDefinition_Impl>()->resetMeanRadiantTemperatureCalculationType();
  }

  boost::optional<std::string> PeopleDefinition::getThermalComfortModelType(int i) const {
    return getImpl<detail::PeopleDefinition_Impl>()->getThermalComfortModelType(i);
  }

  int PeopleDefinition::numThermalComfortModelTypes() const {
    return getImpl<detail::PeopleDefinition_Impl>()->numThermalComfortModelTypes();
  }

  bool PeopleDefinition::pushThermalComfortModelType(const std::string& thermalComfortModelType) {
    return getImpl<detail::PeopleDefinition_Impl>()->pushThermalComfortModelType(thermalComfortModelType);
  }

  bool PeopleDefinition::setThermalComfortModelType(int i, const std::string& thermalComfortModelType) {
    return getImpl<detail::PeopleDefinition_Impl>()->setThermalComfortModelType(i, thermalComfortModelType);
  }

  bool PeopleDefinition::eraseThermalComfortModelType(int i) {
    return getImpl<detail::PeopleDefinition_Impl>()->eraseThermalComfortModelType(i);
  }

  double PeopleDefinition::getNumberOfPeople(double floorArea) const {
    return getImpl<detail::PeopleDefinition_Impl>()->getNumberOfPeople(floorArea);
  }

  double PeopleDefinition::getPeoplePerFloorArea(double floorArea) const {
    return getImpl<detail::PeopleDefinition_Impl>()->getPeoplePerFloorArea(floorArea);
  }

  double PeopleDefinition::getFloorAreaPerPerson(double floorArea) const {
    return getImpl<detail::PeopleDefinition_Impl>()->getFloorAreaPerPerson(floorArea);
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    std::string PeopleDefinition_Impl::numberofPeopleCalculationMethod() const {
      auto value = getString(openstudio::People_DefinitionFields::NumberofPeopleCalculationMethod, true);
      OS_ASSERT(value);
      return *value;
    }

    bool PeopleDefinition_Impl::setNumberOfPeopleCalculationMethod(const std::string& method, double floorArea) {
      if (istringEqual("People", method)) {
        return setNumberofPeople(getNumberOfPeople(floorArea));
      }
      if (istringEqual("People/Area", method)) {
        return setPeopleperSpaceFloorArea(getPeoplePerFloorArea(floorArea));
      }
      if (istringEqual("Area/Person", method)) {
        return setSpaceFloorAreaperPerson(getFloorAreaPerPerson(floorArea));
      }
      return false;
    }

    boost::optional<double> PeopleDefinition_Impl::numberofPeople() const {
      if (istringEqual("People", numberofPeopleCalculationMethod())) {
        return getDouble(openstudio::People_DefinitionFields::NumberofPeople, true);
      }
      return boost::none;
    }

    bool PeopleDefinition_Impl::setNumberofPeople(double numberofPeople) {
      // The IDD rejects invalid values; write the value first so nothing else changes on failure.
      if (!setDouble(openstudio::People_DefinitionFields::NumberofPeople, numberofPeople)) {
        return false;
      }
      OS_ASSERT(setString(openstudio::People_DefinitionFields::NumberofPeopleCalculationMethod, "People"));
      OS_ASSERT(setString(openstudio::People_DefinitionFields::PeopleperFloorArea, ""));
      OS_ASSERT(setString(openstudio::People_DefinitionFields::FloorAreaperPerson, ""));
      return true;
    }

    boost::optional<double> PeopleDefinition_Impl::peopleperSpaceFloorArea() const {
      if (istringEqual("People/Area", numberofPeopleCalculationMethod())) {
        return getDouble(openstudio::People_DefinitionFields::PeopleperFloorArea, true);
      }
      return boost::none;
    }

    bool PeopleDefinition_Impl::setPeopleperSpaceFloorArea(double peopleperSpaceFloorArea) {
      // The IDD rejects invalid values; write the value first so nothing else changes on failure.
      if (!setDouble(openstudio::People_DefinitionFields::PeopleperFloorArea, peopleperSpaceFloorArea)) {
        return false;
      }
      OS_ASSERT(setString(openstudio::People_DefinitionFields::NumberofPeopleCalculationMethod, "People/Area"));
      OS_ASSERT(setString(openstudio::People_DefinitionFields::NumberofPeople, ""));
      OS_ASSERT(setString(openstudio::People_DefinitionFields::FloorAreaperPerson, ""));
      return true;
    }

    boost::optional<double> PeopleDefinition_Impl::spaceFloorAreaperPerson() const {
      if (istringEqual("Area/Person", numberofPeopleCalculationMethod())) {
        return getDouble(openstudio::People_DefinitionFields::FloorAreaperPerson, true);
      }
      return boost::none;
    }

    bool PeopleDefinition_Impl::setSpaceFloorAreaperPerson(double spaceFloorAreaperPerson) {
      // The IDD rejects invalid values; write the value first so nothing else changes on failure.
      if (!setDouble(openstudio::People_DefinitionFields::FloorAreaperPerson, spaceFloorAreaperPerson)) {
        return false;
      }
      OS_ASSERT(setString(openstudio::People_DefinitionFields::NumberofPeopleCalculationMethod, "Area/Person"));
      OS_ASSERT(setString(openstudio::People_DefinitionFields::NumberofPeople, ""));
      OS_ASSERT(setString(openstudio::People_DefinitionFields::PeopleperFloorArea, ""));
      return true;
    }

    double PeopleDefinition_Impl::fractionRadiant() const {
      auto value = getDouble(openstudio::People_DefinitionFields::FractionRadiant, true);
      OS_ASSERT(value);
      return *value;
    }

    bool PeopleDefinition_Impl::setFractionRadiant(double fractionRadiant) {
      return setDouble(openstudio::People_DefinitionFields::FractionRadiant, fractionRadiant);
    }

    boost::optional<double> PeopleDefinition_Impl::sensibleHeatFraction() const {
      return getDouble(openstudio::People_DefinitionFields::SensibleHeatFraction, true);
    }

    bool PeopleDefinition_Impl::isSensibleHeatFractionDefaulted() const {
      return isEmpty(openstudio::People_DefinitionFields::SensibleHeatFraction);
    }

    bool PeopleDefinition_Impl::isSensibleHeatFractionAutocalculated() const {
      if (auto value = getString(openstudio::People_DefinitionFields::SensibleHeatFraction, true)) {
        return istringEqual("Autocalculate", *value);
      }
      return false;
    }

    bool PeopleDefinition_Impl::setSensibleHeatFraction(double sensibleHeatFraction) {
      return setDouble(openstudio::People_DefinitionFields::SensibleHeatFraction, sensibleHeatFraction);
    }

    void PeopleDefinition_Impl::resetSensibleHeatFraction() {
      OS_ASSERT(setString(openstudio::People_DefinitionFields::SensibleHeatFraction, ""));
    }

    void PeopleDefinition_Impl::autocalculateSensibleHeatFraction() {
      OS_ASSERT(setString(openstudio::People_DefinitionFields::SensibleHeatFraction, "Autocalculate"));
    }

    double PeopleDefinition_Impl::carbonDioxideGenerationRate() const {
      auto value = getDouble(openstudio::People_DefinitionFields::CarbonDioxideGenerationRate, true);
      OS_ASSERT(value);
      return *value;
    }

    bool PeopleDefinition_Impl::isCarbonDioxideGenerationRateDefaulted() const {
      return isEmpty(openstudio::People_DefinitionFields::CarbonDioxideGenerationRate);
    }

    bool PeopleDefinition_Impl::setCarbonDioxideGenerationRate(double carbonDioxideGenerationRate) {
      return setDouble(openstudio::People_DefinitionFields::CarbonDioxideGenerationRate, carbonDioxideGenerationRate);
    }

    void PeopleDefinition_Impl::resetCarbonDioxideGenerationRate() {
      OS_ASSERT(setString(openstudio::People_DefinitionFields::CarbonDioxideGenerationRate, ""));
    }

    bool PeopleDefinition_Impl::enableASHRAE55ComfortWarnings() const {
      auto value = getString(openstudio::People_DefinitionFields::EnableASHRAE55ComfortWarnings, true);
      OS_ASSERT(value);
      return istringEqual("Yes", *value);
    }

    bool PeopleDefinition_Impl::isEnableASHRAE55ComfortWarningsDefaulted() const {
      return isEmpty(openstudio::People_DefinitionFields::EnableASHRAE55ComfortWarnings);
    }

    bool PeopleDefinition_Impl::setEnableASHRAE55ComfortWarnings(bool enableASHRAE55ComfortWarnings) {
      return setString(openstudio::People_DefinitionFields::EnableASHRAE55ComfortWarnings, enableASHRAE55ComfortWarnings ? "Yes" : "No");
    }

    void PeopleDefinition_Impl::resetEnableASHRAE55ComfortWarnings() {
      OS_ASSERT(setString(openstudio::People_DefinitionFields::EnableASHRAE55ComfortWarnings, ""));
    }

    std::string PeopleDefinition_Impl::meanRadiantTemperatureCalculationType() const {
      auto value = getString(openstudio::People_DefinitionFields::MeanRadiantTemperatureCalculationType, true);
      OS_ASSERT(value);
      return *value;
    }

    bool PeopleDefinition_Impl::isMeanRadiantTemperatureCalculationTypeDefaulted() const {
      return isEmpty(openstudio::People_DefinitionFields::MeanRadiantTemperatureCalculationType);
    }

    bool PeopleDefinition_Impl::setMeanRadiantTemperatureCalculationType(const std::string& meanRadiantTemperatureCalculationType) {
      return setString(openstudio::People_DefinitionFields::MeanRadiantTemperatureCalculationType, meanRadiantTemperatureCalculationType);
    }

    void PeopleDefinition_Impl::resetMeanRadiantTemperatureCalculationType() {
      OS_ASSERT(setString(openstudio::People_DefinitionFields::MeanRadiantTemperatureCalculationType, ""));
    }

    std::vector<std::string> PeopleDefinition_Impl::thermalComfortModelTypes() const {
      std::vector<std::string> result;
      for (unsigned index = openstudio::People_DefinitionFields::ThermalComfortModel1Type;
           index <= openstudio::People_DefinitionFields::ThermalComfortModel7Type; ++index) {
        if (auto value = getString(index, false, true)) {
          result.push_back(*value);
        }
      }
      return result;
    }

    bool PeopleDefinition_Impl::setThermalComfortModelTypes(const std::vector<std::string>& types) {
      constexpr unsigned firstIndex = openstudio::People_DefinitionFields::ThermalComfortModel1Type;
      constexpr unsigned lastIndex = openstudio::People_DefinitionFields::ThermalComfortModel7Type;
      if (types.size() > (lastIndex - firstIndex + 1)) {
        return false;
      }

      std::vector<std::string> previous;
      for (unsigned index = firstIndex; index <= lastIndex; ++index) {
        previous.push_back(getString(index, false, false).value_or(""));
      }

      for (unsigned index = firstIndex; index <= lastIndex; ++index) {
        const auto offset = index - firstIndex;
        const std::string value = (offset < types.size()) ? types[offset] : "";
        if (value.empty() && (index >= numFields())) {
          // Don't grow the object just to write trailing blanks.
          continue;
        }
        if (!setString(index, value)) {
          // The IDD rejected a key: put every field back as it was.
          for (unsigned restoreIndex = firstIndex; restoreIndex <= lastIndex; ++restoreIndex) {
            OS_ASSERT(setString(restoreIndex, previous[restoreIndex - firstIndex]));
          }
          return false;
        }
      }
      return true;
    }

    boost::optional<std::string> PeopleDefinition_Impl::getThermalComfortModelType(int i) const {
      const auto types = thermalComfortModelTypes();
      if ((i < 0) || (i >= static_cast<int>(types.size()))) {
        return boost::none;
      }
      return types[i];
    }

    int PeopleDefinition_Impl::numThermalComfortModelTypes() const {
      return static_cast<int>(thermalComfortModelTypes().size());
    }

    bool PeopleDefinition_Impl::pushThermalComfortModelType(const std::string& thermalComfortModelType) {
      auto types = thermalComfortModelTypes();
      types.push_back(thermalComfortModelType);
      return setThermalComfortModelTypes(types);
    }

    bool PeopleDefinition_Impl::setThermalComfortModelType(int i, const std::string& thermalComfortModelType) {
      auto types = thermalComfortModelTypes();
      const auto n = static_cast<int>(types.size());
      if (i == n) {
        return pushThermalComfortModelType(thermalComfortModelType);
      }
      if ((i < 0) || (i > n)) {
        return false;
      }
      types[i] = thermalComfortModelType;
      return setThermalComfortModelTypes(types);
    }

    bool PeopleDefinition_Impl::eraseThermalComfortModelType(int i) {
      auto types = thermalComfortModelTypes();
      if ((i < 0) || (i >= static_cast<int>(types.size()))) {
        return false;
      }
      types.erase(types.begin() + i);
      return setThermalComfortModelTypes(types);
    }

    // Canonical form guarantees that the value for the selected method is present, see doCanonicalize.
    double PeopleDefinition_Impl::getNumberOfPeople(double floorArea) const {
      const auto method = numberofPeopleCalculationMethod();
      if (istringEqual("People", method)) {
        return numberofPeople().get();
      }
      if (istringEqual("People/Area", method)) {
        return peopleperSpaceFloorArea().get() * floorArea;
      }
      if (istringEqual("Area/Person", method)) {
        const double areaPerPerson = spaceFloorAreaperPerson().get();
        if (equal(areaPerPerson, 0.0)) {
          LOG_AND_THROW("Calculation would require division by zero.");
        }
        return floorArea / areaPerPerson;
      }
      OS_ASSERT(false);
      return 0.0;
    }

    double PeopleDefinition_Impl::getPeoplePerFloorArea(double floorArea) const {
      const auto method = numberofPeopleCalculationMethod();
      if (istringEqual("People", method)) {
        if (equal(floorArea, 0.0)) {
          LOG_AND_THROW("Calculation would require division by zero.");
        }
        return numberofPeople().get() / floorArea;
      }
      if (istringEqual("People/Area", method)) {
        return peopleperSpaceFloorArea().get();
      }
      if (istringEqual("Area/Person", method)) {
        const double areaPerPerson = spaceFloorAreaperPerson().get();
        if (equal(areaPerPerson, 0.0)) {
          LOG_AND_THROW("Calculation would require division by zero.");
        }
        return 1.0 / areaPerPerson;
      }
      OS_ASSERT(false);
      return 0.0;
    }

    double PeopleDefinition_Impl::getFloorAreaPerPerson(double floorArea) const {
      const auto method = numberofPeopleCalculationMethod();
      if (istringEqual("People", method)) {
        const double numPeople = numberofPeople().get();
        if (equal(numPeople, 0.0)) {
          LOG_AND_THROW("Calculation would require division by zero.");
        }
        return floorArea / numPeople;
      }
      if (istringEqual("People/Area", method)) {
        const double peoplePerArea = peopleperSpaceFloorArea().get();
        if (equal(peoplePerArea, 0.0)) {
          LOG_AND_THROW("Calculation would require division by zero.");
        }
        return 1.0 / peoplePerArea;
      }
      if (istringEqual("Area/Person", method)) {
        return spaceFloorAreaperPerson().get();
      }
      OS_ASSERT(false);
      return 0.0;
    }

    void PeopleDefinition_Impl::doCanonicalize(LoadContext& context) {
      // getNumberOfPeople() and friends rely on the value for the selected method being present.
      const auto method = numberofPeopleCalculationMethod();
      unsigned activeField = openstudio::People_DefinitionFields::NumberofPeople;
      if (istringEqual("People/Area", method)) {
        activeField = openstudio::People_DefinitionFields::PeopleperFloorArea;
      } else if (istringEqual("Area/Person", method)) {
        activeField = openstudio::People_DefinitionFields::FloorAreaperPerson;
      }
      if (getDouble(activeField)) {
        return;
      }

      const std::string description = "People:Definition '" + nameString() + "'";
      if (!context.repairEnabled()) {
        addLoadWarning(context, description + " has no value for its '" + method + "' number of people calculation method.");
        return;
      }
      if (activeField == openstudio::People_DefinitionFields::FloorAreaperPerson) {
        // Zero floor area per person would be a division by zero (EnergyPlus terminates, and getNumberOfPeople throws). EnergyPlus treats the
        // blank value as zero occupants, so store that explicitly with the People method.
        OS_ASSERT(setNumberofPeople(0.0));
        addLoadWarning(context, "Set the blank 'Area/Person' value of " + description + " to zero occupants using the 'People' method.");
        return;
      }
      OS_ASSERT(setDouble(activeField, 0.0));
      addLoadWarning(context, "Set the blank '" + method + "' value of " + description + " to zero.");
    }

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio
