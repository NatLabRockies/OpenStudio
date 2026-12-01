/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_SPACELOAD_HPP
#define EPMODEL_SPACELOAD_HPP

#include "EPModelAPI.hpp"
#include "ModelObject/ModelObject.hpp"

#include <boost/optional.hpp>

#include <memory>

namespace openstudio {
namespace epmodel {

  class Space;
  class SpaceType;

  namespace detail {
    class SpaceLoad_Impl;
  }

  /** \brief Base class for an internal gain or airflow load assigned to a space.
   *
   * \par EnergyPlus object
   * There is no single EnergyPlus object. This class represents the loads whose parent is a zone or space reference field,
   * such as <code>Zone or ZoneList or Space or SpaceList Name</code> on \epobject{group-internal-gains-people-lights-other.html#electricequipmentinstance,ElectricEquipment:Instance} and
   * \epobject{group-airflow.html#zoneinfiltrationdesignflowrate,ZoneInfiltration:DesignFlowRate}, or <code>Zone or Space Name</code> on
   * \epobject{group-airflow.html#zoneinfiltrationeffectiveleakagearea,ZoneInfiltration:EffectiveLeakageArea}.
   *
   * \par OpenStudio Model API
   * The corresponding OpenStudio Model class is <code>openstudio::model::SpaceLoad</code>.
   * <b>Changed:</b> <code>space()</code>, <code>setSpace()</code>, and <code>resetSpace()</code> are declared here instead of on
   * <code>SpaceItem</code>, which has no EPModel counterpart.
   * <b>Changed:</b> EPModel's SpaceType is an EnergyPlus SpaceList, so <code>setSpaceType()</code> applies the load to each
   * space listed in it. It fails for objects whose parent field only accepts a zone or space, such as
   * <code>ElectricEquipment:ITE:AirCooled:Instance</code>.
   * <b>Not yet available:</b> <code>hardSize()</code>, <code>hardApplySchedules()</code>, and <code>isAbsolute()</code>.
   *
   * \par Known limitations
   * Depending on the object, EnergyPlus also accepts a Zone or ZoneList as the parent. Such parents are preserved, but
   * <code>space()</code> and <code>spaceType()</code> return none for them. <code>resetSpace()</code> and
   * <code>resetSpaceType()</code> leave the required EnergyPlus parent field blank.
   */
  class EPMODEL_API SpaceLoad : public ModelObject
  {
   public:
    virtual ~SpaceLoad() override = default;
    SpaceLoad(const SpaceLoad& other) = default;
    SpaceLoad(SpaceLoad&& other) = default;
    SpaceLoad& operator=(const SpaceLoad&) = default;
    SpaceLoad& operator=(SpaceLoad&&) = default;

    /** Returns the parent Space, if the parent is a Space. */
    boost::optional<Space> space() const;
    bool setSpace(const Space& space);
    void resetSpace();

    /** Returns the parent SpaceType (an EnergyPlus SpaceList), if the parent is one. */
    boost::optional<SpaceType> spaceType() const;
    /** Replaces the parent with spaceType. Fails if the parent field does not accept a SpaceList. */
    bool setSpaceType(const SpaceType& spaceType);
    void resetSpaceType();

   protected:
    using ImplType = detail::SpaceLoad_Impl;

    friend class Model;
    friend class openstudio::IdfObject;
    friend class openstudio::detail::IdfObject_Impl;

    SpaceLoad(IddObjectType type, const Model& model);
    explicit SpaceLoad(std::shared_ptr<ImplType> impl);
  };

}  // namespace epmodel
}  // namespace openstudio

#endif
