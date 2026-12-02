/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_ENERGYMANAGEMENTSYSTEMMETEREDOUTPUTVARIABLE_IMPL_HPP
#define EPMODEL_ENERGYMANAGEMENTSYSTEMMETEREDOUTPUTVARIABLE_IMPL_HPP

#include "ModelObject_Impl.hpp"

#include <utilities/data/DataEnums.hpp>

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

    class EPMODEL_API EnergyManagementSystemMeteredOutputVariable_Impl : public ModelObject_Impl
    {
     public:
      using ModelObject_Impl::ModelObject_Impl;
      virtual ~EnergyManagementSystemMeteredOutputVariable_Impl() override = default;

      std::vector<std::string> updateFrequencyValues() const;
      std::vector<std::string> resourceTypeValues() const;
      std::vector<std::string> groupTypeValues() const;
      std::vector<std::string> endUseCategoryValues() const;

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

      std::string updateFrequency() const;
      bool setUpdateFrequency(const std::string& updateFrequency);

      std::string resourceType() const;
      bool setResourceType(const std::string& resourceType);

      std::string groupType() const;
      bool setGroupType(const std::string& groupType);

      std::string endUseCategory() const;
      bool setEndUseCategory(const std::string& endUseCategory);

      std::string endUseSubcategory() const;
      bool setEndUseSubcategory(const std::string& endUseSubcategory);
      void resetEndUseSubcategory();

      std::string units() const;
      bool setUnits(const std::string& units);
      void resetUnits();

      ComponentType componentType() const;
      std::vector<FuelType> coolingFuelTypes() const;
      std::vector<FuelType> heatingFuelTypes() const;
      std::vector<AppGFuelType> appGHeatingFuelTypes() const;

     private:
      // Shared by the three fuel-type methods, as in OpenStudio Model.
      boost::optional<FuelType> fuelTypeFromResourceType() const;
    };

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio

#endif
