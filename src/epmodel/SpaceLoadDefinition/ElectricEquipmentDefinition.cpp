/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "ElectricEquipmentDefinition.hpp"
#include "ElectricEquipmentDefinition_Impl.hpp"

#include "Model.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/core/Compare.hpp>
#include <utilities/math/FloatCompare.hpp>
#include <utilities/idd/ElectricEquipment_Definition_FieldEnums.hxx>
#include <utilities/idd/IddEnums.hxx>
#include <utilities/idd/IddFactory.hxx>
#include <utilities/idd/IddObject.hpp>

namespace openstudio {
namespace epmodel {

  ElectricEquipmentDefinition::ElectricEquipmentDefinition(const Model& model)
    : SpaceLoadDefinition(ElectricEquipmentDefinition::iddObjectType(), model) {
    OS_ASSERT(setDesignLevel(0.0));
  }

  ElectricEquipmentDefinition::ElectricEquipmentDefinition(std::shared_ptr<detail::ElectricEquipmentDefinition_Impl> impl)
    : SpaceLoadDefinition(std::move(impl)) {}

  IddObjectType ElectricEquipmentDefinition::iddObjectType() {
    return IddObjectType::ElectricEquipment_Definition;
  }

  std::vector<std::string> ElectricEquipmentDefinition::validDesignLevelCalculationMethodValues() {
    return getIddKeyNames(IddFactory::instance().getObject(iddObjectType()).get(),
                          openstudio::ElectricEquipment_DefinitionFields::DesignLevelCalculationMethod);
  }

  std::string ElectricEquipmentDefinition::designLevelCalculationMethod() const {
    return getImpl<detail::ElectricEquipmentDefinition_Impl>()->designLevelCalculationMethod();
  }

  bool ElectricEquipmentDefinition::setDesignLevelCalculationMethod(const std::string& method, double floorArea, double numPeople) {
    return getImpl<detail::ElectricEquipmentDefinition_Impl>()->setDesignLevelCalculationMethod(method, floorArea, numPeople);
  }

  boost::optional<double> ElectricEquipmentDefinition::designLevel() const {
    return getImpl<detail::ElectricEquipmentDefinition_Impl>()->designLevel();
  }

  bool ElectricEquipmentDefinition::setDesignLevel(double designLevel) {
    return getImpl<detail::ElectricEquipmentDefinition_Impl>()->setDesignLevel(designLevel);
  }

  boost::optional<double> ElectricEquipmentDefinition::wattsperSpaceFloorArea() const {
    return getImpl<detail::ElectricEquipmentDefinition_Impl>()->wattsperSpaceFloorArea();
  }

  bool ElectricEquipmentDefinition::setWattsperSpaceFloorArea(double wattsperSpaceFloorArea) {
    return getImpl<detail::ElectricEquipmentDefinition_Impl>()->setWattsperSpaceFloorArea(wattsperSpaceFloorArea);
  }

  boost::optional<double> ElectricEquipmentDefinition::wattsperPerson() const {
    return getImpl<detail::ElectricEquipmentDefinition_Impl>()->wattsperPerson();
  }

  bool ElectricEquipmentDefinition::setWattsperPerson(double wattsperPerson) {
    return getImpl<detail::ElectricEquipmentDefinition_Impl>()->setWattsperPerson(wattsperPerson);
  }

  double ElectricEquipmentDefinition::fractionLatent() const {
    return getImpl<detail::ElectricEquipmentDefinition_Impl>()->fractionLatent();
  }

  bool ElectricEquipmentDefinition::isFractionLatentDefaulted() const {
    return getImpl<detail::ElectricEquipmentDefinition_Impl>()->isFractionLatentDefaulted();
  }

  bool ElectricEquipmentDefinition::setFractionLatent(double fractionLatent) {
    return getImpl<detail::ElectricEquipmentDefinition_Impl>()->setFractionLatent(fractionLatent);
  }

  void ElectricEquipmentDefinition::resetFractionLatent() {
    getImpl<detail::ElectricEquipmentDefinition_Impl>()->resetFractionLatent();
  }

  double ElectricEquipmentDefinition::fractionRadiant() const {
    return getImpl<detail::ElectricEquipmentDefinition_Impl>()->fractionRadiant();
  }

  bool ElectricEquipmentDefinition::isFractionRadiantDefaulted() const {
    return getImpl<detail::ElectricEquipmentDefinition_Impl>()->isFractionRadiantDefaulted();
  }

  bool ElectricEquipmentDefinition::setFractionRadiant(double fractionRadiant) {
    return getImpl<detail::ElectricEquipmentDefinition_Impl>()->setFractionRadiant(fractionRadiant);
  }

  void ElectricEquipmentDefinition::resetFractionRadiant() {
    getImpl<detail::ElectricEquipmentDefinition_Impl>()->resetFractionRadiant();
  }

  double ElectricEquipmentDefinition::fractionLost() const {
    return getImpl<detail::ElectricEquipmentDefinition_Impl>()->fractionLost();
  }

  bool ElectricEquipmentDefinition::isFractionLostDefaulted() const {
    return getImpl<detail::ElectricEquipmentDefinition_Impl>()->isFractionLostDefaulted();
  }

  bool ElectricEquipmentDefinition::setFractionLost(double fractionLost) {
    return getImpl<detail::ElectricEquipmentDefinition_Impl>()->setFractionLost(fractionLost);
  }

  void ElectricEquipmentDefinition::resetFractionLost() {
    getImpl<detail::ElectricEquipmentDefinition_Impl>()->resetFractionLost();
  }

  double ElectricEquipmentDefinition::getDesignLevel(double floorArea, double numPeople) const {
    return getImpl<detail::ElectricEquipmentDefinition_Impl>()->getDesignLevel(floorArea, numPeople);
  }

  double ElectricEquipmentDefinition::getPowerPerFloorArea(double floorArea, double numPeople) const {
    return getImpl<detail::ElectricEquipmentDefinition_Impl>()->getPowerPerFloorArea(floorArea, numPeople);
  }

  double ElectricEquipmentDefinition::getPowerPerPerson(double floorArea, double numPeople) const {
    return getImpl<detail::ElectricEquipmentDefinition_Impl>()->getPowerPerPerson(floorArea, numPeople);
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    std::string ElectricEquipmentDefinition_Impl::designLevelCalculationMethod() const {
      auto value = getString(openstudio::ElectricEquipment_DefinitionFields::DesignLevelCalculationMethod, true);
      OS_ASSERT(value);
      return *value;
    }

    bool ElectricEquipmentDefinition_Impl::setDesignLevelCalculationMethod(const std::string& method, double floorArea, double numPeople) {
      if (istringEqual("EquipmentLevel", method)) {
        return setDesignLevel(getDesignLevel(floorArea, numPeople));
      }
      if (istringEqual("Watts/Area", method)) {
        return setWattsperSpaceFloorArea(getPowerPerFloorArea(floorArea, numPeople));
      }
      if (istringEqual("Watts/Person", method)) {
        return setWattsperPerson(getPowerPerPerson(floorArea, numPeople));
      }
      return false;
    }

    boost::optional<double> ElectricEquipmentDefinition_Impl::designLevel() const {
      if (istringEqual("EquipmentLevel", designLevelCalculationMethod())) {
        return getDouble(openstudio::ElectricEquipment_DefinitionFields::DesignLevel, true);
      }
      return boost::none;
    }

    bool ElectricEquipmentDefinition_Impl::setDesignLevel(double designLevel) {
      // The IDD rejects invalid values; write the value first so nothing else changes on failure.
      if (!setDouble(openstudio::ElectricEquipment_DefinitionFields::DesignLevel, designLevel)) {
        return false;
      }
      OS_ASSERT(setString(openstudio::ElectricEquipment_DefinitionFields::DesignLevelCalculationMethod, "EquipmentLevel"));
      OS_ASSERT(setString(openstudio::ElectricEquipment_DefinitionFields::WattsperFloorArea, ""));
      OS_ASSERT(setString(openstudio::ElectricEquipment_DefinitionFields::WattsperPerson, ""));
      return true;
    }

    boost::optional<double> ElectricEquipmentDefinition_Impl::wattsperSpaceFloorArea() const {
      if (istringEqual("Watts/Area", designLevelCalculationMethod())) {
        return getDouble(openstudio::ElectricEquipment_DefinitionFields::WattsperFloorArea, true);
      }
      return boost::none;
    }

    bool ElectricEquipmentDefinition_Impl::setWattsperSpaceFloorArea(double wattsperSpaceFloorArea) {
      // The IDD rejects invalid values; write the value first so nothing else changes on failure.
      if (!setDouble(openstudio::ElectricEquipment_DefinitionFields::WattsperFloorArea, wattsperSpaceFloorArea)) {
        return false;
      }
      OS_ASSERT(setString(openstudio::ElectricEquipment_DefinitionFields::DesignLevelCalculationMethod, "Watts/Area"));
      OS_ASSERT(setString(openstudio::ElectricEquipment_DefinitionFields::DesignLevel, ""));
      OS_ASSERT(setString(openstudio::ElectricEquipment_DefinitionFields::WattsperPerson, ""));
      return true;
    }

    boost::optional<double> ElectricEquipmentDefinition_Impl::wattsperPerson() const {
      if (istringEqual("Watts/Person", designLevelCalculationMethod())) {
        return getDouble(openstudio::ElectricEquipment_DefinitionFields::WattsperPerson, true);
      }
      return boost::none;
    }

    bool ElectricEquipmentDefinition_Impl::setWattsperPerson(double wattsperPerson) {
      // The IDD rejects invalid values; write the value first so nothing else changes on failure.
      if (!setDouble(openstudio::ElectricEquipment_DefinitionFields::WattsperPerson, wattsperPerson)) {
        return false;
      }
      OS_ASSERT(setString(openstudio::ElectricEquipment_DefinitionFields::DesignLevelCalculationMethod, "Watts/Person"));
      OS_ASSERT(setString(openstudio::ElectricEquipment_DefinitionFields::DesignLevel, ""));
      OS_ASSERT(setString(openstudio::ElectricEquipment_DefinitionFields::WattsperFloorArea, ""));
      return true;
    }

    double ElectricEquipmentDefinition_Impl::fractionLatent() const {
      auto value = getDouble(openstudio::ElectricEquipment_DefinitionFields::FractionLatent, true);
      OS_ASSERT(value);
      return *value;
    }

    bool ElectricEquipmentDefinition_Impl::isFractionLatentDefaulted() const {
      return isEmpty(openstudio::ElectricEquipment_DefinitionFields::FractionLatent);
    }

    bool ElectricEquipmentDefinition_Impl::setFractionLatent(double fractionLatent) {
      const double fractionRadiantAndLost = fractionRadiant() + fractionLost();
      if ((fractionLatent + fractionRadiantAndLost) > 1.0) {
        LOG(Error, "Radiant Fraction and Lost Fraction sum to " << fractionRadiantAndLost << " and you supplied a Latent Fraction of "
                                                                << fractionLatent << " which would result in a sum greater than 1.0");
        return false;
      }
      return setDouble(openstudio::ElectricEquipment_DefinitionFields::FractionLatent, fractionLatent);
    }

    void ElectricEquipmentDefinition_Impl::resetFractionLatent() {
      OS_ASSERT(setString(openstudio::ElectricEquipment_DefinitionFields::FractionLatent, ""));
    }

    double ElectricEquipmentDefinition_Impl::fractionRadiant() const {
      auto value = getDouble(openstudio::ElectricEquipment_DefinitionFields::FractionRadiant, true);
      OS_ASSERT(value);
      return *value;
    }

    bool ElectricEquipmentDefinition_Impl::isFractionRadiantDefaulted() const {
      return isEmpty(openstudio::ElectricEquipment_DefinitionFields::FractionRadiant);
    }

    bool ElectricEquipmentDefinition_Impl::setFractionRadiant(double fractionRadiant) {
      const double fractionLatentAndLost = fractionLatent() + fractionLost();
      if ((fractionRadiant + fractionLatentAndLost) > 1.0) {
        LOG(Error, "Latent Fraction and Lost Fraction sum to " << fractionLatentAndLost << " and you supplied a Radiant Fraction of "
                                                               << fractionRadiant << " which would result in a sum greater than 1.0");
        return false;
      }
      return setDouble(openstudio::ElectricEquipment_DefinitionFields::FractionRadiant, fractionRadiant);
    }

    void ElectricEquipmentDefinition_Impl::resetFractionRadiant() {
      OS_ASSERT(setString(openstudio::ElectricEquipment_DefinitionFields::FractionRadiant, ""));
    }

    double ElectricEquipmentDefinition_Impl::fractionLost() const {
      auto value = getDouble(openstudio::ElectricEquipment_DefinitionFields::FractionLost, true);
      OS_ASSERT(value);
      return *value;
    }

    bool ElectricEquipmentDefinition_Impl::isFractionLostDefaulted() const {
      return isEmpty(openstudio::ElectricEquipment_DefinitionFields::FractionLost);
    }

    bool ElectricEquipmentDefinition_Impl::setFractionLost(double fractionLost) {
      const double fractionLatentAndRadiant = fractionLatent() + fractionRadiant();
      if ((fractionLost + fractionLatentAndRadiant) > 1.0) {
        LOG(Error, "Latent Fraction and Radiant Fraction sum to " << fractionLatentAndRadiant << " and you supplied a Lost Fraction of "
                                                                  << fractionLost << " which would result in a sum greater than 1.0");
        return false;
      }
      return setDouble(openstudio::ElectricEquipment_DefinitionFields::FractionLost, fractionLost);
    }

    void ElectricEquipmentDefinition_Impl::resetFractionLost() {
      OS_ASSERT(setString(openstudio::ElectricEquipment_DefinitionFields::FractionLost, ""));
    }

    // Canonical form guarantees that the value for the selected method is present, see doCanonicalize.
    double ElectricEquipmentDefinition_Impl::getDesignLevel(double floorArea, double numPeople) const {
      const auto method = designLevelCalculationMethod();
      if (istringEqual("EquipmentLevel", method)) {
        return designLevel().get();
      }
      if (istringEqual("Watts/Area", method)) {
        return wattsperSpaceFloorArea().get() * floorArea;
      }
      if (istringEqual("Watts/Person", method)) {
        return wattsperPerson().get() * numPeople;
      }
      OS_ASSERT(false);
      return 0.0;
    }

    double ElectricEquipmentDefinition_Impl::getPowerPerFloorArea(double floorArea, double numPeople) const {
      const auto method = designLevelCalculationMethod();
      if (istringEqual("EquipmentLevel", method)) {
        if (equal(floorArea, 0.0)) {
          LOG_AND_THROW("Calculation would require division by zero.");
        }
        return designLevel().get() / floorArea;
      }
      if (istringEqual("Watts/Area", method)) {
        return wattsperSpaceFloorArea().get();
      }
      if (istringEqual("Watts/Person", method)) {
        if (equal(floorArea, 0.0)) {
          LOG_AND_THROW("Calculation would require division by zero.");
        }
        return wattsperPerson().get() * numPeople / floorArea;
      }
      OS_ASSERT(false);
      return 0.0;
    }

    double ElectricEquipmentDefinition_Impl::getPowerPerPerson(double floorArea, double numPeople) const {
      const auto method = designLevelCalculationMethod();
      if (istringEqual("EquipmentLevel", method)) {
        if (equal(numPeople, 0.0)) {
          LOG_AND_THROW("Calculation would require division by zero.");
        }
        return designLevel().get() / numPeople;
      }
      if (istringEqual("Watts/Area", method)) {
        if (equal(numPeople, 0.0)) {
          LOG_AND_THROW("Calculation would require division by zero.");
        }
        return wattsperSpaceFloorArea().get() * floorArea / numPeople;
      }
      if (istringEqual("Watts/Person", method)) {
        return wattsperPerson().get();
      }
      OS_ASSERT(false);
      return 0.0;
    }

    void ElectricEquipmentDefinition_Impl::doCanonicalize(LoadContext& context) {
      // getDesignLevel() and friends rely on the value for the selected method being present.
      const auto method = designLevelCalculationMethod();
      unsigned activeField = openstudio::ElectricEquipment_DefinitionFields::DesignLevel;
      if (istringEqual("Watts/Area", method)) {
        activeField = openstudio::ElectricEquipment_DefinitionFields::WattsperFloorArea;
      } else if (istringEqual("Watts/Person", method)) {
        activeField = openstudio::ElectricEquipment_DefinitionFields::WattsperPerson;
      }
      if (getDouble(activeField)) {
        return;
      }

      const std::string description = "ElectricEquipment:Definition '" + nameString() + "'";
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
