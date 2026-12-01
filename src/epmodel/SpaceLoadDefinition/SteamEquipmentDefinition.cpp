/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "SteamEquipmentDefinition.hpp"
#include "SteamEquipmentDefinition_Impl.hpp"

#include "Model.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/core/Compare.hpp>
#include <utilities/math/FloatCompare.hpp>
#include <utilities/idd/SteamEquipment_Definition_FieldEnums.hxx>
#include <utilities/idd/IddEnums.hxx>
#include <utilities/idd/IddFactory.hxx>
#include <utilities/idd/IddObject.hpp>

namespace openstudio {
namespace epmodel {

  SteamEquipmentDefinition::SteamEquipmentDefinition(const Model& model) : SpaceLoadDefinition(SteamEquipmentDefinition::iddObjectType(), model) {
    OS_ASSERT(setDesignLevel(0.0));
  }

  SteamEquipmentDefinition::SteamEquipmentDefinition(std::shared_ptr<detail::SteamEquipmentDefinition_Impl> impl)
    : SpaceLoadDefinition(std::move(impl)) {}

  IddObjectType SteamEquipmentDefinition::iddObjectType() {
    return IddObjectType::SteamEquipment_Definition;
  }

  std::vector<std::string> SteamEquipmentDefinition::validDesignLevelCalculationMethodValues() {
    return getIddKeyNames(IddFactory::instance().getObject(iddObjectType()).get(),
                          openstudio::SteamEquipment_DefinitionFields::DesignLevelCalculationMethod);
  }

  std::string SteamEquipmentDefinition::designLevelCalculationMethod() const {
    return getImpl<detail::SteamEquipmentDefinition_Impl>()->designLevelCalculationMethod();
  }

  bool SteamEquipmentDefinition::setDesignLevelCalculationMethod(const std::string& method, double floorArea, double numPeople) {
    return getImpl<detail::SteamEquipmentDefinition_Impl>()->setDesignLevelCalculationMethod(method, floorArea, numPeople);
  }

  boost::optional<double> SteamEquipmentDefinition::designLevel() const {
    return getImpl<detail::SteamEquipmentDefinition_Impl>()->designLevel();
  }

  bool SteamEquipmentDefinition::setDesignLevel(double designLevel) {
    return getImpl<detail::SteamEquipmentDefinition_Impl>()->setDesignLevel(designLevel);
  }

  boost::optional<double> SteamEquipmentDefinition::wattsperSpaceFloorArea() const {
    return getImpl<detail::SteamEquipmentDefinition_Impl>()->wattsperSpaceFloorArea();
  }

  bool SteamEquipmentDefinition::setWattsperSpaceFloorArea(double wattsperSpaceFloorArea) {
    return getImpl<detail::SteamEquipmentDefinition_Impl>()->setWattsperSpaceFloorArea(wattsperSpaceFloorArea);
  }

  boost::optional<double> SteamEquipmentDefinition::wattsperPerson() const {
    return getImpl<detail::SteamEquipmentDefinition_Impl>()->wattsperPerson();
  }

  bool SteamEquipmentDefinition::setWattsperPerson(double wattsperPerson) {
    return getImpl<detail::SteamEquipmentDefinition_Impl>()->setWattsperPerson(wattsperPerson);
  }

  double SteamEquipmentDefinition::fractionLatent() const {
    return getImpl<detail::SteamEquipmentDefinition_Impl>()->fractionLatent();
  }

  bool SteamEquipmentDefinition::isFractionLatentDefaulted() const {
    return getImpl<detail::SteamEquipmentDefinition_Impl>()->isFractionLatentDefaulted();
  }

  bool SteamEquipmentDefinition::setFractionLatent(double fractionLatent) {
    return getImpl<detail::SteamEquipmentDefinition_Impl>()->setFractionLatent(fractionLatent);
  }

  void SteamEquipmentDefinition::resetFractionLatent() {
    getImpl<detail::SteamEquipmentDefinition_Impl>()->resetFractionLatent();
  }

  double SteamEquipmentDefinition::fractionRadiant() const {
    return getImpl<detail::SteamEquipmentDefinition_Impl>()->fractionRadiant();
  }

  bool SteamEquipmentDefinition::isFractionRadiantDefaulted() const {
    return getImpl<detail::SteamEquipmentDefinition_Impl>()->isFractionRadiantDefaulted();
  }

  bool SteamEquipmentDefinition::setFractionRadiant(double fractionRadiant) {
    return getImpl<detail::SteamEquipmentDefinition_Impl>()->setFractionRadiant(fractionRadiant);
  }

  void SteamEquipmentDefinition::resetFractionRadiant() {
    getImpl<detail::SteamEquipmentDefinition_Impl>()->resetFractionRadiant();
  }

  double SteamEquipmentDefinition::fractionLost() const {
    return getImpl<detail::SteamEquipmentDefinition_Impl>()->fractionLost();
  }

  bool SteamEquipmentDefinition::isFractionLostDefaulted() const {
    return getImpl<detail::SteamEquipmentDefinition_Impl>()->isFractionLostDefaulted();
  }

  bool SteamEquipmentDefinition::setFractionLost(double fractionLost) {
    return getImpl<detail::SteamEquipmentDefinition_Impl>()->setFractionLost(fractionLost);
  }

  void SteamEquipmentDefinition::resetFractionLost() {
    getImpl<detail::SteamEquipmentDefinition_Impl>()->resetFractionLost();
  }

  double SteamEquipmentDefinition::getDesignLevel(double floorArea, double numPeople) const {
    return getImpl<detail::SteamEquipmentDefinition_Impl>()->getDesignLevel(floorArea, numPeople);
  }

  double SteamEquipmentDefinition::getPowerPerFloorArea(double floorArea, double numPeople) const {
    return getImpl<detail::SteamEquipmentDefinition_Impl>()->getPowerPerFloorArea(floorArea, numPeople);
  }

  double SteamEquipmentDefinition::getPowerPerPerson(double floorArea, double numPeople) const {
    return getImpl<detail::SteamEquipmentDefinition_Impl>()->getPowerPerPerson(floorArea, numPeople);
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    std::string SteamEquipmentDefinition_Impl::designLevelCalculationMethod() const {
      auto value = getString(openstudio::SteamEquipment_DefinitionFields::DesignLevelCalculationMethod, true);
      OS_ASSERT(value);
      return *value;
    }

    bool SteamEquipmentDefinition_Impl::setDesignLevelCalculationMethod(const std::string& method, double floorArea, double numPeople) {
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

    bool SteamEquipmentDefinition_Impl::isDesignLevelMethod() const {
      return istringEqual("EquipmentLevel", designLevelCalculationMethod());
    }

    // EnergyPlus accepts Power/Area and Power/Person as aliases of Watts/Area and Watts/Person.
    bool SteamEquipmentDefinition_Impl::isPowerPerFloorAreaMethod() const {
      const auto method = designLevelCalculationMethod();
      return istringEqual("Watts/Area", method) || istringEqual("Power/Area", method);
    }

    bool SteamEquipmentDefinition_Impl::isPowerPerPersonMethod() const {
      const auto method = designLevelCalculationMethod();
      return istringEqual("Watts/Person", method) || istringEqual("Power/Person", method);
    }

    boost::optional<double> SteamEquipmentDefinition_Impl::designLevel() const {
      if (isDesignLevelMethod()) {
        return getDouble(openstudio::SteamEquipment_DefinitionFields::DesignLevel, true);
      }
      return boost::none;
    }

    bool SteamEquipmentDefinition_Impl::setDesignLevel(double designLevel) {
      // The IDD rejects invalid values; write the value first so nothing else changes on failure.
      if (!setDouble(openstudio::SteamEquipment_DefinitionFields::DesignLevel, designLevel)) {
        return false;
      }
      OS_ASSERT(setString(openstudio::SteamEquipment_DefinitionFields::DesignLevelCalculationMethod, "EquipmentLevel"));
      OS_ASSERT(setString(openstudio::SteamEquipment_DefinitionFields::PowerperFloorArea, ""));
      OS_ASSERT(setString(openstudio::SteamEquipment_DefinitionFields::PowerperPerson, ""));
      return true;
    }

    boost::optional<double> SteamEquipmentDefinition_Impl::wattsperSpaceFloorArea() const {
      if (isPowerPerFloorAreaMethod()) {
        return getDouble(openstudio::SteamEquipment_DefinitionFields::PowerperFloorArea, true);
      }
      return boost::none;
    }

    bool SteamEquipmentDefinition_Impl::setWattsperSpaceFloorArea(double wattsperSpaceFloorArea) {
      // The IDD rejects invalid values; write the value first so nothing else changes on failure.
      if (!setDouble(openstudio::SteamEquipment_DefinitionFields::PowerperFloorArea, wattsperSpaceFloorArea)) {
        return false;
      }
      OS_ASSERT(setString(openstudio::SteamEquipment_DefinitionFields::DesignLevelCalculationMethod, "Watts/Area"));
      OS_ASSERT(setString(openstudio::SteamEquipment_DefinitionFields::DesignLevel, ""));
      OS_ASSERT(setString(openstudio::SteamEquipment_DefinitionFields::PowerperPerson, ""));
      return true;
    }

    boost::optional<double> SteamEquipmentDefinition_Impl::wattsperPerson() const {
      if (isPowerPerPersonMethod()) {
        return getDouble(openstudio::SteamEquipment_DefinitionFields::PowerperPerson, true);
      }
      return boost::none;
    }

    bool SteamEquipmentDefinition_Impl::setWattsperPerson(double wattsperPerson) {
      // The IDD rejects invalid values; write the value first so nothing else changes on failure.
      if (!setDouble(openstudio::SteamEquipment_DefinitionFields::PowerperPerson, wattsperPerson)) {
        return false;
      }
      OS_ASSERT(setString(openstudio::SteamEquipment_DefinitionFields::DesignLevelCalculationMethod, "Watts/Person"));
      OS_ASSERT(setString(openstudio::SteamEquipment_DefinitionFields::DesignLevel, ""));
      OS_ASSERT(setString(openstudio::SteamEquipment_DefinitionFields::PowerperFloorArea, ""));
      return true;
    }

    double SteamEquipmentDefinition_Impl::fractionLatent() const {
      auto value = getDouble(openstudio::SteamEquipment_DefinitionFields::FractionLatent, true);
      OS_ASSERT(value);
      return *value;
    }

    bool SteamEquipmentDefinition_Impl::isFractionLatentDefaulted() const {
      return isEmpty(openstudio::SteamEquipment_DefinitionFields::FractionLatent);
    }

    bool SteamEquipmentDefinition_Impl::setFractionLatent(double fractionLatent) {
      const double fractionRadiantAndLost = fractionRadiant() + fractionLost();
      if ((fractionLatent + fractionRadiantAndLost) > 1.0) {
        LOG(Error, "Radiant Fraction and Lost Fraction sum to " << fractionRadiantAndLost << " and you supplied a Latent Fraction of "
                                                                << fractionLatent << " which would result in a sum greater than 1.0");
        return false;
      }
      return setDouble(openstudio::SteamEquipment_DefinitionFields::FractionLatent, fractionLatent);
    }

    void SteamEquipmentDefinition_Impl::resetFractionLatent() {
      OS_ASSERT(setString(openstudio::SteamEquipment_DefinitionFields::FractionLatent, ""));
    }

    double SteamEquipmentDefinition_Impl::fractionRadiant() const {
      auto value = getDouble(openstudio::SteamEquipment_DefinitionFields::FractionRadiant, true);
      OS_ASSERT(value);
      return *value;
    }

    bool SteamEquipmentDefinition_Impl::isFractionRadiantDefaulted() const {
      return isEmpty(openstudio::SteamEquipment_DefinitionFields::FractionRadiant);
    }

    bool SteamEquipmentDefinition_Impl::setFractionRadiant(double fractionRadiant) {
      const double fractionLatentAndLost = fractionLatent() + fractionLost();
      if ((fractionRadiant + fractionLatentAndLost) > 1.0) {
        LOG(Error, "Latent Fraction and Lost Fraction sum to " << fractionLatentAndLost << " and you supplied a Radiant Fraction of "
                                                               << fractionRadiant << " which would result in a sum greater than 1.0");
        return false;
      }
      return setDouble(openstudio::SteamEquipment_DefinitionFields::FractionRadiant, fractionRadiant);
    }

    void SteamEquipmentDefinition_Impl::resetFractionRadiant() {
      OS_ASSERT(setString(openstudio::SteamEquipment_DefinitionFields::FractionRadiant, ""));
    }

    double SteamEquipmentDefinition_Impl::fractionLost() const {
      auto value = getDouble(openstudio::SteamEquipment_DefinitionFields::FractionLost, true);
      OS_ASSERT(value);
      return *value;
    }

    bool SteamEquipmentDefinition_Impl::isFractionLostDefaulted() const {
      return isEmpty(openstudio::SteamEquipment_DefinitionFields::FractionLost);
    }

    bool SteamEquipmentDefinition_Impl::setFractionLost(double fractionLost) {
      const double fractionLatentAndRadiant = fractionLatent() + fractionRadiant();
      if ((fractionLost + fractionLatentAndRadiant) > 1.0) {
        LOG(Error, "Latent Fraction and Radiant Fraction sum to " << fractionLatentAndRadiant << " and you supplied a Lost Fraction of "
                                                                  << fractionLost << " which would result in a sum greater than 1.0");
        return false;
      }
      return setDouble(openstudio::SteamEquipment_DefinitionFields::FractionLost, fractionLost);
    }

    void SteamEquipmentDefinition_Impl::resetFractionLost() {
      OS_ASSERT(setString(openstudio::SteamEquipment_DefinitionFields::FractionLost, ""));
    }

    // Canonical form guarantees that the value for the selected method is present, see doCanonicalize.
    double SteamEquipmentDefinition_Impl::getDesignLevel(double floorArea, double numPeople) const {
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

    double SteamEquipmentDefinition_Impl::getPowerPerFloorArea(double floorArea, double numPeople) const {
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

    double SteamEquipmentDefinition_Impl::getPowerPerPerson(double floorArea, double numPeople) const {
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

    void SteamEquipmentDefinition_Impl::doCanonicalize(LoadContext& context) {
      // getDesignLevel() and friends rely on the value for the selected method being present.
      const auto method = designLevelCalculationMethod();
      unsigned activeField = openstudio::SteamEquipment_DefinitionFields::DesignLevel;
      if (isPowerPerFloorAreaMethod()) {
        activeField = openstudio::SteamEquipment_DefinitionFields::PowerperFloorArea;
      } else if (isPowerPerPersonMethod()) {
        activeField = openstudio::SteamEquipment_DefinitionFields::PowerperPerson;
      }
      if (getDouble(activeField)) {
        return;
      }

      const std::string description = "SteamEquipment:Definition '" + nameString() + "'";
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
