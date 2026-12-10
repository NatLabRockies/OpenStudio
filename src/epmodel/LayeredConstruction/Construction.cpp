/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "LayeredConstruction/Construction.hpp"
#include "LayeredConstruction/Construction_Impl.hpp"

#include "Model.hpp"
#include "FenestrationMaterial/FenestrationMaterial.hpp"
#include "Material/Material.hpp"
#include "Material/Material_Impl.hpp"
#include "OpaqueMaterial/OpaqueMaterial.hpp"

#include <utilities/idd/IddEnums.hxx>

#include <algorithm>

namespace openstudio {
namespace epmodel {

  Construction::Construction(const Model& model) : LayeredConstruction(Construction::iddObjectType(), model) {}

  Construction::Construction(std::shared_ptr<detail::Construction_Impl> impl) : LayeredConstruction(std::move(impl)) {}

  Construction::Construction(const std::vector<OpaqueMaterial>& opaqueMaterials)
    : LayeredConstruction(Construction::iddObjectType(), (opaqueMaterials.empty() ? openstudio::epmodel::Model() : opaqueMaterials.at(0).model())) {
    if (opaqueMaterials.empty()) {
      // DLM: do not remove, this was only added to a temporary model
      //this->remove();
      LOG_AND_THROW("Cannot create construction from empty opaque layers.");
    } else if (opaqueMaterials.size() > 10) {
      this->remove();
      LOG_AND_THROW("Cannot create construction with more than 10 opaque layers.");
    }

    std::vector<Material> materials = castVector<Material>(opaqueMaterials);
    bool ok = setLayers(materials);
    OS_ASSERT(ok);
  }

  Construction::Construction(const std::vector<FenestrationMaterial>& fenestrationMaterials)
    : LayeredConstruction(Construction::iddObjectType(),
                          (fenestrationMaterials.empty() ? openstudio::epmodel::Model() : fenestrationMaterials.at(0).model())) {
    if (fenestrationMaterials.empty()) {
      // DLM: do not remove, this was only added to a temporary model
      //this->remove();
      LOG_AND_THROW("Cannot create construction from empty fenestration layers.");
    } else if (fenestrationMaterials.size() > 8) {
      this->remove();
      LOG_AND_THROW("Cannot create construction with more than 8 fenestration layers.");
    }

    std::vector<Material> materials = castVector<Material>(fenestrationMaterials);
    bool ok = setLayers(materials);
    OS_ASSERT(ok);
  }

  // TODO: need to add the ModelPartitionMaterial abstract class
  // Construction::Construction(const ModelPartitionMaterial& modelPartitionMaterial)
  //   : LayeredConstruction(Construction::iddObjectType(), modelPartitionMaterial.model()) {
  //   bool ok = setLayer(modelPartitionMaterial);
  //   OS_ASSERT(ok);
  // }

  IddObjectType Construction::iddObjectType() {
    return IddObjectType::Construction;
  }

  Construction Construction::reverseConstruction() const {
    return getImpl<detail::Construction_Impl>()->reverseConstruction();
  }

  namespace detail {

    Construction Construction_Impl::reverseConstruction() const {
      if (this->isSymmetric()) {
        return this->getObject<Construction>();
      }

      // Functionally equivalent to the following, but we want to build vector layers only once
      // for (const auto& other : model().getConcreteModelObjects<Construction>()) {
      //   if (this->reverseEqualLayers(other)) {
      //     return other;
      //   }
      // }

      std::vector<Material> reverseLayers(this->layers());
      std::ranges::reverse(reverseLayers);

      Model model = this->model();
      for (const auto& other : model.getConcreteModelObjects<Construction>()) {
        if (std::ranges::equal(reverseLayers, other.layers(), [](const Material& a, const Material& b) { return a.handle() == b.handle(); })) {
          return other;
        }
      }

      // TODO: this should also copy (and modify) standards information object

      // no match, make one
      Construction result(model);
      result.setName(this->name().get() + " Reversed");
      result.setLayers(reverseLayers);

      return result;
    }

  }  // namespace detail

}  // namespace epmodel
}  // namespace openstudio
