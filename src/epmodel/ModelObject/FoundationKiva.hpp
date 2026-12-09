/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_FOUNDATIONKIVA_HPP
#define EPMODEL_FOUNDATIONKIVA_HPP

#include "EPModelAPI.hpp"
#include "ModelObject.hpp"
#include "Material/Material.hpp"

#include <memory>
#include <ostream>
#include <vector>

namespace openstudio {
namespace epmodel {

  class ConstructionBase;
  class Model;
  class Surface;

  namespace detail {
    class FoundationKiva_Impl;
  }

  /** \brief A custom block of material in a Kiva foundation.
   *
   * \par EnergyPlus object
   * There is no standalone EnergyPlus object. A CustomBlock is one <code>Custom Block</code> extensible row of a
   * <code>Foundation:Kiva</code> object, giving its material, depth, X position and Z position. It is a value: changing a
   * foundation's blocks goes through FoundationKiva::addCustomBlock and FoundationKiva::removeCustomBlock.
   *
   * \par OpenStudio Model API
   * The corresponding OpenStudio Model class is <code>openstudio::model::CustomBlock</code>. No known public API differences.
   *
   * \par Known limitations
   * No known EPModel-specific limitations.
   */
  class EPMODEL_API CustomBlock
  {
   public:
    /** Throws if depth is negative. */
    CustomBlock(const Material& material, double depth, double xPosition, double zPosition);

    Material material() const;
    double depth() const;
    double xPosition() const;
    double zPosition() const;

   private:
    Material m_material;
    double m_depth;
    double m_xPosition;
    double m_zPosition;
  };

  EPMODEL_API std::ostream& operator<<(std::ostream& out, const CustomBlock& customBlock);

  /** \brief Represents <code>Foundation:Kiva</code>.
   *
   * \par EnergyPlus object
   * \epobject{group-advanced-surface-concepts.html#foundationkiva,Foundation:Kiva}
   *
   * \par Important behavior
   * A Surface uses a foundation through Surface::setAdjacentFoundation, which sets the Surface's outside boundary
   * condition to <code>Foundation</code>. Each custom block is one extensible row; a foundation has at most 10.
   *
   * \par OpenStudio Model API
   * The corresponding OpenStudio Model class is <code>openstudio::model::FoundationKiva</code>.
   * <b>Changed:</b> <code>addCustomBlock</code> returns false when the Material is not in this model or a value is not
   * valid (such as a depth of 0); Model returns true without adding the row. <code>addCustomBlocks</code> adds none of the
   * blocks if one of them fails; Model adds the others and returns true.
   *
   * \par Known limitations
   * No known EPModel-specific limitations.
   */
  class EPMODEL_API FoundationKiva : public ModelObject
  {
   public:
    explicit FoundationKiva(const Model& model);

    virtual ~FoundationKiva() override = default;
    FoundationKiva(const FoundationKiva& other) = default;
    FoundationKiva(FoundationKiva&& other) = default;
    FoundationKiva& operator=(const FoundationKiva&) = default;
    FoundationKiva& operator=(FoundationKiva&&) = default;

    static IddObjectType iddObjectType();

    /** @name Custom blocks */
    //@{

    /** Adds a custom block as a new extensible row. Returns false if the foundation already has 10 custom blocks. */
    bool addCustomBlock(const CustomBlock& customBlock);
    /** Throws if depth is negative. */
    bool addCustomBlock(const Material& material, double depth, double xPosition, double zPosition);
    /** Adds all the custom blocks, or none of them if that would make more than 10 or one of them fails. */
    bool addCustomBlocks(const std::vector<CustomBlock>& customBlocks);
    void removeCustomBlock(int groupIndex);
    void removeAllCustomBlocks();
    std::vector<CustomBlock> customBlocks() const;
    unsigned int numberofCustomBlocks() const;

    //@}

    /** Returns the surfaces whose outside boundary condition object is this foundation. */
    std::vector<Surface> surfaces() const;

    boost::optional<double> initialIndoorAirTemperature();
    bool setInitialIndoorAirTemperature(double initialIndoorAirTemperature);

    boost::optional<Material> interiorHorizontalInsulationMaterial() const;
    bool setInteriorHorizontalInsulationMaterial(const Material& material);
    void resetInteriorHorizontalInsulationMaterial();

    double interiorHorizontalInsulationDepth() const;
    bool isInteriorHorizontalInsulationDepthDefaulted() const;
    bool setInteriorHorizontalInsulationDepth(double interiorHorizontalInsulationDepth);
    void resetInteriorHorizontalInsulationDepth();

    boost::optional<double> interiorHorizontalInsulationWidth();
    bool setInteriorHorizontalInsulationWidth(double interiorHorizontalInsulationWidth);

    boost::optional<Material> interiorVerticalInsulationMaterial() const;
    bool setInteriorVerticalInsulationMaterial(const Material& material);
    void resetInteriorVerticalInsulationMaterial();

    boost::optional<double> interiorVerticalInsulationDepth();
    bool setInteriorVerticalInsulationDepth(double interiorVerticalInsulationDepth);

    boost::optional<Material> exteriorHorizontalInsulationMaterial() const;
    bool setExteriorHorizontalInsulationMaterial(const Material& material);
    void resetExteriorHorizontalInsulationMaterial();

    boost::optional<double> exteriorHorizontalInsulationDepth();
    bool setExteriorHorizontalInsulationDepth(double exteriorHorizontalInsulationDepth);

    double exteriorHorizontalInsulationWidth() const;
    bool isExteriorHorizontalInsulationWidthDefaulted() const;
    bool setExteriorHorizontalInsulationWidth(double exteriorHorizontalInsulationWidth);
    void resetExteriorHorizontalInsulationWidth();

    boost::optional<Material> exteriorVerticalInsulationMaterial() const;
    bool setExteriorVerticalInsulationMaterial(const Material& material);
    void resetExteriorVerticalInsulationMaterial();

    boost::optional<double> exteriorVerticalInsulationDepth();
    bool setExteriorVerticalInsulationDepth(double exteriorVerticalInsulationDepth);

    double wallHeightAboveGrade() const;
    bool isWallHeightAboveGradeDefaulted() const;
    bool setWallHeightAboveGrade(double wallHeightAboveGrade);
    void resetWallHeightAboveGrade();

    double wallDepthBelowSlab() const;
    bool isWallDepthBelowSlabDefaulted() const;
    bool setWallDepthBelowSlab(double wallDepthBelowSlab);
    void resetWallDepthBelowSlab();

    boost::optional<ConstructionBase> footingWallConstruction() const;
    bool setFootingWallConstruction(const ConstructionBase& construction);
    void resetFootingWallConstruction();

    boost::optional<Material> footingMaterial() const;
    bool setFootingMaterial(const Material& material);
    void resetFootingMaterial();

    double footingDepth() const;
    bool isFootingDepthDefaulted() const;
    bool setFootingDepth(double footingDepth);
    void resetFootingDepth();

   protected:
    using ImplType = detail::FoundationKiva_Impl;

    friend class Model;
    friend class openstudio::IdfObject;
    friend class openstudio::detail::IdfObject_Impl;

    explicit FoundationKiva(std::shared_ptr<detail::FoundationKiva_Impl> impl);
  };

}  // namespace epmodel
}  // namespace openstudio

#endif
