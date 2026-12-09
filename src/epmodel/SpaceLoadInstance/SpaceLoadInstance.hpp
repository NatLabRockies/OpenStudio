/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_SPACELOADINSTANCE_HPP
#define EPMODEL_SPACELOADINSTANCE_HPP

#include "EPModelAPI.hpp"
#include "SpaceLoad/SpaceLoad.hpp"

#include <memory>

namespace openstudio {
namespace epmodel {

  class SpaceLoadDefinition;

  namespace detail {
    class SpaceLoadInstance_Impl;
  }

  /** \brief Base class for an internal gain placed in a space, whose physical characteristics come from a SpaceLoadDefinition.
   *
   * \par EnergyPlus object
   * There is no single EnergyPlus object. This class represents the internal-gain <code>*:Instance</code> family, such as
   * \epobject{group-internal-gains-people-lights-other.html#electricequipmentinstance,ElectricEquipment:Instance}.
   *
   * \par Important behavior
   * Loading removes an instance whose definition is blank or cannot be resolved, because it has no usable design level.
   * A new instance is named like in Model, without the IDD "Instance" suffix: "Lights 1" for a Lights:Instance.
   *
   * \par OpenStudio Model API
   * The corresponding OpenStudio Model class is <code>openstudio::model::SpaceLoadInstance</code>.
   * <b>Not yet available:</b> <code>floorArea()</code> and <code>quantity()</code>.
   *
   * \par Known limitations
   * See SpaceLoad for parent assignment limitations.
   */
  class EPMODEL_API SpaceLoadInstance : public SpaceLoad
  {
   public:
    virtual ~SpaceLoadInstance() override = default;
    SpaceLoadInstance(const SpaceLoadInstance& other) = default;
    SpaceLoadInstance(SpaceLoadInstance&& other) = default;
    SpaceLoadInstance& operator=(const SpaceLoadInstance&) = default;
    SpaceLoadInstance& operator=(SpaceLoadInstance&&) = default;

    /** Returns the definition of this instance. */
    SpaceLoadDefinition definition() const;

    /** Sets the definition of this instance. Returns false if the definition is not of the matching type. */
    bool setDefinition(const SpaceLoadDefinition& definition);

    /** Ensures that no other instances share this instance's definition. */
    void makeUnique();

    /** Gets the multiplier for this instance, defaults to 1. */
    double multiplier() const;

    /** Returns true if the multiplier is defaulted. */
    bool isMultiplierDefaulted() const;

   protected:
    using ImplType = detail::SpaceLoadInstance_Impl;

    friend class Model;
    friend class openstudio::IdfObject;
    friend class openstudio::detail::IdfObject_Impl;

    SpaceLoadInstance(IddObjectType type, const SpaceLoadDefinition& definition);
    explicit SpaceLoadInstance(std::shared_ptr<ImplType> impl);
  };

}  // namespace epmodel
}  // namespace openstudio

#endif
