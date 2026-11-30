#ifndef EPMODEL_Loop_I
#define EPMODEL_Loop_I

#ifdef SWIGPYTHON
  %module openstudioepmodelloop
#endif

%include <epmodel/EPModel_Common_Include.i>
%import <epmodel/EPModel.i>
%import <epmodel/ParentObject/EPModelParentObject.i>
%import <epmodel/HVACComponent/EPModelHVACComponent.i>
%import <epmodel/StraightComponent/EPModelStraightComponent.i>

// std::vector<T> for types wrapped in submodules this one does not %import. Without a local %template, SWIG mangles
// it with the default std::allocator<T> argument (swig/swig#3553), so it never merges with the owning submodule's
// vector: methods return an opaque pointer, and the stray type can shadow TVector in SWIG's by-name lookup.
EPMODELOBJECT_TEMPLATES(AvailabilityManager, 0)

%{
  #include <epmodel/Loop/AirLoopHVAC_Impl.hpp>
%}

EPMODELOBJECT_WRAP(Loop, <epmodel/Loop/Loop.hpp>, 0, 0)
EPMODELOBJECT_WRAP(AirLoopHVAC, <epmodel/Loop/AirLoopHVAC.hpp>, 0, 1)
EPMODELOBJECT_WRAP(PlantLoop, <epmodel/Loop/PlantLoop.hpp>, 0, 1)

// Free functions adding template HVAC systems, see model/'s ModelHVAC.i. They live here because they return Loop and take ThermalZone (imported from HVACComponent)
%{
  #include <epmodel/HVACTemplates.hpp>
%}
%include <epmodel/HVACTemplates.hpp>

#endif
