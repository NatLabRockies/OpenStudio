/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_ENERGYMANAGEMENTSYSTEMACTUATOR_HPP
#define EPMODEL_ENERGYMANAGEMENTSYSTEMACTUATOR_HPP

#include "EPModelAPI.hpp"
#include "ModelObject.hpp"

#include <utilities/idd/IddEnums.hxx>

#include <memory>

namespace openstudio {
namespace epmodel {

  class Model;

  namespace detail {
    class EnergyManagementSystemActuator_Impl;
  }

  /** \brief Represents <code>EnergyManagementSystem:Actuator</code>.
   *
   * \par EnergyPlus object
   * \epobject{group-energy-management-system-ems.html#energymanagementsystemactuator,EnergyManagementSystem:Actuator}
   *
   * \par OpenStudio Model API
   * The corresponding OpenStudio Model class is <code>openstudio::model::EnergyManagementSystemActuator</code>.
   * **Not yet available:** <code>zoneOrSpace()</code>, <code>thermalZone()</code>, <code>space()</code>,
   * <code>setThermalZone()</code>, <code>setSpace()</code>, <code>resetZoneOrSpace()</code> and the deprecated
   * <code>zoneName()</code> and <code>resetZoneName()</code>. In OpenStudio Model these choose which zone or space
   * instance of a space load to actuate, and the forward translator turns that choice into the instance's EnergyPlus
   * name. EPModel has no such translation step, so the actuator names the load object itself.
   * **Added:** the <code>EnergyManagementSystemActuator(model)</code> constructor, which leaves the component, type
   * and control type empty.
   *
   * \par Known limitations
   * The actuated component is stored by name, as EnergyPlus requires, so it does not follow renames of the component.
   * <code>actuatedComponent()</code> returns an object with that name, which may be the wrong object if objects of
   * different types share the name.
   */
  class EPMODEL_API EnergyManagementSystemActuator : public ModelObject
  {
   public:
    explicit EnergyManagementSystemActuator(const ModelObject& actuatedComponent, const std::string& actuatedComponentType,
                                            const std::string& actuatedComponentControlType);

    explicit EnergyManagementSystemActuator(const Model& model);

    virtual ~EnergyManagementSystemActuator() override = default;
    EnergyManagementSystemActuator(const EnergyManagementSystemActuator& other) = default;
    EnergyManagementSystemActuator(EnergyManagementSystemActuator&& other) = default;
    EnergyManagementSystemActuator& operator=(const EnergyManagementSystemActuator&) = default;
    EnergyManagementSystemActuator& operator=(EnergyManagementSystemActuator&&) = default;

    static IddObjectType iddObjectType();
    boost::optional<ModelObject> actuatedComponent() const;
    bool setActuatedComponent(const ModelObject& actuatedComponent);

    std::string actuatedComponentControlType() const;
    bool setActuatedComponentControlType(const std::string& actuatedComponentControlType);

    std::string actuatedComponentType() const;
    bool setActuatedComponentType(const std::string& actuatedComponentType);

   protected:
    using ImplType = detail::EnergyManagementSystemActuator_Impl;

    friend class Model;
    friend class openstudio::IdfObject;
    friend class openstudio::detail::IdfObject_Impl;

    explicit EnergyManagementSystemActuator(std::shared_ptr<detail::EnergyManagementSystemActuator_Impl> impl);
  };

}  // namespace epmodel
}  // namespace openstudio

#endif
