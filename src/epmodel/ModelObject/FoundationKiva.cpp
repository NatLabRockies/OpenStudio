/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "FoundationKiva.hpp"
#include "FoundationKiva_Impl.hpp"

#include "Model.hpp"
#include "ConstructionBase/ConstructionBase.hpp"
#include "ConstructionBase/ConstructionBase_Impl.hpp"
#include "Material/Material_Impl.hpp"
#include "PlanarSurface/Surface.hpp"
#include "PlanarSurface/Surface_Impl.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/core/Logger.hpp>
#include <utilities/idd/Foundation_Kiva_FieldEnums.hxx>
#include <utilities/idd/IddEnums.hxx>
#include <utilities/idf/WorkspaceExtensibleGroup.hpp>

namespace openstudio {
namespace epmodel {

  CustomBlock::CustomBlock(const Material& material, double depth, double xPosition, double zPosition)
    : m_material(material), m_depth(depth), m_xPosition(xPosition), m_zPosition(zPosition) {
    if (m_depth < 0) {
      LOG_FREE_AND_THROW("openstudio.epmodel.CustomBlock", "Unable to create custom block, depth of " << m_depth << " less than 0");
    }
  }

  Material CustomBlock::material() const {
    return m_material;
  }

  double CustomBlock::depth() const {
    return m_depth;
  }

  double CustomBlock::xPosition() const {
    return m_xPosition;
  }

  double CustomBlock::zPosition() const {
    return m_zPosition;
  }

  std::ostream& operator<<(std::ostream& out, const CustomBlock& customBlock) {
    out << "material name=" << customBlock.material().nameString() << ", depth=" << customBlock.depth()
        << ", x position=" << customBlock.xPosition() << ", z position=" << customBlock.zPosition();
    return out;
  }

  FoundationKiva::FoundationKiva(const Model& model) : ModelObject(FoundationKiva::iddObjectType(), model) {}

  FoundationKiva::FoundationKiva(std::shared_ptr<detail::FoundationKiva_Impl> impl) : ModelObject(std::move(impl)) {}

  IddObjectType FoundationKiva::iddObjectType() {
    return IddObjectType::Foundation_Kiva;
  }

  bool FoundationKiva::addCustomBlock(const CustomBlock& customBlock) {
    return getImpl<detail::FoundationKiva_Impl>()->addCustomBlock(customBlock);
  }

  bool FoundationKiva::addCustomBlock(const Material& material, double depth, double xPosition, double zPosition) {
    return getImpl<detail::FoundationKiva_Impl>()->addCustomBlock(CustomBlock(material, depth, xPosition, zPosition));
  }

  bool FoundationKiva::addCustomBlocks(const std::vector<CustomBlock>& customBlocks) {
    return getImpl<detail::FoundationKiva_Impl>()->addCustomBlocks(customBlocks);
  }

  void FoundationKiva::removeCustomBlock(int groupIndex) {
    getImpl<detail::FoundationKiva_Impl>()->removeCustomBlock(groupIndex);
  }

  void FoundationKiva::removeAllCustomBlocks() {
    getImpl<detail::FoundationKiva_Impl>()->removeAllCustomBlocks();
  }

  std::vector<CustomBlock> FoundationKiva::customBlocks() const {
    return getImpl<detail::FoundationKiva_Impl>()->customBlocks();
  }

  unsigned int FoundationKiva::numberofCustomBlocks() const {
    return getImpl<detail::FoundationKiva_Impl>()->numberofCustomBlocks();
  }

  std::vector<Surface> FoundationKiva::surfaces() const {
    return getImpl<detail::FoundationKiva_Impl>()->surfaces();
  }

  boost::optional<double> FoundationKiva::initialIndoorAirTemperature() {
    return getImpl<detail::FoundationKiva_Impl>()->initialIndoorAirTemperature();
  }

  bool FoundationKiva::setInitialIndoorAirTemperature(double initialIndoorAirTemperature) {
    return getImpl<detail::FoundationKiva_Impl>()->setInitialIndoorAirTemperature(initialIndoorAirTemperature);
  }

  boost::optional<Material> FoundationKiva::interiorHorizontalInsulationMaterial() const {
    return getImpl<detail::FoundationKiva_Impl>()->interiorHorizontalInsulationMaterial();
  }

  bool FoundationKiva::setInteriorHorizontalInsulationMaterial(const Material& material) {
    return getImpl<detail::FoundationKiva_Impl>()->setInteriorHorizontalInsulationMaterial(material);
  }

  void FoundationKiva::resetInteriorHorizontalInsulationMaterial() {
    getImpl<detail::FoundationKiva_Impl>()->resetInteriorHorizontalInsulationMaterial();
  }

  double FoundationKiva::interiorHorizontalInsulationDepth() const {
    return getImpl<detail::FoundationKiva_Impl>()->interiorHorizontalInsulationDepth();
  }

  bool FoundationKiva::isInteriorHorizontalInsulationDepthDefaulted() const {
    return getImpl<detail::FoundationKiva_Impl>()->isInteriorHorizontalInsulationDepthDefaulted();
  }

  bool FoundationKiva::setInteriorHorizontalInsulationDepth(double interiorHorizontalInsulationDepth) {
    return getImpl<detail::FoundationKiva_Impl>()->setInteriorHorizontalInsulationDepth(interiorHorizontalInsulationDepth);
  }

  void FoundationKiva::resetInteriorHorizontalInsulationDepth() {
    getImpl<detail::FoundationKiva_Impl>()->resetInteriorHorizontalInsulationDepth();
  }

  boost::optional<double> FoundationKiva::interiorHorizontalInsulationWidth() {
    return getImpl<detail::FoundationKiva_Impl>()->interiorHorizontalInsulationWidth();
  }

  bool FoundationKiva::setInteriorHorizontalInsulationWidth(double interiorHorizontalInsulationWidth) {
    return getImpl<detail::FoundationKiva_Impl>()->setInteriorHorizontalInsulationWidth(interiorHorizontalInsulationWidth);
  }

  boost::optional<Material> FoundationKiva::interiorVerticalInsulationMaterial() const {
    return getImpl<detail::FoundationKiva_Impl>()->interiorVerticalInsulationMaterial();
  }

  bool FoundationKiva::setInteriorVerticalInsulationMaterial(const Material& material) {
    return getImpl<detail::FoundationKiva_Impl>()->setInteriorVerticalInsulationMaterial(material);
  }

  void FoundationKiva::resetInteriorVerticalInsulationMaterial() {
    getImpl<detail::FoundationKiva_Impl>()->resetInteriorVerticalInsulationMaterial();
  }

  boost::optional<double> FoundationKiva::interiorVerticalInsulationDepth() {
    return getImpl<detail::FoundationKiva_Impl>()->interiorVerticalInsulationDepth();
  }

  bool FoundationKiva::setInteriorVerticalInsulationDepth(double interiorVerticalInsulationDepth) {
    return getImpl<detail::FoundationKiva_Impl>()->setInteriorVerticalInsulationDepth(interiorVerticalInsulationDepth);
  }

  boost::optional<Material> FoundationKiva::exteriorHorizontalInsulationMaterial() const {
    return getImpl<detail::FoundationKiva_Impl>()->exteriorHorizontalInsulationMaterial();
  }

  bool FoundationKiva::setExteriorHorizontalInsulationMaterial(const Material& material) {
    return getImpl<detail::FoundationKiva_Impl>()->setExteriorHorizontalInsulationMaterial(material);
  }

  void FoundationKiva::resetExteriorHorizontalInsulationMaterial() {
    getImpl<detail::FoundationKiva_Impl>()->resetExteriorHorizontalInsulationMaterial();
  }

  boost::optional<double> FoundationKiva::exteriorHorizontalInsulationDepth() {
    return getImpl<detail::FoundationKiva_Impl>()->exteriorHorizontalInsulationDepth();
  }

  bool FoundationKiva::setExteriorHorizontalInsulationDepth(double exteriorHorizontalInsulationDepth) {
    return getImpl<detail::FoundationKiva_Impl>()->setExteriorHorizontalInsulationDepth(exteriorHorizontalInsulationDepth);
  }

  double FoundationKiva::exteriorHorizontalInsulationWidth() const {
    return getImpl<detail::FoundationKiva_Impl>()->exteriorHorizontalInsulationWidth();
  }

  bool FoundationKiva::isExteriorHorizontalInsulationWidthDefaulted() const {
    return getImpl<detail::FoundationKiva_Impl>()->isExteriorHorizontalInsulationWidthDefaulted();
  }

  bool FoundationKiva::setExteriorHorizontalInsulationWidth(double exteriorHorizontalInsulationWidth) {
    return getImpl<detail::FoundationKiva_Impl>()->setExteriorHorizontalInsulationWidth(exteriorHorizontalInsulationWidth);
  }

  void FoundationKiva::resetExteriorHorizontalInsulationWidth() {
    getImpl<detail::FoundationKiva_Impl>()->resetExteriorHorizontalInsulationWidth();
  }

  boost::optional<Material> FoundationKiva::exteriorVerticalInsulationMaterial() const {
    return getImpl<detail::FoundationKiva_Impl>()->exteriorVerticalInsulationMaterial();
  }

  bool FoundationKiva::setExteriorVerticalInsulationMaterial(const Material& material) {
    return getImpl<detail::FoundationKiva_Impl>()->setExteriorVerticalInsulationMaterial(material);
  }

  void FoundationKiva::resetExteriorVerticalInsulationMaterial() {
    getImpl<detail::FoundationKiva_Impl>()->resetExteriorVerticalInsulationMaterial();
  }

  boost::optional<double> FoundationKiva::exteriorVerticalInsulationDepth() {
    return getImpl<detail::FoundationKiva_Impl>()->exteriorVerticalInsulationDepth();
  }

  bool FoundationKiva::setExteriorVerticalInsulationDepth(double exteriorVerticalInsulationDepth) {
    return getImpl<detail::FoundationKiva_Impl>()->setExteriorVerticalInsulationDepth(exteriorVerticalInsulationDepth);
  }

  double FoundationKiva::wallHeightAboveGrade() const {
    return getImpl<detail::FoundationKiva_Impl>()->wallHeightAboveGrade();
  }

  bool FoundationKiva::isWallHeightAboveGradeDefaulted() const {
    return getImpl<detail::FoundationKiva_Impl>()->isWallHeightAboveGradeDefaulted();
  }

  bool FoundationKiva::setWallHeightAboveGrade(double wallHeightAboveGrade) {
    return getImpl<detail::FoundationKiva_Impl>()->setWallHeightAboveGrade(wallHeightAboveGrade);
  }

  void FoundationKiva::resetWallHeightAboveGrade() {
    getImpl<detail::FoundationKiva_Impl>()->resetWallHeightAboveGrade();
  }

  double FoundationKiva::wallDepthBelowSlab() const {
    return getImpl<detail::FoundationKiva_Impl>()->wallDepthBelowSlab();
  }

  bool FoundationKiva::isWallDepthBelowSlabDefaulted() const {
    return getImpl<detail::FoundationKiva_Impl>()->isWallDepthBelowSlabDefaulted();
  }

  bool FoundationKiva::setWallDepthBelowSlab(double wallDepthBelowSlab) {
    return getImpl<detail::FoundationKiva_Impl>()->setWallDepthBelowSlab(wallDepthBelowSlab);
  }

  void FoundationKiva::resetWallDepthBelowSlab() {
    getImpl<detail::FoundationKiva_Impl>()->resetWallDepthBelowSlab();
  }

  boost::optional<ConstructionBase> FoundationKiva::footingWallConstruction() const {
    return getImpl<detail::FoundationKiva_Impl>()->footingWallConstruction();
  }

  bool FoundationKiva::setFootingWallConstruction(const ConstructionBase& construction) {
    return getImpl<detail::FoundationKiva_Impl>()->setFootingWallConstruction(construction);
  }

  void FoundationKiva::resetFootingWallConstruction() {
    getImpl<detail::FoundationKiva_Impl>()->resetFootingWallConstruction();
  }

  boost::optional<Material> FoundationKiva::footingMaterial() const {
    return getImpl<detail::FoundationKiva_Impl>()->footingMaterial();
  }

  bool FoundationKiva::setFootingMaterial(const Material& material) {
    return getImpl<detail::FoundationKiva_Impl>()->setFootingMaterial(material);
  }

  void FoundationKiva::resetFootingMaterial() {
    getImpl<detail::FoundationKiva_Impl>()->resetFootingMaterial();
  }

  double FoundationKiva::footingDepth() const {
    return getImpl<detail::FoundationKiva_Impl>()->footingDepth();
  }

  bool FoundationKiva::isFootingDepthDefaulted() const {
    return getImpl<detail::FoundationKiva_Impl>()->isFootingDepthDefaulted();
  }

  bool FoundationKiva::setFootingDepth(double footingDepth) {
    return getImpl<detail::FoundationKiva_Impl>()->setFootingDepth(footingDepth);
  }

  void FoundationKiva::resetFootingDepth() {
    getImpl<detail::FoundationKiva_Impl>()->resetFootingDepth();
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    // Foundation:Kiva allows at most 10 Custom Block extensible rows.
    static constexpr unsigned maxCustomBlocks = 10;

    bool FoundationKiva_Impl::addCustomBlock(const CustomBlock& customBlock) {
      if (numberofCustomBlocks() >= maxCustomBlocks) {
        LOG(Warn, briefDescription() << " already has " << maxCustomBlocks << " custom blocks which is the limit");
        return false;
      }

      auto group = getObject<ModelObject>().pushExtensibleGroup().cast<WorkspaceExtensibleGroup>();
      OS_ASSERT(!group.empty());
      // setPointer fails for a Material from another model, and setDouble for a value the IDD rejects (the depth must be
      // greater than 0). Drop the new row instead of leaving it half written.
      if (!group.setPointer(openstudio::Foundation_KivaExtensibleFields::CustomBlockMaterialName, customBlock.material().handle())) {
        LOG(Warn, "Unable to add a custom block to " << briefDescription() << ": " << customBlock.material().briefDescription()
                                                     << " is not in the same model.");
        getObject<ModelObject>().eraseExtensibleGroup(group.groupIndex());
        return false;
      }
      if (!group.setDouble(openstudio::Foundation_KivaExtensibleFields::CustomBlockDepth, customBlock.depth())
          || !group.setDouble(openstudio::Foundation_KivaExtensibleFields::CustomBlockXPosition, customBlock.xPosition())
          || !group.setDouble(openstudio::Foundation_KivaExtensibleFields::CustomBlockZPosition, customBlock.zPosition())) {
        LOG(Warn, "Unable to add a custom block to " << briefDescription() << ": " << customBlock
                                                     << " is not valid (the depth must be greater than 0).");
        getObject<ModelObject>().eraseExtensibleGroup(group.groupIndex());
        return false;
      }
      return true;
    }

    bool FoundationKiva_Impl::addCustomBlocks(const std::vector<CustomBlock>& customBlocks) {
      const unsigned numBefore = numberofCustomBlocks();
      if (numBefore + customBlocks.size() > maxCustomBlocks) {
        LOG(Warn, briefDescription() << " would have more than the " << maxCustomBlocks << " maximum custom blocks");
        return false;
      }
      for (const CustomBlock& customBlock : customBlocks) {
        if (!addCustomBlock(customBlock)) {
          // All or none: drop the rows this call added
          while (numberofCustomBlocks() > numBefore) {
            getObject<ModelObject>().eraseExtensibleGroup(numberofCustomBlocks() - 1);
          }
          return false;
        }
      }
      return true;
    }

    bool FoundationKiva_Impl::removeCustomBlock(unsigned groupIndex) {
      if (groupIndex >= numberofCustomBlocks()) {
        LOG(Warn, "Unable to remove custom block " << groupIndex << " of " << briefDescription() << ": it has " << numberofCustomBlocks()
                                                   << " custom blocks.");
        return false;
      }
      getObject<ModelObject>().eraseExtensibleGroup(groupIndex);
      return true;
    }

    void FoundationKiva_Impl::removeAllCustomBlocks() {
      getObject<ModelObject>().clearExtensibleGroups();
    }

    std::vector<CustomBlock> FoundationKiva_Impl::customBlocks() const {
      std::vector<CustomBlock> result;
      for (const auto& idfGroup : extensibleGroups()) {
        auto group = idfGroup.cast<WorkspaceExtensibleGroup>();
        boost::optional<WorkspaceObject> target = group.getTarget(openstudio::Foundation_KivaExtensibleFields::CustomBlockMaterialName);
        boost::optional<Material> material = target ? target->optionalCast<Material>() : boost::none;
        boost::optional<double> depth = group.getDouble(openstudio::Foundation_KivaExtensibleFields::CustomBlockDepth);
        boost::optional<double> xPosition = group.getDouble(openstudio::Foundation_KivaExtensibleFields::CustomBlockXPosition);
        boost::optional<double> zPosition = group.getDouble(openstudio::Foundation_KivaExtensibleFields::CustomBlockZPosition);
        // Like Model, skip a row whose material does not resolve or that is missing a number.
        if (material && depth && xPosition && zPosition) {
          result.emplace_back(*material, *depth, *xPosition, *zPosition);
        }
      }
      return result;
    }

    unsigned int FoundationKiva_Impl::numberofCustomBlocks() const {
      return numExtensibleGroups();
    }

    std::vector<Surface> FoundationKiva_Impl::surfaces() const {
      return getObject<ModelObject>().getModelObjectSources<Surface>(Surface::iddObjectType());
    }

    boost::optional<Material> FoundationKiva_Impl::interiorHorizontalInsulationMaterial() const {
      return getObject<ModelObject>().getModelObjectTarget<Material>(openstudio::Foundation_KivaFields::InteriorHorizontalInsulationMaterialName);
    }

    bool FoundationKiva_Impl::setInteriorHorizontalInsulationMaterial(const Material& material) {
      return setPointer(openstudio::Foundation_KivaFields::InteriorHorizontalInsulationMaterialName, material.handle());
    }

    void FoundationKiva_Impl::resetInteriorHorizontalInsulationMaterial() {
      OS_ASSERT(setString(openstudio::Foundation_KivaFields::InteriorHorizontalInsulationMaterialName, ""));
    }

    boost::optional<Material> FoundationKiva_Impl::interiorVerticalInsulationMaterial() const {
      return getObject<ModelObject>().getModelObjectTarget<Material>(openstudio::Foundation_KivaFields::InteriorVerticalInsulationMaterialName);
    }

    bool FoundationKiva_Impl::setInteriorVerticalInsulationMaterial(const Material& material) {
      return setPointer(openstudio::Foundation_KivaFields::InteriorVerticalInsulationMaterialName, material.handle());
    }

    void FoundationKiva_Impl::resetInteriorVerticalInsulationMaterial() {
      OS_ASSERT(setString(openstudio::Foundation_KivaFields::InteriorVerticalInsulationMaterialName, ""));
    }

    boost::optional<Material> FoundationKiva_Impl::exteriorHorizontalInsulationMaterial() const {
      return getObject<ModelObject>().getModelObjectTarget<Material>(openstudio::Foundation_KivaFields::ExteriorHorizontalInsulationMaterialName);
    }

    bool FoundationKiva_Impl::setExteriorHorizontalInsulationMaterial(const Material& material) {
      return setPointer(openstudio::Foundation_KivaFields::ExteriorHorizontalInsulationMaterialName, material.handle());
    }

    void FoundationKiva_Impl::resetExteriorHorizontalInsulationMaterial() {
      OS_ASSERT(setString(openstudio::Foundation_KivaFields::ExteriorHorizontalInsulationMaterialName, ""));
    }

    boost::optional<Material> FoundationKiva_Impl::exteriorVerticalInsulationMaterial() const {
      return getObject<ModelObject>().getModelObjectTarget<Material>(openstudio::Foundation_KivaFields::ExteriorVerticalInsulationMaterialName);
    }

    bool FoundationKiva_Impl::setExteriorVerticalInsulationMaterial(const Material& material) {
      return setPointer(openstudio::Foundation_KivaFields::ExteriorVerticalInsulationMaterialName, material.handle());
    }

    void FoundationKiva_Impl::resetExteriorVerticalInsulationMaterial() {
      OS_ASSERT(setString(openstudio::Foundation_KivaFields::ExteriorVerticalInsulationMaterialName, ""));
    }

    boost::optional<ConstructionBase> FoundationKiva_Impl::footingWallConstruction() const {
      return getObject<ModelObject>().getModelObjectTarget<ConstructionBase>(openstudio::Foundation_KivaFields::FootingWallConstructionName);
    }

    bool FoundationKiva_Impl::setFootingWallConstruction(const ConstructionBase& construction) {
      return setPointer(openstudio::Foundation_KivaFields::FootingWallConstructionName, construction.handle());
    }

    void FoundationKiva_Impl::resetFootingWallConstruction() {
      OS_ASSERT(setString(openstudio::Foundation_KivaFields::FootingWallConstructionName, ""));
    }

    boost::optional<Material> FoundationKiva_Impl::footingMaterial() const {
      return getObject<ModelObject>().getModelObjectTarget<Material>(openstudio::Foundation_KivaFields::FootingMaterialName);
    }

    bool FoundationKiva_Impl::setFootingMaterial(const Material& material) {
      return setPointer(openstudio::Foundation_KivaFields::FootingMaterialName, material.handle());
    }

    void FoundationKiva_Impl::resetFootingMaterial() {
      OS_ASSERT(setString(openstudio::Foundation_KivaFields::FootingMaterialName, ""));
    }

    boost::optional<double> FoundationKiva_Impl::initialIndoorAirTemperature() {
      return getDouble(openstudio::Foundation_KivaFields::InitialIndoorAirTemperature);
    }

    bool FoundationKiva_Impl::setInitialIndoorAirTemperature(double initialIndoorAirTemperature) {
      const bool result = setDouble(openstudio::Foundation_KivaFields::InitialIndoorAirTemperature, initialIndoorAirTemperature);
      OS_ASSERT(result);
      return result;
    }

    double FoundationKiva_Impl::interiorHorizontalInsulationDepth() const {
      const auto value = getDouble(openstudio::Foundation_KivaFields::InteriorHorizontalInsulationDepth, true);
      OS_ASSERT(value);
      return *value;
    }

    bool FoundationKiva_Impl::isInteriorHorizontalInsulationDepthDefaulted() const {
      return isEmpty(openstudio::Foundation_KivaFields::InteriorHorizontalInsulationDepth);
    }

    bool FoundationKiva_Impl::setInteriorHorizontalInsulationDepth(double interiorHorizontalInsulationDepth) {
      const bool result = setDouble(openstudio::Foundation_KivaFields::InteriorHorizontalInsulationDepth, interiorHorizontalInsulationDepth);
      OS_ASSERT(result);
      return result;
    }

    void FoundationKiva_Impl::resetInteriorHorizontalInsulationDepth() {
      OS_ASSERT(setString(openstudio::Foundation_KivaFields::InteriorHorizontalInsulationDepth, ""));
    }

    boost::optional<double> FoundationKiva_Impl::interiorHorizontalInsulationWidth() {
      return getDouble(openstudio::Foundation_KivaFields::InteriorHorizontalInsulationWidth);
    }

    bool FoundationKiva_Impl::setInteriorHorizontalInsulationWidth(double interiorHorizontalInsulationWidth) {
      const bool result = setDouble(openstudio::Foundation_KivaFields::InteriorHorizontalInsulationWidth, interiorHorizontalInsulationWidth);
      OS_ASSERT(result);
      return result;
    }

    boost::optional<double> FoundationKiva_Impl::interiorVerticalInsulationDepth() {
      return getDouble(openstudio::Foundation_KivaFields::InteriorVerticalInsulationDepth);
    }

    bool FoundationKiva_Impl::setInteriorVerticalInsulationDepth(double interiorVerticalInsulationDepth) {
      const bool result = setDouble(openstudio::Foundation_KivaFields::InteriorVerticalInsulationDepth, interiorVerticalInsulationDepth);
      OS_ASSERT(result);
      return result;
    }

    boost::optional<double> FoundationKiva_Impl::exteriorHorizontalInsulationDepth() {
      return getDouble(openstudio::Foundation_KivaFields::ExteriorHorizontalInsulationDepth);
    }

    bool FoundationKiva_Impl::setExteriorHorizontalInsulationDepth(double exteriorHorizontalInsulationDepth) {
      const bool result = setDouble(openstudio::Foundation_KivaFields::ExteriorHorizontalInsulationDepth, exteriorHorizontalInsulationDepth);
      OS_ASSERT(result);
      return result;
    }

    double FoundationKiva_Impl::exteriorHorizontalInsulationWidth() const {
      const auto value = getDouble(openstudio::Foundation_KivaFields::ExteriorHorizontalInsulationWidth, true);
      OS_ASSERT(value);
      return *value;
    }

    bool FoundationKiva_Impl::isExteriorHorizontalInsulationWidthDefaulted() const {
      return isEmpty(openstudio::Foundation_KivaFields::ExteriorHorizontalInsulationWidth);
    }

    bool FoundationKiva_Impl::setExteriorHorizontalInsulationWidth(double exteriorHorizontalInsulationWidth) {
      const bool result = setDouble(openstudio::Foundation_KivaFields::ExteriorHorizontalInsulationWidth, exteriorHorizontalInsulationWidth);
      OS_ASSERT(result);
      return result;
    }

    void FoundationKiva_Impl::resetExteriorHorizontalInsulationWidth() {
      OS_ASSERT(setString(openstudio::Foundation_KivaFields::ExteriorHorizontalInsulationWidth, ""));
    }

    boost::optional<double> FoundationKiva_Impl::exteriorVerticalInsulationDepth() {
      return getDouble(openstudio::Foundation_KivaFields::ExteriorVerticalInsulationDepth);
    }

    bool FoundationKiva_Impl::setExteriorVerticalInsulationDepth(double exteriorVerticalInsulationDepth) {
      const bool result = setDouble(openstudio::Foundation_KivaFields::ExteriorVerticalInsulationDepth, exteriorVerticalInsulationDepth);
      OS_ASSERT(result);
      return result;
    }

    double FoundationKiva_Impl::wallHeightAboveGrade() const {
      const auto value = getDouble(openstudio::Foundation_KivaFields::WallHeightAboveGrade, true);
      OS_ASSERT(value);
      return *value;
    }

    bool FoundationKiva_Impl::isWallHeightAboveGradeDefaulted() const {
      return isEmpty(openstudio::Foundation_KivaFields::WallHeightAboveGrade);
    }

    bool FoundationKiva_Impl::setWallHeightAboveGrade(double wallHeightAboveGrade) {
      const bool result = setDouble(openstudio::Foundation_KivaFields::WallHeightAboveGrade, wallHeightAboveGrade);
      OS_ASSERT(result);
      return result;
    }

    void FoundationKiva_Impl::resetWallHeightAboveGrade() {
      OS_ASSERT(setString(openstudio::Foundation_KivaFields::WallHeightAboveGrade, ""));
    }

    double FoundationKiva_Impl::wallDepthBelowSlab() const {
      const auto value = getDouble(openstudio::Foundation_KivaFields::WallDepthBelowSlab, true);
      OS_ASSERT(value);
      return *value;
    }

    bool FoundationKiva_Impl::isWallDepthBelowSlabDefaulted() const {
      return isEmpty(openstudio::Foundation_KivaFields::WallDepthBelowSlab);
    }

    bool FoundationKiva_Impl::setWallDepthBelowSlab(double wallDepthBelowSlab) {
      const bool result = setDouble(openstudio::Foundation_KivaFields::WallDepthBelowSlab, wallDepthBelowSlab);
      OS_ASSERT(result);
      return result;
    }

    void FoundationKiva_Impl::resetWallDepthBelowSlab() {
      OS_ASSERT(setString(openstudio::Foundation_KivaFields::WallDepthBelowSlab, ""));
    }

    double FoundationKiva_Impl::footingDepth() const {
      const auto value = getDouble(openstudio::Foundation_KivaFields::FootingDepth, true);
      OS_ASSERT(value);
      return *value;
    }

    bool FoundationKiva_Impl::isFootingDepthDefaulted() const {
      return isEmpty(openstudio::Foundation_KivaFields::FootingDepth);
    }

    bool FoundationKiva_Impl::setFootingDepth(double footingDepth) {
      const bool result = setDouble(openstudio::Foundation_KivaFields::FootingDepth, footingDepth);
      OS_ASSERT(result);
      return result;
    }

    void FoundationKiva_Impl::resetFootingDepth() {
      OS_ASSERT(setString(openstudio::Foundation_KivaFields::FootingDepth, ""));
    }

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio
