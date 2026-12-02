#ifndef EPMODEL_PYTHON_SUBMODULES_I
#define EPMODEL_PYTHON_SUBMODULES_I

#ifdef SWIGPYTHON
  %pythoncode %{
    from openstudioepmodelresourceobject import *
    from openstudioepmodelparentobject import *
    from openstudioepmodelairflownetworklinkage import *
    from openstudioepmodelairflownetworknode import *
    from openstudioepmodelavailabilitymanager import *
    from openstudioepmodelexteriorloadinstance import *
    from openstudioepmodelschedulebase import *
    from openstudioepmodelschedule import *
    from openstudioepmodelspaceload import *
    from openstudioepmodelspaceloadinstance import *
    from openstudioepmodelmaterial import *
    from openstudioepmodelfenestrationmaterial import *
    from openstudioepmodelgaslayer import *
    from openstudioepmodelshadingmaterial import *
    from openstudioepmodelopaquematerial import *
    from openstudioepmodelmodelpartitionmaterial import *
    from openstudioepmodelthermostat import *
    from openstudioepmodelsizingperiod import *
    from openstudioepmodelconstructionbase import *
    from openstudioepmodellayeredconstruction import *
    from openstudioepmodelinverter import *
    from openstudioepmodelelectricalstorage import *
    from openstudioepmodelplanarsurface import *
    from openstudioepmodelgenerator import *
    from openstudioepmodelphotovoltaicperformance import *
    from openstudioepmodelglazing import *
    from openstudioepmodelplanarsurfacegroup import *
    from openstudioepmodelcurve import *
    from openstudioepmodelhvaccomponent import *
    from openstudioepmodelscheduleinterval import *
    from openstudioepmodelstraightcomponent import *
    from openstudioepmodelloop import *
    from openstudioepmodelmodelobject import *
    # After modelobject: PlantEquipmentOperationSchemes' Model.getPlantEquipmentOperationSchemes(handle) clashes with
    # PlantEquipmentOperationScheme's plural getter, and the last loaded wins. Keep the plural one.
    from openstudioepmodelplantequipmentoperationscheme import *
    from openstudioepmodelwatertoaircomponent import *
    from openstudioepmodelzonehvaccomponent import *
    from openstudioepmodelwatertowatercomponent import *
    from openstudioepmodelairtoaircomponent import *
    from openstudioepmodelmixer import *
    from openstudioepmodelsplitter import *
    from openstudioepmodelsetpointmanager import *
  %}
#endif

#endif
