########################################################################################################################
#  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
#  See also https://openstudio.net/license
########################################################################################################################

require 'openstudio'
require 'minitest/autorun'

# The EPModel FoundationKiva, Surface foundation and exposed perimeter accessors, called as OpenStudio-HPXML calls them.
class EPModel_Kiva_Test < Minitest::Test
  def slab(model)
    vertices = OpenStudio::Point3dVector.new
    [[1, 0, 0], [0, 0, 0], [0, 2, 0]].each { |x, y, z| vertices << OpenStudio::Point3d.new(x, y, z) }
    OpenStudio::EPModel::Surface.new(vertices, model)
  end

  def test_insulation_materials
    model = OpenStudio::EPModel::Model.new
    kiva = OpenStudio::EPModel::FoundationKiva.new(model)
    material = OpenStudio::EPModel::StandardOpaqueMaterial.new(model)

    assert(kiva.interiorHorizontalInsulationMaterial.empty?)
    assert(kiva.setInteriorHorizontalInsulationMaterial(material))
    assert_equal(material, kiva.interiorHorizontalInsulationMaterial.get)
    assert(kiva.setExteriorVerticalInsulationMaterial(material))
    assert_kind_of(OpenStudio::EPModel::Material, kiva.exteriorVerticalInsulationMaterial.get)
    kiva.resetExteriorVerticalInsulationMaterial
    assert(kiva.exteriorVerticalInsulationMaterial.empty?)
  end

  def test_custom_blocks
    model = OpenStudio::EPModel::Model.new
    kiva = OpenStudio::EPModel::FoundationKiva.new(model)
    material = OpenStudio::EPModel::StandardOpaqueMaterial.new(model)

    assert(kiva.addCustomBlock(material, 0.5, 0.1, -0.2))
    assert_equal(1, kiva.numberofCustomBlocks)

    blocks = kiva.customBlocks
    assert_equal(1, blocks.size)
    blocks.each do |block|
      assert_equal(material, block.material)
      assert_in_delta(0.5, block.depth)
      assert_in_delta(0.1, block.xPosition)
      assert_in_delta(-0.2, block.zPosition)
      assert_includes(block.to_s, 'depth=0.5')
    end

    block = OpenStudio::EPModel::CustomBlock.new(material, 1.0, 0, 0)
    assert(kiva.addCustomBlocks([block, block]))
    assert_equal(3, kiva.numberofCustomBlocks)
    kiva.removeAllCustomBlocks
    assert_equal(0, kiva.numberofCustomBlocks)
  end

  def test_adjacent_foundation_and_exposed_perimeter
    model = OpenStudio::EPModel::Model.new
    surface = slab(model)
    kiva = OpenStudio::EPModel::FoundationKiva.new(model)

    assert(surface.adjacentFoundation.empty?)
    assert(surface.setAdjacentFoundation(kiva))
    assert_equal('Foundation', surface.outsideBoundaryCondition)
    assert_equal(kiva, surface.adjacentFoundation.get)
    assert_equal([surface], kiva.surfaces.to_a)

    perimeter = surface.createSurfacePropertyExposedFoundationPerimeter('TotalExposedPerimeter', 8.0)
    assert(perimeter.is_initialized)
    assert_equal(surface, perimeter.get.surface)
    assert_in_delta(8.0, perimeter.get.totalExposedPerimeter.get)
    assert(surface.createSurfacePropertyExposedFoundationPerimeter('TotalExposedPerimeter', 8.0).empty?)
    assert_equal(perimeter.get, surface.surfacePropertyExposedFoundationPerimeter.get)
  end
end
