/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_HOTWATEREQUIPMENTDEFINITION_HPP
#define EPMODEL_HOTWATEREQUIPMENTDEFINITION_HPP

#include "EPModelAPI.hpp"
#include "SpaceLoadDefinition.hpp"

#include <utilities/idd/IddEnums.hxx>

#include <boost/optional.hpp>

#include <memory>
#include <string>
#include <vector>

namespace openstudio {
namespace epmodel {

  class Model;

  namespace detail {
    class HotWaterEquipmentDefinition_Impl;
  }

  /** \brief Defines the design level and heat gain fractions of hot water equipment, shared by one or more HotWaterEquipmentInstance objects.
   *
   * \par EnergyPlus object
   * \epobject{group-internal-gains-people-lights-other.html#hotwaterequipmentdefinition,HotWaterEquipment:Definition}
   *
   * \par Important behavior
   * Setting a design level, a power per floor area, or a power per person also selects the matching design level calculation
   * method and clears the other two values. Loading fills a blank value for the selected method with zero.
   * The EnergyPlus <code>Power/Area</code> and <code>Power/Person</code> methods are treated as <code>Watts/Area</code> and
   * <code>Watts/Person</code>; <code>designLevelCalculationMethod()</code> returns the stored key as is.
   *
   * \par OpenStudio Model API
   * The corresponding OpenStudio Model class is <code>openstudio::model::HotWaterEquipmentDefinition</code>.
   * <b>Not yet available:</b> the life-cycle cost, EMS actuator, and EMS internal variable methods.
   *
   * \par Known limitations
   * No known EPModel-specific limitations.
   */
  class EPMODEL_API HotWaterEquipmentDefinition : public SpaceLoadDefinition
  {
   public:
    explicit HotWaterEquipmentDefinition(const Model& model);

    virtual ~HotWaterEquipmentDefinition() override = default;
    HotWaterEquipmentDefinition(const HotWaterEquipmentDefinition& other) = default;
    HotWaterEquipmentDefinition(HotWaterEquipmentDefinition&& other) = default;
    HotWaterEquipmentDefinition& operator=(const HotWaterEquipmentDefinition&) = default;
    HotWaterEquipmentDefinition& operator=(HotWaterEquipmentDefinition&&) = default;

    static IddObjectType iddObjectType();

    static std::vector<std::string> validDesignLevelCalculationMethodValues();

    std::string designLevelCalculationMethod() const;
    /** If method is a valid design level calculation method, changes this definition to an equivalent power level, under
     *  the assumptions of floorArea (m^2) and numPeople. */
    bool setDesignLevelCalculationMethod(const std::string& method, double floorArea, double numPeople);

    boost::optional<double> designLevel() const;
    /** Also sets designLevelCalculationMethod accordingly. */
    bool setDesignLevel(double designLevel);

    boost::optional<double> wattsperSpaceFloorArea() const;
    /** Also sets designLevelCalculationMethod accordingly. */
    bool setWattsperSpaceFloorArea(double wattsperSpaceFloorArea);

    boost::optional<double> wattsperPerson() const;
    /** Also sets designLevelCalculationMethod accordingly. */
    bool setWattsperPerson(double wattsperPerson);

    double fractionLatent() const;
    bool isFractionLatentDefaulted() const;
    bool setFractionLatent(double fractionLatent);
    void resetFractionLatent();

    double fractionRadiant() const;
    bool isFractionRadiantDefaulted() const;
    bool setFractionRadiant(double fractionRadiant);
    void resetFractionRadiant();

    double fractionLost() const;
    bool isFractionLostDefaulted() const;
    bool setFractionLost(double fractionLost);
    void resetFractionLost();

    /** Returns the design level represented by this definition, assuming floorArea (m^2) and numPeople. */
    double getDesignLevel(double floorArea, double numPeople) const;

    /** Returns the watts/m^2 represented by this definition, assuming floorArea (m^2) and numPeople. */
    double getPowerPerFloorArea(double floorArea, double numPeople) const;

    /** Returns the watts/person represented by this definition, assuming floorArea (m^2) and numPeople. */
    double getPowerPerPerson(double floorArea, double numPeople) const;

   protected:
    using ImplType = detail::HotWaterEquipmentDefinition_Impl;

    friend class Model;
    friend class openstudio::IdfObject;
    friend class openstudio::detail::IdfObject_Impl;

    explicit HotWaterEquipmentDefinition(std::shared_ptr<detail::HotWaterEquipmentDefinition_Impl> impl);
  };

}  // namespace epmodel
}  // namespace openstudio

#endif
