/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_SPACETYPE_HPP
#define EPMODEL_SPACETYPE_HPP

#include "EPModelAPI.hpp"
#include "SpaceList.hpp"

#include <memory>

namespace openstudio {
namespace epmodel {

  class Model;

  namespace detail {
    class SpaceType_Impl;
  }

  /** \brief A group of spaces sharing loads, backed by an EnergyPlus SpaceList.
   *
   * \par EnergyPlus object
   * \epobject{group-thermal-zone-description-geometry.html#spacelist,SpaceList}. EnergyPlus has no SpaceType object.
   *
   * \par Important behavior
   * Every SpaceList in the model is also a SpaceType: both wrappers share the same object, so a SpaceList created
   * through SpaceList, BuildingStory, or loaded from an IDF casts to SpaceType, and getConcreteModelObjects returns the
   * same objects for both types. A load assigned to a SpaceType applies to each space in the list.
   * A new SpaceType is named "Space Type N" like in Model.
   *
   * \par OpenStudio Model API
   * The corresponding OpenStudio Model class is <code>openstudio::model::SpaceType</code>.
   * <b>Changed:</b> membership is the list of spaces (<code>spaces()</code>, <code>addSpace()</code>) rather than a field
   * on each Space, so a space can belong to several SpaceTypes.
   * <b>Not yet available:</b> default construction and schedule sets, rendering color, standards information, and the
   * load helpers.
   *
   * \par Known limitations
   * TODO: a SpaceType object in EnergyPlus, referenced by the Space "Space Type" field and able to carry a Construction
   * Assignment Set, would make this a real type with one SpaceType per Space.
   */
  class EPMODEL_API SpaceType : public SpaceList
  {
   public:
    explicit SpaceType(const Model& model);

    virtual ~SpaceType() override = default;
    SpaceType(const SpaceType& other) = default;
    SpaceType(SpaceType&& other) = default;
    SpaceType& operator=(const SpaceType&) = default;
    SpaceType& operator=(SpaceType&&) = default;

   protected:
    using ImplType = detail::SpaceType_Impl;

    friend class Model;
    friend class openstudio::IdfObject;
    friend class openstudio::detail::IdfObject_Impl;

    explicit SpaceType(std::shared_ptr<detail::SpaceType_Impl> impl);
  };

}  // namespace epmodel
}  // namespace openstudio

#endif
