/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_HVACTEMPLATES_HPP
#define EPMODEL_HVACTEMPLATES_HPP

#include "EPModelAPI.hpp"
#include <vector>

namespace openstudio {

namespace epmodel {

  class Loop;
  class Model;
  class ThermalZone;

  EPMODEL_API void addSystemType1(Model& model, std::vector<ThermalZone> zones);

  EPMODEL_API void addSystemType2(Model& model, std::vector<ThermalZone> zones);

  EPMODEL_API Loop addSystemType3(Model& model);

  EPMODEL_API Loop addSystemType4(Model& model);

  EPMODEL_API Loop addSystemType5(Model& model);

  EPMODEL_API Loop addSystemType6(Model& model);

  EPMODEL_API Loop addSystemType7(Model& model);

  EPMODEL_API Loop addSystemType8(Model& model);

  EPMODEL_API Loop addSystemType9(Model& model);

  EPMODEL_API Loop addSystemType10(Model& model);

  /** Add an example Service Hot Water (SHW) Loop */
  EPMODEL_API Loop addSHWLoop(Model& model);

}  // namespace epmodel

}  // namespace openstudio

#endif  // EPMODEL_HVACTEMPLATES_HPP
