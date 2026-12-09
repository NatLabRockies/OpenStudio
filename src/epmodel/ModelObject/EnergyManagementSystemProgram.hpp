/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_ENERGYMANAGEMENTSYSTEMPROGRAM_HPP
#define EPMODEL_ENERGYMANAGEMENTSYSTEMPROGRAM_HPP

#include "EPModelAPI.hpp"
#include "ModelObject.hpp"

#include <utilities/idd/IddEnums.hxx>

#include <memory>
#include <string>
#include <vector>

namespace openstudio {
namespace epmodel {

  class Model;
  class EnergyManagementSystemMeteredOutputVariable;

  namespace detail {
    class EnergyManagementSystemProgram_Impl;
  }

  /** \brief Represents <code>EnergyManagementSystem:Program</code>.
   *
   * \par EnergyPlus object
   * \epobject{group-energy-management-system-ems.html#energymanagementsystemprogram,EnergyManagementSystem:Program}
   *
   * \par Important behavior
   * Each program line is one extensible field. <code>addLine()</code> and <code>setBody()</code> remove carriage
   * returns, line feeds and commas, trim surrounding whitespace, and keep the text after <code>!</code> as the field
   * comment. <code>lines()</code> and <code>body()</code> return each line with its comment and a trailing newline.
   *
   * \par OpenStudio Model API
   * The corresponding OpenStudio Model class is <code>openstudio::model::EnergyManagementSystemProgram</code>.
   * **Not yet available:** <code>referencedObjects()</code> and <code>invalidReferencedObjects()</code>. In OpenStudio
   * Model these find the object handles written into program lines; EPModel program lines name EMS objects instead of
   * holding handles.
   *
   * \par Known limitations
   * EMS objects named in the program lines are stored as text and do not follow renames.
   * <code>energyManagementSystemMeteredOutputVariables()</code> matches metered output variables by this program's
   * name, so it does not follow renames either.
   */
  class EPMODEL_API EnergyManagementSystemProgram : public ModelObject
  {
   public:
    explicit EnergyManagementSystemProgram(const Model& model);

    virtual ~EnergyManagementSystemProgram() override = default;
    EnergyManagementSystemProgram(const EnergyManagementSystemProgram& other) = default;
    EnergyManagementSystemProgram(EnergyManagementSystemProgram&& other) = default;
    EnergyManagementSystemProgram& operator=(const EnergyManagementSystemProgram&) = default;
    EnergyManagementSystemProgram& operator=(EnergyManagementSystemProgram&&) = default;

    static IddObjectType iddObjectType();

    /** @name Program body accessors */
    //@{
    /** Returns all program lines, each with its comment if any, terminated by a newline. */
    std::string body() const;
    /** Replaces the program with the lines of body. Blank lines are skipped. Returns false if body is empty or no line
     *  could be stored. */
    bool setBody(const std::string& body);
    /** Removes all program lines. Returns true if there were lines to remove. */
    bool resetBody();
    //@}

    /** @name Program line accessors */
    //@{
    /** Returns each program line, with its comment if any, terminated by a newline. */
    std::vector<std::string> lines() const;
    /** Appends one program line. Returns false if the line could not be stored. */
    bool addLine(const std::string& line);
    /** Replaces all program lines. Returns false if lines is empty or a line could not be stored. */
    bool setLines(const std::vector<std::string>& lines);
    //@}

    /** Returns the metered output variables whose EMS Program or Subroutine Name is this program's name. */
    std::vector<EnergyManagementSystemMeteredOutputVariable> energyManagementSystemMeteredOutputVariables() const;

   protected:
    using ImplType = detail::EnergyManagementSystemProgram_Impl;

    friend class Model;
    friend class openstudio::IdfObject;
    friend class openstudio::detail::IdfObject_Impl;

    explicit EnergyManagementSystemProgram(std::shared_ptr<detail::EnergyManagementSystemProgram_Impl> impl);
  };

}  // namespace epmodel
}  // namespace openstudio

#endif
