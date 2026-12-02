/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_ENERGYMANAGEMENTSYSTEMSUBROUTINE_IMPL_HPP
#define EPMODEL_ENERGYMANAGEMENTSYSTEMSUBROUTINE_IMPL_HPP

#include "ModelObject_Impl.hpp"

#include <string>
#include <vector>

namespace openstudio {
namespace epmodel {

  class EnergyManagementSystemMeteredOutputVariable;

  namespace detail {

    class EPMODEL_API EnergyManagementSystemSubroutine_Impl : public ModelObject_Impl
    {
     public:
      using ModelObject_Impl::ModelObject_Impl;
      virtual ~EnergyManagementSystemSubroutine_Impl() override = default;

      std::string body() const;
      bool setBody(const std::string& body);
      bool resetBody();

      std::vector<std::string> lines() const;
      bool addLine(const std::string& line);
      bool setLines(const std::vector<std::string>& lines);

      std::vector<EnergyManagementSystemMeteredOutputVariable> energyManagementSystemMeteredOutputVariables() const;
    };

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio

#endif
