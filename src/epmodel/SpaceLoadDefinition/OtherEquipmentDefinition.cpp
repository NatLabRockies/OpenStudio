/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "OtherEquipmentDefinition.hpp"
#include "OtherEquipmentDefinition_Impl.hpp"

#include "Model.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/core/Compare.hpp>
#include <utilities/math/FloatCompare.hpp>
#include <utilities/idd/OtherEquipment_Definition_FieldEnums.hxx>
#include <utilities/idd/IddEnums.hxx>
#include <utilities/idd/IddFactory.hxx>
#include <utilities/idd/IddObject.hpp>

namespace openstudio {
namespace epmodel {

  OtherEquipmentDefinition::OtherEquipmentDefinition(const Model& model) : SpaceLoadDefinition(OtherEquipmentDefinition::iddObjectType(), model) {
    OS_ASSERT(setDesignLevel(0.0));
  }

  OtherEquipmentDefinition::OtherEquipmentDefinition(std::shared_ptr<detail::OtherEquipmentDefinition_Impl> impl)
    : SpaceLoadDefinition(std::move(impl)) {}

  IddObjectType OtherEquipmentDefinition::iddObjectType() {
    return IddObjectType::OtherEquipment_Definition;
  }

  std::vector<std::string> OtherEquipmentDefinition::validDesignLevelCalculationMethodValues() {
    return getIddKeyNames(IddFactory::instance().getObject(iddObjectType()).get(),
                          openstudio::OtherEquipment_DefinitionFields::DesignLevelCalculationMethod);
  }

  std::string OtherEquipmentDefinition::designLevelCalculationMethod() const {
    return getImpl<detail::OtherEquipmentDefinition_Impl>()->designLevelCalculationMethod();
  }

  bool OtherEquipmentDefinition::setDesignLevelCalculationMethod(const std::string& method, double floorArea, double numPeople) {
    return getImpl<detail::OtherEquipmentDefinition_Impl>()->setDesignLevelCalculationMethod(method, floorArea, numPeople);
  }

  boost::optional<double> OtherEquipmentDefinition::designLevel() const {
    return getImpl<detail::OtherEquipmentDefinition_Impl>()->designLevel();
  }

  bool OtherEquipmentDefinition::setDesignLevel(double designLevel) {
    return getImpl<detail::OtherEquipmentDefinition_Impl>()->setDesignLevel(designLevel);
  }

  boost::optional<double> OtherEquipmentDefinition::wattsperSpaceFloorArea() const {
    return getImpl<detail::OtherEquipmentDefinition_Impl>()->wattsperSpaceFloorArea();
  }

  bool OtherEquipmentDefinition::setWattsperSpaceFloorArea(double wattsperSpaceFloorArea) {
    return getImpl<detail::OtherEquipmentDefinition_Impl>()->setWattsperSpaceFloorArea(wattsperSpaceFloorArea);
  }

  boost::optional<double> OtherEquipmentDefinition::wattsperPerson() const {
    return getImpl<detail::OtherEquipmentDefinition_Impl>()->wattsperPerson();
  }

  bool OtherEquipmentDefinition::setWattsperPerson(double wattsperPerson) {
    return getImpl<detail::OtherEquipmentDefinition_Impl>()->setWattsperPerson(wattsperPerson);
  }

  double OtherEquipmentDefinition::fractionLatent() const {
    return getImpl<detail::OtherEquipmentDefinition_Impl>()->fractionLatent();
  }

  bool OtherEquipmentDefinition::isFractionLatentDefaulted() const {
    return getImpl<detail::OtherEquipmentDefinition_Impl>()->isFractionLatentDefaulted();
  }

  bool OtherEquipmentDefinition::setFractionLatent(double fractionLatent) {
    return getImpl<detail::OtherEquipmentDefinition_Impl>()->setFractionLatent(fractionLatent);
  }

  void OtherEquipmentDefinition::resetFractionLatent() {
    getImpl<detail::OtherEquipmentDefinition_Impl>()->resetFractionLatent();
  }

  double OtherEquipmentDefinition::fractionRadiant() const {
    return getImpl<detail::OtherEquipmentDefinition_Impl>()->fractionRadiant();
  }

  bool OtherEquipmentDefinition::isFractionRadiantDefaulted() const {
    return getImpl<detail::OtherEquipmentDefinition_Impl>()->isFractionRadiantDefaulted();
  }

  bool OtherEquipmentDefinition::setFractionRadiant(double fractionRadiant) {
    return getImpl<detail::OtherEquipmentDefinition_Impl>()->setFractionRadiant(fractionRadiant);
  }

  void OtherEquipmentDefinition::resetFractionRadiant() {
    getImpl<detail::OtherEquipmentDefinition_Impl>()->resetFractionRadiant();
  }

  double OtherEquipmentDefinition::fractionLost() const {
    return getImpl<detail::OtherEquipmentDefinition_Impl>()->fractionLost();
  }

  bool OtherEquipmentDefinition::isFractionLostDefaulted() const {
    return getImpl<detail::OtherEquipmentDefinition_Impl>()->isFractionLostDefaulted();
  }

  bool OtherEquipmentDefinition::setFractionLost(double fractionLost) {
    return getImpl<detail::OtherEquipmentDefinition_Impl>()->setFractionLost(fractionLost);
  }

  void OtherEquipmentDefinition::resetFractionLost() {
    getImpl<detail::OtherEquipmentDefinition_Impl>()->resetFractionLost();
  }

  double OtherEquipmentDefinition::carbonDioxideGenerationRate() const {
    return getImpl<detail::OtherEquipmentDefinition_Impl>()->carbonDioxideGenerationRate();
  }

  bool OtherEquipmentDefinition::isCarbonDioxideGenerationRateDefaulted() const {
    return getImpl<detail::OtherEquipmentDefinition_Impl>()->isCarbonDioxideGenerationRateDefaulted();
  }

  bool OtherEquipmentDefinition::setCarbonDioxideGenerationRate(double carbonDioxideGenerationRate) {
    return getImpl<detail::OtherEquipmentDefinition_Impl>()->setCarbonDioxideGenerationRate(carbonDioxideGenerationRate);
  }

  void OtherEquipmentDefinition::resetCarbonDioxideGenerationRate() {
    getImpl<detail::OtherEquipmentDefinition_Impl>()->resetCarbonDioxideGenerationRate();
  }

  double OtherEquipmentDefinition::getDesignLevel(double floorArea, double numPeople) const {
    return getImpl<detail::OtherEquipmentDefinition_Impl>()->getDesignLevel(floorArea, numPeople);
  }

  double OtherEquipmentDefinition::getPowerPerFloorArea(double floorArea, double numPeople) const {
    return getImpl<detail::OtherEquipmentDefinition_Impl>()->getPowerPerFloorArea(floorArea, numPeople);
  }

  double OtherEquipmentDefinition::getPowerPerPerson(double floorArea, double numPeople) const {
    return getImpl<detail::OtherEquipmentDefinition_Impl>()->getPowerPerPerson(floorArea, numPeople);
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    std::string OtherEquipmentDefinition_Impl::designLevelCalculationMethod() const {
      auto value = getString(openstudio::OtherEquipment_DefinitionFields::DesignLevelCalculationMethod, true);
      OS_ASSERT(value);
      return *value;
    }

    bool OtherEquipmentDefinition_Impl::setDesignLevelCalculationMethod(const std::string& method, double floorArea, double numPeople) {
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

    bool OtherEquipmentDefinition_Impl::isDesignLevelMethod() const {
      return istringEqual("EquipmentLevel", designLevelCalculationMethod());
    }

    // EnergyPlus accepts Power/Area and Power/Person as aliases of Watts/Area and Watts/Person.
    bool OtherEquipmentDefinition_Impl::isPowerPerFloorAreaMethod() const {
      const auto method = designLevelCalculationMethod();
      return istringEqual("Watts/Area", method) || istringEqual("Power/Area", method);
    }

    bool OtherEquipmentDefinition_Impl::isPowerPerPersonMethod() const {
      const auto method = designLevelCalculationMethod();
      return istringEqual("Watts/Person", method) || istringEqual("Power/Person", method);
    }

    boost::optional<double> OtherEquipmentDefinition_Impl::designLevel() const {
      if (isDesignLevelMethod()) {
        return getDouble(openstudio::OtherEquipment_DefinitionFields::DesignLevel, true);
      }
      return boost::none;
    }

    bool OtherEquipmentDefinition_Impl::setDesignLevel(double designLevel) {
      // The IDD rejects invalid values; write the value first so nothing else changes on failure.
      if (!setDouble(openstudio::OtherEquipment_DefinitionFields::DesignLevel, designLevel)) {
        return false;
      }
      OS_ASSERT(setString(openstudio::OtherEquipment_DefinitionFields::DesignLevelCalculationMethod, "EquipmentLevel"));
      OS_ASSERT(setString(openstudio::OtherEquipment_DefinitionFields::PowerperFloorArea, ""));
      OS_ASSERT(setString(openstudio::OtherEquipment_DefinitionFields::PowerperPerson, ""));
      return true;
    }

    boost::optional<double> OtherEquipmentDefinition_Impl::wattsperSpaceFloorArea() const {
      if (isPowerPerFloorAreaMethod()) {
        return getDouble(openstudio::OtherEquipment_DefinitionFields::PowerperFloorArea, true);
      }
      return boost::none;
    }

    bool OtherEquipmentDefinition_Impl::setWattsperSpaceFloorArea(double wattsperSpaceFloorArea) {
      // The IDD rejects invalid values; write the value first so nothing else changes on failure.
      if (!setDouble(openstudio::OtherEquipment_DefinitionFields::PowerperFloorArea, wattsperSpaceFloorArea)) {
        return false;
      }
      OS_ASSERT(setString(openstudio::OtherEquipment_DefinitionFields::DesignLevelCalculationMethod, "Watts/Area"));
      OS_ASSERT(setString(openstudio::OtherEquipment_DefinitionFields::DesignLevel, ""));
      OS_ASSERT(setString(openstudio::OtherEquipment_DefinitionFields::PowerperPerson, ""));
      return true;
    }

    boost::optional<double> OtherEquipmentDefinition_Impl::wattsperPerson() const {
      if (isPowerPerPersonMethod()) {
        return getDouble(openstudio::OtherEquipment_DefinitionFields::PowerperPerson, true);
      }
      return boost::none;
    }

    bool OtherEquipmentDefinition_Impl::setWattsperPerson(double wattsperPerson) {
      // The IDD rejects invalid values; write the value first so nothing else changes on failure.
      if (!setDouble(openstudio::OtherEquipment_DefinitionFields::PowerperPerson, wattsperPerson)) {
        return false;
      }
      OS_ASSERT(setString(openstudio::OtherEquipment_DefinitionFields::DesignLevelCalculationMethod, "Watts/Person"));
      OS_ASSERT(setString(openstudio::OtherEquipment_DefinitionFields::DesignLevel, ""));
      OS_ASSERT(setString(openstudio::OtherEquipment_DefinitionFields::PowerperFloorArea, ""));
      return true;
    }

    double OtherEquipmentDefinition_Impl::fractionLatent() const {
      auto value = getDouble(openstudio::OtherEquipment_DefinitionFields::FractionLatent, true);
      OS_ASSERT(value);
      return *value;
    }

    bool OtherEquipmentDefinition_Impl::isFractionLatentDefaulted() const {
      return isEmpty(openstudio::OtherEquipment_DefinitionFields::FractionLatent);
    }

    bool OtherEquipmentDefinition_Impl::setFractionLatent(double fractionLatent) {
      const double fractionRadiantAndLost = fractionRadiant() + fractionLost();
      if ((fractionLatent + fractionRadiantAndLost) > 1.0) {
        LOG(Error, "Radiant Fraction and Lost Fraction sum to " << fractionRadiantAndLost << " and you supplied a Latent Fraction of "
                                                                << fractionLatent << " which would result in a sum greater than 1.0");
        return false;
      }
      return setDouble(openstudio::OtherEquipment_DefinitionFields::FractionLatent, fractionLatent);
    }

    void OtherEquipmentDefinition_Impl::resetFractionLatent() {
      OS_ASSERT(setString(openstudio::OtherEquipment_DefinitionFields::FractionLatent, ""));
    }

    double OtherEquipmentDefinition_Impl::fractionRadiant() const {
      auto value = getDouble(openstudio::OtherEquipment_DefinitionFields::FractionRadiant, true);
      OS_ASSERT(value);
      return *value;
    }

    bool OtherEquipmentDefinition_Impl::isFractionRadiantDefaulted() const {
      return isEmpty(openstudio::OtherEquipment_DefinitionFields::FractionRadiant);
    }

    bool OtherEquipmentDefinition_Impl::setFractionRadiant(double fractionRadiant) {
      const double fractionLatentAndLost = fractionLatent() + fractionLost();
      if ((fractionRadiant + fractionLatentAndLost) > 1.0) {
        LOG(Error, "Latent Fraction and Lost Fraction sum to " << fractionLatentAndLost << " and you supplied a Radiant Fraction of "
                                                               << fractionRadiant << " which would result in a sum greater than 1.0");
        return false;
      }
      return setDouble(openstudio::OtherEquipment_DefinitionFields::FractionRadiant, fractionRadiant);
    }

    void OtherEquipmentDefinition_Impl::resetFractionRadiant() {
      OS_ASSERT(setString(openstudio::OtherEquipment_DefinitionFields::FractionRadiant, ""));
    }

    double OtherEquipmentDefinition_Impl::fractionLost() const {
      auto value = getDouble(openstudio::OtherEquipment_DefinitionFields::FractionLost, true);
      OS_ASSERT(value);
      return *value;
    }

    bool OtherEquipmentDefinition_Impl::isFractionLostDefaulted() const {
      return isEmpty(openstudio::OtherEquipment_DefinitionFields::FractionLost);
    }

    bool OtherEquipmentDefinition_Impl::setFractionLost(double fractionLost) {
      const double fractionLatentAndRadiant = fractionLatent() + fractionRadiant();
      if ((fractionLost + fractionLatentAndRadiant) > 1.0) {
        LOG(Error, "Latent Fraction and Radiant Fraction sum to " << fractionLatentAndRadiant << " and you supplied a Lost Fraction of "
                                                                  << fractionLost << " which would result in a sum greater than 1.0");
        return false;
      }
      return setDouble(openstudio::OtherEquipment_DefinitionFields::FractionLost, fractionLost);
    }

    void OtherEquipmentDefinition_Impl::resetFractionLost() {
      OS_ASSERT(setString(openstudio::OtherEquipment_DefinitionFields::FractionLost, ""));
    }

    double OtherEquipmentDefinition_Impl::carbonDioxideGenerationRate() const {
      auto value = getDouble(openstudio::OtherEquipment_DefinitionFields::CarbonDioxideGenerationRate, true);
      OS_ASSERT(value);
      return *value;
    }

    bool OtherEquipmentDefinition_Impl::isCarbonDioxideGenerationRateDefaulted() const {
      return isEmpty(openstudio::OtherEquipment_DefinitionFields::CarbonDioxideGenerationRate);
    }

    bool OtherEquipmentDefinition_Impl::setCarbonDioxideGenerationRate(double carbonDioxideGenerationRate) {
      return setDouble(openstudio::OtherEquipment_DefinitionFields::CarbonDioxideGenerationRate, carbonDioxideGenerationRate);
    }

    void OtherEquipmentDefinition_Impl::resetCarbonDioxideGenerationRate() {
      OS_ASSERT(setString(openstudio::OtherEquipment_DefinitionFields::CarbonDioxideGenerationRate, ""));
    }

    // Canonical form guarantees that the value for the selected method is present, see doCanonicalize.
    double OtherEquipmentDefinition_Impl::getDesignLevel(double floorArea, double numPeople) const {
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

    double OtherEquipmentDefinition_Impl::getPowerPerFloorArea(double floorArea, double numPeople) const {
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

    double OtherEquipmentDefinition_Impl::getPowerPerPerson(double floorArea, double numPeople) const {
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

    void OtherEquipmentDefinition_Impl::doCanonicalize(LoadContext& context) {
      // getDesignLevel() and friends rely on the value for the selected method being present.
      const auto method = designLevelCalculationMethod();
      unsigned activeField = openstudio::OtherEquipment_DefinitionFields::DesignLevel;
      if (isPowerPerFloorAreaMethod()) {
        activeField = openstudio::OtherEquipment_DefinitionFields::PowerperFloorArea;
      } else if (isPowerPerPersonMethod()) {
        activeField = openstudio::OtherEquipment_DefinitionFields::PowerperPerson;
      }
      if (getDouble(activeField)) {
        return;
      }

      const std::string description = "OtherEquipment:Definition '" + nameString() + "'";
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
