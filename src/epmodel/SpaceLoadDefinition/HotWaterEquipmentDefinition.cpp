/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "HotWaterEquipmentDefinition.hpp"
#include "HotWaterEquipmentDefinition_Impl.hpp"

#include "Model.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/core/Compare.hpp>
#include <utilities/math/FloatCompare.hpp>
#include <utilities/idd/HotWaterEquipment_Definition_FieldEnums.hxx>
#include <utilities/idd/IddEnums.hxx>
#include <utilities/idd/IddFactory.hxx>
#include <utilities/idd/IddObject.hpp>

namespace openstudio {
namespace epmodel {

  HotWaterEquipmentDefinition::HotWaterEquipmentDefinition(const Model& model)
    : SpaceLoadDefinition(HotWaterEquipmentDefinition::iddObjectType(), model) {
    OS_ASSERT(setDesignLevel(0.0));
  }

  HotWaterEquipmentDefinition::HotWaterEquipmentDefinition(std::shared_ptr<detail::HotWaterEquipmentDefinition_Impl> impl)
    : SpaceLoadDefinition(std::move(impl)) {}

  IddObjectType HotWaterEquipmentDefinition::iddObjectType() {
    return IddObjectType::HotWaterEquipment_Definition;
  }

  std::vector<std::string> HotWaterEquipmentDefinition::validDesignLevelCalculationMethodValues() {
    return getIddKeyNames(IddFactory::instance().getObject(iddObjectType()).get(),
                          openstudio::HotWaterEquipment_DefinitionFields::DesignLevelCalculationMethod);
  }

  std::string HotWaterEquipmentDefinition::designLevelCalculationMethod() const {
    return getImpl<detail::HotWaterEquipmentDefinition_Impl>()->designLevelCalculationMethod();
  }

  bool HotWaterEquipmentDefinition::setDesignLevelCalculationMethod(const std::string& method, double floorArea, double numPeople) {
    return getImpl<detail::HotWaterEquipmentDefinition_Impl>()->setDesignLevelCalculationMethod(method, floorArea, numPeople);
  }

  boost::optional<double> HotWaterEquipmentDefinition::designLevel() const {
    return getImpl<detail::HotWaterEquipmentDefinition_Impl>()->designLevel();
  }

  bool HotWaterEquipmentDefinition::setDesignLevel(double designLevel) {
    return getImpl<detail::HotWaterEquipmentDefinition_Impl>()->setDesignLevel(designLevel);
  }

  boost::optional<double> HotWaterEquipmentDefinition::wattsperSpaceFloorArea() const {
    return getImpl<detail::HotWaterEquipmentDefinition_Impl>()->wattsperSpaceFloorArea();
  }

  bool HotWaterEquipmentDefinition::setWattsperSpaceFloorArea(double wattsperSpaceFloorArea) {
    return getImpl<detail::HotWaterEquipmentDefinition_Impl>()->setWattsperSpaceFloorArea(wattsperSpaceFloorArea);
  }

  boost::optional<double> HotWaterEquipmentDefinition::wattsperPerson() const {
    return getImpl<detail::HotWaterEquipmentDefinition_Impl>()->wattsperPerson();
  }

  bool HotWaterEquipmentDefinition::setWattsperPerson(double wattsperPerson) {
    return getImpl<detail::HotWaterEquipmentDefinition_Impl>()->setWattsperPerson(wattsperPerson);
  }

  double HotWaterEquipmentDefinition::fractionLatent() const {
    return getImpl<detail::HotWaterEquipmentDefinition_Impl>()->fractionLatent();
  }

  bool HotWaterEquipmentDefinition::isFractionLatentDefaulted() const {
    return getImpl<detail::HotWaterEquipmentDefinition_Impl>()->isFractionLatentDefaulted();
  }

  bool HotWaterEquipmentDefinition::setFractionLatent(double fractionLatent) {
    return getImpl<detail::HotWaterEquipmentDefinition_Impl>()->setFractionLatent(fractionLatent);
  }

  void HotWaterEquipmentDefinition::resetFractionLatent() {
    getImpl<detail::HotWaterEquipmentDefinition_Impl>()->resetFractionLatent();
  }

  double HotWaterEquipmentDefinition::fractionRadiant() const {
    return getImpl<detail::HotWaterEquipmentDefinition_Impl>()->fractionRadiant();
  }

  bool HotWaterEquipmentDefinition::isFractionRadiantDefaulted() const {
    return getImpl<detail::HotWaterEquipmentDefinition_Impl>()->isFractionRadiantDefaulted();
  }

  bool HotWaterEquipmentDefinition::setFractionRadiant(double fractionRadiant) {
    return getImpl<detail::HotWaterEquipmentDefinition_Impl>()->setFractionRadiant(fractionRadiant);
  }

  void HotWaterEquipmentDefinition::resetFractionRadiant() {
    getImpl<detail::HotWaterEquipmentDefinition_Impl>()->resetFractionRadiant();
  }

  double HotWaterEquipmentDefinition::fractionLost() const {
    return getImpl<detail::HotWaterEquipmentDefinition_Impl>()->fractionLost();
  }

  bool HotWaterEquipmentDefinition::isFractionLostDefaulted() const {
    return getImpl<detail::HotWaterEquipmentDefinition_Impl>()->isFractionLostDefaulted();
  }

  bool HotWaterEquipmentDefinition::setFractionLost(double fractionLost) {
    return getImpl<detail::HotWaterEquipmentDefinition_Impl>()->setFractionLost(fractionLost);
  }

  void HotWaterEquipmentDefinition::resetFractionLost() {
    getImpl<detail::HotWaterEquipmentDefinition_Impl>()->resetFractionLost();
  }

  double HotWaterEquipmentDefinition::getDesignLevel(double floorArea, double numPeople) const {
    return getImpl<detail::HotWaterEquipmentDefinition_Impl>()->getDesignLevel(floorArea, numPeople);
  }

  double HotWaterEquipmentDefinition::getPowerPerFloorArea(double floorArea, double numPeople) const {
    return getImpl<detail::HotWaterEquipmentDefinition_Impl>()->getPowerPerFloorArea(floorArea, numPeople);
  }

  double HotWaterEquipmentDefinition::getPowerPerPerson(double floorArea, double numPeople) const {
    return getImpl<detail::HotWaterEquipmentDefinition_Impl>()->getPowerPerPerson(floorArea, numPeople);
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    std::string HotWaterEquipmentDefinition_Impl::designLevelCalculationMethod() const {
      auto value = getString(openstudio::HotWaterEquipment_DefinitionFields::DesignLevelCalculationMethod, true);
      OS_ASSERT(value);
      return *value;
    }

    bool HotWaterEquipmentDefinition_Impl::setDesignLevelCalculationMethod(const std::string& method, double floorArea, double numPeople) {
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

    bool HotWaterEquipmentDefinition_Impl::isDesignLevelMethod() const {
      return istringEqual("EquipmentLevel", designLevelCalculationMethod());
    }

    // EnergyPlus accepts Power/Area and Power/Person as aliases of Watts/Area and Watts/Person.
    bool HotWaterEquipmentDefinition_Impl::isPowerPerFloorAreaMethod() const {
      const auto method = designLevelCalculationMethod();
      return istringEqual("Watts/Area", method) || istringEqual("Power/Area", method);
    }

    bool HotWaterEquipmentDefinition_Impl::isPowerPerPersonMethod() const {
      const auto method = designLevelCalculationMethod();
      return istringEqual("Watts/Person", method) || istringEqual("Power/Person", method);
    }

    boost::optional<double> HotWaterEquipmentDefinition_Impl::designLevel() const {
      if (isDesignLevelMethod()) {
        return getDouble(openstudio::HotWaterEquipment_DefinitionFields::DesignLevel, true);
      }
      return boost::none;
    }

    bool HotWaterEquipmentDefinition_Impl::setDesignLevel(double designLevel) {
      // The IDD rejects invalid values; write the value first so nothing else changes on failure.
      if (!setDouble(openstudio::HotWaterEquipment_DefinitionFields::DesignLevel, designLevel)) {
        return false;
      }
      OS_ASSERT(setString(openstudio::HotWaterEquipment_DefinitionFields::DesignLevelCalculationMethod, "EquipmentLevel"));
      OS_ASSERT(setString(openstudio::HotWaterEquipment_DefinitionFields::PowerperFloorArea, ""));
      OS_ASSERT(setString(openstudio::HotWaterEquipment_DefinitionFields::PowerperPerson, ""));
      return true;
    }

    boost::optional<double> HotWaterEquipmentDefinition_Impl::wattsperSpaceFloorArea() const {
      if (isPowerPerFloorAreaMethod()) {
        return getDouble(openstudio::HotWaterEquipment_DefinitionFields::PowerperFloorArea, true);
      }
      return boost::none;
    }

    bool HotWaterEquipmentDefinition_Impl::setWattsperSpaceFloorArea(double wattsperSpaceFloorArea) {
      // The IDD rejects invalid values; write the value first so nothing else changes on failure.
      if (!setDouble(openstudio::HotWaterEquipment_DefinitionFields::PowerperFloorArea, wattsperSpaceFloorArea)) {
        return false;
      }
      OS_ASSERT(setString(openstudio::HotWaterEquipment_DefinitionFields::DesignLevelCalculationMethod, "Watts/Area"));
      OS_ASSERT(setString(openstudio::HotWaterEquipment_DefinitionFields::DesignLevel, ""));
      OS_ASSERT(setString(openstudio::HotWaterEquipment_DefinitionFields::PowerperPerson, ""));
      return true;
    }

    boost::optional<double> HotWaterEquipmentDefinition_Impl::wattsperPerson() const {
      if (isPowerPerPersonMethod()) {
        return getDouble(openstudio::HotWaterEquipment_DefinitionFields::PowerperPerson, true);
      }
      return boost::none;
    }

    bool HotWaterEquipmentDefinition_Impl::setWattsperPerson(double wattsperPerson) {
      // The IDD rejects invalid values; write the value first so nothing else changes on failure.
      if (!setDouble(openstudio::HotWaterEquipment_DefinitionFields::PowerperPerson, wattsperPerson)) {
        return false;
      }
      OS_ASSERT(setString(openstudio::HotWaterEquipment_DefinitionFields::DesignLevelCalculationMethod, "Watts/Person"));
      OS_ASSERT(setString(openstudio::HotWaterEquipment_DefinitionFields::DesignLevel, ""));
      OS_ASSERT(setString(openstudio::HotWaterEquipment_DefinitionFields::PowerperFloorArea, ""));
      return true;
    }

    double HotWaterEquipmentDefinition_Impl::fractionLatent() const {
      auto value = getDouble(openstudio::HotWaterEquipment_DefinitionFields::FractionLatent, true);
      OS_ASSERT(value);
      return *value;
    }

    bool HotWaterEquipmentDefinition_Impl::isFractionLatentDefaulted() const {
      return isEmpty(openstudio::HotWaterEquipment_DefinitionFields::FractionLatent);
    }

    bool HotWaterEquipmentDefinition_Impl::setFractionLatent(double fractionLatent) {
      const double fractionRadiantAndLost = fractionRadiant() + fractionLost();
      if ((fractionLatent + fractionRadiantAndLost) > 1.0) {
        LOG(Error, "Radiant Fraction and Lost Fraction sum to " << fractionRadiantAndLost << " and you supplied a Latent Fraction of "
                                                                << fractionLatent << " which would result in a sum greater than 1.0");
        return false;
      }
      return setDouble(openstudio::HotWaterEquipment_DefinitionFields::FractionLatent, fractionLatent);
    }

    void HotWaterEquipmentDefinition_Impl::resetFractionLatent() {
      OS_ASSERT(setString(openstudio::HotWaterEquipment_DefinitionFields::FractionLatent, ""));
    }

    double HotWaterEquipmentDefinition_Impl::fractionRadiant() const {
      auto value = getDouble(openstudio::HotWaterEquipment_DefinitionFields::FractionRadiant, true);
      OS_ASSERT(value);
      return *value;
    }

    bool HotWaterEquipmentDefinition_Impl::isFractionRadiantDefaulted() const {
      return isEmpty(openstudio::HotWaterEquipment_DefinitionFields::FractionRadiant);
    }

    bool HotWaterEquipmentDefinition_Impl::setFractionRadiant(double fractionRadiant) {
      const double fractionLatentAndLost = fractionLatent() + fractionLost();
      if ((fractionRadiant + fractionLatentAndLost) > 1.0) {
        LOG(Error, "Latent Fraction and Lost Fraction sum to " << fractionLatentAndLost << " and you supplied a Radiant Fraction of "
                                                               << fractionRadiant << " which would result in a sum greater than 1.0");
        return false;
      }
      return setDouble(openstudio::HotWaterEquipment_DefinitionFields::FractionRadiant, fractionRadiant);
    }

    void HotWaterEquipmentDefinition_Impl::resetFractionRadiant() {
      OS_ASSERT(setString(openstudio::HotWaterEquipment_DefinitionFields::FractionRadiant, ""));
    }

    double HotWaterEquipmentDefinition_Impl::fractionLost() const {
      auto value = getDouble(openstudio::HotWaterEquipment_DefinitionFields::FractionLost, true);
      OS_ASSERT(value);
      return *value;
    }

    bool HotWaterEquipmentDefinition_Impl::isFractionLostDefaulted() const {
      return isEmpty(openstudio::HotWaterEquipment_DefinitionFields::FractionLost);
    }

    bool HotWaterEquipmentDefinition_Impl::setFractionLost(double fractionLost) {
      const double fractionLatentAndRadiant = fractionLatent() + fractionRadiant();
      if ((fractionLost + fractionLatentAndRadiant) > 1.0) {
        LOG(Error, "Latent Fraction and Radiant Fraction sum to " << fractionLatentAndRadiant << " and you supplied a Lost Fraction of "
                                                                  << fractionLost << " which would result in a sum greater than 1.0");
        return false;
      }
      return setDouble(openstudio::HotWaterEquipment_DefinitionFields::FractionLost, fractionLost);
    }

    void HotWaterEquipmentDefinition_Impl::resetFractionLost() {
      OS_ASSERT(setString(openstudio::HotWaterEquipment_DefinitionFields::FractionLost, ""));
    }

    // Canonical form guarantees that the value for the selected method is present, see doCanonicalize.
    double HotWaterEquipmentDefinition_Impl::getDesignLevel(double floorArea, double numPeople) const {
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

    double HotWaterEquipmentDefinition_Impl::getPowerPerFloorArea(double floorArea, double numPeople) const {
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

    double HotWaterEquipmentDefinition_Impl::getPowerPerPerson(double floorArea, double numPeople) const {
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

    void HotWaterEquipmentDefinition_Impl::doCanonicalize(LoadContext& context) {
      // getDesignLevel() and friends rely on the value for the selected method being present.
      const auto method = designLevelCalculationMethod();
      unsigned activeField = openstudio::HotWaterEquipment_DefinitionFields::DesignLevel;
      if (isPowerPerFloorAreaMethod()) {
        activeField = openstudio::HotWaterEquipment_DefinitionFields::PowerperFloorArea;
      } else if (isPowerPerPersonMethod()) {
        activeField = openstudio::HotWaterEquipment_DefinitionFields::PowerperPerson;
      }
      if (getDouble(activeField)) {
        return;
      }

      const std::string description = "HotWaterEquipment:Definition '" + nameString() + "'";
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
