/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_ENERGYMANAGEMENTSYSTEMTRENDVARIABLE_IMPL_HPP
#define EPMODEL_ENERGYMANAGEMENTSYSTEMTRENDVARIABLE_IMPL_HPP

#include "ModelObject_Impl.hpp"

#include <boost/optional.hpp>

namespace openstudio {
namespace epmodel {

  class EnergyManagementSystemActuator;
  class EnergyManagementSystemSensor;
  class EnergyManagementSystemGlobalVariable;
  class EnergyManagementSystemTrendVariable;
  class EnergyManagementSystemInternalVariable;
  class EnergyManagementSystemCurveOrTableIndexVariable;
  class EnergyManagementSystemConstructionIndexVariable;

  namespace detail {

    class EPMODEL_API EnergyManagementSystemTrendVariable_Impl : public ModelObject_Impl
    {
     public:
      using ModelObject_Impl::ModelObject_Impl;
      virtual ~EnergyManagementSystemTrendVariable_Impl() override = default;

      std::string emsVariableName() const;
      boost::optional<ModelObject> emsVariableObject() const;
      boost::optional<EnergyManagementSystemActuator> emsActuator() const;
      boost::optional<EnergyManagementSystemSensor> emsSensor() const;
      boost::optional<EnergyManagementSystemGlobalVariable> emsGlobalVariable() const;
      boost::optional<EnergyManagementSystemTrendVariable> emsTrendVariable() const;
      boost::optional<EnergyManagementSystemInternalVariable> emsInternalVariable() const;
      boost::optional<EnergyManagementSystemCurveOrTableIndexVariable> emsCurveOrTableIndexVariable() const;
      boost::optional<EnergyManagementSystemConstructionIndexVariable> emsConstructionIndexVariable() const;
      bool setEMSVariableName(const std::string& eMSVariableName);
      bool setEMSVariableName(const EnergyManagementSystemActuator& object);
      bool setEMSVariableName(const EnergyManagementSystemSensor& object);
      bool setEMSVariableName(const EnergyManagementSystemGlobalVariable& object);
      bool setEMSVariableName(const EnergyManagementSystemTrendVariable& object);
      bool setEMSVariableName(const EnergyManagementSystemInternalVariable& object);
      bool setEMSVariableName(const EnergyManagementSystemCurveOrTableIndexVariable& object);
      bool setEMSVariableName(const EnergyManagementSystemConstructionIndexVariable& object);

      int numberOfTimestepsToBeLogged() const;
      bool setNumberOfTimestepsToBeLogged(int numberofTimestepstobeLogged);
    };

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio

#endif
