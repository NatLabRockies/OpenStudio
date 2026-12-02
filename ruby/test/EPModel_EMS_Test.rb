########################################################################################################################
#  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
#  See also https://openstudio.net/license
########################################################################################################################

require 'openstudio'

require 'minitest/autorun'

class EPModel_EMS_Test < Minitest::Test

  def test_program_lines
    model = OpenStudio::EPModel::Model.new
    program = OpenStudio::EPModel::EnergyManagementSystemProgram.new(model)

    assert(program.addLine("   SET mult = OATdb_Sensor / 15.0, !- This is nonsense\r\n"))
    assert(program.addLine("SET a = 1"))
    lines = program.lines
    assert_equal(["SET mult = OATdb_Sensor / 15.0 !- This is nonsense\n", "SET a = 1\n"], lines.to_a)
    assert_kind_of(String, lines[0])

    assert(program.setLines(["SET b = 2", "SET c = 3 !- comment"]))
    assert_equal(["SET b = 2\n", "SET c = 3 !- comment\n"], program.lines.to_a)
    assert(program.setLines(program.lines))
    assert_equal(2, program.lines.size)
  end

  def test_subroutine_lines
    model = OpenStudio::EPModel::Model.new
    subroutine = OpenStudio::EPModel::EnergyManagementSystemSubroutine.new(model)

    assert(subroutine.setLines(["SET b = 2", "SET c = 3"]))
    assert(subroutine.addLine("SET d = 4"))
    assert_equal(["SET b = 2\n", "SET c = 3\n", "SET d = 4\n"], subroutine.lines.to_a)
    subroutine.lines.each { |line| assert_kind_of(String, line) }
  end

  def test_global_variable_name
    model = OpenStudio::EPModel::Model.new
    global_variable = OpenStudio::EPModel::EnergyManagementSystemGlobalVariable.new(model, "glob_var")
    assert_equal("glob_var", global_variable.nameString)
    assert_equal("glob_var", global_variable.name.get)

    objects = model.getObjectsByType("EnergyManagementSystem:GlobalVariable".to_IddObjectType)
    assert_equal(1, objects.size)
    typed = OpenStudio::EPModel::toEnergyManagementSystemGlobalVariable(objects[0])
    assert(typed.is_initialized)
    assert_equal("glob_var", typed.get.nameString)
    # setName through the generic wrapper writes the Erl variable name
    assert(objects[0].setName("renamed var").is_initialized)
    assert_equal("renamed_var", global_variable.nameString)
  end

  def test_program_body_and_metered_output_variables
    model = OpenStudio::EPModel::Model.new
    program = OpenStudio::EPModel::EnergyManagementSystemProgram.new(model)
    assert(program.setName("my_program").is_initialized)
    assert(program.setBody("SET a = 1\r\nSET b = 2 !- comment"))
    assert_equal("SET a = 1\nSET b = 2 !- comment\n", program.body)

    metered = OpenStudio::EPModel::EnergyManagementSystemMeteredOutputVariable.new(model, "a")
    assert(metered.setEMSProgramOrSubroutineName(program))
    variables = program.energyManagementSystemMeteredOutputVariables
    assert_equal(1, variables.size)
    assert_kind_of(OpenStudio::EPModel::EnergyManagementSystemMeteredOutputVariable, variables[0])
    assert_equal(program.handle.to_s, metered.emsProgram.get.handle.to_s)

    assert(metered.setEndUseCategory("Heating"))
    assert(metered.setResourceType("NaturalGas"))
    fuel_types = metered.heatingFuelTypes
    assert_equal(1, fuel_types.size)
    assert_equal("Gas", fuel_types[0].valueName)
  end

  def test_ems_variable_object
    model = OpenStudio::EPModel::Model.new
    global_variable = OpenStudio::EPModel::EnergyManagementSystemGlobalVariable.new(model, "glob_var")
    trend = OpenStudio::EPModel::EnergyManagementSystemTrendVariable.new(model, global_variable)
    assert_equal("glob_var", trend.emsVariableName)
    assert(trend.emsGlobalVariable.is_initialized)
    assert(trend.emsVariableObject.is_initialized)

    output_variable = OpenStudio::EPModel::EnergyManagementSystemOutputVariable.new(model, trend)
    assert_equal(trend.nameString, output_variable.emsVariableName)
    assert(output_variable.emsTrendVariable.is_initialized)
  end

  def test_sensor
    model = OpenStudio::EPModel::Model.new
    sensor = OpenStudio::EPModel::EnergyManagementSystemSensor.new(model, "Site Outdoor Air Drybulb Temperature")
    assert_equal("Site Outdoor Air Drybulb Temperature", sensor.outputVariableOrMeterName)
    assert_equal("", sensor.keyName)
    assert(sensor.setKeyName("Environment"))
    assert_equal("Environment", sensor.keyName)
  end

end
