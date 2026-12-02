/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_SPACELOADDEFINITION_HPP
#define EPMODEL_SPACELOADDEFINITION_HPP

#include "EPModelAPI.hpp"
#include "ResourceObject/ResourceObject.hpp"

#include <memory>
#include <vector>

namespace openstudio {
namespace epmodel {

  class SpaceLoadInstance;

  namespace detail {
    class SpaceLoadDefinition_Impl;
  }

  /** \brief Base class for the physical characteristics of an internal gain, shared by one or more SpaceLoadInstance objects.
   *
   * \par EnergyPlus object
   * There is no single EnergyPlus object. This class represents the internal-gain <code>*:Definition</code> family, such as
   * \epobject{group-internal-gains-people-lights-other.html#electricequipmentdefinition,ElectricEquipment:Definition}.
   *
   * \par Important behavior
   * Removing a definition also removes every instance that references it, because EnergyPlus requires each instance to
   * reference a definition.
   *
   * \par OpenStudio Model API
   * The corresponding OpenStudio Model class is <code>openstudio::model::SpaceLoadDefinition</code>.
   * <b>Not yet available:</b> <code>floorArea()</code> and <code>quantity()</code>.
   *
   * \par Known limitations
   * No known EPModel-specific limitations.
   */
  class EPMODEL_API SpaceLoadDefinition : public ResourceObject
  {
   public:
    virtual ~SpaceLoadDefinition() override = default;
    SpaceLoadDefinition(const SpaceLoadDefinition& other) = default;
    SpaceLoadDefinition(SpaceLoadDefinition&& other) = default;
    SpaceLoadDefinition& operator=(const SpaceLoadDefinition&) = default;
    SpaceLoadDefinition& operator=(SpaceLoadDefinition&&) = default;

    /** Returns all instances of this definition. */
    std::vector<SpaceLoadInstance> instances() const;

   protected:
    using ImplType = detail::SpaceLoadDefinition_Impl;

    friend class Model;
    friend class openstudio::IdfObject;
    friend class openstudio::detail::IdfObject_Impl;

    SpaceLoadDefinition(IddObjectType type, const Model& model);
    explicit SpaceLoadDefinition(std::shared_ptr<ImplType> impl);
  };

}  // namespace epmodel
}  // namespace openstudio

#endif
