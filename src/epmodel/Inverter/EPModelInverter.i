#ifndef EPMODEL_Inverter_I
#define EPMODEL_Inverter_I

#ifdef SWIGPYTHON
  %module openstudioepmodelinverter
#endif

%include <epmodel/EPModel_Common_Include.i>
%import <epmodel/EPModel.i>
%import <epmodel/ParentObject/EPModelParentObject.i>

EPMODELOBJECT_WRAP(Inverter, <epmodel/Inverter/Inverter.hpp>, 0, 0)
EPMODELOBJECT_WRAP(ElectricLoadCenterInverterLookUpTable, <epmodel/Inverter/ElectricLoadCenterInverterLookUpTable.hpp>, 0, 1)
EPMODELOBJECT_WRAP(ElectricLoadCenterInverterPVWatts, <epmodel/Inverter/ElectricLoadCenterInverterPVWatts.hpp>, 0, 1)
EPMODELOBJECT_WRAP(ElectricLoadCenterInverterSimple, <epmodel/Inverter/ElectricLoadCenterInverterSimple.hpp>, 0, 1)

#endif
