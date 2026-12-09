/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_EXAMPLEMODEL_HPP
#define EPMODEL_EXAMPLEMODEL_HPP

#include "EPModelAPI.hpp"

namespace openstudio {

namespace epmodel {
  class Model;

  /// Returns an example model useful for testing.
  EPMODEL_API Model exampleModel();

  /// Adds example model objects to an existing model.
  EPMODEL_API void addExampleModelObjects(Model& model);

  EPMODEL_API void addExampleSchedules(Model& model);

  EPMODEL_API void addExampleConstructions(Model& model);

}  // namespace epmodel
}  // namespace openstudio

#endif  // EPMODEL_EXAMPLEMODEL_HPP
