#ifndef EPMODEL_SpaceLoad_I
#define EPMODEL_SpaceLoad_I

#ifdef SWIGPYTHON
  %module openstudioepmodelspaceload
#endif

%include <epmodel/EPModel_Common_Include.i>
%import <epmodel/EPModel.i>

EPMODELOBJECT_WRAP(SpaceLoad, <epmodel/SpaceLoad/SpaceLoad.hpp>, 0, 0)

EPMODELOBJECT_WRAP(SpaceInfiltrationDesignFlowRate, <epmodel/SpaceLoad/SpaceInfiltrationDesignFlowRate.hpp>, 0, 1)
EPMODELOBJECT_WRAP(SpaceInfiltrationFlowCoefficient, <epmodel/SpaceLoad/SpaceInfiltrationFlowCoefficient.hpp>, 0, 1)
EPMODELOBJECT_WRAP(SpaceInfiltrationEffectiveLeakageArea, <epmodel/SpaceLoad/SpaceInfiltrationEffectiveLeakageArea.hpp>, 0, 1)
EPMODELOBJECT_WRAP(ElectricEquipment, <epmodel/SpaceLoad/ElectricEquipment.hpp>, 0, 1)
EPMODELOBJECT_WRAP(ElectricEquipmentITEAirCooled, <epmodel/SpaceLoad/ElectricEquipmentITEAirCooled.hpp>, 0, 1)
EPMODELOBJECT_WRAP(GasEquipment, <epmodel/SpaceLoad/GasEquipment.hpp>, 0, 1)
EPMODELOBJECT_WRAP(HotWaterEquipment, <epmodel/SpaceLoad/HotWaterEquipment.hpp>, 0, 1)
EPMODELOBJECT_WRAP(SteamEquipment, <epmodel/SpaceLoad/SteamEquipment.hpp>, 0, 1)
EPMODELOBJECT_WRAP(OtherEquipment, <epmodel/SpaceLoad/OtherEquipment.hpp>, 0, 1)
EPMODELOBJECT_WRAP(Lights, <epmodel/SpaceLoad/Lights.hpp>, 0, 1)
EPMODELOBJECT_WRAP(People, <epmodel/SpaceLoad/People.hpp>, 0, 1)

#endif
