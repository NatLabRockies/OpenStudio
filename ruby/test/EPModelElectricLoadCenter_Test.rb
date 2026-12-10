########################################################################################################################
#  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
#  See also https://openstudio.net/license
########################################################################################################################

require 'openstudio'
require 'minitest/autorun'

# The electric load center calls that measures make through the Ruby bindings: generators, an inverter, storage with
# a converter and power fraction schedules, the microturbine curves, a PV surface, and a transformer. Several of these
# pass objects that other submodules wrap, such as surfaces, curves, zones, and the transformer.
class EPModelElectricLoadCenter_Test < Minitest::Test
  def test_pv_with_inverter
    model = OpenStudio::EPModel::Model.new
    elcd = OpenStudio::EPModel::ElectricLoadCenterDistribution.new(model)
    inverter = OpenStudio::EPModel::ElectricLoadCenterInverterPVWatts.new(model)
    assert(elcd.setInverter(inverter))
    assert_equal('DirectCurrentWithInverter', elcd.electricalBussType)
    assert_equal(inverter, elcd.inverter.get)

    pv = OpenStudio::EPModel::GeneratorPVWatts.new(model, 5000.0)
    assert_in_delta(5000.0, pv.dcSystemCapacity)
    assert(elcd.addGenerator(pv))
    assert_equal('Baseload', elcd.generatorOperationSchemeType)

    generators = elcd.generators
    assert_equal(1, generators.size)
    assert_kind_of(OpenStudio::EPModel::Generator, generators[0])
    assert_equal(pv, generators[0].to_GeneratorPVWatts.get)
    assert_equal(elcd, pv.electricLoadCenterDistribution.get)

    pv.remove
    assert_empty(elcd.generators)
  end

  def test_pv_on_surface
    model = OpenStudio::EPModel::Model.new
    vertices = OpenStudio::Point3dVector.new
    vertices << OpenStudio::Point3d.new(0, 0, 3)
    vertices << OpenStudio::Point3d.new(10, 0, 3)
    vertices << OpenStudio::Point3d.new(10, 10, 3)
    vertices << OpenStudio::Point3d.new(0, 10, 3)
    roof = OpenStudio::EPModel::Surface.new(vertices, model)

    pv = OpenStudio::EPModel::GeneratorPVWatts.new(model, roof, 5000.0)
    assert_equal(roof, pv.surface.get.to_Surface.get)
    pv.resetSurface
    assert(pv.surface.empty?)
    assert(pv.setSurface(roof))

    photovoltaic = OpenStudio::EPModel::GeneratorPhotovoltaic.new(model)
    assert(photovoltaic.setSurface(roof))
    assert_equal(roof, photovoltaic.surface.get.to_Surface.get)
  end

  def test_microturbine
    model = OpenStudio::EPModel::Model.new
    microturbine = OpenStudio::EPModel::GeneratorMicroTurbine.new(model)
    assert(microturbine.setReferenceElectricalPowerOutput(1000.0))
    biquadratic = OpenStudio::EPModel::CurveBiquadratic.new(model)
    cubic = OpenStudio::EPModel::CurveCubic.new(model)
    assert(microturbine.setElectricalPowerFunctionofTemperatureandElevationCurve(biquadratic))
    assert(microturbine.setElectricalEfficiencyFunctionofTemperatureCurve(cubic))
    assert(microturbine.setElectricalEfficiencyFunctionofPartLoadRatioCurve(cubic))
    assert_equal(biquadratic, microturbine.electricalPowerFunctionofTemperatureandElevationCurve.get)
    assert(microturbine.setAncillaryPowerFunctionofFuelInputCurve(cubic))
    assert_equal(cubic, microturbine.ancillaryPowerFunctionofFuelInputCurve.get)

    elcd = OpenStudio::EPModel::ElectricLoadCenterDistribution.new(model)
    assert(elcd.setGeneratorOperationSchemeType('Baseload'))
    assert(elcd.addGenerator(microturbine))
    assert(elcd.setElectricalBussType('AlternatingCurrent'))
    assert_equal(1, elcd.generators.size)
  end

  def test_battery
    model = OpenStudio::EPModel::Model.new
    zone = OpenStudio::EPModel::ThermalZone.new(model)
    battery = OpenStudio::EPModel::ElectricLoadCenterStorageLiIonNMCBattery.new(model)
    assert(battery.setThermalZone(zone))
    assert_equal(zone, battery.thermalZone.get)

    elcd = OpenStudio::EPModel::ElectricLoadCenterDistribution.new(model)
    assert(elcd.setElectricalStorage(battery))
    assert_equal(battery, elcd.electricalStorage.get.to_ElectricLoadCenterStorageLiIonNMCBattery.get)
    assert(elcd.setElectricalBussType('AlternatingCurrentWithStorage'))
    assert(elcd.setStorageOperationScheme('TrackChargeDischargeSchedules'))

    charging = OpenStudio::EPModel::ScheduleConstant.new(model)
    discharging = OpenStudio::EPModel::ScheduleConstant.new(model)
    assert(elcd.setStorageChargePowerFractionSchedule(charging))
    assert(elcd.setStorageDischargePowerFractionSchedule(discharging))
    assert_equal(charging, elcd.storageChargePowerFractionSchedule.get)
    assert_equal(discharging, elcd.storageDischargePowerFractionSchedule.get)

    converter = OpenStudio::EPModel::ElectricLoadCenterStorageConverter.new(model)
    assert(elcd.setStorageConverter(converter))
    assert_equal(converter, elcd.storageConverter.get)
    assert_equal(elcd, converter.electricLoadCenterDistribution.get)
    assert(converter.setThermalZone(zone))
    assert(converter.setEfficiencyFunctionofPowerCurve(OpenStudio::EPModel::CurveQuadratic.new(model)))
    assert_equal('FunctionOfPower', converter.powerConversionEfficiencyMethod)

    assert(elcd.setDesignStorageControlChargePower(10000.0))
    assert(elcd.setDesignStorageControlDischargePower(10000.0))
    assert(elcd.validityCheck)
  end

  def test_transformer
    model = OpenStudio::EPModel::Model.new
    transformer = OpenStudio::EPModel::ElectricLoadCenterTransformer.new(model)
    assert(transformer.setAvailabilitySchedule(model.alwaysOnDiscreteSchedule))
    assert(transformer.setZone(OpenStudio::EPModel::ThermalZone.new(model)))
    assert(transformer.addMeter('Electricity:Facility'))
    assert_equal(['Electricity:Facility'], transformer.meters.to_a)

    elcd = OpenStudio::EPModel::ElectricLoadCenterDistribution.new(model)
    assert(elcd.setTransformer(transformer))
    assert_equal(transformer, elcd.transformer.get)
  end
end
