/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_SPACEINFILTRATIONEFFECTIVELEAKAGEAREA_IMPL_HPP
#define EPMODEL_SPACEINFILTRATIONEFFECTIVELEAKAGEAREA_IMPL_HPP

#include "SpaceLoad_Impl.hpp"

#include <boost/optional.hpp>
#include <string>

namespace openstudio {
namespace epmodel {

  class Model_Impl;

  namespace detail {

    class EPMODEL_API SpaceInfiltrationEffectiveLeakageArea_Impl : public SpaceLoad_Impl
    {
     public:
      SpaceInfiltrationEffectiveLeakageArea_Impl(const IdfObject& object, Model_Impl* model, bool keepHandle);
      SpaceInfiltrationEffectiveLeakageArea_Impl(const openstudio::detail::WorkspaceObject_Impl& other, Model_Impl* model, bool keepHandle);
      SpaceInfiltrationEffectiveLeakageArea_Impl(const SpaceInfiltrationEffectiveLeakageArea_Impl& other, Model_Impl* model, bool keepHandle);
      virtual ~SpaceInfiltrationEffectiveLeakageArea_Impl() override = default;

      double effectiveAirLeakageArea() const;
      bool setEffectiveAirLeakageArea(double effectiveAirLeakageArea);

      double stackCoefficient() const;
      bool setStackCoefficient(double stackCoefficient);

      double windCoefficient() const;
      bool setWindCoefficient(double windCoefficient);

     protected:
      unsigned parentIndex() const override;

     private:
      REGISTER_LOGGER("openstudio.epmodel.SpaceInfiltrationEffectiveLeakageArea");
    };

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio

#endif
