/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_AVAILABILITYMANAGERHIGHTEMPERATURETURNOFF_IMPL_HPP
#define EPMODEL_AVAILABILITYMANAGERHIGHTEMPERATURETURNOFF_IMPL_HPP

#include "ModelObject_Impl.hpp"

namespace openstudio {
namespace epmodel {

  namespace detail {

    class EPMODEL_API AvailabilityManagerHighTemperatureTurnOff_Impl : public ModelObject_Impl
    {
     public:
      using ModelObject_Impl::ModelObject_Impl;
      virtual ~AvailabilityManagerHighTemperatureTurnOff_Impl() override = default;

      const std::vector<std::string>& outputVariableNames() const override;

      /** @name Temperature Accessors */
      //@{
      double temperature() const;
      bool setTemperature(double temperature);
      //@}
    };

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio

#endif
