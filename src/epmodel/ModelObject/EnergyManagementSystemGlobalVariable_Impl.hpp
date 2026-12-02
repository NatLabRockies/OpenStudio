/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_ENERGYMANAGEMENTSYSTEMGLOBALVARIABLE_IMPL_HPP
#define EPMODEL_ENERGYMANAGEMENTSYSTEMGLOBALVARIABLE_IMPL_HPP

#include "ModelObject_Impl.hpp"

#include <boost/optional.hpp>

#include <string>

namespace openstudio {
namespace epmodel {

  namespace detail {

    class EPMODEL_API EnergyManagementSystemGlobalVariable_Impl : public ModelObject_Impl
    {
     public:
      using ModelObject_Impl::ModelObject_Impl;
      virtual ~EnergyManagementSystemGlobalVariable_Impl() override = default;

      // EnergyManagementSystem:GlobalVariable has no Name field. Its name is the Erl variable name
      // stored in the first extensible group, which is what OpenStudio Model calls the object's name.
      // IdfObject_Impl::name is not virtual, so this is reached only through the typed wrapper; setName
      // is virtual and is reached through generic wrappers too.
      boost::optional<std::string> name() const;

      using ModelObject_Impl::setName;
      virtual boost::optional<std::string> setName(const std::string& newName, bool checkValidity) override;
    };

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio

#endif
