#ifndef EPMODEL_ResourceObject_I
#define EPMODEL_ResourceObject_I

#ifdef SWIGPYTHON
  %module openstudioepmodelresourceobject
#endif

%include <epmodel/EPModel_Common_Include.i>
%import <epmodel/EPModel.i>

// std::vector<T> for types wrapped in submodules this one does not %import. Without a local %template, SWIG mangles
// it with the default std::allocator<T> argument (swig/swig#3553), so it never merges with the owning submodule's
// vector: methods return an opaque pointer, and the stray type can shadow TVector in SWIG's by-name lookup.
EPMODELOBJECT_TEMPLATES(TableLookup, 0)

%include <epmodel/ResourceObject/ResourceObject.hpp>

EPMODELOBJECT_WRAP(DesignSpecificationOutdoorAir, <epmodel/ResourceObject/DesignSpecificationOutdoorAir.hpp>, 0, 1)
EPMODELOBJECT_WRAP(ScheduleTypeLimits, <epmodel/ResourceObject/ScheduleTypeLimits.hpp>, 0, 1)
EPMODELOBJECT_WRAP(ScheduleWeek, <epmodel/ResourceObject/ScheduleWeek.hpp>, 0, 1)
EPMODELOBJECT_WRAP(ShadingControl, <epmodel/ResourceObject/ShadingControl.hpp>, 0, 1)
EPMODELOBJECT_WRAP(PythonPluginInstance, <epmodel/ResourceObject/PythonPluginInstance.hpp>, 0, 1)
EPMODELOBJECT_WRAP(PythonPluginSearchPaths, <epmodel/ResourceObject/PythonPluginSearchPaths.hpp>, 1, 1)
EPMODELOBJECT_WRAP(SurfacePropertyOtherSideCoefficients, <epmodel/ResourceObject/SurfacePropertyOtherSideCoefficients.hpp>, 0, 1)
EPMODELOBJECT_WRAP(SurfacePropertyOtherSideConditionsModel, <epmodel/ResourceObject/SurfacePropertyOtherSideConditionsModel.hpp>, 0, 1)
EPMODELOBJECT_WRAP(TableIndependentVariable, <epmodel/ResourceObject/TableIndependentVariable.hpp>, 0, 1)
EPMODELOBJECT_WRAP(WindowPropertyFrameAndDivider, <epmodel/ResourceObject/WindowPropertyFrameAndDivider.hpp>, 0, 1)
EPMODELOBJECT_WRAP(CoilCoolingDXCurveFitPerformance, <epmodel/ResourceObject/CoilCoolingDXCurveFitPerformance.hpp>, 0, 1)
EPMODELOBJECT_WRAP(CoilCoolingDXCurveFitOperatingMode, <epmodel/ResourceObject/CoilCoolingDXCurveFitOperatingMode.hpp>, 0, 1)
EPMODELOBJECT_WRAP(CoilCoolingDXCurveFitSpeed, <epmodel/ResourceObject/CoilCoolingDXCurveFitSpeed.hpp>, 0, 1)
EPMODELOBJECT_WRAP(HeatExchangerDesiccantBalancedFlowPerformanceDataType1, <epmodel/ResourceObject/HeatExchangerDesiccantBalancedFlowPerformanceDataType1.hpp>, 0, 1)
EPMODELOBJECT_WRAP(MaterialPropertyGlazingSpectralData, <epmodel/ResourceObject/MaterialPropertyGlazingSpectralData.hpp>, 0, 1)
EPMODELOBJECT_WRAP(SurfaceConstructionAssignments, <epmodel/ResourceObject/SurfaceConstructionAssignments.hpp>, 0, 1)
EPMODELOBJECT_WRAP(SubSurfaceConstructionAssignments, <epmodel/ResourceObject/SubSurfaceConstructionAssignments.hpp>, 0, 1)
EPMODELOBJECT_WRAP(ConstructionAssignmentSet, <epmodel/ResourceObject/ConstructionAssignmentSet.hpp>, 0, 1)

#endif
