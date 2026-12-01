/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "GasEquipmentDefinition.hpp"
#include "GasEquipmentDefinition_Impl.hpp"

#include "Model.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/core/Compare.hpp>
#include <utilities/math/FloatCompare.hpp>
#include <utilities/idd/GasEquipment_Definition_FieldEnums.hxx>
#include <utilities/idd/IddEnums.hxx>
#include <utilities/idd/IddFactory.hxx>
#include <utilities/idd/IddObject.hpp>

namespace openstudio {
namespace epmodel {

  GasEquipmentDefinition::GasEquipmentDefinition(const Model& model) : SpaceLoadDefinition(GasEquipmentDefinition::iddObjectType(), model) {
    OS_ASSERT(setDesignLevel(0.0));
  }

  GasEquipmentDefinition::GasEquipmentDefinition(std::shared_ptr<detail::GasEquipmentDefinition_Impl> impl) : SpaceLoadDefinition(std::move(impl)) {}

  IddObjectType GasEquipmentDefinition::iddObjectType() {
    return IddObjectType::GasEquipment_Definition;
  }

  std::vector<std::string> GasEquipmentDefinition::validDesignLevelCalculationMethodValues() {
    return getIddKeyNames(IddFactory::instance().getObject(iddObjectType()).get(),
                          openstudio::GasEquipment_DefinitionFields::DesignLevelCalculationMethod);
  }

  std::string GasEquipmentDefinition::designLevelCalculationMethod() const {
    return getImpl<detail::GasEquipmentDefinition_Impl>()->designLevelCalculationMethod();
  }

  bool GasEquipmentDefinition::setDesignLevelCalculationMethod(const std::string& method, double floorArea, double numPeople) {
    return getImpl<detail::GasEquipmentDefinition_Impl>()->setDesignLevelCalculationMethod(method, floorArea, numPeople);
  }

  boost::optional<double> GasEquipmentDefinition::designLevel() const {
    return getImpl<detail::GasEquipmentDefinition_Impl>()->designLevel();
  }

  bool GasEquipmentDefinition::setDesignLevel(double designLevel) {
    return getImpl<detail::GasEquipmentDefinition_Impl>()->setDesignLevel(designLevel);
  }

  boost::optional<double> GasEquipmentDefinition::wattsperSpaceFloorArea() const {
    return getImpl<detail::GasEquipmentDefinition_Impl>()->wattsperSpaceFloorArea();
  }

  bool GasEquipmentDefinition::setWattsperSpaceFloorArea(double wattsperSpaceFloorArea) {
    return getImpl<detail::GasEquipmentDefinition_Impl>()->setWattsperSpaceFloorArea(wattsperSpaceFloorArea);
  }

  boost::optional<double> GasEquipmentDefinition::wattsperPerson() const {
    return getImpl<detail::GasEquipmentDefinition_Impl>()->wattsperPerson();
  }

  bool GasEquipmentDefinition::setWattsperPerson(double wattsperPerson) {
    return getImpl<detail::GasEquipmentDefinition_Impl>()->setWattsperPerson(wattsperPerson);
  }

  double GasEquipmentDefinition::fractionLatent() const {
    return getImpl<detail::GasEquipmentDefinition_Impl>()->fractionLatent();
  }

  bool GasEquipmentDefinition::isFractionLatentDefaulted() const {
    return getImpl<detail::GasEquipmentDefinition_Impl>()->isFractionLatentDefaulted();
  }

  bool GasEquipmentDefinition::setFractionLatent(double fractionLatent) {
    return getImpl<detail::GasEquipmentDefinition_Impl>()->setFractionLatent(fractionLatent);
  }

  void GasEquipmentDefinition::resetFractionLatent() {
    getImpl<detail::GasEquipmentDefinition_Impl>()->resetFractionLatent();
  }

  double GasEquipmentDefinition::fractionRadiant() const {
    return getImpl<detail::GasEquipmentDefinition_Impl>()->fractionRadiant();
  }

  bool GasEquipmentDefinition::isFractionRadiantDefaulted() const {
    return getImpl<detail::GasEquipmentDefinition_Impl>()->isFractionRadiantDefaulted();
  }

  bool GasEquipmentDefinition::setFractionRadiant(double fractionRadiant) {
    return getImpl<detail::GasEquipmentDefinition_Impl>()->setFractionRadiant(fractionRadiant);
  }

  void GasEquipmentDefinition::resetFractionRadiant() {
    getImpl<detail::GasEquipmentDefinition_Impl>()->resetFractionRadiant();
  }

  double GasEquipmentDefinition::fractionLost() const {
    return getImpl<detail::GasEquipmentDefinition_Impl>()->fractionLost();
  }

  bool GasEquipmentDefinition::isFractionLostDefaulted() const {
    return getImpl<detail::GasEquipmentDefinition_Impl>()->isFractionLostDefaulted();
  }

  bool GasEquipmentDefinition::setFractionLost(double fractionLost) {
    return getImpl<detail::GasEquipmentDefinition_Impl>()->setFractionLost(fractionLost);
  }

  void GasEquipmentDefinition::resetFractionLost() {
    getImpl<detail::GasEquipmentDefinition_Impl>()->resetFractionLost();
  }

  double GasEquipmentDefinition::carbonDioxideGenerationRate() const {
    return getImpl<detail::GasEquipmentDefinition_Impl>()->carbonDioxideGenerationRate();
  }

  bool GasEquipmentDefinition::isCarbonDioxideGenerationRateDefaulted() const {
    return getImpl<detail::GasEquipmentDefinition_Impl>()->isCarbonDioxideGenerationRateDefaulted();
  }

  bool GasEquipmentDefinition::setCarbonDioxideGenerationRate(double carbonDioxideGenerationRate) {
    return getImpl<detail::GasEquipmentDefinition_Impl>()->setCarbonDioxideGenerationRate(carbonDioxideGenerationRate);
  }

  void GasEquipmentDefinition::resetCarbonDioxideGenerationRate() {
    getImpl<detail::GasEquipmentDefinition_Impl>()->resetCarbonDioxideGenerationRate();
  }

  double GasEquipmentDefinition::getDesignLevel(double floorArea, double numPeople) const {
    return getImpl<detail::GasEquipmentDefinition_Impl>()->getDesignLevel(floorArea, numPeople);
  }

  double GasEquipmentDefinition::getPowerPerFloorArea(double floorArea, double numPeople) const {
    return getImpl<detail::GasEquipmentDefinition_Impl>()->getPowerPerFloorArea(floorArea, numPeople);
  }

  double GasEquipmentDefinition::getPowerPerPerson(double floorArea, double numPeople) const {
    return getImpl<detail::GasEquipmentDefinition_Impl>()->getPowerPerPerson(floorArea, numPeople);
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    std::string GasEquipmentDefinition_Impl::designLevelCalculationMethod() const {
      auto value = getString(openstudio::GasEquipment_DefinitionFields::DesignLevelCalculationMethod, true);
      OS_ASSERT(value);
      return *value;
    }

    bool GasEquipmentDefinition_Impl::setDesignLevelCalculationMethod(const std::string& method, double floorArea, double numPeople) {
      if (istringEqual("EquipmentLevel", method)) {
        return setDesignLevel(getDesignLevel(floorArea, numPeople));
      }
      if (istringEqual("Watts/Area", method) || istringEqual("Power/Area", method)) {
        return setWattsperSpaceFloorArea(getPowerPerFloorArea(floorArea, numPeople));
      }
      if (istringEqual("Watts/Person", method) || istringEqual("Power/Person", method)) {
        return setWattsperPerson(getPowerPerPerson(floorArea, numPeople));
      }
      return false;
    }

    bool GasEquipmentDefinition_Impl::isDesignLevelMethod() const {
      return istringEqual("EquipmentLevel", designLevelCalculationMethod());
    }

    // EnergyPlus accepts Power/Area and Power/Person as aliases of Watts/Area and Watts/Person.
    bool GasEquipmentDefinition_Impl::isPowerPerFloorAreaMethod() const {
      const auto method = designLevelCalculationMethod();
      return istringEqual("Watts/Area", method) || istringEqual("Power/Area", method);
    }

    bool GasEquipmentDefinition_Impl::isPowerPerPersonMethod() const {
      const auto method = designLevelCalculationMethod();
      return istringEqual("Watts/Person", method) || istringEqual("Power/Person", method);
    }

    boost::optional<double> GasEquipmentDefinition_Impl::designLevel() const {
      if (isDesignLevelMethod()) {
        return getDouble(openstudio::GasEquipment_DefinitionFields::DesignLevel, true);
      }
      return boost::none;
    }

    bool GasEquipmentDefinition_Impl::setDesignLevel(double designLevel) {
      // The IDD rejects invalid values; write the value first so nothing else changes on failure.
      if (!setDouble(openstudio::GasEquipment_DefinitionFields::DesignLevel, designLevel)) {
        return false;
      }
      OS_ASSERT(setString(openstudio::GasEquipment_DefinitionFields::DesignLevelCalculationMethod, "EquipmentLevel"));
      OS_ASSERT(setString(openstudio::GasEquipment_DefinitionFields::PowerperFloorArea, ""));
      OS_ASSERT(setString(openstudio::GasEquipment_DefinitionFields::PowerperPerson, ""));
      return true;
    }

    boost::optional<double> GasEquipmentDefinition_Impl::wattsperSpaceFloorArea() const {
      if (isPowerPerFloorAreaMethod()) {
        return getDouble(openstudio::GasEquipment_DefinitionFields::PowerperFloorArea, true);
      }
      return boost::none;
    }

    bool GasEquipmentDefinition_Impl::setWattsperSpaceFloorArea(double wattsperSpaceFloorArea) {
      // The IDD rejects invalid values; write the value first so nothing else changes on failure.
      if (!setDouble(openstudio::GasEquipment_DefinitionFields::PowerperFloorArea, wattsperSpaceFloorArea)) {
        return false;
      }
      OS_ASSERT(setString(openstudio::GasEquipment_DefinitionFields::DesignLevelCalculationMethod, "Watts/Area"));
      OS_ASSERT(setString(openstudio::GasEquipment_DefinitionFields::DesignLevel, ""));
      OS_ASSERT(setString(openstudio::GasEquipment_DefinitionFields::PowerperPerson, ""));
      return true;
    }

    boost::optional<double> GasEquipmentDefinition_Impl::wattsperPerson() const {
      if (isPowerPerPersonMethod()) {
        return getDouble(openstudio::GasEquipment_DefinitionFields::PowerperPerson, true);
      }
      return boost::none;
    }

    bool GasEquipmentDefinition_Impl::setWattsperPerson(double wattsperPerson) {
      // The IDD rejects invalid values; write the value first so nothing else changes on failure.
      if (!setDouble(openstudio::GasEquipment_DefinitionFields::PowerperPerson, wattsperPerson)) {
        return false;
      }
      OS_ASSERT(setString(openstudio::GasEquipment_DefinitionFields::DesignLevelCalculationMethod, "Watts/Person"));
      OS_ASSERT(setString(openstudio::GasEquipment_DefinitionFields::DesignLevel, ""));
      OS_ASSERT(setString(openstudio::GasEquipment_DefinitionFields::PowerperFloorArea, ""));
      return true;
    }

    double GasEquipmentDefinition_Impl::fractionLatent() const {
      auto value = getDouble(openstudio::GasEquipment_DefinitionFields::FractionLatent, true);
      OS_ASSERT(value);
      return *value;
    }

    bool GasEquipmentDefinition_Impl::isFractionLatentDefaulted() const {
      return isEmpty(openstudio::GasEquipment_DefinitionFields::FractionLatent);
    }

    bool GasEquipmentDefinition_Impl::setFractionLatent(double fractionLatent) {
      const double fractionRadiantAndLost = fractionRadiant() + fractionLost();
      if ((fractionLatent + fractionRadiantAndLost) > 1.0) {
        LOG(Error, "Radiant Fraction and Lost Fraction sum to " << fractionRadiantAndLost << " and you supplied a Latent Fraction of "
                                                                << fractionLatent << " which would result in a sum greater than 1.0");
        return false;
      }
      return setDouble(openstudio::GasEquipment_DefinitionFields::FractionLatent, fractionLatent);
    }

    void GasEquipmentDefinition_Impl::resetFractionLatent() {
      OS_ASSERT(setString(openstudio::GasEquipment_DefinitionFields::FractionLatent, ""));
    }

    double GasEquipmentDefinition_Impl::fractionRadiant() const {
      auto value = getDouble(openstudio::GasEquipment_DefinitionFields::FractionRadiant, true);
      OS_ASSERT(value);
      return *value;
    }

    bool GasEquipmentDefinition_Impl::isFractionRadiantDefaulted() const {
      return isEmpty(openstudio::GasEquipment_DefinitionFields::FractionRadiant);
    }

    bool GasEquipmentDefinition_Impl::setFractionRadiant(double fractionRadiant) {
      const double fractionLatentAndLost = fractionLatent() + fractionLost();
      if ((fractionRadiant + fractionLatentAndLost) > 1.0) {
        LOG(Error, "Latent Fraction and Lost Fraction sum to " << fractionLatentAndLost << " and you supplied a Radiant Fraction of "
                                                               << fractionRadiant << " which would result in a sum greater than 1.0");
        return false;
      }
      return setDouble(openstudio::GasEquipment_DefinitionFields::FractionRadiant, fractionRadiant);
    }

    void GasEquipmentDefinition_Impl::resetFractionRadiant() {
      OS_ASSERT(setString(openstudio::GasEquipment_DefinitionFields::FractionRadiant, ""));
    }

    double GasEquipmentDefinition_Impl::fractionLost() const {
      auto value = getDouble(openstudio::GasEquipment_DefinitionFields::FractionLost, true);
      OS_ASSERT(value);
      return *value;
    }

    bool GasEquipmentDefinition_Impl::isFractionLostDefaulted() const {
      return isEmpty(openstudio::GasEquipment_DefinitionFields::FractionLost);
    }

    bool GasEquipmentDefinition_Impl::setFractionLost(double fractionLost) {
      const double fractionLatentAndRadiant = fractionLatent() + fractionRadiant();
      if ((fractionLost + fractionLatentAndRadiant) > 1.0) {
        LOG(Error, "Latent Fraction and Radiant Fraction sum to " << fractionLatentAndRadiant << " and you supplied a Lost Fraction of "
                                                                  << fractionLost << " which would result in a sum greater than 1.0");
        return false;
      }
      return setDouble(openstudio::GasEquipment_DefinitionFields::FractionLost, fractionLost);
    }

    void GasEquipmentDefinition_Impl::resetFractionLost() {
      OS_ASSERT(setString(openstudio::GasEquipment_DefinitionFields::FractionLost, ""));
    }

    double GasEquipmentDefinition_Impl::carbonDioxideGenerationRate() const {
      auto value = getDouble(openstudio::GasEquipment_DefinitionFields::CarbonDioxideGenerationRate, true);
      OS_ASSERT(value);
      return *value;
    }

    bool GasEquipmentDefinition_Impl::isCarbonDioxideGenerationRateDefaulted() const {
      return isEmpty(openstudio::GasEquipment_DefinitionFields::CarbonDioxideGenerationRate);
    }

    bool GasEquipmentDefinition_Impl::setCarbonDioxideGenerationRate(double carbonDioxideGenerationRate) {
      return setDouble(openstudio::GasEquipment_DefinitionFields::CarbonDioxideGenerationRate, carbonDioxideGenerationRate);
    }

    void GasEquipmentDefinition_Impl::resetCarbonDioxideGenerationRate() {
      OS_ASSERT(setString(openstudio::GasEquipment_DefinitionFields::CarbonDioxideGenerationRate, ""));
    }

    // Canonical form guarantees that the value for the selected method is present, see doCanonicalize.
    double GasEquipmentDefinition_Impl::getDesignLevel(double floorArea, double numPeople) const {
      if (isDesignLevelMethod()) {
        return designLevel().get();
      }
      if (isPowerPerFloorAreaMethod()) {
        return wattsperSpaceFloorArea().get() * floorArea;
      }
      if (isPowerPerPersonMethod()) {
        return wattsperPerson().get() * numPeople;
      }
      OS_ASSERT(false);
      return 0.0;
    }

    double GasEquipmentDefinition_Impl::getPowerPerFloorArea(double floorArea, double numPeople) const {
      if (isDesignLevelMethod()) {
        if (equal(floorArea, 0.0)) {
          LOG_AND_THROW("Calculation would require division by zero.");
        }
        return designLevel().get() / floorArea;
      }
      if (isPowerPerFloorAreaMethod()) {
        return wattsperSpaceFloorArea().get();
      }
      if (isPowerPerPersonMethod()) {
        if (equal(floorArea, 0.0)) {
          LOG_AND_THROW("Calculation would require division by zero.");
        }
        return wattsperPerson().get() * numPeople / floorArea;
      }
      OS_ASSERT(false);
      return 0.0;
    }

    double GasEquipmentDefinition_Impl::getPowerPerPerson(double floorArea, double numPeople) const {
      if (isDesignLevelMethod()) {
        if (equal(numPeople, 0.0)) {
          LOG_AND_THROW("Calculation would require division by zero.");
        }
        return designLevel().get() / numPeople;
      }
      if (isPowerPerFloorAreaMethod()) {
        if (equal(numPeople, 0.0)) {
          LOG_AND_THROW("Calculation would require division by zero.");
        }
        return wattsperSpaceFloorArea().get() * floorArea / numPeople;
      }
      if (isPowerPerPersonMethod()) {
        return wattsperPerson().get();
      }
      OS_ASSERT(false);
      return 0.0;
    }

    void GasEquipmentDefinition_Impl::doCanonicalize(LoadContext& context) {
      // getDesignLevel() and friends rely on the value for the selected method being present.
      const auto method = designLevelCalculationMethod();
      unsigned activeField = openstudio::GasEquipment_DefinitionFields::DesignLevel;
      if (isPowerPerFloorAreaMethod()) {
        activeField = openstudio::GasEquipment_DefinitionFields::PowerperFloorArea;
      } else if (isPowerPerPersonMethod()) {
        activeField = openstudio::GasEquipment_DefinitionFields::PowerperPerson;
      }
      if (getDouble(activeField)) {
        return;
      }

      const std::string description = "GasEquipment:Definition '" + nameString() + "'";
      if (!context.repairEnabled()) {
        addLoadWarning(context, description + " has no value for its '" + method + "' design level calculation method.");
        return;
      }
      OS_ASSERT(setDouble(activeField, 0.0));
      addLoadWarning(context, "Set the blank '" + method + "' value of " + description + " to zero.");
    }

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio
