/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include <gtest/gtest.h>

#include "ModelFixture.hpp"

#include "../Model.hpp"
#include "../Model_Impl.hpp"

#include "../Material.hpp"
#include "../Material_Impl.hpp"
#include "../StandardOpaqueMaterial.hpp"
#include "../StandardOpaqueMaterial_Impl.hpp"
#include "../MasslessOpaqueMaterial.hpp"
#include "../MasslessOpaqueMaterial_Impl.hpp"
#include "../AirGap.hpp"
#include "../AirGap_Impl.hpp"
#include "../MaterialPropertyPhaseChange.hpp"
#include "../StandardsInformationMaterial.hpp"
#include "../StandardsInformationMaterial_Impl.hpp"

#include "../../utilities/geometry/Point3d.hpp"
#include "../../utilities/idf/IdfFile.hpp"

#include <utilities/idd/OS_Construction_FieldEnums.hxx>
#include <utilities/idd/OS_Material_FieldEnums.hxx>
#include <utilities/idd/OS_Material_AirGap_FieldEnums.hxx>
#include <utilities/idd/IddEnums.hxx>

using namespace openstudio;
using namespace openstudio::model;

TEST_F(ModelFixture, Material) {
  Model model;

  StandardOpaqueMaterial exterior(model);

  MaterialVector materials = model.getModelObjects<Material>();
  ASSERT_EQ(static_cast<unsigned>(1), materials.size());

  StandardsInformationMaterialVector materialInformations = model.getConcreteModelObjects<StandardsInformationMaterial>();
  ASSERT_EQ(static_cast<unsigned>(0), materialInformations.size());

  {
    Model testModel;

    exterior.clone(testModel);

    materials = model.getModelObjects<Material>();
    ASSERT_EQ(static_cast<unsigned>(1), materials.size());

    materialInformations = model.getConcreteModelObjects<StandardsInformationMaterial>();
    ASSERT_EQ(static_cast<unsigned>(0), materialInformations.size());

    materials = testModel.getModelObjects<Material>();
    ASSERT_EQ(static_cast<unsigned>(1), materials.size());

    materialInformations = testModel.getConcreteModelObjects<StandardsInformationMaterial>();
    ASSERT_EQ(static_cast<unsigned>(0), materialInformations.size());
  }

  StandardsInformationMaterial info = exterior.standardsInformation();

  {
    Model testModel;

    exterior.clone(testModel);

    materials = model.getModelObjects<Material>();
    ASSERT_EQ(static_cast<unsigned>(1), materials.size());

    materialInformations = model.getConcreteModelObjects<StandardsInformationMaterial>();
    ASSERT_EQ(static_cast<unsigned>(1), materialInformations.size());

    materials = testModel.getModelObjects<Material>();
    ASSERT_EQ(static_cast<unsigned>(1), materials.size());

    materialInformations = testModel.getConcreteModelObjects<StandardsInformationMaterial>();
    ASSERT_EQ(static_cast<unsigned>(1), materialInformations.size());
  }

  {
    Model testModel;

    info.clone(testModel);

    materials = model.getModelObjects<Material>();
    ASSERT_EQ(static_cast<unsigned>(1), materials.size());

    materialInformations = model.getConcreteModelObjects<StandardsInformationMaterial>();
    ASSERT_EQ(static_cast<unsigned>(1), materialInformations.size());

    materials = testModel.getModelObjects<Material>();
    ASSERT_EQ(static_cast<unsigned>(0), materials.size());

    materialInformations = testModel.getConcreteModelObjects<StandardsInformationMaterial>();
    ASSERT_EQ(static_cast<unsigned>(1), materialInformations.size());
  }

  auto exteriorClone = exterior.clone().cast<StandardOpaqueMaterial>();

  materials = model.getModelObjects<Material>();
  ASSERT_EQ(static_cast<unsigned>(2), materials.size());

  materialInformations = model.getConcreteModelObjects<StandardsInformationMaterial>();
  ASSERT_EQ(static_cast<unsigned>(2), materialInformations.size());
}

TEST_F(ModelFixture, Material_IsFaceSymmetric) {
  Model model;

  // Materials without distinct inside face absorptances are always face symmetric
  AirGap airGap(model);
  EXPECT_TRUE(airGap.isFaceSymmetric());

  // Blank inside face absorptances are equal to the outside face ones
  StandardOpaqueMaterial standard(model);
  EXPECT_TRUE(standard.isFaceSymmetric());

  EXPECT_TRUE(standard.setVisibleAbsorptanceInsideFace(0.3));
  EXPECT_FALSE(standard.isFaceSymmetric());

  // Explicitly entered but equal to the outside face
  EXPECT_TRUE(standard.setVisibleAbsorptanceInsideFace(standard.visibleAbsorptance()));
  EXPECT_TRUE(standard.isFaceSymmetric());

  standard.resetVisibleAbsorptanceInsideFace();
  EXPECT_TRUE(standard.isFaceSymmetric());

  MasslessOpaqueMaterial massless(model);
  EXPECT_TRUE(massless.isFaceSymmetric());
  EXPECT_TRUE(massless.setThermalAbsorptanceInsideFace(0.5));
  EXPECT_FALSE(massless.isFaceSymmetric());
}

TEST_F(ModelFixture, Material_IsFlipped) {
  Model model;

  StandardOpaqueMaterial material(model, "Rough", 0.1, 0.5, 800.0, 1000.0);
  EXPECT_TRUE(material.setThermalAbsorptance(0.9));
  EXPECT_TRUE(material.setSolarAbsorptance(0.75));
  EXPECT_TRUE(material.setVisibleAbsorptance(0.7));
  EXPECT_TRUE(material.setThermalAbsorptanceInsideFace(0.85));
  EXPECT_TRUE(material.setSolarAbsorptanceInsideFace(0.6));
  // Visible absorptance inside face is left blank: it is equal to the outside face one

  // A material is never flipped relative to itself
  EXPECT_FALSE(material.isFlipped(material));

  // A clone with the face absorptances swapped, and a different name, is flipped both ways
  auto flipped = material.clone(model).cast<StandardOpaqueMaterial>();
  flipped.setName("Flipped");
  EXPECT_TRUE(flipped.setThermalAbsorptance(0.85));
  EXPECT_TRUE(flipped.setSolarAbsorptance(0.6));
  EXPECT_TRUE(flipped.setThermalAbsorptanceInsideFace(0.9));
  EXPECT_TRUE(flipped.setSolarAbsorptanceInsideFace(0.75));
  EXPECT_TRUE(material.isFlipped(flipped));
  EXPECT_TRUE(flipped.isFlipped(material));

  // An unswapped clone is not flipped
  auto copy = material.clone(model).cast<StandardOpaqueMaterial>();
  EXPECT_FALSE(material.isFlipped(copy));

  // Any other field must match
  EXPECT_TRUE(flipped.setThickness(0.2));
  EXPECT_FALSE(material.isFlipped(flipped));
  EXPECT_TRUE(flipped.setThickness(0.1));
  EXPECT_TRUE(material.isFlipped(flipped));
  EXPECT_TRUE(flipped.setRoughness("Smooth"));
  EXPECT_FALSE(material.isFlipped(flipped));
  EXPECT_TRUE(flipped.setRoughness("Rough"));
  EXPECT_TRUE(material.isFlipped(flipped));

  // Attached property objects must be equal too
  const std::vector<TemperatureEnthalpy> pairs{TemperatureEnthalpy(-20.0, 0.1), TemperatureEnthalpy(22.0, 18260.0),
                                               TemperatureEnthalpy(60.0, 71000.0)};
  ASSERT_TRUE(material.createMaterialPropertyPhaseChange(pairs));
  EXPECT_FALSE(material.isFlipped(flipped));
  EXPECT_FALSE(flipped.isFlipped(material));
  ASSERT_TRUE(flipped.createMaterialPropertyPhaseChange(pairs));
  EXPECT_TRUE(material.isFlipped(flipped));
  EXPECT_TRUE(flipped.isFlipped(material));

  // A different material type is never flipped, even with swapped face absorptances
  MasslessOpaqueMaterial massless(model);
  EXPECT_TRUE(massless.setThermalAbsorptance(0.85));
  EXPECT_TRUE(massless.setSolarAbsorptance(0.6));
  EXPECT_TRUE(massless.setVisibleAbsorptance(0.7));
  EXPECT_TRUE(massless.setThermalAbsorptanceInsideFace(0.9));
  EXPECT_TRUE(massless.setSolarAbsorptanceInsideFace(0.75));
  EXPECT_FALSE(material.isFlipped(massless));
  EXPECT_FALSE(massless.isFlipped(material));

  // Always false for materials without distinct inside face absorptances, even for an equal clone
  AirGap airGap(model);
  auto airGapCopy = airGap.clone(model).cast<AirGap>();
  EXPECT_FALSE(airGap.isFlipped(airGapCopy));

  // An equal clone of a face symmetric material is equal to it turned around
  StandardOpaqueMaterial symmetric(model);
  auto symmetricCopy = symmetric.clone(model).cast<StandardOpaqueMaterial>();
  EXPECT_TRUE(symmetric.isFlipped(symmetricCopy));
}

TEST_F(ModelFixture, Material_ReverseMaterial) {
  Model model;

  // Face symmetric materials are returned as is
  AirGap airGap(model);
  EXPECT_EQ(airGap.handle(), airGap.reverseMaterial().handle());
  StandardOpaqueMaterial symmetric(model);
  EXPECT_EQ(symmetric.handle(), symmetric.reverseMaterial().handle());
  EXPECT_EQ(1, model.getConcreteModelObjects<StandardOpaqueMaterial>().size());

  StandardOpaqueMaterial material(model, "Rough", 0.1, 0.5, 800.0, 1000.0);
  material.setName("Gypsum");
  EXPECT_TRUE(material.setThermalAbsorptance(0.9));
  EXPECT_TRUE(material.setSolarAbsorptance(0.75));
  EXPECT_TRUE(material.setThermalAbsorptanceInsideFace(0.85));
  EXPECT_TRUE(material.setSolarAbsorptanceInsideFace(0.6));
  const std::vector<TemperatureEnthalpy> pairs{TemperatureEnthalpy(-20.0, 0.1), TemperatureEnthalpy(22.0, 18260.0),
                                               TemperatureEnthalpy(60.0, 71000.0)};
  ASSERT_TRUE(material.createMaterialPropertyPhaseChange(pairs));

  // With no flipped material in the model, a clone is made with the face absorptances swapped
  Material reversed = material.reverseMaterial();
  EXPECT_NE(material.handle(), reversed.handle());
  EXPECT_EQ(3, model.getConcreteModelObjects<StandardOpaqueMaterial>().size());
  auto flipped_ = reversed.optionalCast<StandardOpaqueMaterial>();
  ASSERT_TRUE(flipped_);
  EXPECT_EQ("Gypsum Reversed", flipped_->nameString());
  EXPECT_EQ(0.85, flipped_->thermalAbsorptance());
  EXPECT_EQ(0.6, flipped_->solarAbsorptance());
  EXPECT_EQ(material.visibleAbsorptance(), flipped_->visibleAbsorptance());
  EXPECT_EQ(0.9, flipped_->thermalAbsorptanceInsideFace());
  EXPECT_EQ(0.75, flipped_->solarAbsorptanceInsideFace());
  EXPECT_EQ(material.visibleAbsorptance(), flipped_->visibleAbsorptanceInsideFace());
  EXPECT_EQ(material.thickness(), flipped_->thickness());
  EXPECT_TRUE(flipped_->materialPropertyPhaseChange());  // property objects are copied
  EXPECT_TRUE(material.isFlipped(reversed));
  EXPECT_FALSE(reversed.isFaceSymmetric());

  // Reversing again finds the existing flipped material, in both directions
  EXPECT_EQ(reversed.handle(), material.reverseMaterial().handle());
  EXPECT_EQ(material.handle(), reversed.reverseMaterial().handle());
  EXPECT_EQ(3, model.getConcreteModelObjects<StandardOpaqueMaterial>().size());

  // Massless materials are reversed the same way
  MasslessOpaqueMaterial massless(model);
  EXPECT_TRUE(massless.setVisibleAbsorptanceInsideFace(0.4));
  Material reversedMassless = massless.reverseMaterial();
  EXPECT_NE(massless.handle(), reversedMassless.handle());
  auto flippedMassless = reversedMassless.cast<MasslessOpaqueMaterial>();
  EXPECT_EQ(0.4, flippedMassless.visibleAbsorptance().get());
  EXPECT_EQ(massless.visibleAbsorptance().get(), flippedMassless.visibleAbsorptanceInsideFace().get());
  EXPECT_EQ(massless.handle(), reversedMassless.reverseMaterial().handle());
  EXPECT_EQ(2, model.getConcreteModelObjects<MasslessOpaqueMaterial>().size());
}
