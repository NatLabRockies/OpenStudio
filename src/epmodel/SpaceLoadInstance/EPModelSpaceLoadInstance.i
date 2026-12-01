#ifndef EPMODEL_SpaceLoadInstance_I
#define EPMODEL_SpaceLoadInstance_I

#ifdef SWIGPYTHON
  %module openstudioepmodelspaceloadinstance
#endif

%include <epmodel/EPModel_Common_Include.i>
%import <epmodel/EPModel.i>
%import <epmodel/SpaceLoad/EPModelSpaceLoad.i>

EPMODELOBJECT_WRAP(SpaceLoadInstance, <epmodel/SpaceLoadInstance/SpaceLoadInstance.hpp>, 0, 0)
EPMODELOBJECT_WRAP(SpaceLoadDefinition, <epmodel/SpaceLoadDefinition/SpaceLoadDefinition.hpp>, 0, 0)

EPMODELOBJECT_WRAP(ElectricEquipmentDefinition, <epmodel/SpaceLoadDefinition/ElectricEquipmentDefinition.hpp>, 0, 1)
EPMODELOBJECT_WRAP(ElectricEquipmentInstance, <epmodel/SpaceLoadInstance/ElectricEquipmentInstance.hpp>, 0, 1)

EPMODELOBJECT_WRAP(ElectricEquipmentITEAirCooledDefinition, <epmodel/SpaceLoadDefinition/ElectricEquipmentITEAirCooledDefinition.hpp>, 0, 1)
EPMODELOBJECT_WRAP(ElectricEquipmentITEAirCooledInstance, <epmodel/SpaceLoadInstance/ElectricEquipmentITEAirCooledInstance.hpp>, 0, 1)

EPMODELOBJECT_WRAP(GasEquipmentDefinition, <epmodel/SpaceLoadDefinition/GasEquipmentDefinition.hpp>, 0, 1)
EPMODELOBJECT_WRAP(GasEquipmentInstance, <epmodel/SpaceLoadInstance/GasEquipmentInstance.hpp>, 0, 1)

EPMODELOBJECT_WRAP(HotWaterEquipmentDefinition, <epmodel/SpaceLoadDefinition/HotWaterEquipmentDefinition.hpp>, 0, 1)
EPMODELOBJECT_WRAP(HotWaterEquipmentInstance, <epmodel/SpaceLoadInstance/HotWaterEquipmentInstance.hpp>, 0, 1)

EPMODELOBJECT_WRAP(LightsDefinition, <epmodel/SpaceLoadDefinition/LightsDefinition.hpp>, 0, 1)
EPMODELOBJECT_WRAP(LightsInstance, <epmodel/SpaceLoadInstance/LightsInstance.hpp>, 0, 1)

EPMODELOBJECT_WRAP(OtherEquipmentDefinition, <epmodel/SpaceLoadDefinition/OtherEquipmentDefinition.hpp>, 0, 1)
EPMODELOBJECT_WRAP(OtherEquipmentInstance, <epmodel/SpaceLoadInstance/OtherEquipmentInstance.hpp>, 0, 1)

EPMODELOBJECT_WRAP(PeopleDefinition, <epmodel/SpaceLoadDefinition/PeopleDefinition.hpp>, 0, 1)
EPMODELOBJECT_WRAP(PeopleInstance, <epmodel/SpaceLoadInstance/PeopleInstance.hpp>, 0, 1)

EPMODELOBJECT_WRAP(SteamEquipmentDefinition, <epmodel/SpaceLoadDefinition/SteamEquipmentDefinition.hpp>, 0, 1)
EPMODELOBJECT_WRAP(SteamEquipmentInstance, <epmodel/SpaceLoadInstance/SteamEquipmentInstance.hpp>, 0, 1)

EPMODELOBJECT_WRAP(WaterUseEquipment, <epmodel/SpaceLoadInstance/WaterUseEquipment.hpp>, 0, 1)

#endif
