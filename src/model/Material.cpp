/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "Material.hpp"
#include "Material_Impl.hpp"
#include "StandardsInformationMaterial.hpp"
#include "StandardsInformationMaterial_Impl.hpp"

#include "Model.hpp"
#include "Model_Impl.hpp"

#include "../utilities/core/Assert.hpp"
#include "../utilities/idd/IddField.hpp"
#include "../utilities/idd/IddFieldProperties.hpp"

#include <algorithm>

namespace openstudio {
namespace model {

  namespace {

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

  }  // namespace

  namespace detail {

    Material_Impl::Material_Impl(const IdfObject& idfObject, Model_Impl* model, bool keepHandle)
      : ResourceObject_Impl(idfObject, model, keepHandle) {}

    Material_Impl::Material_Impl(const openstudio::detail::WorkspaceObject_Impl& other, Model_Impl* model, bool keepHandle)
      : ResourceObject_Impl(other, model, keepHandle) {}

    Material_Impl::Material_Impl(const Material_Impl& other, Model_Impl* model, bool keepHandle) : ResourceObject_Impl(other, model, keepHandle) {}

    std::vector<ModelObject> Material_Impl::children() const {
      std::vector<ModelObject> results(castVector<ModelObject>(getObject<Material>().getModelObjectSources<StandardsInformationMaterial>()));

      return results;
    }

    double Material_Impl::thickness() const {
      return 0.0;
    }

    boost::optional<double> Material_Impl::interiorVisibleAbsorptance() const {
      return boost::none;
    }

    boost::optional<double> Material_Impl::exteriorVisibleAbsorptance() const {
      return boost::none;
    }

    bool Material_Impl::setThickness(double /*value*/) {
      return false;
    }

    boost::optional<FaceAbsorptances> Material_Impl::faceAbsorptances() const {
      return boost::none;
    }

    std::vector<unsigned> Material_Impl::faceAbsorptanceFieldIndices() const {
      return {};
    }

    bool Material_Impl::setFaceAbsorptances(const FaceAbsorptances& /*faces*/) {
      return false;
    }

    bool Material_Impl::isFaceSymmetric() const {
      boost::optional<FaceAbsorptances> faces = faceAbsorptances();
      return !faces || faces->isSymmetric();
    }

    bool Material_Impl::isFlipped(const Material& other) const {
      if ((handle() == other.handle()) || (iddObjectType() != other.iddObjectType())) {
        return false;
      }

      boost::optional<FaceAbsorptances> faces = faceAbsorptances();
      boost::optional<FaceAbsorptances> otherFaces = other.getImpl<Material_Impl>()->faceAbsorptances();
      if (!faces || !otherFaces || (faces->reversed() != *otherFaces)) {
        return false;
      }

      // All other fields, except the handle and name, must match
      std::vector<unsigned> skipped = faceAbsorptanceFieldIndices();
      skipped.push_back(0);
      if (boost::optional<unsigned> nameIndex = iddObject().nameFieldIndex()) {
        skipped.push_back(*nameIndex);
      }
      const auto material = getObject<Material>();
      if (!equalFields(material, other, skipped)) {
        return false;
      }

      return equalPropertyObjects(material, other);
    }

    Material Material_Impl::reverseMaterial() const {
      const auto material = getObject<Material>();
      boost::optional<FaceAbsorptances> faces = faceAbsorptances();
      if (!faces || faces->isSymmetric()) {
        return material;
      }

      Model model = this->model();
      for (const WorkspaceObject& object : model.getObjectsByType(iddObjectType())) {
        auto candidate = object.cast<Material>();
        if (isFlipped(candidate)) {
          return candidate;
        }
      }

      auto result = material.clone(model).cast<Material>();
      result.setName(nameString() + " Reversed");
      const bool ok = result.getImpl<Material_Impl>()->setFaceAbsorptances(faces->reversed());
      OS_ASSERT(ok);
      return result;
    }

    StandardsInformationMaterial Material_Impl::standardsInformation() const {
      StandardsInformationMaterialVector candidates = getObject<Material>().getModelObjectSources<StandardsInformationMaterial>();
      if (candidates.size() > 1) {
        for (unsigned i = 1, n = candidates.size(); i < n; ++i) {
          candidates[i].remove();
        }
        LOG(Warn, "Removed extraneous StandardsInformationMaterial objects pointing to " << briefDescription() << ".");
      }
      if (candidates.size() == 1) {
        return candidates[0];
      }
      return StandardsInformationMaterial(getObject<Material>());
    }

  }  // namespace detail

  Material::Material(IddObjectType type, const Model& model) : ResourceObject(type, model) {
    OS_ASSERT(getImpl<detail::Material_Impl>());
  }

  double Material::thickness() const {
    return getImpl<detail::Material_Impl>()->thickness();
  }

  OptionalDouble Material::getVisibleTransmittance() const {
    return getImpl<detail::Material_Impl>()->getVisibleTransmittance();
  }

  boost::optional<double> Material::interiorVisibleAbsorptance() const {
    return getImpl<detail::Material_Impl>()->interiorVisibleAbsorptance();
  }

  boost::optional<double> Material::exteriorVisibleAbsorptance() const {
    return getImpl<detail::Material_Impl>()->exteriorVisibleAbsorptance();
  }

  bool Material::setThickness(double value) {
    return getImpl<detail::Material_Impl>()->setThickness(value);
  }

  StandardsInformationMaterial Material::standardsInformation() const {
    return getImpl<detail::Material_Impl>()->standardsInformation();
  }

  bool Material::isFaceSymmetric() const {
    return getImpl<detail::Material_Impl>()->isFaceSymmetric();
  }

  bool Material::isFlipped(const Material& other) const {
    return getImpl<detail::Material_Impl>()->isFlipped(other);
  }

  Material Material::reverseMaterial() const {
    return getImpl<detail::Material_Impl>()->reverseMaterial();
  }

  /// @cond
  Material::Material(std::shared_ptr<detail::Material_Impl> impl) : ResourceObject(std::move(impl)) {}
  /// @endcond

}  // namespace model
}  // namespace openstudio
