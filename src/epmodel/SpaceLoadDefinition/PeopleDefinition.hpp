/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_PEOPLEDEFINITION_HPP
#define EPMODEL_PEOPLEDEFINITION_HPP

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
    class PeopleDefinition_Impl;
  }

  /** \brief Defines the number of people, heat gain fractions, CO2 generation rate, and thermal comfort models of occupants,
   *  shared by one or more PeopleInstance objects.
   *
   * \par EnergyPlus object
   * \epobject{group-internal-gains-people-lights-other.html#peopledefinition,People:Definition}
   *
   * \par Important behavior
   * Setting a number of people, people per floor area, or floor area per person also selects the matching number of
   * people calculation method and clears the other two values. Loading fills a blank value for the selected method with
   * zero. EnergyPlus stores the thermal comfort model types in seven fixed fields; EPModel presents the non-blank ones as
   * a list, and setting or erasing one packs them into the leading fields.
   *
   * \par OpenStudio Model API
   * The corresponding OpenStudio Model class is <code>openstudio::model::PeopleDefinition</code>.
   * <b>Changed:</b> at most seven thermal comfort model types can be set, since EnergyPlus has seven fields for them.
   * <b>Not yet available:</b> the life-cycle cost, EMS actuator, and EMS internal variable methods.
   *
   * \par Known limitations
   * No known EPModel-specific limitations.
   */
  class EPMODEL_API PeopleDefinition : public SpaceLoadDefinition
  {
   public:
    explicit PeopleDefinition(const Model& model);

    virtual ~PeopleDefinition() override = default;
    PeopleDefinition(const PeopleDefinition& other) = default;
    PeopleDefinition(PeopleDefinition&& other) = default;
    PeopleDefinition& operator=(const PeopleDefinition&) = default;
    PeopleDefinition& operator=(PeopleDefinition&&) = default;

    static IddObjectType iddObjectType();

    static std::vector<std::string> numberofPeopleCalculationMethodValues();

    static std::vector<std::string> meanRadiantTemperatureCalculationTypeValues();

    static std::vector<std::string> thermalComfortModelTypeValues();

    std::string numberofPeopleCalculationMethod() const;
    /** If method is a valid number of people calculation method, changes this definition to an equivalent number of
     *  people, under the assumption of floorArea (m^2). */
    bool setNumberOfPeopleCalculationMethod(const std::string& method, double floorArea);

    boost::optional<double> numberofPeople() const;
    /** Also sets numberofPeopleCalculationMethod accordingly. */
    bool setNumberofPeople(double numberofPeople);

    boost::optional<double> peopleperSpaceFloorArea() const;
    /** Also sets numberofPeopleCalculationMethod accordingly. */
    bool setPeopleperSpaceFloorArea(double peopleperSpaceFloorArea);

    boost::optional<double> spaceFloorAreaperPerson() const;
    /** Also sets numberofPeopleCalculationMethod accordingly. */
    bool setSpaceFloorAreaperPerson(double spaceFloorAreaperPerson);

    double fractionRadiant() const;
    bool setFractionRadiant(double fractionRadiant);

    /** Returns boost::none when autocalculated. */
    boost::optional<double> sensibleHeatFraction() const;
    bool isSensibleHeatFractionDefaulted() const;
    bool isSensibleHeatFractionAutocalculated() const;
    bool setSensibleHeatFraction(double sensibleHeatFraction);
    void resetSensibleHeatFraction();
    void autocalculateSensibleHeatFraction();

    double carbonDioxideGenerationRate() const;
    bool isCarbonDioxideGenerationRateDefaulted() const;
    bool setCarbonDioxideGenerationRate(double carbonDioxideGenerationRate);
    void resetCarbonDioxideGenerationRate();

    bool enableASHRAE55ComfortWarnings() const;
    bool isEnableASHRAE55ComfortWarningsDefaulted() const;
    bool setEnableASHRAE55ComfortWarnings(bool enableASHRAE55ComfortWarnings);
    void resetEnableASHRAE55ComfortWarnings();

    std::string meanRadiantTemperatureCalculationType() const;
    bool isMeanRadiantTemperatureCalculationTypeDefaulted() const;
    bool setMeanRadiantTemperatureCalculationType(const std::string& meanRadiantTemperatureCalculationType);
    void resetMeanRadiantTemperatureCalculationType();

    /** Returns the i-th (0-based) thermal comfort model type, if any. */
    boost::optional<std::string> getThermalComfortModelType(int i) const;
    int numThermalComfortModelTypes() const;
    /** Fails if seven thermal comfort model types are already set. */
    bool pushThermalComfortModelType(const std::string& thermalComfortModelType);
    /** Sets the i-th (0-based) thermal comfort model type. If i is numThermalComfortModelTypes(), pushes it instead. */
    bool setThermalComfortModelType(int i, const std::string& thermalComfortModelType);
    /** Removes the i-th (0-based) thermal comfort model type, shifting the following ones down. */
    bool eraseThermalComfortModelType(int i);

    /** Returns the number of people represented by this definition, assuming floorArea (m^2). */
    double getNumberOfPeople(double floorArea) const;

    /** Returns the people/m^2 represented by this definition, assuming floorArea (m^2). */
    double getPeoplePerFloorArea(double floorArea) const;

    /** Returns the m^2/person represented by this definition, assuming floorArea (m^2). */
    double getFloorAreaPerPerson(double floorArea) const;

   protected:
    using ImplType = detail::PeopleDefinition_Impl;

    friend class Model;
    friend class openstudio::IdfObject;
    friend class openstudio::detail::IdfObject_Impl;

    explicit PeopleDefinition(std::shared_ptr<detail::PeopleDefinition_Impl> impl);
  };

}  // namespace epmodel
}  // namespace openstudio

#endif
