/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "StraightComponent/CoilCoolingDXSingleSpeed.hpp"
#include "StraightComponent/CoilCoolingDXSingleSpeed_Impl.hpp"

#include "Curve/CurveBiquadratic.hpp"
#include "Curve/Curve.hpp"
#include "Curve/Curve_Impl.hpp"
#include "Curve/CurveQuadratic.hpp"
#include "Loop/AirLoopHVAC.hpp"
#include "HVACComponent/AirLoopHVACOutdoorAirSystem.hpp"
#include "ModelObject/AirLoopHVACDedicatedOutdoorAirSystem.hpp"
#include "ModelObject/CoilSystemCoolingDX.hpp"
#include "ModelObject/CoilSystemCoolingDX_Impl.hpp"
#include "Model.hpp"
#include "Node.hpp"
#include "Schedule/Schedule.hpp"
#include "Schedule/Schedule_Impl.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/core/Logger.hpp>
#include <utilities/core/StringHelpers.hpp>
#include <utilities/idd/Coil_Cooling_DX_SingleSpeed_FieldEnums.hxx>
#include <utilities/idd/CoilSystem_Cooling_DX_FieldEnums.hxx>
#include <utilities/idd/IddEnums.hxx>
#include <utilities/idd/IddFactory.hxx>
#include <utilities/idd/IddObject.hpp>
#include <utilities/idd/OutdoorAir_NodeList_FieldEnums.hxx>
#include <utilities/idf/WorkspaceExtensibleGroup.hpp>

namespace openstudio {
namespace epmodel {

  namespace {

    std::vector<CoilSystemCoolingDX> coilSystemsFor(const Model& model, const Handle& coilHandle) {
      std::vector<CoilSystemCoolingDX> result;
      for (const auto& system : model.getConcreteModelObjects<CoilSystemCoolingDX>()) {
        auto linkedCoil = system.coolingCoil();
        if (linkedCoil && linkedCoil->handle() == coilHandle) {
          result.push_back(system);
        }
      }
      return result;
    }

  }  // namespace

  CoilCoolingDXSingleSpeed::CoilCoolingDXSingleSpeed(const Model& model) : StraightComponent(CoilCoolingDXSingleSpeed::iddObjectType(), model) {
    CurveBiquadratic coolingCurveFofTemp = CurveBiquadratic(model);
    coolingCurveFofTemp.setCoefficient1Constant(0.942587793);
    coolingCurveFofTemp.setCoefficient2x(0.009543347);
    coolingCurveFofTemp.setCoefficient3xPOW2(0.000683770);
    coolingCurveFofTemp.setCoefficient4y(-0.011042676);
    coolingCurveFofTemp.setCoefficient5yPOW2(0.000005249);
    coolingCurveFofTemp.setCoefficient6xTIMESY(-0.000009720);
    coolingCurveFofTemp.setMinimumValueofx(17.0);
    coolingCurveFofTemp.setMaximumValueofx(22.0);
    coolingCurveFofTemp.setMinimumValueofy(13.0);
    coolingCurveFofTemp.setMaximumValueofy(46.0);

    CurveQuadratic coolingCurveFofFlow = CurveQuadratic(model);
    coolingCurveFofFlow.setCoefficient1Constant(0.8);
    coolingCurveFofFlow.setCoefficient2x(0.2);
    coolingCurveFofFlow.setCoefficient3xPOW2(0.0);
    coolingCurveFofFlow.setMinimumValueofx(0.5);
    coolingCurveFofFlow.setMaximumValueofx(1.5);

    CurveBiquadratic energyInputRatioFofTemp = CurveBiquadratic(model);
    energyInputRatioFofTemp.setCoefficient1Constant(0.342414409);
    energyInputRatioFofTemp.setCoefficient2x(0.034885008);
    energyInputRatioFofTemp.setCoefficient3xPOW2(-0.000623700);
    energyInputRatioFofTemp.setCoefficient4y(0.004977216);
    energyInputRatioFofTemp.setCoefficient5yPOW2(0.000437951);
    energyInputRatioFofTemp.setCoefficient6xTIMESY(-0.000728028);
    energyInputRatioFofTemp.setMinimumValueofx(17.0);
    energyInputRatioFofTemp.setMaximumValueofx(22.0);
    energyInputRatioFofTemp.setMinimumValueofy(13.0);
    energyInputRatioFofTemp.setMaximumValueofy(46.0);

    CurveQuadratic energyInputRatioFofFlow = CurveQuadratic(model);
    energyInputRatioFofFlow.setCoefficient1Constant(1.1552);
    energyInputRatioFofFlow.setCoefficient2x(-0.1808);
    energyInputRatioFofFlow.setCoefficient3xPOW2(0.0256);
    energyInputRatioFofFlow.setMinimumValueofx(0.5);
    energyInputRatioFofFlow.setMaximumValueofx(1.5);

    CurveQuadratic partLoadFraction = CurveQuadratic(model);
    partLoadFraction.setCoefficient1Constant(0.85);
    partLoadFraction.setCoefficient2x(0.15);
    partLoadFraction.setCoefficient3xPOW2(0.0);
    partLoadFraction.setMinimumValueofx(0.0);
    partLoadFraction.setMaximumValueofx(1.0);

    auto schedule = model.alwaysOnDiscreteSchedule();
    OS_ASSERT(setAvailabilitySchedule(schedule));
    autosizeRatedTotalCoolingCapacity();
    autosizeRatedSensibleHeatRatio();
    autosizeRatedAirFlowRate();
    OS_ASSERT(setRatedCOP(3.0));
    OS_ASSERT(setRatedEvaporatorFanPowerPerVolumeFlowRate2017(773.3));
    OS_ASSERT(setRatedEvaporatorFanPowerPerVolumeFlowRate2023(934.4));
    OS_ASSERT(setTotalCoolingCapacityFunctionOfTemperatureCurve(coolingCurveFofTemp));
    OS_ASSERT(setTotalCoolingCapacityFunctionOfFlowFractionCurve(coolingCurveFofFlow));
    OS_ASSERT(setEnergyInputRatioFunctionOfTemperatureCurve(energyInputRatioFofTemp));
    OS_ASSERT(setEnergyInputRatioFunctionOfFlowFractionCurve(energyInputRatioFofFlow));
    OS_ASSERT(setPartLoadFractionCorrelationCurve(partLoadFraction));
    autosizeEvaporativeCondenserAirFlowRate();
    // NOTE: [model-parity-override] Evaporative Condenser Pump Rated Power Consumption: Model autosize, E+ default 0.0
    autosizeEvaporativeCondenserPumpRatedPowerConsumption();
    OS_ASSERT(setMinimumOutdoorDryBulbTemperatureforCompressorOperation(-25.0));
    OS_ASSERT(setNominalTimeForCondensateRemovalToBegin(0.0));
    OS_ASSERT(setRatioOfInitialMoistureEvaporationRateAndSteadyStateLatentCapacity(0.0));
    OS_ASSERT(setMaximumCyclingRate(0.0));
    OS_ASSERT(setLatentCapacityTimeConstant(0.0));
    OS_ASSERT(setCondenserType("AirCooled"));
    OS_ASSERT(setEvaporativeCondenserEffectiveness(0.9));
    OS_ASSERT(setCrankcaseHeaterCapacity(0.0));
    OS_ASSERT(setMaximumOutdoorDryBulbTemperatureForCrankcaseHeaterOperation(10.0));
    OS_ASSERT(setBasinHeaterCapacity(0.0));
    OS_ASSERT(setBasinHeaterSetpointTemperature(2.0));
  }

  CoilCoolingDXSingleSpeed::CoilCoolingDXSingleSpeed(const Model& model, Schedule& availabilitySchedule, const Curve& coolingCurveFofTemp,
                                                     const Curve& coolingCurveFofFlow, const Curve& energyInputRatioFofTemp,
                                                     const Curve& energyInputRatioFofFlow, const Curve& partLoadFraction)
    : StraightComponent(CoilCoolingDXSingleSpeed::iddObjectType(), model) {
    OS_ASSERT(getImpl<detail::CoilCoolingDXSingleSpeed_Impl>());

    OS_ASSERT(setAvailabilitySchedule(availabilitySchedule));
    autosizeRatedTotalCoolingCapacity();
    autosizeRatedSensibleHeatRatio();
    autosizeRatedAirFlowRate();
    OS_ASSERT(setRatedCOP(3.0));
    OS_ASSERT(setRatedEvaporatorFanPowerPerVolumeFlowRate2017(773.3));
    OS_ASSERT(setRatedEvaporatorFanPowerPerVolumeFlowRate2023(934.4));
    OS_ASSERT(setTotalCoolingCapacityFunctionOfTemperatureCurve(coolingCurveFofTemp));
    OS_ASSERT(setTotalCoolingCapacityFunctionOfFlowFractionCurve(coolingCurveFofFlow));
    OS_ASSERT(setEnergyInputRatioFunctionOfTemperatureCurve(energyInputRatioFofTemp));
    OS_ASSERT(setEnergyInputRatioFunctionOfFlowFractionCurve(energyInputRatioFofFlow));
    OS_ASSERT(setPartLoadFractionCorrelationCurve(partLoadFraction));
    autosizeEvaporativeCondenserAirFlowRate();
    // NOTE: [model-parity-override] Evaporative Condenser Pump Rated Power Consumption: Model autosize, E+ default 0.0
    autosizeEvaporativeCondenserPumpRatedPowerConsumption();
    OS_ASSERT(setMinimumOutdoorDryBulbTemperatureforCompressorOperation(-25.0));
    OS_ASSERT(setNominalTimeForCondensateRemovalToBegin(0.0));
    OS_ASSERT(setRatioOfInitialMoistureEvaporationRateAndSteadyStateLatentCapacity(0.0));
    OS_ASSERT(setMaximumCyclingRate(0.0));
    OS_ASSERT(setLatentCapacityTimeConstant(0.0));
    OS_ASSERT(setCondenserType("AirCooled"));
    OS_ASSERT(setEvaporativeCondenserEffectiveness(0.9));
    OS_ASSERT(setCrankcaseHeaterCapacity(0.0));
    OS_ASSERT(setMaximumOutdoorDryBulbTemperatureForCrankcaseHeaterOperation(10.0));
    OS_ASSERT(setBasinHeaterCapacity(0.0));
    OS_ASSERT(setBasinHeaterSetpointTemperature(2.0));
  }

  CoilCoolingDXSingleSpeed::CoilCoolingDXSingleSpeed(std::shared_ptr<detail::CoilCoolingDXSingleSpeed_Impl> impl)
    : StraightComponent(std::move(impl)) {}

  IddObjectType CoilCoolingDXSingleSpeed::iddObjectType() {
    return IddObjectType::Coil_Cooling_DX_SingleSpeed;
  }

  std::vector<std::string> CoilCoolingDXSingleSpeed::condenserTypeValues() {
    return getIddKeyNames(IddFactory::instance().getObject(iddObjectType()).get(), openstudio::Coil_Cooling_DX_SingleSpeedFields::CondenserType);
  }

  Schedule CoilCoolingDXSingleSpeed::availabilitySchedule() const {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->availabilitySchedule();
  }

  bool CoilCoolingDXSingleSpeed::setAvailabilitySchedule(Schedule& schedule) {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->setAvailabilitySchedule(schedule);
  }

  Curve CoilCoolingDXSingleSpeed::totalCoolingCapacityFunctionOfTemperatureCurve() const {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->totalCoolingCapacityFunctionOfTemperatureCurve();
  }

  bool CoilCoolingDXSingleSpeed::setTotalCoolingCapacityFunctionOfTemperatureCurve(const Curve& curve) {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->setTotalCoolingCapacityFunctionOfTemperatureCurve(curve);
  }

  Curve CoilCoolingDXSingleSpeed::totalCoolingCapacityFunctionOfFlowFractionCurve() const {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->totalCoolingCapacityFunctionOfFlowFractionCurve();
  }

  bool CoilCoolingDXSingleSpeed::setTotalCoolingCapacityFunctionOfFlowFractionCurve(const Curve& curve) {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->setTotalCoolingCapacityFunctionOfFlowFractionCurve(curve);
  }

  Curve CoilCoolingDXSingleSpeed::energyInputRatioFunctionOfTemperatureCurve() const {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->energyInputRatioFunctionOfTemperatureCurve();
  }

  bool CoilCoolingDXSingleSpeed::setEnergyInputRatioFunctionOfTemperatureCurve(const Curve& curve) {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->setEnergyInputRatioFunctionOfTemperatureCurve(curve);
  }

  Curve CoilCoolingDXSingleSpeed::energyInputRatioFunctionOfFlowFractionCurve() const {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->energyInputRatioFunctionOfFlowFractionCurve();
  }

  bool CoilCoolingDXSingleSpeed::setEnergyInputRatioFunctionOfFlowFractionCurve(const Curve& curve) {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->setEnergyInputRatioFunctionOfFlowFractionCurve(curve);
  }

  Curve CoilCoolingDXSingleSpeed::partLoadFractionCorrelationCurve() const {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->partLoadFractionCorrelationCurve();
  }

  bool CoilCoolingDXSingleSpeed::setPartLoadFractionCorrelationCurve(const Curve& curve) {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->setPartLoadFractionCorrelationCurve(curve);
  }

  boost::optional<Curve> CoilCoolingDXSingleSpeed::crankcaseHeaterCapacityFunctionofTemperatureCurve() const {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->crankcaseHeaterCapacityFunctionofTemperatureCurve();
  }

  bool CoilCoolingDXSingleSpeed::setCrankcaseHeaterCapacityFunctionofTemperatureCurve(const Curve& curve) {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->setCrankcaseHeaterCapacityFunctionofTemperatureCurve(curve);
  }

  void CoilCoolingDXSingleSpeed::resetCrankcaseHeaterCapacityFunctionofTemperatureCurve() {
    getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->resetCrankcaseHeaterCapacityFunctionofTemperatureCurve();
  }

  boost::optional<Schedule> CoilCoolingDXSingleSpeed::basinHeaterOperatingSchedule() const {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->basinHeaterOperatingSchedule();
  }

  bool CoilCoolingDXSingleSpeed::setBasinHeaterOperatingSchedule(Schedule& schedule) {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->setBasinHeaterOperatingSchedule(schedule);
  }

  void CoilCoolingDXSingleSpeed::resetBasinHeaterOperatingSchedule() {
    getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->resetBasinHeaterOperatingSchedule();
  }

  boost::optional<std::string> CoilCoolingDXSingleSpeed::condenserAirInletNodeName() const {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->condenserAirInletNodeName();
  }

  bool CoilCoolingDXSingleSpeed::setCondenserAirInletNodeName(const boost::optional<std::string>& condenserAirInletNodeName) {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->setCondenserAirInletNodeName(condenserAirInletNodeName);
  }

  std::string CoilCoolingDXSingleSpeed::condenserType() const {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->condenserType();
  }

  bool CoilCoolingDXSingleSpeed::setCondenserType(const std::string& condenserType) {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->setCondenserType(condenserType);
  }

  double CoilCoolingDXSingleSpeed::ratedCOP() const {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->ratedCOP();
  }

  bool CoilCoolingDXSingleSpeed::setRatedCOP(double ratedCOP) {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->setRatedCOP(ratedCOP);
  }

  double CoilCoolingDXSingleSpeed::ratedEvaporatorFanPowerPerVolumeFlowRate2017() const {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->ratedEvaporatorFanPowerPerVolumeFlowRate2017();
  }

  bool CoilCoolingDXSingleSpeed::setRatedEvaporatorFanPowerPerVolumeFlowRate2017(double ratedEvaporatorFanPowerPerVolumeFlowRate2017) {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->setRatedEvaporatorFanPowerPerVolumeFlowRate2017(
      ratedEvaporatorFanPowerPerVolumeFlowRate2017);
  }

  double CoilCoolingDXSingleSpeed::ratedEvaporatorFanPowerPerVolumeFlowRate2023() const {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->ratedEvaporatorFanPowerPerVolumeFlowRate2023();
  }

  bool CoilCoolingDXSingleSpeed::setRatedEvaporatorFanPowerPerVolumeFlowRate2023(double ratedEvaporatorFanPowerPerVolumeFlowRate2023) {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->setRatedEvaporatorFanPowerPerVolumeFlowRate2023(
      ratedEvaporatorFanPowerPerVolumeFlowRate2023);
  }

  boost::optional<double> CoilCoolingDXSingleSpeed::ratedTotalCoolingCapacity() const {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->ratedTotalCoolingCapacity();
  }

  bool CoilCoolingDXSingleSpeed::isRatedTotalCoolingCapacityAutosized() const {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->isRatedTotalCoolingCapacityAutosized();
  }

  bool CoilCoolingDXSingleSpeed::setRatedTotalCoolingCapacity(double ratedTotalCoolingCapacity) {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->setRatedTotalCoolingCapacity(ratedTotalCoolingCapacity);
  }

  void CoilCoolingDXSingleSpeed::autosizeRatedTotalCoolingCapacity() {
    getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->autosizeRatedTotalCoolingCapacity();
  }

  boost::optional<double> CoilCoolingDXSingleSpeed::ratedSensibleHeatRatio() const {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->ratedSensibleHeatRatio();
  }

  bool CoilCoolingDXSingleSpeed::isRatedSensibleHeatRatioAutosized() const {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->isRatedSensibleHeatRatioAutosized();
  }

  bool CoilCoolingDXSingleSpeed::setRatedSensibleHeatRatio(double ratedSensibleHeatRatio) {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->setRatedSensibleHeatRatio(ratedSensibleHeatRatio);
  }

  void CoilCoolingDXSingleSpeed::autosizeRatedSensibleHeatRatio() {
    getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->autosizeRatedSensibleHeatRatio();
  }

  boost::optional<double> CoilCoolingDXSingleSpeed::ratedAirFlowRate() const {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->ratedAirFlowRate();
  }

  bool CoilCoolingDXSingleSpeed::isRatedAirFlowRateAutosized() const {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->isRatedAirFlowRateAutosized();
  }

  bool CoilCoolingDXSingleSpeed::setRatedAirFlowRate(double ratedAirFlowRate) {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->setRatedAirFlowRate(ratedAirFlowRate);
  }

  void CoilCoolingDXSingleSpeed::autosizeRatedAirFlowRate() {
    getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->autosizeRatedAirFlowRate();
  }

  double CoilCoolingDXSingleSpeed::nominalTimeForCondensateRemovalToBegin() const {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->nominalTimeForCondensateRemovalToBegin();
  }

  bool CoilCoolingDXSingleSpeed::setNominalTimeForCondensateRemovalToBegin(double nominalTimeForCondensateRemovalToBegin) {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->setNominalTimeForCondensateRemovalToBegin(nominalTimeForCondensateRemovalToBegin);
  }

  double CoilCoolingDXSingleSpeed::ratioOfInitialMoistureEvaporationRateAndSteadyStateLatentCapacity() const {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->ratioOfInitialMoistureEvaporationRateAndSteadyStateLatentCapacity();
  }

  bool CoilCoolingDXSingleSpeed::setRatioOfInitialMoistureEvaporationRateAndSteadyStateLatentCapacity(
    double ratioOfInitialMoistureEvaporationRateAndSteadyStateLatentCapacity) {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->setRatioOfInitialMoistureEvaporationRateAndSteadyStateLatentCapacity(
      ratioOfInitialMoistureEvaporationRateAndSteadyStateLatentCapacity);
  }

  double CoilCoolingDXSingleSpeed::maximumCyclingRate() const {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->maximumCyclingRate();
  }

  bool CoilCoolingDXSingleSpeed::setMaximumCyclingRate(double maximumCyclingRate) {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->setMaximumCyclingRate(maximumCyclingRate);
  }

  double CoilCoolingDXSingleSpeed::latentCapacityTimeConstant() const {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->latentCapacityTimeConstant();
  }

  bool CoilCoolingDXSingleSpeed::setLatentCapacityTimeConstant(double latentCapacityTimeConstant) {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->setLatentCapacityTimeConstant(latentCapacityTimeConstant);
  }

  double CoilCoolingDXSingleSpeed::evaporativeCondenserEffectiveness() const {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->evaporativeCondenserEffectiveness();
  }

  bool CoilCoolingDXSingleSpeed::setEvaporativeCondenserEffectiveness(double evaporativeCondenserEffectiveness) {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->setEvaporativeCondenserEffectiveness(evaporativeCondenserEffectiveness);
  }

  boost::optional<double> CoilCoolingDXSingleSpeed::evaporativeCondenserAirFlowRate() const {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->evaporativeCondenserAirFlowRate();
  }

  bool CoilCoolingDXSingleSpeed::isEvaporativeCondenserAirFlowRateAutosized() const {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->isEvaporativeCondenserAirFlowRateAutosized();
  }

  bool CoilCoolingDXSingleSpeed::setEvaporativeCondenserAirFlowRate(double evaporativeCondenserAirFlowRate) {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->setEvaporativeCondenserAirFlowRate(evaporativeCondenserAirFlowRate);
  }

  void CoilCoolingDXSingleSpeed::autosizeEvaporativeCondenserAirFlowRate() {
    getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->autosizeEvaporativeCondenserAirFlowRate();
  }

  boost::optional<double> CoilCoolingDXSingleSpeed::evaporativeCondenserPumpRatedPowerConsumption() const {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->evaporativeCondenserPumpRatedPowerConsumption();
  }

  bool CoilCoolingDXSingleSpeed::isEvaporativeCondenserPumpRatedPowerConsumptionAutosized() const {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->isEvaporativeCondenserPumpRatedPowerConsumptionAutosized();
  }

  bool CoilCoolingDXSingleSpeed::setEvaporativeCondenserPumpRatedPowerConsumption(double evaporativeCondenserPumpRatedPowerConsumption) {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->setEvaporativeCondenserPumpRatedPowerConsumption(
      evaporativeCondenserPumpRatedPowerConsumption);
  }

  void CoilCoolingDXSingleSpeed::autosizeEvaporativeCondenserPumpRatedPowerConsumption() {
    getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->autosizeEvaporativeCondenserPumpRatedPowerConsumption();
  }

  double CoilCoolingDXSingleSpeed::crankcaseHeaterCapacity() const {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->crankcaseHeaterCapacity();
  }

  bool CoilCoolingDXSingleSpeed::setCrankcaseHeaterCapacity(double crankcaseHeaterCapacity) {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->setCrankcaseHeaterCapacity(crankcaseHeaterCapacity);
  }

  double CoilCoolingDXSingleSpeed::maximumOutdoorDryBulbTemperatureForCrankcaseHeaterOperation() const {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->maximumOutdoorDryBulbTemperatureForCrankcaseHeaterOperation();
  }

  bool CoilCoolingDXSingleSpeed::setMaximumOutdoorDryBulbTemperatureForCrankcaseHeaterOperation(
    double maximumOutdoorDryBulbTemperatureForCrankcaseHeaterOperation) {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->setMaximumOutdoorDryBulbTemperatureForCrankcaseHeaterOperation(
      maximumOutdoorDryBulbTemperatureForCrankcaseHeaterOperation);
  }

  double CoilCoolingDXSingleSpeed::basinHeaterCapacity() const {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->basinHeaterCapacity();
  }

  bool CoilCoolingDXSingleSpeed::setBasinHeaterCapacity(double basinHeaterCapacity) {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->setBasinHeaterCapacity(basinHeaterCapacity);
  }

  double CoilCoolingDXSingleSpeed::basinHeaterSetpointTemperature() const {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->basinHeaterSetpointTemperature();
  }

  bool CoilCoolingDXSingleSpeed::setBasinHeaterSetpointTemperature(double basinHeaterSetpointTemperature) {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->setBasinHeaterSetpointTemperature(basinHeaterSetpointTemperature);
  }

  double CoilCoolingDXSingleSpeed::minimumOutdoorDryBulbTemperatureforCompressorOperation() const {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->minimumOutdoorDryBulbTemperatureforCompressorOperation();
  }

  bool CoilCoolingDXSingleSpeed::setMinimumOutdoorDryBulbTemperatureforCompressorOperation(
    double minimumOutdoorDryBulbTemperatureforCompressorOperation) {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->setMinimumOutdoorDryBulbTemperatureforCompressorOperation(
      minimumOutdoorDryBulbTemperatureforCompressorOperation);
  }

  bool CoilCoolingDXSingleSpeed::addToNode(Node& node) {
    return getImpl<detail::CoilCoolingDXSingleSpeed_Impl>()->addToNode(node);
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    const std::vector<std::string>& CoilCoolingDXSingleSpeed_Impl::outputVariableNames() const {
      // TODO: static for now
      static const std::vector<std::string> result{
        "Cooling Coil Total Cooling Rate", "Cooling Coil Total Cooling Energy", "Cooling Coil Sensible Cooling Rate",
        "Cooling Coil Sensible Cooling Energy", "Cooling Coil Latent Cooling Rate", "Cooling Coil Latent Cooling Energy",
        "Cooling Coil Electricity Rate", "Cooling Coil Electricity Energy", "Cooling Coil Runtime Fraction",

        // condenserType = [AirCooled, EvaporativelyCooled]
        // if (this->condenserType() == "EvaporativelyCooled") {
        "Cooling Coil Condenser Inlet Temperature", "Cooling Coil Evaporative Condenser Water Volume",
        "Cooling Coil Evaporative Condenser Pump Electricity Rate", "Cooling Coil Evaporative Condenser Pump Electricity Energy",
        "Cooling Coil Basin Heater Electricity Rate", "Cooling Coil Basin Heater Electricity Energy",
        "Cooling Coil Evaporative Condenser Mains Supply Water Volume"
        // }

        // Storage tank isn't implemented
        // if has storage tank:
        // "Cooling Coil Condensate Volume Flow Rate",
        // "Cooling Coil Condensate Volume",
        //

        // If not part of AirLoopHVAC:UnitaryHeatPump:AirToAir
        // (if part of a heat pump, crankcase heater is reported only for the heating coil):
        // if ( !this->containingHVACComponent().empty() ) {
        // "Cooling Coil Crankcase Heater Electricity Rate",
        // "Cooling Coil Crankcase Heater Electricity Energy",
        // }

      };
      return result;
    }

    unsigned CoilCoolingDXSingleSpeed_Impl::inletPort() const {
      return openstudio::Coil_Cooling_DX_SingleSpeedFields::AirInletNodeName;
    }

    unsigned CoilCoolingDXSingleSpeed_Impl::outletPort() const {
      return openstudio::Coil_Cooling_DX_SingleSpeedFields::AirOutletNodeName;
    }

    std::vector<ModelObject> CoilCoolingDXSingleSpeed_Impl::children() const {
      std::vector<ModelObject> result{
        totalCoolingCapacityFunctionOfTemperatureCurve(),
        totalCoolingCapacityFunctionOfFlowFractionCurve(),
        energyInputRatioFunctionOfTemperatureCurve(),
        energyInputRatioFunctionOfFlowFractionCurve(),
        partLoadFractionCorrelationCurve(),
      };
      if (auto crankcaseCurve = crankcaseHeaterCapacityFunctionofTemperatureCurve()) {
        result.push_back(*crankcaseCurve);
      }
      return result;
    }

    Schedule CoilCoolingDXSingleSpeed_Impl::availabilitySchedule() const {
      constexpr auto field = openstudio::Coil_Cooling_DX_SingleSpeedFields::AvailabilityScheduleName;
      const auto raw = openstudio::detail::IdfObject_Impl::getString(field, false, true);
      OS_ASSERT(!raw || raw->empty());
      auto value = getObject<ModelObject>().getModelObjectTarget<Schedule>(field);
      OS_ASSERT(value);
      return *value;
    }

    bool CoilCoolingDXSingleSpeed_Impl::setAvailabilitySchedule(Schedule& schedule) {
      auto systems = coilSystemsFor(model(), handle());
      if (systems.size() > 1u) {
        return false;
      }

      const auto oldSchedule = getObject<ModelObject>().getTarget(openstudio::Coil_Cooling_DX_SingleSpeedFields::AvailabilityScheduleName);
      if (!ModelObject_Impl::setSchedule(openstudio::Coil_Cooling_DX_SingleSpeedFields::AvailabilityScheduleName, "CoilCoolingDXSingleSpeed",
                                         "Availability", schedule)) {
        return false;
      }
      // The CoilSystem:Cooling:DX adapter carries the same availability schedule as its coil
      if (systems.size() == 1u && !systems.front().setPointer(openstudio::CoilSystem_Cooling_DXFields::AvailabilityScheduleName, schedule.handle())) {
        OS_ASSERT(
          setPointer(openstudio::Coil_Cooling_DX_SingleSpeedFields::AvailabilityScheduleName, oldSchedule ? oldSchedule->handle() : Handle(), false));
        return false;
      }
      return true;
    }

    Curve CoilCoolingDXSingleSpeed_Impl::totalCoolingCapacityFunctionOfTemperatureCurve() const {
      auto value = getObject<ModelObject>().getModelObjectTarget<Curve>(
        openstudio::Coil_Cooling_DX_SingleSpeedFields::TotalCoolingCapacityFunctionofTemperatureCurveName);
      OS_ASSERT(value);
      return *value;
    }

    bool CoilCoolingDXSingleSpeed_Impl::setTotalCoolingCapacityFunctionOfTemperatureCurve(const Curve& curve) {
      return setValidatedCurve(openstudio::Coil_Cooling_DX_SingleSpeedFields::TotalCoolingCapacityFunctionofTemperatureCurveName, curve,
                               "total cooling capacity temperature curve");
    }

    Curve CoilCoolingDXSingleSpeed_Impl::totalCoolingCapacityFunctionOfFlowFractionCurve() const {
      auto value = getObject<ModelObject>().getModelObjectTarget<Curve>(
        openstudio::Coil_Cooling_DX_SingleSpeedFields::TotalCoolingCapacityFunctionofFlowFractionCurveName);
      OS_ASSERT(value);
      return *value;
    }

    bool CoilCoolingDXSingleSpeed_Impl::setTotalCoolingCapacityFunctionOfFlowFractionCurve(const Curve& curve) {
      return setValidatedCurve(openstudio::Coil_Cooling_DX_SingleSpeedFields::TotalCoolingCapacityFunctionofFlowFractionCurveName, curve,
                               "total cooling capacity flow-fraction curve");
    }

    Curve CoilCoolingDXSingleSpeed_Impl::energyInputRatioFunctionOfTemperatureCurve() const {
      auto value = getObject<ModelObject>().getModelObjectTarget<Curve>(
        openstudio::Coil_Cooling_DX_SingleSpeedFields::EnergyInputRatioFunctionofTemperatureCurveName);
      OS_ASSERT(value);
      return *value;
    }

    bool CoilCoolingDXSingleSpeed_Impl::setEnergyInputRatioFunctionOfTemperatureCurve(const Curve& curve) {
      return setValidatedCurve(openstudio::Coil_Cooling_DX_SingleSpeedFields::EnergyInputRatioFunctionofTemperatureCurveName, curve,
                               "energy input ratio temperature curve");
    }

    Curve CoilCoolingDXSingleSpeed_Impl::energyInputRatioFunctionOfFlowFractionCurve() const {
      auto value = getObject<ModelObject>().getModelObjectTarget<Curve>(
        openstudio::Coil_Cooling_DX_SingleSpeedFields::EnergyInputRatioFunctionofFlowFractionCurveName);
      OS_ASSERT(value);
      return *value;
    }

    bool CoilCoolingDXSingleSpeed_Impl::setEnergyInputRatioFunctionOfFlowFractionCurve(const Curve& curve) {
      return setValidatedCurve(openstudio::Coil_Cooling_DX_SingleSpeedFields::EnergyInputRatioFunctionofFlowFractionCurveName, curve,
                               "energy input ratio flow-fraction curve");
    }

    Curve CoilCoolingDXSingleSpeed_Impl::partLoadFractionCorrelationCurve() const {
      auto value =
        getObject<ModelObject>().getModelObjectTarget<Curve>(openstudio::Coil_Cooling_DX_SingleSpeedFields::PartLoadFractionCorrelationCurveName);
      OS_ASSERT(value);
      return *value;
    }

    bool CoilCoolingDXSingleSpeed_Impl::setPartLoadFractionCorrelationCurve(const Curve& curve) {
      return setValidatedCurve(openstudio::Coil_Cooling_DX_SingleSpeedFields::PartLoadFractionCorrelationCurveName, curve,
                               "part-load fraction correlation curve");
    }

    std::vector<std::string> CoilCoolingDXSingleSpeed_Impl::condenserTypeValues() const {
      return CoilCoolingDXSingleSpeed::condenserTypeValues();
    }

    std::string CoilCoolingDXSingleSpeed_Impl::condenserType() const {
      const auto value = getString(openstudio::Coil_Cooling_DX_SingleSpeedFields::CondenserType, true);
      OS_ASSERT(value);
      return *value;
    }

    bool CoilCoolingDXSingleSpeed_Impl::setCondenserType(const std::string& condenserType) {
      return setString(openstudio::Coil_Cooling_DX_SingleSpeedFields::CondenserType, condenserType);
    }

    double CoilCoolingDXSingleSpeed_Impl::ratedCOP() const {
      const auto value = getDouble(openstudio::Coil_Cooling_DX_SingleSpeedFields::GrossRatedCoolingCOP, true);
      OS_ASSERT(value);
      return *value;
    }

    bool CoilCoolingDXSingleSpeed_Impl::setRatedCOP(double ratedCOP) {
      return setDouble(openstudio::Coil_Cooling_DX_SingleSpeedFields::GrossRatedCoolingCOP, ratedCOP);
    }

    double CoilCoolingDXSingleSpeed_Impl::ratedEvaporatorFanPowerPerVolumeFlowRate2017() const {
      const auto value = getDouble(openstudio::Coil_Cooling_DX_SingleSpeedFields::RatedEvaporatorFanPowerPerVolumeFlowRate2017, true);
      OS_ASSERT(value);
      return *value;
    }

    bool CoilCoolingDXSingleSpeed_Impl::setRatedEvaporatorFanPowerPerVolumeFlowRate2017(double ratedEvaporatorFanPowerPerVolumeFlowRate2017) {
      return setDouble(openstudio::Coil_Cooling_DX_SingleSpeedFields::RatedEvaporatorFanPowerPerVolumeFlowRate2017,
                       ratedEvaporatorFanPowerPerVolumeFlowRate2017);
    }

    double CoilCoolingDXSingleSpeed_Impl::ratedEvaporatorFanPowerPerVolumeFlowRate2023() const {
      const auto value = getDouble(openstudio::Coil_Cooling_DX_SingleSpeedFields::RatedEvaporatorFanPowerPerVolumeFlowRate2023, true);
      OS_ASSERT(value);
      return *value;
    }

    bool CoilCoolingDXSingleSpeed_Impl::setRatedEvaporatorFanPowerPerVolumeFlowRate2023(double ratedEvaporatorFanPowerPerVolumeFlowRate2023) {
      return setDouble(openstudio::Coil_Cooling_DX_SingleSpeedFields::RatedEvaporatorFanPowerPerVolumeFlowRate2023,
                       ratedEvaporatorFanPowerPerVolumeFlowRate2023);
    }

    boost::optional<double> CoilCoolingDXSingleSpeed_Impl::ratedTotalCoolingCapacity() const {
      return getDouble(openstudio::Coil_Cooling_DX_SingleSpeedFields::GrossRatedTotalCoolingCapacity, true);
    }

    bool CoilCoolingDXSingleSpeed_Impl::isRatedTotalCoolingCapacityAutosized() const {
      if (const auto value = getString(openstudio::Coil_Cooling_DX_SingleSpeedFields::GrossRatedTotalCoolingCapacity, true)) {
        return openstudio::istringEqual(*value, "autosize");
      }
      return false;
    }

    bool CoilCoolingDXSingleSpeed_Impl::setRatedTotalCoolingCapacity(double ratedTotalCoolingCapacity) {
      return setDouble(openstudio::Coil_Cooling_DX_SingleSpeedFields::GrossRatedTotalCoolingCapacity, ratedTotalCoolingCapacity);
    }

    void CoilCoolingDXSingleSpeed_Impl::autosizeRatedTotalCoolingCapacity() {
      const bool result = setString(openstudio::Coil_Cooling_DX_SingleSpeedFields::GrossRatedTotalCoolingCapacity, "autosize");
      OS_ASSERT(result);
    }

    boost::optional<double> CoilCoolingDXSingleSpeed_Impl::ratedSensibleHeatRatio() const {
      return getDouble(openstudio::Coil_Cooling_DX_SingleSpeedFields::GrossRatedSensibleHeatRatio, true);
    }

    bool CoilCoolingDXSingleSpeed_Impl::isRatedSensibleHeatRatioAutosized() const {
      if (const auto value = getString(openstudio::Coil_Cooling_DX_SingleSpeedFields::GrossRatedSensibleHeatRatio, true)) {
        return openstudio::istringEqual(*value, "autosize");
      }
      return false;
    }

    bool CoilCoolingDXSingleSpeed_Impl::setRatedSensibleHeatRatio(double ratedSensibleHeatRatio) {
      return setDouble(openstudio::Coil_Cooling_DX_SingleSpeedFields::GrossRatedSensibleHeatRatio, ratedSensibleHeatRatio);
    }

    void CoilCoolingDXSingleSpeed_Impl::autosizeRatedSensibleHeatRatio() {
      const bool result = setString(openstudio::Coil_Cooling_DX_SingleSpeedFields::GrossRatedSensibleHeatRatio, "autosize");
      OS_ASSERT(result);
    }

    boost::optional<double> CoilCoolingDXSingleSpeed_Impl::ratedAirFlowRate() const {
      return getDouble(openstudio::Coil_Cooling_DX_SingleSpeedFields::RatedAirFlowRate, true);
    }

    bool CoilCoolingDXSingleSpeed_Impl::isRatedAirFlowRateAutosized() const {
      if (const auto value = getString(openstudio::Coil_Cooling_DX_SingleSpeedFields::RatedAirFlowRate, true)) {
        return openstudio::istringEqual(*value, "autosize");
      }
      return false;
    }

    bool CoilCoolingDXSingleSpeed_Impl::setRatedAirFlowRate(double ratedAirFlowRate) {
      return setDouble(openstudio::Coil_Cooling_DX_SingleSpeedFields::RatedAirFlowRate, ratedAirFlowRate);
    }

    void CoilCoolingDXSingleSpeed_Impl::autosizeRatedAirFlowRate() {
      const bool result = setString(openstudio::Coil_Cooling_DX_SingleSpeedFields::RatedAirFlowRate, "autosize");
      OS_ASSERT(result);
    }

    double CoilCoolingDXSingleSpeed_Impl::nominalTimeForCondensateRemovalToBegin() const {
      const auto value = getDouble(openstudio::Coil_Cooling_DX_SingleSpeedFields::NominalTimeforCondensateRemovaltoBegin, true);
      OS_ASSERT(value);
      return *value;
    }

    bool CoilCoolingDXSingleSpeed_Impl::setNominalTimeForCondensateRemovalToBegin(double nominalTimeForCondensateRemovalToBegin) {
      return setDouble(openstudio::Coil_Cooling_DX_SingleSpeedFields::NominalTimeforCondensateRemovaltoBegin, nominalTimeForCondensateRemovalToBegin);
    }

    double CoilCoolingDXSingleSpeed_Impl::ratioOfInitialMoistureEvaporationRateAndSteadyStateLatentCapacity() const {
      const auto value =
        getDouble(openstudio::Coil_Cooling_DX_SingleSpeedFields::RatioofInitialMoistureEvaporationRateandSteadyStateLatentCapacity, true);
      OS_ASSERT(value);
      return *value;
    }

    bool CoilCoolingDXSingleSpeed_Impl::setRatioOfInitialMoistureEvaporationRateAndSteadyStateLatentCapacity(
      double ratioOfInitialMoistureEvaporationRateAndSteadyStateLatentCapacity) {
      return setDouble(openstudio::Coil_Cooling_DX_SingleSpeedFields::RatioofInitialMoistureEvaporationRateandSteadyStateLatentCapacity,
                       ratioOfInitialMoistureEvaporationRateAndSteadyStateLatentCapacity);
    }

    double CoilCoolingDXSingleSpeed_Impl::maximumCyclingRate() const {
      const auto value = getDouble(openstudio::Coil_Cooling_DX_SingleSpeedFields::MaximumCyclingRate, true);
      OS_ASSERT(value);
      return *value;
    }

    bool CoilCoolingDXSingleSpeed_Impl::setMaximumCyclingRate(double maximumCyclingRate) {
      return setDouble(openstudio::Coil_Cooling_DX_SingleSpeedFields::MaximumCyclingRate, maximumCyclingRate);
    }

    double CoilCoolingDXSingleSpeed_Impl::latentCapacityTimeConstant() const {
      const auto value = getDouble(openstudio::Coil_Cooling_DX_SingleSpeedFields::LatentCapacityTimeConstant, true);
      OS_ASSERT(value);
      return *value;
    }

    bool CoilCoolingDXSingleSpeed_Impl::setLatentCapacityTimeConstant(double latentCapacityTimeConstant) {
      return setDouble(openstudio::Coil_Cooling_DX_SingleSpeedFields::LatentCapacityTimeConstant, latentCapacityTimeConstant);
    }

    double CoilCoolingDXSingleSpeed_Impl::evaporativeCondenserEffectiveness() const {
      const auto value = getDouble(openstudio::Coil_Cooling_DX_SingleSpeedFields::EvaporativeCondenserEffectiveness, true);
      OS_ASSERT(value);
      return *value;
    }

    bool CoilCoolingDXSingleSpeed_Impl::setEvaporativeCondenserEffectiveness(double evaporativeCondenserEffectiveness) {
      return setDouble(openstudio::Coil_Cooling_DX_SingleSpeedFields::EvaporativeCondenserEffectiveness, evaporativeCondenserEffectiveness);
    }

    boost::optional<double> CoilCoolingDXSingleSpeed_Impl::evaporativeCondenserAirFlowRate() const {
      return getDouble(openstudio::Coil_Cooling_DX_SingleSpeedFields::EvaporativeCondenserAirFlowRate, true);
    }

    bool CoilCoolingDXSingleSpeed_Impl::isEvaporativeCondenserAirFlowRateAutosized() const {
      if (const auto value = getString(openstudio::Coil_Cooling_DX_SingleSpeedFields::EvaporativeCondenserAirFlowRate, true)) {
        return openstudio::istringEqual(*value, "autosize");
      }
      return false;
    }

    bool CoilCoolingDXSingleSpeed_Impl::setEvaporativeCondenserAirFlowRate(double evaporativeCondenserAirFlowRate) {
      return setDouble(openstudio::Coil_Cooling_DX_SingleSpeedFields::EvaporativeCondenserAirFlowRate, evaporativeCondenserAirFlowRate);
    }

    void CoilCoolingDXSingleSpeed_Impl::autosizeEvaporativeCondenserAirFlowRate() {
      const bool result = setString(openstudio::Coil_Cooling_DX_SingleSpeedFields::EvaporativeCondenserAirFlowRate, "autosize");
      OS_ASSERT(result);
    }

    boost::optional<double> CoilCoolingDXSingleSpeed_Impl::evaporativeCondenserPumpRatedPowerConsumption() const {
      return getDouble(openstudio::Coil_Cooling_DX_SingleSpeedFields::EvaporativeCondenserPumpRatedPowerConsumption, true);
    }

    bool CoilCoolingDXSingleSpeed_Impl::isEvaporativeCondenserPumpRatedPowerConsumptionAutosized() const {
      if (const auto value = getString(openstudio::Coil_Cooling_DX_SingleSpeedFields::EvaporativeCondenserPumpRatedPowerConsumption, true)) {
        return openstudio::istringEqual(*value, "autosize");
      }
      return false;
    }

    bool CoilCoolingDXSingleSpeed_Impl::setEvaporativeCondenserPumpRatedPowerConsumption(double evaporativeCondenserPumpRatedPowerConsumption) {
      return setDouble(openstudio::Coil_Cooling_DX_SingleSpeedFields::EvaporativeCondenserPumpRatedPowerConsumption,
                       evaporativeCondenserPumpRatedPowerConsumption);
    }

    void CoilCoolingDXSingleSpeed_Impl::autosizeEvaporativeCondenserPumpRatedPowerConsumption() {
      const bool result = setString(openstudio::Coil_Cooling_DX_SingleSpeedFields::EvaporativeCondenserPumpRatedPowerConsumption, "autosize");
      OS_ASSERT(result);
    }

    double CoilCoolingDXSingleSpeed_Impl::crankcaseHeaterCapacity() const {
      const auto value = getDouble(openstudio::Coil_Cooling_DX_SingleSpeedFields::CrankcaseHeaterCapacity, true);
      OS_ASSERT(value);
      return *value;
    }

    bool CoilCoolingDXSingleSpeed_Impl::setCrankcaseHeaterCapacity(double crankcaseHeaterCapacity) {
      return setDouble(openstudio::Coil_Cooling_DX_SingleSpeedFields::CrankcaseHeaterCapacity, crankcaseHeaterCapacity);
    }

    boost::optional<Curve> CoilCoolingDXSingleSpeed_Impl::crankcaseHeaterCapacityFunctionofTemperatureCurve() const {
      return getObject<ModelObject>().getModelObjectTarget<Curve>(
        openstudio::Coil_Cooling_DX_SingleSpeedFields::CrankcaseHeaterCapacityFunctionofTemperatureCurveName);
    }

    bool CoilCoolingDXSingleSpeed_Impl::setCrankcaseHeaterCapacityFunctionofTemperatureCurve(const Curve& curve) {
      return setValidatedCurve(openstudio::Coil_Cooling_DX_SingleSpeedFields::CrankcaseHeaterCapacityFunctionofTemperatureCurveName, curve,
                               "crankcase heater capacity temperature curve");
    }

    void CoilCoolingDXSingleSpeed_Impl::resetCrankcaseHeaterCapacityFunctionofTemperatureCurve() {
      OS_ASSERT(setPointer(openstudio::Coil_Cooling_DX_SingleSpeedFields::CrankcaseHeaterCapacityFunctionofTemperatureCurveName, openstudio::Handle(),
                           false));
    }

    double CoilCoolingDXSingleSpeed_Impl::maximumOutdoorDryBulbTemperatureForCrankcaseHeaterOperation() const {
      const auto value = getDouble(openstudio::Coil_Cooling_DX_SingleSpeedFields::MaximumOutdoorDryBulbTemperatureforCrankcaseHeaterOperation, true);
      OS_ASSERT(value);
      return *value;
    }

    bool CoilCoolingDXSingleSpeed_Impl::setMaximumOutdoorDryBulbTemperatureForCrankcaseHeaterOperation(
      double maximumOutdoorDryBulbTemperatureForCrankcaseHeaterOperation) {
      return setDouble(openstudio::Coil_Cooling_DX_SingleSpeedFields::MaximumOutdoorDryBulbTemperatureforCrankcaseHeaterOperation,
                       maximumOutdoorDryBulbTemperatureForCrankcaseHeaterOperation);
    }

    double CoilCoolingDXSingleSpeed_Impl::basinHeaterCapacity() const {
      const auto value = getDouble(openstudio::Coil_Cooling_DX_SingleSpeedFields::BasinHeaterCapacity, true);
      OS_ASSERT(value);
      return *value;
    }

    bool CoilCoolingDXSingleSpeed_Impl::setBasinHeaterCapacity(double basinHeaterCapacity) {
      return setDouble(openstudio::Coil_Cooling_DX_SingleSpeedFields::BasinHeaterCapacity, basinHeaterCapacity);
    }

    double CoilCoolingDXSingleSpeed_Impl::basinHeaterSetpointTemperature() const {
      const auto value = getDouble(openstudio::Coil_Cooling_DX_SingleSpeedFields::BasinHeaterSetpointTemperature, true);
      OS_ASSERT(value);
      return *value;
    }

    bool CoilCoolingDXSingleSpeed_Impl::setBasinHeaterSetpointTemperature(double basinHeaterSetpointTemperature) {
      return setDouble(openstudio::Coil_Cooling_DX_SingleSpeedFields::BasinHeaterSetpointTemperature, basinHeaterSetpointTemperature);
    }

    boost::optional<Schedule> CoilCoolingDXSingleSpeed_Impl::basinHeaterOperatingSchedule() const {
      return getObject<ModelObject>().getModelObjectTarget<Schedule>(openstudio::Coil_Cooling_DX_SingleSpeedFields::BasinHeaterOperatingScheduleName);
    }

    bool CoilCoolingDXSingleSpeed_Impl::setBasinHeaterOperatingSchedule(Schedule& schedule) {
      return ModelObject_Impl::setSchedule(openstudio::Coil_Cooling_DX_SingleSpeedFields::BasinHeaterOperatingScheduleName,
                                           "CoilCoolingDXSingleSpeed", "Basin Heater Operation", schedule);
    }

    void CoilCoolingDXSingleSpeed_Impl::resetBasinHeaterOperatingSchedule() {
      OS_ASSERT(setPointer(openstudio::Coil_Cooling_DX_SingleSpeedFields::BasinHeaterOperatingScheduleName, openstudio::Handle(), false));
    }

    boost::optional<std::string> CoilCoolingDXSingleSpeed_Impl::condenserAirInletNodeName() const {
      auto value = getString(openstudio::Coil_Cooling_DX_SingleSpeedFields::CondenserAirInletNodeName, false, true);
      if (value && value->empty()) {
        return boost::none;
      }
      return value;
    }

    bool CoilCoolingDXSingleSpeed_Impl::setCondenserAirInletNodeName(const boost::optional<std::string>& condenserAirInletNodeName) {
      constexpr auto field = openstudio::Coil_Cooling_DX_SingleSpeedFields::CondenserAirInletNodeName;
      const auto previousNodeName = getString(field, false, true).value_or("");
      if (!(condenserAirInletNodeName && !condenserAirInletNodeName->empty())) {
        if (!setPointer(field, openstudio::Handle(), false) || !openstudio::detail::IdfObject_Impl::setString(field, "", false)) {
          return false;
        }
        removeUnusedCondenserOutdoorAirNode(previousNodeName);
        return true;
      }

      const auto previousNode = resolvedNodeTarget(field);
      // Track provisional ownership before creating so rollback can never remove a shared Node that predated this setter.
      const auto existingCondenserInletNode = model().getConcreteModelObjectByName<Node>(*condenserAirInletNodeName);
      auto condenserInletNode =
        existingCondenserInletNode ? *existingCondenserInletNode : model().getOrCreateTransientByName<Node>(*condenserAirInletNodeName);
      const bool provisionedCondenserInletNode = !existingCondenserInletNode;
      if (!setPointer(field, condenserInletNode.handle(), false)) {
        if (provisionedCondenserInletNode) {
          condenserInletNode.remove();
          OS_ASSERT(!model().getObject(condenserInletNode.handle()));
        }
        return false;
      }
      if (maintainCondenserOutdoorAirNode(previousNodeName)) {
        return true;
      }

      OS_ASSERT(setPointer(field, previousNode ? previousNode->handle() : openstudio::Handle(), false));
      if (provisionedCondenserInletNode) {
        condenserInletNode.remove();
        OS_ASSERT(!model().getObject(condenserInletNode.handle()));
      }
      return false;
    }

    bool CoilCoolingDXSingleSpeed_Impl::maintainCondenserOutdoorAirNode(const std::string& previousNodeName) {
      const auto currentNodeName = condenserAirInletNodeName();
      if (!currentNodeName) {
        return false;
      }

      bool declaredByOutdoorAirNode = false;
      for (const auto& object : model().getObjectsByType(openstudio::IddObjectType::OutdoorAir_Node)) {
        if (openstudio::istringEqual(object.nameString(), *currentNodeName)) {
          declaredByOutdoorAirNode = true;
          break;
        }
      }

      bool declaredAsOutdoorAir = declaredByOutdoorAirNode;
      if (declaredByOutdoorAirNode) {
        removeCondenserOutdoorAirNodeListEntries(*currentNodeName);
      } else {
        for (const auto& object : model().getObjectsByType(openstudio::IddObjectType::OutdoorAir_NodeList)) {
          for (const auto& group : object.extensibleGroups()) {
            auto workspaceGroup = group.optionalCast<openstudio::WorkspaceExtensibleGroup>();
            if (!workspaceGroup) {
              continue;
            }
            const auto nodeName = workspaceGroup->getString(openstudio::OutdoorAir_NodeListExtensibleFields::NodeorNodeListName);
            if (nodeName && openstudio::istringEqual(*nodeName, *currentNodeName)) {
              declaredAsOutdoorAir = true;
              break;
            }
          }
          if (declaredAsOutdoorAir) {
            break;
          }
        }
      }

      if (!declaredAsOutdoorAir) {
        auto nodeList = ModelObject::create(openstudio::IddObjectType::OutdoorAir_NodeList, model());
        auto group = nodeList.pushExtensibleGroup().optionalCast<openstudio::WorkspaceExtensibleGroup>();
        if (!(group && group->setString(openstudio::OutdoorAir_NodeListExtensibleFields::NodeorNodeListName, *currentNodeName))) {
          nodeList.remove();
          return false;
        }
      }

      if (!previousNodeName.empty() && !openstudio::istringEqual(previousNodeName, *currentNodeName)) {
        removeUnusedCondenserOutdoorAirNode(previousNodeName);
      }
      return true;
    }

    unsigned CoilCoolingDXSingleSpeed_Impl::removeCondenserOutdoorAirNodeListEntries(const std::string& nodeName) {
      unsigned removedEntries = 0;
      for (auto object : model().getObjectsByType(openstudio::IddObjectType::OutdoorAir_NodeList)) {
        const auto groups = object.extensibleGroups();
        std::vector<unsigned> matchingGroups;
        for (const auto& group : groups) {
          auto workspaceGroup = group.optionalCast<openstudio::WorkspaceExtensibleGroup>();
          if (!workspaceGroup) {
            continue;
          }
          const auto listedNodeName = workspaceGroup->getString(openstudio::OutdoorAir_NodeListExtensibleFields::NodeorNodeListName);
          if (listedNodeName && openstudio::istringEqual(*listedNodeName, nodeName)) {
            matchingGroups.push_back(workspaceGroup->groupIndex());
          }
        }

        removedEntries += static_cast<unsigned>(matchingGroups.size());
        if (!matchingGroups.empty() && (matchingGroups.size() == groups.size())) {
          object.remove();
          continue;
        }
        for (auto it = matchingGroups.rbegin(); it != matchingGroups.rend(); ++it) {
          object.eraseExtensibleGroup(*it);
        }
      }
      return removedEntries;
    }

    void CoilCoolingDXSingleSpeed_Impl::removeUnusedCondenserOutdoorAirNode(const std::string& nodeName) {
      if (nodeName.empty()) {
        return;
      }

      for (const auto& object : model().objects()) {
        if ((object.handle() == handle()) || (object.iddObject().type() == openstudio::IddObjectType::OutdoorAir_NodeList)) {
          continue;
        }
        for (unsigned fieldIndex = 0; fieldIndex < object.numFields(); ++fieldIndex) {
          const auto iddField = object.iddObject().getField(fieldIndex);
          if (!(iddField && (iddField->properties().type == openstudio::IddFieldType::NodeType))) {
            continue;
          }
          const auto fieldValue = object.getString(fieldIndex);
          if (fieldValue && openstudio::istringEqual(*fieldValue, nodeName)) {
            return;
          }
        }
      }

      removeCondenserOutdoorAirNodeListEntries(nodeName);
    }

    bool CoilCoolingDXSingleSpeed_Impl::setValidatedCurve(unsigned field, const Curve& curve, const char* relationshipName) {
      if (curve.model() != model()) {
        LOG_FREE(Warn, "openstudio.epmodel.CoilCoolingDXSingleSpeed",
                 "Cannot set the " << relationshipName << " because the curve belongs to a different model.");
        return false;
      }
      if (!model().canBeTarget(curve.handle(), iddObject().objectLists(field))) {
        LOG_FREE(Warn, "openstudio.epmodel.CoilCoolingDXSingleSpeed",
                 "Cannot set the " << relationshipName << " because curve type '" << curve.iddObject().type().valueName()
                                   << "' is not accepted by the Coil:Cooling:DX:SingleSpeed field.");
        return false;
      }
      return setPointer(field, curve.handle(), false);
    }

    void CoilCoolingDXSingleSpeed_Impl::doCanonicalize(LoadContext& context) {
      StraightComponent_Impl::doCanonicalize(context);

      {
        constexpr auto field = openstudio::Coil_Cooling_DX_SingleSpeedFields::AvailabilityScheduleName;
        const auto raw = openstudio::detail::IdfObject_Impl::getString(field, false, true);
        if (!(raw && !raw->empty()) && !getObject<ModelObject>().getModelObjectTarget<Schedule>(field)) {
          auto alwaysOn = model().alwaysOnDiscreteSchedule();
          if (setAvailabilitySchedule(alwaysOn)) {
            detail::addLoadInfo(context,
                                "Attached the always-on schedule to single-speed DX cooling coil '" + getObject<ModelObject>().nameString() + "'.");
          } else {
            detail::addLoadError(context, "Failed to attach the always-on schedule to single-speed DX cooling coil '"
                                            + getObject<ModelObject>().nameString() + "'.");
          }
        }
      }

      constexpr auto condenserField = openstudio::Coil_Cooling_DX_SingleSpeedFields::CondenserAirInletNodeName;
      const auto condenserName = getString(condenserField, false, true);
      if (condenserName && !condenserName->empty()) {
        (void)resolvedNodeTarget(condenserField);
        if (!maintainCondenserOutdoorAirNode()) {
          detail::addLoadError(context, "Failed to maintain the condenser outdoor-air declaration for single-speed DX cooling coil '"
                                          + getObject<ModelObject>().nameString() + "'.");
        }
      }
    }

    std::vector<IdfObject> CoilCoolingDXSingleSpeed_Impl::remove() {
      if (!isRemovable()) {
        return {};
      }

      auto systems = coilSystemsFor(model(), handle());
      if (systems.size() > 1u) {
        return {};
      }

      // The CoilSystem:Cooling:DX adapter that places this coil on a branch is removed with it
      std::vector<IdfObject> result;
      if (systems.size() == 1u) {
        auto system = systems.front();
        auto thisCoil = getObject<CoilCoolingDXSingleSpeed>();
        auto systemImpl = system.getImpl<CoilSystemCoolingDX_Impl>();
        OS_ASSERT(systemImpl);
        if (!systemImpl->isCoherentForCoolingCoil(thisCoil)) {
          return {};
        }
        if ((system.airLoopHVAC() || system.airLoopHVACOutdoorAirSystem()) && !system.removeFromLoop()) {
          return {};
        }
        auto removedSystem = system.remove();
        if (model().getObject(system.handle())) {
          return {};
        }
        result.insert(result.end(), removedSystem.begin(), removedSystem.end());
      }

      const auto condenserInlet = condenserAirInletNodeName().value_or("");
      removeUnusedCondenserOutdoorAirNode(condenserInlet);
      auto removedCoil = HVACComponent_Impl::remove();
      result.insert(result.end(), removedCoil.begin(), removedCoil.end());
      return result;
    }

    double CoilCoolingDXSingleSpeed_Impl::minimumOutdoorDryBulbTemperatureforCompressorOperation() const {
      const auto value = getDouble(openstudio::Coil_Cooling_DX_SingleSpeedFields::MinimumOutdoorDryBulbTemperatureforCompressorOperation, true);
      OS_ASSERT(value);
      return *value;
    }

    bool CoilCoolingDXSingleSpeed_Impl::setMinimumOutdoorDryBulbTemperatureforCompressorOperation(
      double minimumOutdoorDryBulbTemperatureforCompressorOperation) {
      return setDouble(openstudio::Coil_Cooling_DX_SingleSpeedFields::MinimumOutdoorDryBulbTemperatureforCompressorOperation,
                       minimumOutdoorDryBulbTemperatureforCompressorOperation);
    }

    bool CoilCoolingDXSingleSpeed_Impl::addToNode(Node& node) {
      auto thisCoil = getObject<CoilCoolingDXSingleSpeed>();
      if (thisCoil.containingHVACComponent()) {
        return false;
      }

      const auto airLoop = node.airLoopHVAC();
      const auto oaSystem = node.airLoopHVACOutdoorAirSystem();
      const bool onAirLoopSupply = airLoop && airLoop->supplyComponent(node.handle());
      const bool onDedicatedOutdoorAirSystem = oaSystem && oaSystem->airLoopHVACDedicatedOutdoorAirSystem();
      if (!onAirLoopSupply && !onDedicatedOutdoorAirSystem) {
        return false;
      }

      auto systems = coilSystemsFor(model(), handle());
      if (systems.size() > 1u) {
        return false;
      }

      boost::optional<CoilSystemCoolingDX> system;
      bool createdSystem = false;
      if (systems.empty()) {
        // A bare DX coil is not valid branch or outdoor air equipment in EnergyPlus: place it through a CoilSystem:Cooling:DX adapter, like
        // Model's ForwardTranslator. Refuse to layer an adapter over legacy live topology that we cannot replace as one transaction.
        if (StraightComponent_Impl::airLoopHVAC() || StraightComponent_Impl::airLoopHVACOutdoorAirSystem()) {
          return false;
        }

        CoilSystemCoolingDX newSystem(model());
        if (!newSystem.setName(thisCoil.nameString() + " CoilSystem")) {
          newSystem.remove();
          return false;
        }
        auto systemImpl = newSystem.getImpl<CoilSystemCoolingDX_Impl>();
        OS_ASSERT(systemImpl);
        if (!systemImpl->configureForCoolingCoil(thisCoil)) {
          newSystem.remove();
          return false;
        }
        system = newSystem;
        createdSystem = true;
      } else {
        system = systems.front();
        auto systemImpl = system->getImpl<CoilSystemCoolingDX_Impl>();
        OS_ASSERT(systemImpl);
        if (!systemImpl->isCoherentForCoolingCoil(thisCoil)) {
          return false;
        }
      }

      if (system->addToNode(node)) {
        return true;
      }
      if (createdSystem) {
        system->remove();
      }
      return false;
    }

    bool CoilCoolingDXSingleSpeed_Impl::removeFromLoop() {
      auto systems = coilSystemsFor(model(), handle());
      if (systems.size() > 1u) {
        return false;
      }
      if (systems.empty()) {
        return StraightComponent_Impl::removeFromLoop();
      }
      auto thisCoil = getObject<CoilCoolingDXSingleSpeed>();
      auto systemImpl = systems.front().getImpl<CoilSystemCoolingDX_Impl>();
      OS_ASSERT(systemImpl);
      if (!systemImpl->isCoherentForCoolingCoil(thisCoil)) {
        return false;
      }
      return systems.front().removeFromLoop();
    }

    void CoilCoolingDXSingleSpeed_Impl::disconnect() {
      auto systems = coilSystemsFor(model(), handle());
      if (systems.size() > 1u) {
        return;
      }
      if (systems.size() == 1u) {
        auto thisCoil = getObject<CoilCoolingDXSingleSpeed>();
        auto systemImpl = systems.front().getImpl<CoilSystemCoolingDX_Impl>();
        OS_ASSERT(systemImpl);
        if (!systemImpl->isCoherentForCoolingCoil(thisCoil)) {
          return;
        }
        systems.front().disconnect();
        return;
      }
      StraightComponent_Impl::disconnect();
    }

    boost::optional<CoilSystemCoolingDX> CoilCoolingDXSingleSpeed_Impl::coilSystemCoolingDX() const {
      auto systems = coilSystemsFor(model(), handle());
      if (systems.size() == 1u) {
        return systems.front();
      }
      return boost::none;
    }

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio
