/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_ELECTRICEQUIPMENTITEAIRCOOLEDDEFINITION_HPP
#define EPMODEL_ELECTRICEQUIPMENTITEAIRCOOLEDDEFINITION_HPP

#include "EPModelAPI.hpp"
#include "SpaceLoadDefinition.hpp"

#include <utilities/idd/IddEnums.hxx>

#include <boost/optional.hpp>

#include <memory>
#include <string>
#include <vector>

namespace openstudio {
namespace epmodel {

  class Curve;
  class Model;
  class Schedule;

  namespace detail {
    class ElectricEquipmentITEAirCooledDefinition_Impl;
  }

  /** \brief Defines the design power, performance curves, and air flow behavior of air-cooled IT equipment, shared by one
   *  or more ElectricEquipmentITEAirCooledInstance objects.
   *
   * \par EnergyPlus object
   * \epobject{group-internal-gains-people-lights-other.html#electricequipmentiteaircooleddefinition,ElectricEquipment:ITE:AirCooled:Definition}
   *
   * \par Important behavior
   * The single-argument constructor creates the three required curves with the same coefficients as the OpenStudio Model.
   * Both constructors set the required design fan air flow rate per power input, which has no EnergyPlus default, to
   * 0.0001 m3/s-W: the value used by the openstudio-standards data center prototypes and the EnergyPlus data center example
   * files. Setting a design level or a power per floor area also selects the matching design power input
   * calculation method and clears the other value. Loading fills a blank value for the selected method with zero.
   * Switching the air flow calculation method to FlowControlWithApproachTemperatures fills a blank supply temperature
   * difference with 5 deltaC and a blank return temperature difference with 2 deltaC, unless the matching schedule is set.
   *
   * \par OpenStudio Model API
   * The corresponding OpenStudio Model class is <code>openstudio::model::ElectricEquipmentITEAirCooledDefinition</code>.
   * <b>Changed:</b> the design power input calculation method values are the EnergyPlus ones, EquipmentLevel and
   * Watts/Area; <code>setDesignPowerInputCalculationMethod()</code> also accepts Model's Watts/Unit.
   * <code>supplyTemperatureDifference()</code> and <code>returnTemperatureDifference()</code> return an optional, since
   * EnergyPlus has no default for them. <code>setDesignEnteringAirTemperature()</code> returns a bool.
   * <b>Not yet available:</b> the deprecated Watts per Unit and Watts per Zone Floor Area methods, and the life-cycle cost,
   * EMS actuator, and EMS internal variable methods.
   *
   * \par Known limitations
   * No known EPModel-specific limitations.
   */
  class EPMODEL_API ElectricEquipmentITEAirCooledDefinition : public SpaceLoadDefinition
  {
   public:
    explicit ElectricEquipmentITEAirCooledDefinition(const Model& model);

    explicit ElectricEquipmentITEAirCooledDefinition(const Model& model, const Curve& cPUPowerInputFunctionofLoadingandAirTemperatureCurve,
                                                     const Curve& airFlowFunctionofLoadingandAirTemperatureCurve,
                                                     const Curve& fanPowerInputFunctionofFlowCurve);

    virtual ~ElectricEquipmentITEAirCooledDefinition() override = default;
    ElectricEquipmentITEAirCooledDefinition(const ElectricEquipmentITEAirCooledDefinition& other) = default;
    ElectricEquipmentITEAirCooledDefinition(ElectricEquipmentITEAirCooledDefinition&& other) = default;
    ElectricEquipmentITEAirCooledDefinition& operator=(const ElectricEquipmentITEAirCooledDefinition&) = default;
    ElectricEquipmentITEAirCooledDefinition& operator=(ElectricEquipmentITEAirCooledDefinition&&) = default;

    static IddObjectType iddObjectType();

    static std::vector<std::string> validAirFlowCalculationMethodValues();

    static std::vector<std::string> validDesignPowerInputCalculationMethodValues();

    static std::vector<std::string> validEnvironmentalClassValues();

    static std::vector<std::string> validAirInletConnectionTypeValues();

    std::string airFlowCalculationMethod() const;
    /** Switching to FlowControlWithApproachTemperatures fills blank supply and return temperature differences. */
    bool setAirFlowCalculationMethod(const std::string& airFlowCalculationMethod);

    std::string designPowerInputCalculationMethod() const;
    /** If method is a valid design power input calculation method (or Model's Watts/Unit), changes this definition to an
     *  equivalent power level, under the assumption of floorArea (m^2). */
    bool setDesignPowerInputCalculationMethod(const std::string& designPowerInputCalculationMethod, double floorArea);

    boost::optional<double> designLevel() const;
    /** Also sets designPowerInputCalculationMethod accordingly. */
    bool setDesignLevel(double designLevel);

    boost::optional<double> wattsperSpaceFloorArea() const;
    /** Also sets designPowerInputCalculationMethod accordingly. */
    bool setWattsperSpaceFloorArea(double wattsperSpaceFloorArea);

    Curve cPUPowerInputFunctionofLoadingandAirTemperatureCurve() const;
    bool setCPUPowerInputFunctionofLoadingandAirTemperatureCurve(const Curve& curve);

    double designFanPowerInputFraction() const;
    bool isDesignFanPowerInputFractionDefaulted() const;
    bool setDesignFanPowerInputFraction(double designFanPowerInputFraction);
    void resetDesignFanPowerInputFraction();

    boost::optional<double> designFanAirFlowRateperPowerInput() const;
    bool setDesignFanAirFlowRateperPowerInput(double designFanAirFlowRateperPowerInput);

    Curve airFlowFunctionofLoadingandAirTemperatureCurve() const;
    bool setAirFlowFunctionofLoadingandAirTemperatureCurve(const Curve& curve);

    Curve fanPowerInputFunctionofFlowCurve() const;
    bool setFanPowerInputFunctionofFlowCurve(const Curve& curve);

    double designEnteringAirTemperature() const;
    bool isDesignEnteringAirTemperatureDefaulted() const;
    bool setDesignEnteringAirTemperature(double designEnteringAirTemperature);
    void resetDesignEnteringAirTemperature();

    std::string environmentalClass() const;
    bool setEnvironmentalClass(const std::string& environmentalClass);

    std::string airInletConnectionType() const;
    bool setAirInletConnectionType(const std::string& airInletConnectionType);

    double designRecirculationFraction() const;
    bool isDesignRecirculationFractionDefaulted() const;
    bool setDesignRecirculationFraction(double designRecirculationFraction);
    void resetDesignRecirculationFraction();

    boost::optional<Curve> recirculationFunctionofLoadingandSupplyTemperatureCurve() const;
    bool setRecirculationFunctionofLoadingandSupplyTemperatureCurve(const Curve& curve);
    void resetRecirculationFunctionofLoadingandSupplyTemperatureCurve();

    double designElectricPowerSupplyEfficiency() const;
    bool isDesignElectricPowerSupplyEfficiencyDefaulted() const;
    bool setDesignElectricPowerSupplyEfficiency(double designElectricPowerSupplyEfficiency);
    void resetDesignElectricPowerSupplyEfficiency();

    boost::optional<Curve> electricPowerSupplyEfficiencyFunctionofPartLoadRatioCurve() const;
    bool setElectricPowerSupplyEfficiencyFunctionofPartLoadRatioCurve(const Curve& curve);
    void resetElectricPowerSupplyEfficiencyFunctionofPartLoadRatioCurve();

    double fractionofElectricPowerSupplyLossestoZone() const;
    bool isFractionofElectricPowerSupplyLossestoZoneDefaulted() const;
    bool setFractionofElectricPowerSupplyLossestoZone(double fractionofElectricPowerSupplyLossestoZone);
    void resetFractionofElectricPowerSupplyLossestoZone();

    boost::optional<double> supplyTemperatureDifference() const;
    bool isSupplyTemperatureDifferenceDefaulted() const;
    bool setSupplyTemperatureDifference(double supplyTemperatureDifference);
    void resetSupplyTemperatureDifference();

    boost::optional<Schedule> supplyTemperatureDifferenceSchedule() const;
    bool setSupplyTemperatureDifferenceSchedule(Schedule& schedule);
    void resetSupplyTemperatureDifferenceSchedule();

    boost::optional<double> returnTemperatureDifference() const;
    bool isReturnTemperatureDifferenceDefaulted() const;
    bool setReturnTemperatureDifference(double returnTemperatureDifference);
    void resetReturnTemperatureDifference();

    boost::optional<Schedule> returnTemperatureDifferenceSchedule() const;
    bool setReturnTemperatureDifferenceSchedule(Schedule& schedule);
    void resetReturnTemperatureDifferenceSchedule();

    /** Returns the design level represented by this definition, assuming floorArea (m^2). */
    double getDesignLevel(double floorArea) const;

    /** Returns the watts/m^2 represented by this definition, assuming floorArea (m^2). */
    double getPowerPerFloorArea(double floorArea) const;

   protected:
    using ImplType = detail::ElectricEquipmentITEAirCooledDefinition_Impl;

    friend class Model;
    friend class openstudio::IdfObject;
    friend class openstudio::detail::IdfObject_Impl;

    explicit ElectricEquipmentITEAirCooledDefinition(std::shared_ptr<detail::ElectricEquipmentITEAirCooledDefinition_Impl> impl);
  };

}  // namespace epmodel
}  // namespace openstudio

#endif
