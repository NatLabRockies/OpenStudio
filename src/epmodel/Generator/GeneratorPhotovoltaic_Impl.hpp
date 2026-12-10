/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_GENERATORPHOTOVOLTAIC_IMPL_HPP
#define EPMODEL_GENERATORPHOTOVOLTAIC_IMPL_HPP

#include "Generator/Generator_Impl.hpp"

#include <vector>

namespace openstudio {
namespace epmodel {

  class PlanarSurface;

  namespace detail {

    class EPMODEL_API GeneratorPhotovoltaic_Impl : public Generator_Impl
    {
     public:
      using Generator_Impl::Generator_Impl;
      virtual ~GeneratorPhotovoltaic_Impl() override = default;

      std::string heatTransferIntegrationMode() const;
      bool isHeatTransferIntegrationModeDefaulted() const;
      bool setHeatTransferIntegrationMode(const std::string& heatTransferIntegrationMode);
      void resetHeatTransferIntegrationMode();

      double numberOfModulesInParallel() const;
      bool isNumberOfModulesInParallelDefaulted() const;
      bool setNumberOfModulesInParallel(double numberOfModulesInParallel);
      void resetNumberOfModulesInParallel();

      double numberOfModulesInSeries() const;
      bool isNumberOfModulesInSeriesDefaulted() const;
      bool setNumberOfModulesInSeries(double numberOfModulesInSeries);
      void resetNumberOfModulesInSeries();

      boost::optional<PlanarSurface> surface() const;
      // Only a Surface is accepted
      bool setSurface(const PlanarSurface& surface);
      void resetSurface();

      std::vector<std::string> heatTransferIntegrationModeValues() const;
    };

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio

#endif
