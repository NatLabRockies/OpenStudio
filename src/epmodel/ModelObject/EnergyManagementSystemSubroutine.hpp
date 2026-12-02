/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef EPMODEL_ENERGYMANAGEMENTSYSTEMSUBROUTINE_HPP
#define EPMODEL_ENERGYMANAGEMENTSYSTEMSUBROUTINE_HPP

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
    class EnergyManagementSystemSubroutine_Impl;
  }

  /** \brief Represents <code>EnergyManagementSystem:Subroutine</code>.
   *
   * \par EnergyPlus object
   * \epobject{group-energy-management-system-ems.html#energymanagementsystemsubroutine,EnergyManagementSystem:Subroutine}
   *
   * \par Important behavior
   * Each subroutine line is one extensible field. <code>addLine()</code> and <code>setBody()</code> remove carriage
   * returns, line feeds and commas, trim surrounding whitespace, and keep the text after <code>!</code> as the field
   * comment. <code>lines()</code> and <code>body()</code> return each line with its comment and a trailing newline.
   *
   * \par OpenStudio Model API
   * The corresponding OpenStudio Model class is <code>openstudio::model::EnergyManagementSystemSubroutine</code>.
   * **Not yet available:** <code>referencedObjects()</code> and <code>invalidReferencedObjects()</code>. In OpenStudio
   * Model these find the object handles written into subroutine lines; EPModel subroutine lines name EMS objects instead of
   * holding handles.
   *
   * \par Known limitations
   * EMS objects named in the subroutine lines are stored as text and do not follow renames.
   * <code>energyManagementSystemMeteredOutputVariables()</code> matches metered output variables by this subroutine's
   * name, so it does not follow renames either.
   */
  class EPMODEL_API EnergyManagementSystemSubroutine : public ModelObject
  {
   public:
    explicit EnergyManagementSystemSubroutine(const Model& model);

    virtual ~EnergyManagementSystemSubroutine() override = default;
    EnergyManagementSystemSubroutine(const EnergyManagementSystemSubroutine& other) = default;
    EnergyManagementSystemSubroutine(EnergyManagementSystemSubroutine&& other) = default;
    EnergyManagementSystemSubroutine& operator=(const EnergyManagementSystemSubroutine&) = default;
    EnergyManagementSystemSubroutine& operator=(EnergyManagementSystemSubroutine&&) = default;

    static IddObjectType iddObjectType();

    /** @name Subroutine body accessors */
    //@{
    /** Returns all subroutine lines, each with its comment if any, terminated by a newline. */
    std::string body() const;
    /** Replaces the subroutine with the lines of body. Blank lines are skipped. Returns false if body is empty or no line
     *  could be stored. */
    bool setBody(const std::string& body);
    /** Removes all subroutine lines. Returns true if there were lines to remove. */
    bool resetBody();
    //@}

    /** @name Subroutine line accessors */
    //@{
    /** Returns each subroutine line, with its comment if any, terminated by a newline. */
    std::vector<std::string> lines() const;
    /** Appends one subroutine line. Returns false if the line could not be stored. */
    bool addLine(const std::string& line);
    /** Replaces all subroutine lines. Returns false if lines is empty or a line could not be stored. */
    bool setLines(const std::vector<std::string>& lines);
    //@}

    /** Returns the metered output variables whose EMS Program or Subroutine Name is this subroutine's name. */
    std::vector<EnergyManagementSystemMeteredOutputVariable> energyManagementSystemMeteredOutputVariables() const;

   protected:
    using ImplType = detail::EnergyManagementSystemSubroutine_Impl;

    friend class Model;
    friend class openstudio::IdfObject;
    friend class openstudio::detail::IdfObject_Impl;

    explicit EnergyManagementSystemSubroutine(std::shared_ptr<detail::EnergyManagementSystemSubroutine_Impl> impl);
  };

}  // namespace epmodel
}  // namespace openstudio

#endif
