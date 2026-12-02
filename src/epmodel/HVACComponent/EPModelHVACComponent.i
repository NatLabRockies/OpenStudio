#ifndef EPMODEL_HVACComponent_I
#define EPMODEL_HVACComponent_I

#ifdef SWIGPYTHON
  %module openstudioepmodelhvaccomponent
#endif

%include <epmodel/EPModel_Common_Include.i>
%import <epmodel/EPModel.i>
%import <epmodel/ParentObject/EPModelParentObject.i>

// std::vector<T> for types wrapped in submodules this one does not %import. Without a local %template, SWIG mangles
// it with the default std::allocator<T> argument (swig/swig#3553), so it never merges with the owning submodule's
// vector: methods return an opaque pointer, and the stray type can shadow TVector in SWIG's by-name lookup.
EPMODELOBJECT_TEMPLATES(ZoneHVACTerminalUnitVariableRefrigerantFlow, 0)

EPMODELOBJECT_WRAP(HVACComponent, <epmodel/HVACComponent/HVACComponent.hpp>, 0, 0)
EPMODELOBJECT_WRAP(AirConditionerVariableRefrigerantFlowFluidTemperatureControl, <epmodel/HVACComponent/AirConditionerVariableRefrigerantFlowFluidTemperatureControl.hpp>, 0, 1)
EPMODELOBJECT_WRAP(AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR, <epmodel/HVACComponent/AirConditionerVariableRefrigerantFlowFluidTemperatureControlHR.hpp>, 0, 1)
EPMODELOBJECT_WRAP(ControllerWaterCoil, <epmodel/HVACComponent/ControllerWaterCoil.hpp>, 0, 1)
EPMODELOBJECT_WRAP(AirLoopHVACOutdoorAirSystem, <epmodel/HVACComponent/AirLoopHVACOutdoorAirSystem.hpp>, 0, 1)
EPMODELOBJECT_WRAP(ThermalZone, <epmodel/HVACComponent/ThermalZone.hpp>, 0, 1)

#endif
