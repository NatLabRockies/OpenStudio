/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_ELECTRICLOADCENTERTRANSFORMER_HPP
#define EPMODEL_ELECTRICLOADCENTERTRANSFORMER_HPP

#include "EPModelAPI.hpp"
#include "ModelObject.hpp"

#include <utilities/idd/IddEnums.hxx>

#include <memory>
#include <vector>

namespace openstudio {
namespace epmodel {

  class Model;
  class Schedule;
  class ThermalZone;

  namespace detail {
    class ElectricLoadCenterTransformer_Impl;
  }

  /** \brief Represents <code>ElectricLoadCenter:Transformer</code>.
   *
   * \par EnergyPlus object
   * \epobject{group-electric-load-center-generator.html#electricloadcentertransformer,ElectricLoadCenter:Transformer}
   *
   * \par Important behavior
   * <code>setMeter(...)</code> inserts a meter at the given index, like Model; it does not replace the meter already there.
   *
   * \par OpenStudio Model API
   * The corresponding OpenStudio Model class is <code>openstudio::model::ElectricLoadCenterTransformer</code>.
   *
   * - <b>Changed:</b> Like Model, the constructor sets the transformer usage to PowerOutToGrid, the rated capacity to
   *   15000 W, the performance input method to NominalEfficiency, and an always-on availability schedule. The schedule
   *   is the model's shared <code>alwaysOnDiscreteSchedule()</code>; Model creates a new "Always On" compact schedule
   *   for each transformer.
   *
   * \par Known limitations
   * No known EPModel-specific limitations.
   */
  class EPMODEL_API ElectricLoadCenterTransformer : public ModelObject
  {
   public:
    explicit ElectricLoadCenterTransformer(const Model& model);

    virtual ~ElectricLoadCenterTransformer() override = default;
    ElectricLoadCenterTransformer(const ElectricLoadCenterTransformer& other) = default;
    ElectricLoadCenterTransformer(ElectricLoadCenterTransformer&& other) = default;
    ElectricLoadCenterTransformer& operator=(const ElectricLoadCenterTransformer&) = default;
    ElectricLoadCenterTransformer& operator=(ElectricLoadCenterTransformer&&) = default;

    static IddObjectType iddObjectType();

    static std::vector<std::string> transformerUsageValues();
    static std::vector<std::string> phaseValues();
    static std::vector<std::string> conductorMaterialValues();
    static std::vector<std::string> performanceInputMethodValues();

    boost::optional<Schedule> availabilitySchedule() const;
    bool setAvailabilitySchedule(Schedule& schedule);
    void resetAvailabilitySchedule();

    std::string transformerUsage() const;
    bool isTransformerUsageDefaulted() const;
    bool setTransformerUsage(const std::string& transformerUsage);
    void resetTransformerUsage();

    boost::optional<ThermalZone> zone() const;
    bool setZone(const ThermalZone& thermalZone);
    void resetZone();

    double radiativeFraction() const;
    bool isRadiativeFractionDefaulted() const;
    bool setRadiativeFraction(double radiativeFraction);
    void resetRadiativeFraction();

    boost::optional<double> ratedCapacity() const;
    bool setRatedCapacity(double ratedCapacity);
    void resetRatedCapacity();

    std::string phase() const;
    bool isPhaseDefaulted() const;
    bool setPhase(const std::string& phase);
    void resetPhase();

    std::string conductorMaterial() const;
    bool isConductorMaterialDefaulted() const;
    bool setConductorMaterial(const std::string& conductorMaterial);
    void resetConductorMaterial();

    double fullLoadTemperatureRise() const;
    bool isFullLoadTemperatureRiseDefaulted() const;
    bool setFullLoadTemperatureRise(double fullLoadTemperatureRise);
    void resetFullLoadTemperatureRise();

    double fractionofEddyCurrentLosses() const;
    bool isFractionofEddyCurrentLossesDefaulted() const;
    bool setFractionofEddyCurrentLosses(double fractionofEddyCurrentLosses);
    void resetFractionofEddyCurrentLosses();

    std::string performanceInputMethod() const;
    bool isPerformanceInputMethodDefaulted() const;
    bool setPerformanceInputMethod(const std::string& performanceInputMethod);
    void resetPerformanceInputMethod();

    boost::optional<double> ratedNoLoadLoss() const;
    bool setRatedNoLoadLoss(double ratedNoLoadLoss);
    void resetRatedNoLoadLoss();

    boost::optional<double> ratedLoadLoss() const;
    bool setRatedLoadLoss(double ratedLoadLoss);
    void resetRatedLoadLoss();

    double nameplateEfficiency() const;
    bool isNameplateEfficiencyDefaulted() const;
    bool setNameplateEfficiency(double nameplateEfficiency);
    void resetNameplateEfficiency();

    double perUnitLoadforNameplateEfficiency() const;
    bool isPerUnitLoadforNameplateEfficiencyDefaulted() const;
    bool setPerUnitLoadforNameplateEfficiency(double perUnitLoadforNameplateEfficiency);
    void resetPerUnitLoadforNameplateEfficiency();

    double referenceTemperatureforNameplateEfficiency() const;
    bool isReferenceTemperatureforNameplateEfficiencyDefaulted() const;
    bool setReferenceTemperatureforNameplateEfficiency(double referenceTemperatureforNameplateEfficiency);
    void resetReferenceTemperatureforNameplateEfficiency();

    boost::optional<double> perUnitLoadforMaximumEfficiency() const;
    bool setPerUnitLoadforMaximumEfficiency(double perUnitLoadforMaximumEfficiency);
    void resetPerUnitLoadforMaximumEfficiency();

    bool considerTransformerLossforUtilityCost() const;
    bool isConsiderTransformerLossforUtilityCostDefaulted() const;
    bool setConsiderTransformerLossforUtilityCost(bool considerTransformerLossforUtilityCost);
    void resetConsiderTransformerLossforUtilityCost();

    // Meter N Name extensible fields
    std::vector<std::string> meters() const;
    boost::optional<std::string> getMeter(unsigned index) const;
    bool addMeter(const std::string& meterName);
    // Inserts the meter at index, which may equal the number of meters
    bool setMeter(const std::string& meterName, unsigned index);
    bool eraseMeter(unsigned index);
    void eraseMeters();

   protected:
    using ImplType = detail::ElectricLoadCenterTransformer_Impl;

    friend class Model;
    friend class openstudio::IdfObject;
    friend class openstudio::detail::IdfObject_Impl;

    explicit ElectricLoadCenterTransformer(std::shared_ptr<detail::ElectricLoadCenterTransformer_Impl> impl);
  };

}  // namespace epmodel
}  // namespace openstudio

#endif
