########################################################################################################################
#  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
#  See also https://openstudio.net/license
########################################################################################################################

require 'openstudio'
require 'minitest/autorun'

# Ruby counterpart of python/test/test_epmodel_swig_types.py: std::vector<T> conversions look T up by name in SWIG's
# shared type table, and that lookup returns NULL when a submodule that %imports T's submodule is initialized first.
# Ruby does not check for NULL there, so these getters segfault instead of returning opaque objects.
class EPModelSwigTypes_Test < Minitest::Test
  def epmodel_classes
    OpenStudio::EPModel.constants.sort.filter_map do |name|
      cls = OpenStudio::EPModel.const_get(name)
      [name.to_s, cls] if cls.is_a?(Class) && cls <= OpenStudio::EPModel::ModelObject
    end
  end

  # Returns the instances constructible from the Model (and vertices, for surfaces), keyed by class name
  def populate(model)
    vertices = OpenStudio::Point3dVector.new
    [[0, 0, 0], [0, 1, 0], [1, 1, 0], [1, 0, 0]].each { |x, y, z| vertices << OpenStudio::Point3d.new(x, y, z) }
    epmodel_classes.each_with_object({}) do |(name, cls), constructed|
      [[model], [vertices, model]].each do |args|
        constructed[name] = cls.new(*args)
        break
      rescue ArgumentError, TypeError
        # No such constructor (abstract base, or a parent object is required)
      end
    end
  end

  def test_straight_component_getters_return_wrapped_objects
    model = OpenStudio::EPModel::Model.new
    OpenStudio::EPModel::FanConstantVolume.new(model)

    fans = model.getFanConstantVolumes
    assert_equal(1, fans.size)
    assert_kind_of(OpenStudio::EPModel::FanConstantVolume, fans[0])

    straight_components = model.getStraightComponents
    refute_empty(straight_components)
    straight_components.each { |c| assert_kind_of(OpenStudio::EPModel::StraightComponent, c) }
  end

  def test_model_getters_return_wrapped_objects
    model = OpenStudio::EPModel::Model.new
    populate(model)

    checked = []
    unwrapped = {}
    epmodel_classes.each do |name, cls|
      next unless model.respond_to?("get#{name}s")

      objects = model.send("get#{name}s")
      next if objects.empty?

      checked << name
      wrong_types = objects.reject { |o| o.is_a?(cls) }.map { |o| o.class.to_s }.uniq.sort
      unwrapped[name] = wrong_types unless wrong_types.empty?
    end

    # Guard against a vacuous pass if the model population step stops building objects
    assert_operator(checked.size, :>, 300)
    assert_empty(unwrapped, "#{unwrapped.size} Model.get<Type>s getters return unwrapped objects: #{unwrapped}")
  end

  def test_vectors_round_trip_their_own_objects
    model = OpenStudio::EPModel::Model.new
    constructed = populate(model)

    checked = []
    rejected = []
    epmodel_classes.each do |name, cls|
      vector_name = "#{name}Vector"
      next unless OpenStudio::EPModel.const_defined?(vector_name)

      # Abstract element types (HVACComponentVector, SetpointManagerVector...) get any constructed derived object
      obj = constructed[name] || constructed.values.find { |o| o.is_a?(cls) }
      next if obj.nil?

      checked << name
      begin
        vector = OpenStudio::EPModel.const_get(vector_name).new
        vector << obj
        rejected << name unless vector[0].is_a?(cls)
      rescue ArgumentError, TypeError
        rejected << name
      end
    end

    assert_operator(checked.size, :>, 300)
    # These vectors are used across submodules, so a broken one surfaces in some other submodule's methods
    ['AvailabilityManager', 'HVACComponent', 'SetpointManager', 'Space', 'Surface', 'WaterUseEquipment'].each do |type|
      assert_includes(checked, type)
    end
    assert_empty(rejected, "#{rejected.size} <Type>Vector classes cannot round-trip their own objects: #{rejected}")
  end

  # TableLookup (Curve submodule) and TableIndependentVariable (ResourceObject submodule) return vectors of each other.
  # A submodule that only forward-declares T mangles std::vector<T> differently from the one that %template's it
  # (swig/swig#3553), so the two never merge and the method returns an opaque vector pointer.
  def test_table_lookup_and_independent_variable_vectors_cross_modules
    model = OpenStudio::EPModel::Model.new
    table = OpenStudio::EPModel::TableLookup.new(model)
    independent_variable = OpenStudio::EPModel::TableIndependentVariable.new(model)
    assert(table.addIndependentVariable(independent_variable))

    independent_variables = table.independentVariables
    assert_kind_of(Array, independent_variables)
    assert_equal(1, independent_variables.size)
    assert_kind_of(OpenStudio::EPModel::TableIndependentVariable, independent_variables[0])

    table_lookups = independent_variable.tableLookups
    assert_kind_of(Array, table_lookups)
    assert_equal(1, table_lookups.size)
    assert_kind_of(OpenStudio::EPModel::TableLookup, table_lookups[0])
  end
end
