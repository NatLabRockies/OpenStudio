/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_GENERATORMICROTURBINE_HPP
#define EPMODEL_GENERATORMICROTURBINE_HPP

#include "EPModelAPI.hpp"
#include "Generator/Generator.hpp"

#include <utilities/idd/IddEnums.hxx>

#include <memory>
#include <vector>

namespace openstudio {
namespace epmodel {

  class Curve;
  class Model;

  namespace detail {
    class GeneratorMicroTurbine_Impl;
  }

  /** \brief Represents a microturbine generator.
   *
   * \par EnergyPlus object
   * \epobject{group-electric-load-center-generator.html#generatormicroturbine,Generator:MicroTurbine}
   *
   * \par Important behavior
   * When the maximum full-load electrical power field is blank,
   * <code>maximumFullLoadElectricalPowerOutput()</code> returns the reference
   * electrical power output, matching the EnergyPlus defaulting behavior.
   *
   * \par OpenStudio Model API
   * The corresponding OpenStudio Model class is
   * <code>openstudio::model::GeneratorMicroTurbine</code>.
   *
   * - <b>Not yet available:</b> <code>generatorMicroTurbineHeatRecovery()</code>.
   * - <b>Changed:</b> The constructor does not create the three required
   *   electrical power and efficiency curves, so
   *   <code>electricalPowerFunctionofTemperatureandElevationCurve()</code>,
   *   <code>electricalEfficiencyFunctionofTemperatureCurve()</code>, and
   *   <code>electricalEfficiencyFunctionofPartLoadRatioCurve()</code> return an
   *   optional curve that is empty until it is set. Model's constructor creates
   *   default curves, and these getters return a <code>Curve</code>.
   * - <b>Changed:</b> <code>Generator:MicroTurbine</code> has no availability
   *   field, so <code>availabilitySchedule()</code> is always empty and
   *   <code>setAvailabilitySchedule(...)</code> and
   *   <code>resetAvailabilitySchedule()</code> are not provided.
   *   <code>ratedThermaltoElectricalPowerRatio()</code> is always empty; Model
   *   reads it from the heat-recovery companion object.
   * - <b>Changed:</b> <code>children()</code> returns no objects; Model returns
   *   the heat-recovery companion object.
   *
   * \par Known limitations
   * EPModel has no wrapper for <code>Generator:MicroTurbine:HeatRecovery</code>, so the generator cannot be
   * connected to one through this class.
   */
  class EPMODEL_API GeneratorMicroTurbine : public Generator
  {
   public:
    explicit GeneratorMicroTurbine(const Model& model);

    virtual ~GeneratorMicroTurbine() override = default;
    GeneratorMicroTurbine(const GeneratorMicroTurbine& other) = default;
    GeneratorMicroTurbine(GeneratorMicroTurbine&& other) = default;
    GeneratorMicroTurbine& operator=(const GeneratorMicroTurbine&) = default;
    GeneratorMicroTurbine& operator=(GeneratorMicroTurbine&&) = default;

    static IddObjectType iddObjectType();

    static std::vector<std::string> validFuelTypeValues();

    double referenceElectricalPowerOutput() const;
    bool setReferenceElectricalPowerOutput(double referenceElectricalPowerOutput);

    double minimumFullLoadElectricalPowerOutput() const;
    bool isMinimumFullLoadElectricalPowerOutputDefaulted() const;
    bool setMinimumFullLoadElectricalPowerOutput(double minimumFullLoadElectricalPowerOutput);
    void resetMinimumFullLoadElectricalPowerOutput();

    double maximumFullLoadElectricalPowerOutput() const;
    bool isMaximumFullLoadElectricalPowerOutputDefaulted() const;
    bool setMaximumFullLoadElectricalPowerOutput(double maximumFullLoadElectricalPowerOutput);
    void resetMaximumFullLoadElectricalPowerOutput();

    double referenceElectricalEfficiencyUsingLowerHeatingValue() const;
    bool setReferenceElectricalEfficiencyUsingLowerHeatingValue(double referenceElectricalEfficiencyUsingLowerHeatingValue);

    double referenceCombustionAirInletTemperature() const;
    bool isReferenceCombustionAirInletTemperatureDefaulted() const;
    bool setReferenceCombustionAirInletTemperature(double referenceCombustionAirInletTemperature);
    void resetReferenceCombustionAirInletTemperature();

    double referenceCombustionAirInletHumidityRatio() const;
    bool isReferenceCombustionAirInletHumidityRatioDefaulted() const;
    bool setReferenceCombustionAirInletHumidityRatio(double referenceCombustionAirInletHumidityRatio);
    void resetReferenceCombustionAirInletHumidityRatio();

    double referenceElevation() const;
    bool isReferenceElevationDefaulted() const;
    bool setReferenceElevation(double referenceElevation);
    void resetReferenceElevation();

    boost::optional<Curve> electricalPowerFunctionofTemperatureandElevationCurve() const;
    bool setElectricalPowerFunctionofTemperatureandElevationCurve(const Curve& curve);

    boost::optional<Curve> electricalEfficiencyFunctionofTemperatureCurve() const;
    bool setElectricalEfficiencyFunctionofTemperatureCurve(const Curve& curve);

    boost::optional<Curve> electricalEfficiencyFunctionofPartLoadRatioCurve() const;
    bool setElectricalEfficiencyFunctionofPartLoadRatioCurve(const Curve& curve);

    std::string fuelType() const;
    bool isFuelTypeDefaulted() const;
    bool setFuelType(const std::string& fuelType);
    void resetFuelType();

    double fuelHigherHeatingValue() const;
    bool isFuelHigherHeatingValueDefaulted() const;
    bool setFuelHigherHeatingValue(double fuelHigherHeatingValue);
    void resetFuelHigherHeatingValue();

    double fuelLowerHeatingValue() const;
    bool isFuelLowerHeatingValueDefaulted() const;
    bool setFuelLowerHeatingValue(double fuelLowerHeatingValue);
    void resetFuelLowerHeatingValue();

    double standbyPower() const;
    bool isStandbyPowerDefaulted() const;
    bool setStandbyPower(double standbyPower);
    void resetStandbyPower();

    double ancillaryPower() const;
    bool isAncillaryPowerDefaulted() const;
    bool setAncillaryPower(double ancillaryPower);
    void resetAncillaryPower();

    boost::optional<Curve> ancillaryPowerFunctionofFuelInputCurve() const;
    bool setAncillaryPowerFunctionofFuelInputCurve(const Curve& curve);
    void resetAncillaryPowerFunctionofFuelInputCurve();

    boost::optional<double> referenceExhaustAirMassFlowRate() const;
    bool setReferenceExhaustAirMassFlowRate(double referenceExhaustAirMassFlowRate);
    void resetReferenceExhaustAirMassFlowRate();

    boost::optional<Curve> exhaustAirFlowRateFunctionofTemperatureCurve() const;
    bool setExhaustAirFlowRateFunctionofTemperatureCurve(const Curve& curve);
    void resetExhaustAirFlowRateFunctionofTemperatureCurve();

    boost::optional<Curve> exhaustAirFlowRateFunctionofPartLoadRatioCurve() const;
    bool setExhaustAirFlowRateFunctionofPartLoadRatioCurve(const Curve& curve);
    void resetExhaustAirFlowRateFunctionofPartLoadRatioCurve();

    boost::optional<double> nominalExhaustAirOutletTemperature() const;
    bool setNominalExhaustAirOutletTemperature(double nominalExhaustAirOutletTemperature);
    void resetNominalExhaustAirOutletTemperature();

    boost::optional<Curve> exhaustAirTemperatureFunctionofTemperatureCurve() const;
    bool setExhaustAirTemperatureFunctionofTemperatureCurve(const Curve& curve);
    void resetExhaustAirTemperatureFunctionofTemperatureCurve();

    boost::optional<Curve> exhaustAirTemperatureFunctionofPartLoadRatioCurve() const;
    bool setExhaustAirTemperatureFunctionofPartLoadRatioCurve(const Curve& curve);
    void resetExhaustAirTemperatureFunctionofPartLoadRatioCurve();

   protected:
    using ImplType = detail::GeneratorMicroTurbine_Impl;

    friend class Model;
    friend class openstudio::IdfObject;
    friend class openstudio::detail::IdfObject_Impl;

    explicit GeneratorMicroTurbine(std::shared_ptr<detail::GeneratorMicroTurbine_Impl> impl);
  };

}  // namespace epmodel
}  // namespace openstudio

#endif
