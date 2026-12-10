/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_ELECTRICLOADCENTERSTORAGECONVERTER_HPP
#define EPMODEL_ELECTRICLOADCENTERSTORAGECONVERTER_HPP

#include "EPModelAPI.hpp"
#include "ParentObject/ParentObject.hpp"

#include <utilities/idd/IddEnums.hxx>

#include <memory>
#include <vector>

namespace openstudio {
namespace epmodel {

  class Curve;
  class ElectricLoadCenterDistribution;
  class Model;
  class Schedule;
  class ThermalZone;

  namespace detail {
    class ElectricLoadCenterStorageConverter_Impl;
  }

/** \brief Defines the conversion efficiency and standby behavior of an electric storage converter.
 *
 * \par EnergyPlus object
 * \epobject{group-electric-load-center-generator.html#electricloadcenterstorageconverter,ElectricLoadCenter:Storage:Converter}
 *
 * \par Important behavior
 * There is no setter for the power conversion efficiency method. <code>setSimpleFixedEfficiency(...)</code> switches it to
 * SimpleFixed and clears the design maximum continuous input power and the efficiency curve.
 * <code>setDesignMaximumContinuousInputPower(...)</code> and <code>setEfficiencyFunctionofPowerCurve(...)</code> switch it to
 * FunctionOfPower and clear the simple fixed efficiency. A new converter uses SimpleFixed with an efficiency of 0.95.
 * <code>electricLoadCenterDistribution()</code> returns the load center only when exactly one load center references the converter.
 *
 * \par OpenStudio Model API
 * The corresponding OpenStudio Model class is <code>openstudio::model::ElectricLoadCenterStorageConverter</code>.
 * No known public API differences.
 *
 * \par Known limitations
 * No known EPModel-specific limitations.
 */
  class EPMODEL_API ElectricLoadCenterStorageConverter : public ParentObject
  {
   public:
    explicit ElectricLoadCenterStorageConverter(const Model& model);

    virtual ~ElectricLoadCenterStorageConverter() override = default;
    ElectricLoadCenterStorageConverter(const ElectricLoadCenterStorageConverter& other) = default;
    ElectricLoadCenterStorageConverter(ElectricLoadCenterStorageConverter&& other) = default;
    ElectricLoadCenterStorageConverter& operator=(const ElectricLoadCenterStorageConverter&) = default;
    ElectricLoadCenterStorageConverter& operator=(ElectricLoadCenterStorageConverter&&) = default;

    static IddObjectType iddObjectType();

    static std::vector<std::string> powerConversionEfficiencyMethodValues();

    boost::optional<ElectricLoadCenterDistribution> electricLoadCenterDistribution() const;

    // availabilitySchedule field; a blank field means always on
    Schedule availabilitySchedule() const;
    bool isAvailabilityScheduleDefaulted() const;
    bool setAvailabilitySchedule(Schedule& schedule);
    void resetAvailabilitySchedule();

    std::string powerConversionEfficiencyMethod() const;

    // simpleFixedEfficiency field
    boost::optional<double> simpleFixedEfficiency() const;
    bool setSimpleFixedEfficiency(double simpleFixedEfficiency);

    // designMaximumContinuousInputPower field
    boost::optional<double> designMaximumContinuousInputPower() const;
    bool setDesignMaximumContinuousInputPower(double designMaximumContinuousInputPower);

    // efficiencyFunctionofPowerCurve field
    boost::optional<Curve> efficiencyFunctionofPowerCurve() const;
    bool setEfficiencyFunctionofPowerCurve(const Curve& efficiencyFunctionofPowerCurve);

    // ancillaryPowerConsumedInStandby field
    double ancillaryPowerConsumedInStandby() const;
    bool isAncillaryPowerConsumedInStandbyDefaulted() const;
    bool setAncillaryPowerConsumedInStandby(double ancillaryPowerConsumedInStandby);
    void resetAncillaryPowerConsumedInStandby();

    // thermalZone field
    boost::optional<ThermalZone> thermalZone() const;
    bool setThermalZone(const ThermalZone& thermalZone);
    void resetThermalZone();

    // radiativeFraction field
    double radiativeFraction() const;
    bool isRadiativeFractionDefaulted() const;
    bool setRadiativeFraction(double radiativeFraction);
    void resetRadiativeFraction();

   protected:
    using ImplType = detail::ElectricLoadCenterStorageConverter_Impl;

    friend class Model;
    friend class openstudio::IdfObject;
    friend class openstudio::detail::IdfObject_Impl;

    explicit ElectricLoadCenterStorageConverter(std::shared_ptr<detail::ElectricLoadCenterStorageConverter_Impl> impl);
  };

}  // namespace epmodel
}  // namespace openstudio

#endif
