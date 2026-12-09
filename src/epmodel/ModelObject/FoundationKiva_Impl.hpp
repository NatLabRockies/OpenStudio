/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_FOUNDATIONKIVA_IMPL_HPP
#define EPMODEL_FOUNDATIONKIVA_IMPL_HPP

#include "ModelObject_Impl.hpp"

#include <vector>

namespace openstudio {
namespace epmodel {

  class ConstructionBase;
  class CustomBlock;
  class Material;
  class Surface;

  namespace detail {

    class EPMODEL_API FoundationKiva_Impl : public ModelObject_Impl
    {
     public:
      using ModelObject_Impl::ModelObject_Impl;
      virtual ~FoundationKiva_Impl() override = default;

      bool addCustomBlock(const CustomBlock& customBlock);
      bool addCustomBlocks(const std::vector<CustomBlock>& customBlocks);
      bool removeCustomBlock(unsigned groupIndex);
      void removeAllCustomBlocks();
      std::vector<CustomBlock> customBlocks() const;
      unsigned int numberofCustomBlocks() const;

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

     private:
      REGISTER_LOGGER("openstudio.epmodel.FoundationKiva");
    };

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio

#endif
