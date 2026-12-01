/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "LightsDefinition.hpp"
#include "LightsDefinition_Impl.hpp"

#include "Model.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/core/Compare.hpp>
#include <utilities/math/FloatCompare.hpp>
#include <utilities/idd/Lights_Definition_FieldEnums.hxx>
#include <utilities/idd/IddEnums.hxx>
#include <utilities/idd/IddFactory.hxx>
#include <utilities/idd/IddObject.hpp>

namespace openstudio {
namespace epmodel {

  LightsDefinition::LightsDefinition(const Model& model) : SpaceLoadDefinition(LightsDefinition::iddObjectType(), model) {
    OS_ASSERT(setLightingLevel(0.0));
  }

  LightsDefinition::LightsDefinition(std::shared_ptr<detail::LightsDefinition_Impl> impl) : SpaceLoadDefinition(std::move(impl)) {}

  IddObjectType LightsDefinition::iddObjectType() {
    return IddObjectType::Lights_Definition;
  }

  std::vector<std::string> LightsDefinition::validDesignLevelCalculationMethodValues() {
    return getIddKeyNames(IddFactory::instance().getObject(iddObjectType()).get(), openstudio::Lights_DefinitionFields::DesignLevelCalculationMethod);
  }

  std::string LightsDefinition::designLevelCalculationMethod() const {
    return getImpl<detail::LightsDefinition_Impl>()->designLevelCalculationMethod();
  }

  bool LightsDefinition::setDesignLevelCalculationMethod(const std::string& method, double floorArea, double numPeople) {
    return getImpl<detail::LightsDefinition_Impl>()->setDesignLevelCalculationMethod(method, floorArea, numPeople);
  }

  boost::optional<double> LightsDefinition::lightingLevel() const {
    return getImpl<detail::LightsDefinition_Impl>()->lightingLevel();
  }

  bool LightsDefinition::setLightingLevel(double lightingLevel) {
    return getImpl<detail::LightsDefinition_Impl>()->setLightingLevel(lightingLevel);
  }

  boost::optional<double> LightsDefinition::wattsperSpaceFloorArea() const {
    return getImpl<detail::LightsDefinition_Impl>()->wattsperSpaceFloorArea();
  }

  bool LightsDefinition::setWattsperSpaceFloorArea(double wattsperSpaceFloorArea) {
    return getImpl<detail::LightsDefinition_Impl>()->setWattsperSpaceFloorArea(wattsperSpaceFloorArea);
  }

  boost::optional<double> LightsDefinition::wattsperPerson() const {
    return getImpl<detail::LightsDefinition_Impl>()->wattsperPerson();
  }

  bool LightsDefinition::setWattsperPerson(double wattsperPerson) {
    return getImpl<detail::LightsDefinition_Impl>()->setWattsperPerson(wattsperPerson);
  }

  double LightsDefinition::returnAirFraction() const {
    return getImpl<detail::LightsDefinition_Impl>()->returnAirFraction();
  }

  bool LightsDefinition::isReturnAirFractionDefaulted() const {
    return getImpl<detail::LightsDefinition_Impl>()->isReturnAirFractionDefaulted();
  }

  bool LightsDefinition::setReturnAirFraction(double returnAirFraction) {
    return getImpl<detail::LightsDefinition_Impl>()->setReturnAirFraction(returnAirFraction);
  }

  void LightsDefinition::resetReturnAirFraction() {
    getImpl<detail::LightsDefinition_Impl>()->resetReturnAirFraction();
  }

  double LightsDefinition::fractionRadiant() const {
    return getImpl<detail::LightsDefinition_Impl>()->fractionRadiant();
  }

  bool LightsDefinition::isFractionRadiantDefaulted() const {
    return getImpl<detail::LightsDefinition_Impl>()->isFractionRadiantDefaulted();
  }

  bool LightsDefinition::setFractionRadiant(double fractionRadiant) {
    return getImpl<detail::LightsDefinition_Impl>()->setFractionRadiant(fractionRadiant);
  }

  void LightsDefinition::resetFractionRadiant() {
    getImpl<detail::LightsDefinition_Impl>()->resetFractionRadiant();
  }

  double LightsDefinition::fractionVisible() const {
    return getImpl<detail::LightsDefinition_Impl>()->fractionVisible();
  }

  bool LightsDefinition::isFractionVisibleDefaulted() const {
    return getImpl<detail::LightsDefinition_Impl>()->isFractionVisibleDefaulted();
  }

  bool LightsDefinition::setFractionVisible(double fractionVisible) {
    return getImpl<detail::LightsDefinition_Impl>()->setFractionVisible(fractionVisible);
  }

  void LightsDefinition::resetFractionVisible() {
    getImpl<detail::LightsDefinition_Impl>()->resetFractionVisible();
  }

  bool LightsDefinition::returnAirFractionCalculatedfromPlenumTemperature() const {
    return getImpl<detail::LightsDefinition_Impl>()->returnAirFractionCalculatedfromPlenumTemperature();
  }

  bool LightsDefinition::isReturnAirFractionCalculatedfromPlenumTemperatureDefaulted() const {
    return getImpl<detail::LightsDefinition_Impl>()->isReturnAirFractionCalculatedfromPlenumTemperatureDefaulted();
  }

  bool LightsDefinition::setReturnAirFractionCalculatedfromPlenumTemperature(bool returnAirFractionCalculatedfromPlenumTemperature) {
    return getImpl<detail::LightsDefinition_Impl>()->setReturnAirFractionCalculatedfromPlenumTemperature(
      returnAirFractionCalculatedfromPlenumTemperature);
  }

  void LightsDefinition::resetReturnAirFractionCalculatedfromPlenumTemperature() {
    getImpl<detail::LightsDefinition_Impl>()->resetReturnAirFractionCalculatedfromPlenumTemperature();
  }

  double LightsDefinition::returnAirFractionFunctionofPlenumTemperatureCoefficient1() const {
    return getImpl<detail::LightsDefinition_Impl>()->returnAirFractionFunctionofPlenumTemperatureCoefficient1();
  }

  bool LightsDefinition::isReturnAirFractionFunctionofPlenumTemperatureCoefficient1Defaulted() const {
    return getImpl<detail::LightsDefinition_Impl>()->isReturnAirFractionFunctionofPlenumTemperatureCoefficient1Defaulted();
  }

  bool
    LightsDefinition::setReturnAirFractionFunctionofPlenumTemperatureCoefficient1(double returnAirFractionFunctionofPlenumTemperatureCoefficient1) {
    return getImpl<detail::LightsDefinition_Impl>()->setReturnAirFractionFunctionofPlenumTemperatureCoefficient1(
      returnAirFractionFunctionofPlenumTemperatureCoefficient1);
  }

  void LightsDefinition::resetReturnAirFractionFunctionofPlenumTemperatureCoefficient1() {
    getImpl<detail::LightsDefinition_Impl>()->resetReturnAirFractionFunctionofPlenumTemperatureCoefficient1();
  }

  double LightsDefinition::returnAirFractionFunctionofPlenumTemperatureCoefficient2() const {
    return getImpl<detail::LightsDefinition_Impl>()->returnAirFractionFunctionofPlenumTemperatureCoefficient2();
  }

  bool LightsDefinition::isReturnAirFractionFunctionofPlenumTemperatureCoefficient2Defaulted() const {
    return getImpl<detail::LightsDefinition_Impl>()->isReturnAirFractionFunctionofPlenumTemperatureCoefficient2Defaulted();
  }

  bool
    LightsDefinition::setReturnAirFractionFunctionofPlenumTemperatureCoefficient2(double returnAirFractionFunctionofPlenumTemperatureCoefficient2) {
    return getImpl<detail::LightsDefinition_Impl>()->setReturnAirFractionFunctionofPlenumTemperatureCoefficient2(
      returnAirFractionFunctionofPlenumTemperatureCoefficient2);
  }

  void LightsDefinition::resetReturnAirFractionFunctionofPlenumTemperatureCoefficient2() {
    getImpl<detail::LightsDefinition_Impl>()->resetReturnAirFractionFunctionofPlenumTemperatureCoefficient2();
  }

  double LightsDefinition::getLightingPower(double floorArea, double numPeople) const {
    return getImpl<detail::LightsDefinition_Impl>()->getLightingPower(floorArea, numPeople);
  }

  double LightsDefinition::getPowerPerFloorArea(double floorArea, double numPeople) const {
    return getImpl<detail::LightsDefinition_Impl>()->getPowerPerFloorArea(floorArea, numPeople);
  }

  double LightsDefinition::getPowerPerPerson(double floorArea, double numPeople) const {
    return getImpl<detail::LightsDefinition_Impl>()->getPowerPerPerson(floorArea, numPeople);
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    std::string LightsDefinition_Impl::designLevelCalculationMethod() const {
      auto value = getString(openstudio::Lights_DefinitionFields::DesignLevelCalculationMethod, true);
      OS_ASSERT(value);
      return *value;
    }

    bool LightsDefinition_Impl::setDesignLevelCalculationMethod(const std::string& method, double floorArea, double numPeople) {
      if (istringEqual("LightingLevel", method)) {
        return setLightingLevel(getLightingPower(floorArea, numPeople));
      }
      if (istringEqual("Watts/Area", method)) {
        return setWattsperSpaceFloorArea(getPowerPerFloorArea(floorArea, numPeople));
      }
      if (istringEqual("Watts/Person", method)) {
        return setWattsperPerson(getPowerPerPerson(floorArea, numPeople));
      }
      return false;
    }

    boost::optional<double> LightsDefinition_Impl::lightingLevel() const {
      if (istringEqual("LightingLevel", designLevelCalculationMethod())) {
        return getDouble(openstudio::Lights_DefinitionFields::LightingLevel, true);
      }
      return boost::none;
    }

    bool LightsDefinition_Impl::setLightingLevel(double lightingLevel) {
      // The IDD rejects invalid values; write the value first so nothing else changes on failure.
      if (!setDouble(openstudio::Lights_DefinitionFields::LightingLevel, lightingLevel)) {
        return false;
      }
      OS_ASSERT(setString(openstudio::Lights_DefinitionFields::DesignLevelCalculationMethod, "LightingLevel"));
      OS_ASSERT(setString(openstudio::Lights_DefinitionFields::WattsperFloorArea, ""));
      OS_ASSERT(setString(openstudio::Lights_DefinitionFields::WattsperPerson, ""));
      return true;
    }

    boost::optional<double> LightsDefinition_Impl::wattsperSpaceFloorArea() const {
      if (istringEqual("Watts/Area", designLevelCalculationMethod())) {
        return getDouble(openstudio::Lights_DefinitionFields::WattsperFloorArea, true);
      }
      return boost::none;
    }

    bool LightsDefinition_Impl::setWattsperSpaceFloorArea(double wattsperSpaceFloorArea) {
      // The IDD rejects invalid values; write the value first so nothing else changes on failure.
      if (!setDouble(openstudio::Lights_DefinitionFields::WattsperFloorArea, wattsperSpaceFloorArea)) {
        return false;
      }
      OS_ASSERT(setString(openstudio::Lights_DefinitionFields::DesignLevelCalculationMethod, "Watts/Area"));
      OS_ASSERT(setString(openstudio::Lights_DefinitionFields::LightingLevel, ""));
      OS_ASSERT(setString(openstudio::Lights_DefinitionFields::WattsperPerson, ""));
      return true;
    }

    boost::optional<double> LightsDefinition_Impl::wattsperPerson() const {
      if (istringEqual("Watts/Person", designLevelCalculationMethod())) {
        return getDouble(openstudio::Lights_DefinitionFields::WattsperPerson, true);
      }
      return boost::none;
    }

    bool LightsDefinition_Impl::setWattsperPerson(double wattsperPerson) {
      // The IDD rejects invalid values; write the value first so nothing else changes on failure.
      if (!setDouble(openstudio::Lights_DefinitionFields::WattsperPerson, wattsperPerson)) {
        return false;
      }
      OS_ASSERT(setString(openstudio::Lights_DefinitionFields::DesignLevelCalculationMethod, "Watts/Person"));
      OS_ASSERT(setString(openstudio::Lights_DefinitionFields::LightingLevel, ""));
      OS_ASSERT(setString(openstudio::Lights_DefinitionFields::WattsperFloorArea, ""));
      return true;
    }

    double LightsDefinition_Impl::returnAirFraction() const {
      auto value = getDouble(openstudio::Lights_DefinitionFields::ReturnAirFraction, true);
      OS_ASSERT(value);
      return *value;
    }

    bool LightsDefinition_Impl::isReturnAirFractionDefaulted() const {
      return isEmpty(openstudio::Lights_DefinitionFields::ReturnAirFraction);
    }

    bool LightsDefinition_Impl::setReturnAirFraction(double returnAirFraction) {
      const double fractionRadiantAndVisible = fractionRadiant() + fractionVisible();
      if ((returnAirFraction + fractionRadiantAndVisible) > 1.0) {
        LOG(Error, "Radiant Fraction and Visible Fraction sum to " << fractionRadiantAndVisible << " and you supplied a Return Air Fraction of "
                                                                   << returnAirFraction << " which would result in a sum greater than 1.0");
        return false;
      }
      return setDouble(openstudio::Lights_DefinitionFields::ReturnAirFraction, returnAirFraction);
    }

    void LightsDefinition_Impl::resetReturnAirFraction() {
      OS_ASSERT(setString(openstudio::Lights_DefinitionFields::ReturnAirFraction, ""));
    }

    double LightsDefinition_Impl::fractionRadiant() const {
      auto value = getDouble(openstudio::Lights_DefinitionFields::FractionRadiant, true);
      OS_ASSERT(value);
      return *value;
    }

    bool LightsDefinition_Impl::isFractionRadiantDefaulted() const {
      return isEmpty(openstudio::Lights_DefinitionFields::FractionRadiant);
    }

    bool LightsDefinition_Impl::setFractionRadiant(double fractionRadiant) {
      const double returnAirFractionAndVisible = returnAirFraction() + fractionVisible();
      if ((fractionRadiant + returnAirFractionAndVisible) > 1.0) {
        LOG(Error, "Return Air Fraction and Visible Fraction sum to " << returnAirFractionAndVisible << " and you supplied a Radiant Fraction of "
                                                                      << fractionRadiant << " which would result in a sum greater than 1.0");
        return false;
      }
      return setDouble(openstudio::Lights_DefinitionFields::FractionRadiant, fractionRadiant);
    }

    void LightsDefinition_Impl::resetFractionRadiant() {
      OS_ASSERT(setString(openstudio::Lights_DefinitionFields::FractionRadiant, ""));
    }

    double LightsDefinition_Impl::fractionVisible() const {
      auto value = getDouble(openstudio::Lights_DefinitionFields::FractionVisible, true);
      OS_ASSERT(value);
      return *value;
    }

    bool LightsDefinition_Impl::isFractionVisibleDefaulted() const {
      return isEmpty(openstudio::Lights_DefinitionFields::FractionVisible);
    }

    bool LightsDefinition_Impl::setFractionVisible(double fractionVisible) {
      const double returnAirFractionAndRadiant = returnAirFraction() + fractionRadiant();
      if ((fractionVisible + returnAirFractionAndRadiant) > 1.0) {
        LOG(Error, "Return Air Fraction and Radiant Fraction sum to " << returnAirFractionAndRadiant << " and you supplied a Visible Fraction of "
                                                                      << fractionVisible << " which would result in a sum greater than 1.0");
        return false;
      }
      return setDouble(openstudio::Lights_DefinitionFields::FractionVisible, fractionVisible);
    }

    void LightsDefinition_Impl::resetFractionVisible() {
      OS_ASSERT(setString(openstudio::Lights_DefinitionFields::FractionVisible, ""));
    }

    bool LightsDefinition_Impl::returnAirFractionCalculatedfromPlenumTemperature() const {
      auto value = getString(openstudio::Lights_DefinitionFields::ReturnAirFractionCalculatedfromPlenumTemperature, true);
      OS_ASSERT(value);
      return istringEqual("Yes", *value);
    }

    bool LightsDefinition_Impl::isReturnAirFractionCalculatedfromPlenumTemperatureDefaulted() const {
      return isEmpty(openstudio::Lights_DefinitionFields::ReturnAirFractionCalculatedfromPlenumTemperature);
    }

    bool LightsDefinition_Impl::setReturnAirFractionCalculatedfromPlenumTemperature(bool returnAirFractionCalculatedfromPlenumTemperature) {
      return setString(openstudio::Lights_DefinitionFields::ReturnAirFractionCalculatedfromPlenumTemperature,
                       returnAirFractionCalculatedfromPlenumTemperature ? "Yes" : "No");
    }

    void LightsDefinition_Impl::resetReturnAirFractionCalculatedfromPlenumTemperature() {
      OS_ASSERT(setString(openstudio::Lights_DefinitionFields::ReturnAirFractionCalculatedfromPlenumTemperature, ""));
    }

    double LightsDefinition_Impl::returnAirFractionFunctionofPlenumTemperatureCoefficient1() const {
      auto value = getDouble(openstudio::Lights_DefinitionFields::ReturnAirFractionFunctionofPlenumTemperatureCoefficient1, true);
      OS_ASSERT(value);
      return *value;
    }

    bool LightsDefinition_Impl::isReturnAirFractionFunctionofPlenumTemperatureCoefficient1Defaulted() const {
      return isEmpty(openstudio::Lights_DefinitionFields::ReturnAirFractionFunctionofPlenumTemperatureCoefficient1);
    }

    bool LightsDefinition_Impl::setReturnAirFractionFunctionofPlenumTemperatureCoefficient1(
      double returnAirFractionFunctionofPlenumTemperatureCoefficient1) {
      return setDouble(openstudio::Lights_DefinitionFields::ReturnAirFractionFunctionofPlenumTemperatureCoefficient1,
                       returnAirFractionFunctionofPlenumTemperatureCoefficient1);
    }

    void LightsDefinition_Impl::resetReturnAirFractionFunctionofPlenumTemperatureCoefficient1() {
      OS_ASSERT(setString(openstudio::Lights_DefinitionFields::ReturnAirFractionFunctionofPlenumTemperatureCoefficient1, ""));
    }

    double LightsDefinition_Impl::returnAirFractionFunctionofPlenumTemperatureCoefficient2() const {
      auto value = getDouble(openstudio::Lights_DefinitionFields::ReturnAirFractionFunctionofPlenumTemperatureCoefficient2, true);
      OS_ASSERT(value);
      return *value;
    }

    bool LightsDefinition_Impl::isReturnAirFractionFunctionofPlenumTemperatureCoefficient2Defaulted() const {
      return isEmpty(openstudio::Lights_DefinitionFields::ReturnAirFractionFunctionofPlenumTemperatureCoefficient2);
    }

    bool LightsDefinition_Impl::setReturnAirFractionFunctionofPlenumTemperatureCoefficient2(
      double returnAirFractionFunctionofPlenumTemperatureCoefficient2) {
      return setDouble(openstudio::Lights_DefinitionFields::ReturnAirFractionFunctionofPlenumTemperatureCoefficient2,
                       returnAirFractionFunctionofPlenumTemperatureCoefficient2);
    }

    void LightsDefinition_Impl::resetReturnAirFractionFunctionofPlenumTemperatureCoefficient2() {
      OS_ASSERT(setString(openstudio::Lights_DefinitionFields::ReturnAirFractionFunctionofPlenumTemperatureCoefficient2, ""));
    }

    // Canonical form guarantees that the value for the selected method is present, see doCanonicalize.
    double LightsDefinition_Impl::getLightingPower(double floorArea, double numPeople) const {
      const auto method = designLevelCalculationMethod();
      if (istringEqual("LightingLevel", method)) {
        return lightingLevel().get();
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

    double LightsDefinition_Impl::getPowerPerFloorArea(double floorArea, double numPeople) const {
      const auto method = designLevelCalculationMethod();
      if (istringEqual("LightingLevel", method)) {
        if (equal(floorArea, 0.0)) {
          LOG_AND_THROW("Calculation would require division by zero.");
        }
        return lightingLevel().get() / floorArea;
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

    double LightsDefinition_Impl::getPowerPerPerson(double floorArea, double numPeople) const {
      const auto method = designLevelCalculationMethod();
      if (istringEqual("LightingLevel", method)) {
        if (equal(numPeople, 0.0)) {
          LOG_AND_THROW("Calculation would require division by zero.");
        }
        return lightingLevel().get() / numPeople;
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

    void LightsDefinition_Impl::doCanonicalize(LoadContext& context) {
      // getLightingPower() and friends rely on the value for the selected method being present.
      const auto method = designLevelCalculationMethod();
      unsigned activeField = openstudio::Lights_DefinitionFields::LightingLevel;
      if (istringEqual("Watts/Area", method)) {
        activeField = openstudio::Lights_DefinitionFields::WattsperFloorArea;
      } else if (istringEqual("Watts/Person", method)) {
        activeField = openstudio::Lights_DefinitionFields::WattsperPerson;
      }
      if (getDouble(activeField)) {
        return;
      }

      const std::string description = "Lights:Definition '" + nameString() + "'";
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
