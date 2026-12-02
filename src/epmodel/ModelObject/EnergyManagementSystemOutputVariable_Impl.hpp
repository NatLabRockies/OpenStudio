/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_ENERGYMANAGEMENTSYSTEMOUTPUTVARIABLE_IMPL_HPP
#define EPMODEL_ENERGYMANAGEMENTSYSTEMOUTPUTVARIABLE_IMPL_HPP

#include "ModelObject_Impl.hpp"

#include <boost/optional.hpp>

#include <vector>

namespace openstudio {
namespace epmodel {

  class EnergyManagementSystemActuator;
  class EnergyManagementSystemSensor;
  class EnergyManagementSystemGlobalVariable;
  class EnergyManagementSystemTrendVariable;
  class EnergyManagementSystemInternalVariable;
  class EnergyManagementSystemCurveOrTableIndexVariable;
  class EnergyManagementSystemConstructionIndexVariable;
  class EnergyManagementSystemProgram;
  class EnergyManagementSystemSubroutine;

  namespace detail {

    class EPMODEL_API EnergyManagementSystemOutputVariable_Impl : public ModelObject_Impl
    {
     public:
      using ModelObject_Impl::ModelObject_Impl;
      virtual ~EnergyManagementSystemOutputVariable_Impl() override = default;

      std::vector<std::string> typeOfDataInVariableValues() const;
      std::vector<std::string> updateFrequencyValues() const;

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

      std::string emsProgramOrSubroutineName() const;
      boost::optional<EnergyManagementSystemProgram> emsProgram() const;
      boost::optional<EnergyManagementSystemSubroutine> emsSubroutine() const;
      bool setEMSProgramOrSubroutineName(const EnergyManagementSystemProgram& program);
      bool setEMSProgramOrSubroutineName(const EnergyManagementSystemSubroutine& subroutine);
      void resetEMSProgramOrSubroutineName();

      std::string typeOfDataInVariable() const;
      bool setTypeOfDataInVariable(const std::string& typeofDatainVariable);

      std::string updateFrequency() const;
      bool setUpdateFrequency(const std::string& updateFrequency);

      std::string units() const;
      bool setUnits(const std::string& units);
      void resetUnits();
    };

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio

#endif
