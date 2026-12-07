/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "LayeredConstruction.hpp"
#include "LayeredConstruction_Impl.hpp"
#include "Model.hpp"

#include "StandardsInformationConstruction.hpp"
#include "Material.hpp"
#include "OpaqueMaterial.hpp"
#include "OpaqueMaterial_Impl.hpp"
#include "AirGap.hpp"
#include "AirGap_Impl.hpp"
#include "RoofVegetation.hpp"
#include "RoofVegetation_Impl.hpp"
#include "FenestrationMaterial.hpp"
#include "FenestrationMaterial_Impl.hpp"
#include "SimpleGlazing.hpp"
#include "SimpleGlazing_Impl.hpp"
#include "StandardGlazing.hpp"
#include "StandardGlazing_Impl.hpp"
#include "RefractionExtinctionGlazing.hpp"
#include "RefractionExtinctionGlazing_Impl.hpp"
#include "GasLayer.hpp"
#include "GasLayer_Impl.hpp"
#include "ShadingMaterial.hpp"
#include "ShadingMaterial_Impl.hpp"
#include "ModelPartitionMaterial.hpp"
#include "ModelPartitionMaterial_Impl.hpp"
#include "StandardOpaqueMaterial.hpp"
#include "StandardOpaqueMaterial_Impl.hpp"
#include "MasslessOpaqueMaterial.hpp"
#include "MasslessOpaqueMaterial_Impl.hpp"
#include "StandardsInformationMaterial.hpp"
#include "StandardsInformationMaterial_Impl.hpp"

#include "ModelExtensibleGroup.hpp"

#include "../utilities/idf/ValidityReport.hpp"
#include "../utilities/sql/SqlFile.hpp"
#include "../utilities/core/Assert.hpp"
#include "../utilities/idd/IddField.hpp"
#include "../utilities/idd/IddFieldProperties.hpp"

#include <utilities/idd/OS_Material_FieldEnums.hxx>
#include <utilities/idd/OS_Material_NoMass_FieldEnums.hxx>

#include <algorithm>
#include <array>
#include <vector>

namespace openstudio {
namespace model {

  namespace {

    // Effective (defaults resolved) absorptances of the two faces of a material. Only opaque materials that
    // support distinct inside face absorptances (Material and Material:NoMass) have them.
    struct FaceAbsorptances
    {
      double thermalOutside;
      double solarOutside;
      double visibleOutside;
      double thermalInside;
      double solarInside;
      double visibleInside;
    };

    boost::optional<FaceAbsorptances> faceAbsorptances(const Material& material) {
      if (auto m = material.optionalCast<StandardOpaqueMaterial>()) {
        return FaceAbsorptances{m->thermalAbsorptance(),           m->solarAbsorptance(),           m->visibleAbsorptance(),
                                m->thermalAbsorptanceInsideFace(), m->solarAbsorptanceInsideFace(), m->visibleAbsorptanceInsideFace()};
      }
      if (auto m = material.optionalCast<MasslessOpaqueMaterial>()) {
        // These always have a value: outside face fields have IDD defaults, inside face fields fall back to the outside face
        return FaceAbsorptances{m->thermalAbsorptance().get(),         m->solarAbsorptance().get(),
                                m->visibleAbsorptance().get(),         m->thermalAbsorptanceInsideFace().get(),
                                m->solarAbsorptanceInsideFace().get(), m->visibleAbsorptanceInsideFace().get()};
      }
      return boost::none;
    }

    // Field indices holding the face absorptances, which are excluded when comparing the rest of two materials
    std::array<unsigned, 6> faceAbsorptanceFieldIndices(const Material& material) {
      if (material.iddObjectType() == StandardOpaqueMaterial::iddObjectType()) {
        return {OS_MaterialFields::ThermalAbsorptance,         OS_MaterialFields::SolarAbsorptance,
                OS_MaterialFields::VisibleAbsorptance,         OS_MaterialFields::ThermalAbsorptanceInsideFace,
                OS_MaterialFields::SolarAbsorptanceInsideFace, OS_MaterialFields::VisibleAbsorptanceInsideFace};
      }
      OS_ASSERT(material.iddObjectType() == MasslessOpaqueMaterial::iddObjectType());
      return {OS_Material_NoMassFields::ThermalAbsorptance,         OS_Material_NoMassFields::SolarAbsorptance,
              OS_Material_NoMassFields::VisibleAbsorptance,         OS_Material_NoMassFields::ThermalAbsorptanceInsideFace,
              OS_Material_NoMassFields::SolarAbsorptanceInsideFace, OS_Material_NoMassFields::VisibleAbsorptanceInsideFace};
    }

    /** A material is face symmetric if both of its faces have the same absorptances, so that it is unchanged when the
     *  construction it is in is reversed. Materials without distinct inside face absorptances are always face symmetric. */
    bool isFaceSymmetric(const Material& material) {
      boost::optional<FaceAbsorptances> faces = faceAbsorptances(material);
      if (!faces) {
        return true;
      }
      return (faces->thermalOutside == faces->thermalInside) && (faces->solarOutside == faces->solarInside)
             && (faces->visibleOutside == faces->visibleInside);
    }

    /** Returns true if objects a and b, of the same type, have equal fields, extensible ones included, except those whose
     *  index is in skipped. Numeric fields are compared as doubles, so that e.g. "0.9" and "0.90" are equal. */
    bool equalFields(const ModelObject& a, const ModelObject& b, const std::vector<unsigned>& skipped) {
      const unsigned numFields = std::max(a.numFields(), b.numFields());
      for (unsigned i = 0; i < numFields; ++i) {
        if (std::find(skipped.begin(), skipped.end(), i) != skipped.end()) {
          continue;
        }
        // Only numeric fields are compared as doubles: getDouble logs an error on a text field such as Roughness
        boost::optional<IddField> iddField = a.iddObject().getField(i);
        const bool isNumeric =
          iddField && ((iddField->properties().type == IddFieldType::RealType) || (iddField->properties().type == IddFieldType::IntegerType));
        if (isNumeric) {
          boost::optional<double> d1 = a.getDouble(i, true);
          boost::optional<double> d2 = b.getDouble(i, true);
          if (d1 && d2) {
            if (*d1 != *d2) {
              return false;
            }
            continue;
          }
        }
        if (a.getString(i, true, true).value_or("") != b.getString(i, true, true).value_or("")) {
          return false;
        }
      }
      return true;
    }

    /** The physical property objects attached to a material, such as phase change or moisture penetration depth settings.
     *  They are separate objects pointing to the material, not material fields. Standards information is only metadata
     *  and is left out. */
    std::vector<ModelObject> propertyObjects(const Material& material) {
      std::vector<ModelObject> result;
      for (const ModelObject& child : material.children()) {
        if (!child.optionalCast<StandardsInformationMaterial>()) {
          result.push_back(child);
        }
      }
      return result;
    }

    /** Returns true if material and candidate have the same types of property objects attached, with equal fields. The
     *  handle, the name and the fields pointing to the material itself are not compared. */
    bool equalPropertyObjects(const Material& material, const Material& candidate) {
      const std::vector<ModelObject> objects = propertyObjects(material);
      const std::vector<ModelObject> candidateObjects = propertyObjects(candidate);
      if (objects.size() != candidateObjects.size()) {
        return false;
      }

      for (const ModelObject& object : objects) {
        // A material has at most one property object of each type
        auto it = std::find_if(candidateObjects.begin(), candidateObjects.end(),
                               [&object](const ModelObject& c) { return c.iddObjectType() == object.iddObjectType(); });
        if (it == candidateObjects.end()) {
          return false;
        }

        std::vector<unsigned> skipped;
        if (boost::optional<unsigned> nameIndex = object.iddObject().nameFieldIndex()) {
          skipped.push_back(*nameIndex);
        }
        for (unsigned i = 0; i < object.numFields(); ++i) {
          boost::optional<IddField> iddField = object.iddObject().getField(i);
          if (iddField && (iddField->properties().type == IddFieldType::HandleType)) {
            skipped.push_back(i);
          } else if (boost::optional<WorkspaceObject> target = object.getTarget(i)) {
            if (target->handle() == material.handle()) {
              skipped.push_back(i);
            }
          }
        }

        if (!equalFields(object, *it, skipped)) {
          return false;
        }
      }

      return true;
    }

    /** Returns true if candidate is a distinct material equal to material turned around: same type and properties,
     *  with its outside face absorptances equal to material's inside face ones and vice versa. Attached property objects,
     *  such as phase change, must be equal too. */
    bool isFlippedMaterial(const Material& material, const Material& candidate) {
      if ((material.handle() == candidate.handle()) || (material.iddObjectType() != candidate.iddObjectType())) {
        return false;
      }

      boost::optional<FaceAbsorptances> faces = faceAbsorptances(material);
      boost::optional<FaceAbsorptances> candidateFaces = faceAbsorptances(candidate);
      if (!faces || !candidateFaces) {
        return false;
      }
      if ((faces->thermalOutside != candidateFaces->thermalInside) || (faces->solarOutside != candidateFaces->solarInside)
          || (faces->visibleOutside != candidateFaces->visibleInside) || (faces->thermalInside != candidateFaces->thermalOutside)
          || (faces->solarInside != candidateFaces->solarOutside) || (faces->visibleInside != candidateFaces->visibleOutside)) {
        return false;
      }

      // All other fields, except the handle and name, must match
      const std::array<unsigned, 6> faceFields = faceAbsorptanceFieldIndices(material);
      std::vector<unsigned> skipped{0, 1};
      skipped.insert(skipped.end(), faceFields.begin(), faceFields.end());
      if (!equalFields(material, candidate, skipped)) {
        return false;
      }

      return equalPropertyObjects(material, candidate);
    }

    /** Two materials are reversed equivalents if one is the other turned around. A face symmetric material is only its own
     *  reversed equivalent (a distinct but equal material is not, as before inside face absorptances existed), and a face
     *  asymmetric material only a distinct flipped material. */
    bool isReversedMaterial(const Material& material, const Material& other) {
      if (isFaceSymmetric(material)) {
        return material.handle() == other.handle();
      }
      return isFlippedMaterial(material, other);
    }

    // Inside face fields are always entered, even when equal to the outside face ones, so that every swapped value is explicit
    void setFaceAbsorptances(Material& material, const FaceAbsorptances& faces) {
      if (auto m = material.optionalCast<StandardOpaqueMaterial>()) {
        m->setThermalAbsorptance(faces.thermalOutside);
        m->setSolarAbsorptance(faces.solarOutside);
        m->setVisibleAbsorptance(faces.visibleOutside);
        m->setThermalAbsorptanceInsideFace(faces.thermalInside);
        m->setSolarAbsorptanceInsideFace(faces.solarInside);
        m->setVisibleAbsorptanceInsideFace(faces.visibleInside);
      } else if (auto m = material.optionalCast<MasslessOpaqueMaterial>()) {
        m->setThermalAbsorptance(faces.thermalOutside);
        m->setSolarAbsorptance(faces.solarOutside);
        m->setVisibleAbsorptance(faces.visibleOutside);
        m->setThermalAbsorptanceInsideFace(faces.thermalInside);
        m->setSolarAbsorptanceInsideFace(faces.solarInside);
        m->setVisibleAbsorptanceInsideFace(faces.visibleInside);
      }
    }

    /** Returns material turned around: material itself if it is face symmetric, else an existing flipped material
     *  from the model, else a new clone of material with its face absorptances swapped. */
    Material flippedMaterial(const Material& material) {
      if (isFaceSymmetric(material)) {
        return material;
      }

      Model model = material.model();
      for (const WorkspaceObject& object : model.getObjectsByType(material.iddObjectType())) {
        auto candidate = object.cast<Material>();
        if (isFlippedMaterial(material, candidate)) {
          return candidate;
        }
      }

      boost::optional<FaceAbsorptances> faces = faceAbsorptances(material);
      OS_ASSERT(faces);
      auto result = material.clone(model).cast<Material>();
      result.setName(material.nameString() + " Reversed");
      setFaceAbsorptances(result, FaceAbsorptances{faces->thermalInside, faces->solarInside, faces->visibleInside, faces->thermalOutside,
                                                   faces->solarOutside, faces->visibleOutside});
      return result;
    }

  }  // namespace

  namespace detail {

    LayeredConstruction_Impl::LayeredConstruction_Impl(const IdfObject& idfObject, Model_Impl* model, bool keepHandle)
      : ConstructionBase_Impl(idfObject, model, keepHandle) {}

    LayeredConstruction_Impl::LayeredConstruction_Impl(const openstudio::detail::WorkspaceObject_Impl& other, Model_Impl* model, bool keepHandle)
      : ConstructionBase_Impl(other, model, keepHandle) {}

    LayeredConstruction_Impl::LayeredConstruction_Impl(const LayeredConstruction_Impl& other, Model_Impl* model, bool keepHandle)
      : ConstructionBase_Impl(other, model, keepHandle) {}

    std::vector<Material> LayeredConstruction_Impl::layers() const {
      MaterialVector result;

      // loop through extensible groups
      for (const IdfExtensibleGroup& idfGroup : extensibleGroups()) {
        auto group = idfGroup.cast<ModelExtensibleGroup>();
        // get object pointed to by extensible group
        // unit test checks that both layered constructions have extensible groups of size 1
        // implementation must change if that test starts failing
        OptionalMaterial oMaterial = group.getModelObjectTarget<Material>(0);
        if (!oMaterial) {
          LOG(Warn, "Skipping layer " << group.groupIndex() << " in " << briefDescription()
                                      << ", as there is no Material object referenced by the corresponding field.");
          continue;
        }
        result.push_back(*oMaterial);
      }

      return result;
    }

    Material LayeredConstruction_Impl::getLayer(unsigned layerIndex) const {
      if (layerIndex >= numLayers()) {
        LOG_AND_THROW("Asked to get material layer indexed " << layerIndex << ", but " << briefDescription() << " has just " << numLayers()
                                                             << " layers.");
      }

      IdfExtensibleGroup idfGroup = getExtensibleGroup(layerIndex);
      OS_ASSERT(!idfGroup.empty());
      auto group = idfGroup.cast<ModelExtensibleGroup>();
      OptionalMaterial oMaterial = group.getModelObjectTarget<Material>(0);
      if (!oMaterial) {
        LOG_AND_THROW("There is no material at layerIndex " << layerIndex << " in " << briefDescription() << ".");
      }
      return *oMaterial;
    }

    bool LayeredConstruction_Impl::eraseLayer(unsigned layerIndex) {

      layerIndex = mf_clearNullLayers(layerIndex);

      MaterialVector layers = this->layers();
      if (!(layerIndex < layers.size())) {
        return false;
      }
      auto layersBegin = layers.begin();
      auto toEraseIt = layersBegin;
      while (static_cast<unsigned>(toEraseIt - layersBegin) < layerIndex) {
        ++toEraseIt;
      }
      layers.erase(toEraseIt);

      if ((model().strictnessLevel() < StrictnessLevel::Final) || LayeredConstruction::layersAreValid(layers)) {
        return !eraseExtensibleGroup(layerIndex).empty();
      }

      return false;
    }

    bool LayeredConstruction_Impl::insertLayer(unsigned layerIndex, const Material& material) {
      if (material.model() != model()) {
        return false;
      }
      layerIndex = mf_clearNullLayers(layerIndex);

      // DLM: duplicates check in layersAreValid which is not called if strictness < Final
      if (isFenestration()) {
        if (layerIndex >= 8) {
          return false;
        }
      } else if (layerIndex >= 10) {
        return false;
      }

      unsigned n = numLayers();
      MaterialVector layers = this->layers();
      auto layersBegin = layers.begin();
      auto layersEnd = layers.end();
      auto insertAtIt = layersBegin;
      while ((static_cast<unsigned>(insertAtIt - layersBegin) < layerIndex) && (insertAtIt != layersEnd)) {
        ++insertAtIt;
      }
      layers.insert(insertAtIt, material);
      OS_ASSERT(layers.size() == ++n);
      if ((model().strictnessLevel() < StrictnessLevel::Final) || LayeredConstruction::layersAreValid(layers)) {
        IdfExtensibleGroup idfGroup = insertExtensibleGroup(layerIndex, StringVector());
        OS_ASSERT(!idfGroup.empty());
        auto group = idfGroup.cast<ModelExtensibleGroup>();
        bool ok = group.setPointer(0, material.handle());
        OS_ASSERT(ok);
        return true;
      }

      return false;
    }

    bool LayeredConstruction_Impl::setLayer(unsigned layerIndex, const Material& material) {
      if (material.model() != model()) {
        return false;
      }
      layerIndex = mf_clearNullLayers(layerIndex);
      if (layerIndex >= numLayers()) {
        LOG(Info, "Asked to change the Material at layer " << layerIndex << " in " << briefDescription() << ", but there are only " << numLayers()
                                                           << " layers.");
        return false;
      }

      MaterialVector layers = this->layers();
      layers[layerIndex] = material;
      if ((model().strictnessLevel() < StrictnessLevel::Final) || LayeredConstruction::layersAreValid(layers)) {
        auto group = getExtensibleGroup(layerIndex).cast<ModelExtensibleGroup>();
        OS_ASSERT(!group.empty());
        bool ok = group.setPointer(0, material.handle());
        OS_ASSERT(ok);
        return true;
      }

      return false;
    }

    bool LayeredConstruction_Impl::setLayers(const std::vector<Material>& materials) {

      // DLM: duplicates check in layersAreValid which is not called if strictness < Final
      if (materials.empty()) {
        // ok
      } else if (materials[0].optionalCast<FenestrationMaterial>()) {
        if (materials.size() > 8) {
          return false;
        }
      } else if (materials.size() > 10) {
        return false;
      }
      for (const Material& material : materials) {
        if (material.model() != model()) {
          return false;
        }
      }

      if ((model().strictnessLevel() < StrictnessLevel::Final) || LayeredConstruction::layersAreValid(materials)) {
        clearExtensibleGroups();
        for (const Material& material : materials) {
          OS_ASSERT(material.model() == model());
          auto group = pushExtensibleGroup(StringVector(), false).cast<ModelExtensibleGroup>();
          OS_ASSERT(!group.empty());
          bool ok = group.setPointer(0, material.handle());
          OS_ASSERT(ok);
        }
        return true;
      }

      return false;
    }

    bool LayeredConstruction_Impl::setLayer(const ModelPartitionMaterial& modelPartitionMaterial) {

      if (modelPartitionMaterial.model() != model()) {
        return false;
      }
      clearExtensibleGroups();
      auto group = pushExtensibleGroup(StringVector(), false).cast<ModelExtensibleGroup>();
      OS_ASSERT(!group.empty());
      bool ok = group.setPointer(0, modelPartitionMaterial.handle());
      OS_ASSERT(ok);
      return true;
    }

    bool LayeredConstruction_Impl::setUFactor(double value) {
      if (isFenestration()) {
        FenestrationMaterialVector fenestrationLayers = castVector<FenestrationMaterial>(layers());
        // can only set if one layer == SimpleGlazing
        if ((fenestrationLayers.size() == 1) && (fenestrationLayers[0].optionalCast<SimpleGlazing>())) {
          auto simpleGlazing = fenestrationLayers[0].cast<SimpleGlazing>();
          return simpleGlazing.setUFactor(value);
        }
      }
      return false;
    }

    bool LayeredConstruction_Impl::setUFactor(double value, double filmResistance) {
      if (isOpaque()) {
        // convert to conductance
        double thermalResistance = 1.0 / value - filmResistance;
        return setThermalConductance(1.0 / thermalResistance);
      }
      if (isFenestration()) {
        FenestrationMaterialVector fenestrationLayers = castVector<FenestrationMaterial>(layers());
        if (fenestrationLayers.size() == 1) {
          if (fenestrationLayers[0].optionalCast<SimpleGlazing>()) {
            return setUFactor(value);
          }
          if (fenestrationLayers[0].optionalCast<StandardGlazing>() || fenestrationLayers[0].optionalCast<RefractionExtinctionGlazing>()) {
            // convert to conductance
            double thermalResistance = 1.0 / value - filmResistance;
            return setThermalConductance(1.0 / thermalResistance);
          }
        }
      }
      return false;
    }

    bool LayeredConstruction_Impl::setThermalConductance(double value) {
      if (isOpaque() && !isGreenRoof()) {
        LOG(Trace, "Attempting to set the thermal conductance of an opaque construction to " << value << ".")
        OpaqueMaterialVector opaqueLayers = castVector<OpaqueMaterial>(layers());
        // can set if one layer ...
        if (opaqueLayers.size() == 1) {
          LOG(Trace, "Single-layer construction, setting conductance of " << '\n' << opaqueLayers[0] << ".");
          return opaqueLayers[0].setThermalConductance(value);
        }
        // ... or if perturbable construction is called out
        StandardsInformationConstruction stdsInfo = standardsInformation();
        OptionalMaterial oMaterial = stdsInfo.perturbableLayer();
        if (oMaterial && thermalConductance()) {
          auto perturbableLayer = oMaterial->cast<OpaqueMaterial>();
          // calculate required resistance of perturbableLayer
          double desiredResistance = 1.0 / value;
          double currentResistance = 1.0 / thermalConductance().get();
          double layerResistance = perturbableLayer.thermalResistance();
          //                              desired           - contribution from other layers
          double desiredLayerResistance = desiredResistance - (currentResistance - layerResistance);
          LOG(Trace, "Attempting to set thermal conductance of " << '\n' << perturbableLayer << " to " << desiredLayerResistance << ".");
          return perturbableLayer.setThermalResistance(desiredLayerResistance);
        }
      }
      if (isFenestration()) {
        FenestrationMaterialVector fenestrationLayers = castVector<FenestrationMaterial>(layers());
        // can only set if one layer and StandardGlazing or RefractionExtinctionGlazing
        if (fenestrationLayers.size() == 1) {
          OptionalStandardGlazing oStandardGlazing = fenestrationLayers[0].optionalCast<StandardGlazing>();
          if (oStandardGlazing) {
            return oStandardGlazing->setThermalConductance(value);
          }
          OptionalRefractionExtinctionGlazing oRefractionExtinctionGlazing = fenestrationLayers[0].optionalCast<RefractionExtinctionGlazing>();
          if (oRefractionExtinctionGlazing) {
            return oRefractionExtinctionGlazing->setThermalConductance(value);
          }
        }
      }
      return false;
    }

    bool LayeredConstruction_Impl::setThermalConductance(double value, double filmResistance) {
      if (isOpaque()) {
        return setThermalConductance(value);
      }
      if (isFenestration()) {
        FenestrationMaterialVector fenestrationLayers = castVector<FenestrationMaterial>(layers());
        if (fenestrationLayers.size() == 1) {
          if (fenestrationLayers[0].optionalCast<StandardGlazing>() || fenestrationLayers[0].optionalCast<RefractionExtinctionGlazing>()) {
            return setThermalConductance(value);
          }
          if (fenestrationLayers[0].optionalCast<SimpleGlazing>()) {
            // convert to u-factor
            double thermalResistance = 1.0 / value + filmResistance;
            return setUFactor(1.0 / thermalResistance);
          }
        }
      }
      return false;
    }

    bool LayeredConstruction_Impl::setConductance(double value) {
      return setThermalConductance(value);
    }

    bool LayeredConstruction_Impl::setConductance(double value, double filmResistance) {
      return setThermalConductance(value, filmResistance);
    }

    bool LayeredConstruction_Impl::isOpaque() const {
      MaterialVector layers = this->layers();
      for (const Material& layer : layers) {
        if (!layer.optionalCast<OpaqueMaterial>()) {
          return false;
        }
      }
      return true;
    }

    bool LayeredConstruction_Impl::isFenestration() const {
      MaterialVector layers = this->layers();
      for (const Material& layer : layers) {
        if (!layer.optionalCast<FenestrationMaterial>()) {
          return false;
        }
      }
      return true;
    }

    bool LayeredConstruction_Impl::isSolarDiffusing() const {

      // empty material is not solar diffusing
      MaterialVector layers = this->layers();
      if (layers.empty()) {
        return false;
      }

      // if not fenestration then this is not solar diffusing
      if (!this->isFenestration()) {
        return false;
      }

      // return true if any layer is solar diffusing
      for (const Material& layer : layers) {
        if (layer.optionalCast<StandardGlazing>()) {
          if (layer.cast<StandardGlazing>().solarDiffusing()) {
            return true;
          }
        } else if (layer.optionalCast<RefractionExtinctionGlazing>()) {
          if (layer.cast<RefractionExtinctionGlazing>().solarDiffusing()) {
            return true;
          }
        } else if (layer.optionalCast<SimpleGlazing>()) {
          // DLM: we do not know if this is solar diffusing or not
          // would need to add a field to OS:WindowMaterial:SimpleGlazingSystem
        }
      }

      // otherwise false
      return false;
    }

    bool LayeredConstruction_Impl::isModelPartition() const {
      MaterialVector layers = this->layers();
      for (const Material& layer : layers) {
        if (!layer.optionalCast<ModelPartitionMaterial>()) {
          return false;
        }
      }
      return true;
    }

    bool LayeredConstruction_Impl::isGreenRoof() const {
      MaterialVector layers = this->layers();
      if ((!layers.empty()) && (layers[0].optionalCast<RoofVegetation>())) {
        return true;
      }
      return false;
    }

    bool LayeredConstruction_Impl::isSymmetric() const {
      return reverseEqualLayers(getObject<LayeredConstruction>());
    }

    bool LayeredConstruction_Impl::equalLayers(const LayeredConstruction& other) const {
      MaterialVector layers = this->layers();
      MaterialVector otherLayers(other.layers());

      if (layers.size() != otherLayers.size()) {
        return false;
      }

      for (unsigned i = 0; i < layers.size(); ++i) {
        if (layers[i].handle() != otherLayers[i].handle()) {
          return false;
        }
      }

      return true;
    }

    bool LayeredConstruction_Impl::reverseEqualLayers(const LayeredConstruction& other) const {
      MaterialVector layers = this->layers();
      MaterialVector reverseLayers(other.layers());

      if (layers.size() != reverseLayers.size()) {
        return false;
      }

      std::reverse(reverseLayers.begin(), reverseLayers.end());

      const size_t N = layers.size();
      for (size_t i = 0; i < N; ++i) {
        if ((i == 0) || (i == N - 1)) {
          // The outermost and innermost layers expose a face, which is turned around when the construction is reversed
          if (!isReversedMaterial(layers[i], reverseLayers[i])) {
            return false;
          }
        } else if (layers[i].handle() != reverseLayers[i].handle()) {
          return false;
        }
      }

      return true;
    }

    std::vector<Material> LayeredConstruction_Impl::reversedLayers() const {
      MaterialVector result(this->layers());
      std::reverse(result.begin(), result.end());
      if (!result.empty()) {
        result.front() = flippedMaterial(result.front());
        if (result.size() > 1) {
          result.back() = flippedMaterial(result.back());
        }
      }
      return result;
    }

    std::vector<unsigned> LayeredConstruction_Impl::nullLayers() const {
      UnsignedVector result;

      // loop through extensible groups
      for (const IdfExtensibleGroup& idfGroup : extensibleGroups()) {
        auto group = idfGroup.cast<ModelExtensibleGroup>();
        OptionalMaterial oMaterial = group.getModelObjectTarget<Material>(0);
        if (!oMaterial) {
          result.push_back(group.groupIndex());  // non-Material object referenced
        }
      }

      return result;
    }

    unsigned LayeredConstruction_Impl::numLayers() const {
      return this->layers().size();
    }

    std::vector<unsigned> LayeredConstruction_Impl::getLayerIndices(const Material& material) const {
      UnsignedVector result;
      for (const ModelExtensibleGroup& group : castVector<ModelExtensibleGroup>(extensibleGroups())) {
        OptionalMaterial oMaterial = group.getModelObjectTarget<Material>(0);
        if (oMaterial && (material == *oMaterial)) {
          result.push_back(group.groupIndex());
        }
      }
      return result;
    }

    boost::optional<double> LayeredConstruction_Impl::uFactor() const {
      if (isFenestration()) {
        FenestrationMaterialVector fenestrationLayers = castVector<FenestrationMaterial>(layers());
        if (fenestrationLayers.size() == 1) {
          OptionalSimpleGlazing oSimpleGlazing = fenestrationLayers[0].optionalCast<SimpleGlazing>();
          if (oSimpleGlazing) {
            return oSimpleGlazing->uFactor();
          }
        }
      }
      return boost::none;
    }

    boost::optional<double> LayeredConstruction_Impl::uFactor(double filmResistance) const {
      OptionalDouble result = uFactor();
      if (result) {
        return result;
      }
      result = thermalConductance();
      if (result) {
        result = 1.0 / (1.0 / (*result) + filmResistance);
      }
      return result;
    }

    boost::optional<double> LayeredConstruction_Impl::thermalConductance() const {
      if (isOpaque()) {
        OpaqueMaterialVector opaqueLayers = castVector<OpaqueMaterial>(layers());
        double thermalResistance(0.0);
        for (const OpaqueMaterial& layer : opaqueLayers) {
          thermalResistance += layer.thermalResistance();
        }
        return 1.0 / thermalResistance;
      }
      return boost::none;
    }

    boost::optional<double> LayeredConstruction_Impl::thermalConductance(double filmResistance) const {
      OptionalDouble result = thermalConductance();
      if (result) {
        return result;
      }
      result = uFactor();
      if (result) {
        result = 1.0 / (1.0 / (*result) - filmResistance);
      }
      return result;
    }

    boost::optional<double> LayeredConstruction_Impl::heatCapacity() const {
      if (isOpaque()) {
        OpaqueMaterialVector opaqueLayers = castVector<OpaqueMaterial>(layers());
        double heatCapacity(0.0);
        for (const auto& layer : opaqueLayers) {
          OptionalDouble temp = layer.heatCapacity();
          if (temp) {
            heatCapacity += *temp;
          }
        }
        return heatCapacity;
      }
      return boost::none;
    }

    boost::optional<double> LayeredConstruction_Impl::interiorVisibleAbsorptance() const {
      MaterialVector layers = this->layers();
      if (!layers.empty()) {
        return layers.back().interiorVisibleAbsorptance();
      }
      return boost::none;
    }

    boost::optional<double> LayeredConstruction_Impl::exteriorVisibleAbsorptance() const {
      MaterialVector layers = this->layers();
      if (!layers.empty()) {
        return layers.front().exteriorVisibleAbsorptance();
      }
      return boost::none;
    }

    boost::optional<double> LayeredConstruction_Impl::visibleTransmittance() const {
      if (isOpaque()) {
        return 0.0;
      }
      MaterialVector layers = this->layers();
      OptionalDouble result;
      if (layers.size() == 1) {
        try {
          result = layers[0].getVisibleTransmittance();
        } catch (...) {
        }
      }
      /*
    // duplicates code in PlanarSurface_Impl::visibleTransmittance
    if (!result){
      OptionalSqlFile mySqlFile = model().sqlFile();
      if (mySqlFile && mySqlFile->connectionOpen())
      {
        boost::optional<std::string> name = this->name();
        if (name){
          std::string query = "SELECT RowName FROM tabulardatawithstrings WHERE \
ReportName = 'EnvelopeSummary' AND \
ReportForString = 'Entire Facility' AND \
ColumnName = 'Construction' AND \
Value = '";
          query += boost::to_upper_copy(*name);
          query += "';";
          boost::optional<std::string> surfaceName = mySqlFile->execAndReturnFirstString(query);
          if (surfaceName){

            query = "SELECT Value FROM tabulardatawithstrings WHERE \
ReportName = 'EnvelopeSummary' AND \
ReportForString = 'Entire Facility' AND \
ColumnName = 'Glass Visible Transmittance' AND \
RowName = '";
            query += boost::to_upper_copy(*surfaceName);
            query += "';";
            result = mySqlFile->execAndReturnFirstDouble(query);
          }
        }
      }
    }
    */

      return result;
    }

    boost::optional<OpaqueMaterial> LayeredConstruction_Impl::insulation() const {
      StandardsInformationConstruction stdsInfo = standardsInformation();
      boost::optional<std::string> perturbableLayerType = stdsInfo.perturbableLayerType();
      if (perturbableLayerType) {
        if (istringEqual(*perturbableLayerType, "Insulation")) {
          OptionalMaterial result = stdsInfo.perturbableLayer();
          if (result) {
            return result->optionalCast<OpaqueMaterial>();
          }
        }
      }
      return boost::none;
    }

    bool LayeredConstruction_Impl::setInsulation(const OpaqueMaterial& insulationLayer) {
      UnsignedVector indices = getLayerIndices(insulationLayer);
      if (indices.size() == 1) {
        StandardsInformationConstruction stdsInfo = standardsInformation();
        stdsInfo.setPerturbableLayer(indices[0]);
        stdsInfo.setPerturbableLayerType("Insulation");
        return true;
      }
      return false;
    }

    void LayeredConstruction_Impl::resetInsulation() {
      StandardsInformationConstruction stdsInfo = standardsInformation();
      boost::optional<std::string> perturbableLayerType = stdsInfo.perturbableLayerType();
      if (perturbableLayerType) {
        if (istringEqual(*perturbableLayerType, "Insulation")) {
          stdsInfo.resetPerturbableLayer();
        }
      }
    }

    void LayeredConstruction_Impl::ensureUniqueLayers() {
      // loop through extensible groups
      for (const IdfExtensibleGroup& idfGroup : extensibleGroups()) {
        auto group = idfGroup.cast<ModelExtensibleGroup>();
        // get object pointed to by extensible group
        // unit test checks that both layered constructions have extensible groups of size 1
        // implementation must change if that test starts failing
        OptionalMaterial oMaterial = group.getModelObjectTarget<Material>(0);
        if (!oMaterial) {
          LOG(Warn, "Skipping layer " << group.groupIndex() << " in " << briefDescription()
                                      << ", as there is no Material object referenced by the corresponding field.");
          continue;
        }
        unsigned numSources = oMaterial->getModelObjectSources<LayeredConstruction>().size();
        if (numSources > 1) {
          ModelObject newMaterial = oMaterial->clone();
          bool test = group.setPointer(0, newMaterial.handle());
          OS_ASSERT(test);
        }
      }
    }

    unsigned LayeredConstruction_Impl::mf_clearNullLayers(unsigned layerIndex) {
      UnsignedVector indices = nullLayers();
      for (int i = indices.size() - 1; i >= 0; --i) {
        unsigned index = indices[i];
        StringVector eraseResult = eraseExtensibleGroup(index);
        OS_ASSERT(!eraseResult.empty());
        if (layerIndex > index) {
          --layerIndex;
        }
      }
      return layerIndex;
    }

    boost::optional<ModelObject> LayeredConstruction_Impl::insulationAsModelObject() const {
      OptionalModelObject result;
      OptionalOpaqueMaterial intermediate = insulation();
      if (intermediate) {
        result = *intermediate;
      }
      return result;
    }

    bool LayeredConstruction_Impl::setInsulationAsModelObject(const boost::optional<ModelObject>& modelObject) {
      if (modelObject) {
        OptionalOpaqueMaterial intermediate = modelObject->optionalCast<OpaqueMaterial>();
        if (intermediate) {
          return setInsulation(*intermediate);
        } else {
          return false;
        }
      } else {
        resetInsulation();
      }
      return true;
    }

  }  // namespace detail

  LayeredConstruction::LayeredConstruction(IddObjectType type, const Model& model) : ConstructionBase(type, model) {
    OS_ASSERT(getImpl<detail::LayeredConstruction_Impl>());
  }

  LayeredConstruction::LayeredConstruction(std::shared_ptr<detail::LayeredConstruction_Impl> impl) : ConstructionBase(std::move(impl)) {}

  std::vector<Material> LayeredConstruction::layers() const {
    return getImpl<detail::LayeredConstruction_Impl>()->layers();
  }

  Material LayeredConstruction::getLayer(unsigned layerIndex) const {
    return getImpl<detail::LayeredConstruction_Impl>()->getLayer(layerIndex);
  }

  bool LayeredConstruction::eraseLayer(unsigned layerIndex) {
    return getImpl<detail::LayeredConstruction_Impl>()->eraseLayer(layerIndex);
  }

  bool LayeredConstruction::insertLayer(unsigned layerIndex, const Material& material) {
    return getImpl<detail::LayeredConstruction_Impl>()->insertLayer(layerIndex, material);
  }

  bool LayeredConstruction::setLayer(unsigned layerIndex, const Material& material) {
    return getImpl<detail::LayeredConstruction_Impl>()->setLayer(layerIndex, material);
  }

  bool LayeredConstruction::setLayers(const std::vector<Material>& materials) {
    return getImpl<detail::LayeredConstruction_Impl>()->setLayers(materials);
  }

  bool LayeredConstruction::setLayer(const ModelPartitionMaterial& modelPartitionMaterial) {
    return getImpl<detail::LayeredConstruction_Impl>()->setLayer(modelPartitionMaterial);
  }

  bool LayeredConstruction::isSymmetric() const {
    return getImpl<detail::LayeredConstruction_Impl>()->isSymmetric();
  }

  bool LayeredConstruction::equalLayers(const LayeredConstruction& other) const {
    return getImpl<detail::LayeredConstruction_Impl>()->equalLayers(other);
  }

  bool LayeredConstruction::reverseEqualLayers(const LayeredConstruction& other) const {
    return getImpl<detail::LayeredConstruction_Impl>()->reverseEqualLayers(other);
  }

  std::vector<unsigned> LayeredConstruction::nullLayers() const {
    return getImpl<detail::LayeredConstruction_Impl>()->nullLayers();
  }

  unsigned LayeredConstruction::numLayers() const {
    return getImpl<detail::LayeredConstruction_Impl>()->numLayers();
  }

  std::vector<unsigned> LayeredConstruction::getLayerIndices(const Material& material) const {
    return getImpl<detail::LayeredConstruction_Impl>()->getLayerIndices(material);
  }

  boost::optional<OpaqueMaterial> LayeredConstruction::insulation() const {
    return getImpl<detail::LayeredConstruction_Impl>()->insulation();
  }

  bool LayeredConstruction::setInsulation(const OpaqueMaterial& insulationLayer) {
    return getImpl<detail::LayeredConstruction_Impl>()->setInsulation(insulationLayer);
  }

  void LayeredConstruction::resetInsulation() {
    getImpl<detail::LayeredConstruction_Impl>()->resetInsulation();
  }

  void LayeredConstruction::ensureUniqueLayers() {
    getImpl<detail::LayeredConstruction_Impl>()->ensureUniqueLayers();
  }

  bool LayeredConstruction::layersAreValid(const std::vector<Material>& materials) {
    if (materials.empty()) {
      return false;
    }

    if (materials[0].optionalCast<OpaqueMaterial>()) {
      std::vector<OpaqueMaterial> opaqueMaterials;
      for (const Material& material : materials) {
        if (!material.optionalCast<OpaqueMaterial>()) {
          LOG(Info, "Not all materials can be converted to OpaqueMaterial.");
          return false;
        }
        opaqueMaterials.push_back(material.cast<OpaqueMaterial>());
      }
      return layersAreValid(opaqueMaterials);
    }

    if (materials[0].optionalCast<FenestrationMaterial>()) {
      std::vector<FenestrationMaterial> fenestrationMaterials;
      for (const Material& material : materials) {
        if (!material.optionalCast<FenestrationMaterial>()) {
          LOG(Info, "Not all materials can be converted to FenestrationMaterial.");
          return false;
        }
        fenestrationMaterials.push_back(material.cast<FenestrationMaterial>());
      }
      return layersAreValid(fenestrationMaterials);
    }

    if (materials[0].optionalCast<ModelPartitionMaterial>()) {
      if (materials.size() == 1) {
        return true;
      } else {
        LOG(Info, "More than one ModelPartitionMaterial are not allowed in a layered construction.");
        return false;
      }
    }

    return false;
  }

  bool LayeredConstruction::layersAreValid(const std::vector<OpaqueMaterial>& opaqueMaterials) {
    // Rule 1: AirGap must have non-AirGap on either side.
    // Rule 2: RoofVegetation must be on exterior layer.
    // Rule 3: Up to 10 layers are allowed, IDD limit

    // Rule 3
    if (opaqueMaterials.size() > 10) {
      return false;
    }

    bool previousWasNonAirGap = false;
    for (unsigned i = 0, n = opaqueMaterials.size(); i < n; ++i) {
      // Rule 1
      if (opaqueMaterials[i].optionalCast<AirGap>()) {
        if (!previousWasNonAirGap) {
          LOG(Info, "Proposed OpaqueMaterials are invalid because an AirGap at layer " << i << " either starts the construction, or is preceded by "
                                                                                       << "another AirGap.");
          return false;
        }
        previousWasNonAirGap = false;
      } else {
        previousWasNonAirGap = true;
      }
      // Rule 2
      if (opaqueMaterials[i].optionalCast<RoofVegetation>() && (i > 0)) {
        LOG(Info, "Proposed OpaqueMaterials are invalid because RoofVegetation must be at layer 0, " << "not layer " << i << ".");
        return false;
      }
    }

    // Rule 1 -- Cannot end on an AirGap.
    if ((!opaqueMaterials.empty()) && (!previousWasNonAirGap)) {
      LOG(Info,
          "Proposed OpaqueMaterials are invalid because an AirGap at layer " << opaqueMaterials.size() << " is the last layer in the construction.");
      return false;
    }

    return true;
  }

  bool LayeredConstruction::layersAreValid(const std::vector<FenestrationMaterial>& fenestrationMaterials) {
    // Rule 1 -- SimpleGlazing cannot be combined with other Glazings or any GasLayers.
    // Rule 2 -- GasLayers must have non-GasLayer on either side.
    // Rule 3 -- Ultimately, GasLayers must have Glazing on either side.
    // Rule 4 -- Up to 8 layers are allowed, IDD limit

    // Rule 4
    if (fenestrationMaterials.size() > 8) {
      return false;
    }

    bool hasSimpleGlazing = false;
    bool hasGlazing = false;
    bool hasGasLayer = false;
    bool previousWasNonGasLayer = false;
    bool gasLayerEnclosed = true;
    for (const auto& fenestrationMaterial : fenestrationMaterials) {
      bool isGlazing = fenestrationMaterial.optionalCast<Glazing>().has_value();
      bool isSimpleGlazing = fenestrationMaterial.optionalCast<SimpleGlazing>().has_value();
      bool isGasLayer = fenestrationMaterial.optionalCast<GasLayer>().has_value();
      // Rule 1
      if (isSimpleGlazing) {
        if (hasGlazing) {
          return false;
        }
        if (hasGasLayer) {
          return false;
        }
        hasSimpleGlazing = true;
        hasGlazing = true;
      }
      if (isGlazing && !isSimpleGlazing && hasSimpleGlazing) {
        return false;
      }
      if (isGasLayer && hasSimpleGlazing) {
        return false;
      }
      // Rules 2 and 3
      if (isGasLayer) {
        if (!previousWasNonGasLayer) {
          return false;
        }
        if (!hasGlazing) {
          return false;
        }
        hasGasLayer = true;
        previousWasNonGasLayer = false;
        gasLayerEnclosed = false;
      } else {
        previousWasNonGasLayer = true;
      }
      // Final Updates of State
      if (isGlazing) {
        hasGlazing = true;
        gasLayerEnclosed = true;
      }
    }

    // Rule 3
    if ((!fenestrationMaterials.empty()) && (!previousWasNonGasLayer)) {
      return false;
    }
    if (!gasLayerEnclosed) {
      return false;
    }

    return true;
  }

}  // namespace model
}  // namespace openstudio
