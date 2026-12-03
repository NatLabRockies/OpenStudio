/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "Glazing/ThermochromicGlazing.hpp"
#include "Glazing/ThermochromicGlazing_Impl.hpp"

#include "Model.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/idd/IddEnums.hxx>

namespace openstudio {
namespace epmodel {

  namespace detail {

    const std::vector<std::string>& ThermochromicGlazing_Impl::outputVariableNames() const {
      // TODO: Technically, this is not on this object, but on the Glazed Surface that uses the Construction that references this ThermochromicGlazing
      // Add it to SubSurface?
      static const std::vector<std::string> result{"Surface Window Thermochromic Layer Temperature",
                                                   "Surface Window Thermochromic Layer Property Specification Temperature"};
      return result;
    }

  }  // namespace detail

  ThermochromicGlazing::ThermochromicGlazing(const Model& model) : Glazing(ThermochromicGlazing::iddObjectType(), model) {
    OS_ASSERT(getImpl<detail::ThermochromicGlazing_Impl>());
  }

  ThermochromicGlazing::ThermochromicGlazing(std::shared_ptr<detail::ThermochromicGlazing_Impl> impl) : Glazing(std::move(impl)) {}

  IddObjectType ThermochromicGlazing::iddObjectType() {
    return IddObjectType::WindowMaterial_GlazingGroup_Thermochromic;
  }

}  // namespace epmodel
}  // namespace openstudio
