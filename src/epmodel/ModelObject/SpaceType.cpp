/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "SpaceType.hpp"
#include "SpaceType_Impl.hpp"

#include "Model.hpp"

namespace openstudio {
namespace epmodel {

  // SpaceType_Impl is the registered Impl for IddObjectType::SpaceList, see Model.cpp.
  SpaceType::SpaceType(const Model& model) : SpaceList(model) {
    // Name it like Model's SpaceType instead of the IDD-derived "Space List"
    setName(model.nextName("Space Type", true));
  }

  SpaceType::SpaceType(std::shared_ptr<detail::SpaceType_Impl> impl) : SpaceList(std::move(impl)) {}

}  // namespace epmodel
}  // namespace openstudio
