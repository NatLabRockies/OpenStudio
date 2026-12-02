/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#include "EnergyManagementSystemProgram.hpp"
#include "EnergyManagementSystemProgram_Impl.hpp"
#include "EnergyManagementSystemMeteredOutputVariable.hpp"
#include "EnergyManagementSystemMeteredOutputVariable_Impl.hpp"

#include "Model.hpp"

#include <utilities/core/Assert.hpp>
#include <utilities/core/Compare.hpp>
#include <utilities/core/StringHelpers.hpp>
#include <utilities/idd/EnergyManagementSystem_Program_FieldEnums.hxx>
#include <utilities/idd/IddEnums.hxx>
#include <utilities/idf/WorkspaceExtensibleGroup.hpp>

#include <boost/algorithm/string.hpp>

namespace openstudio {
namespace epmodel {

  EnergyManagementSystemProgram::EnergyManagementSystemProgram(const Model& model)
    : ModelObject(EnergyManagementSystemProgram::iddObjectType(), model) {}

  EnergyManagementSystemProgram::EnergyManagementSystemProgram(std::shared_ptr<detail::EnergyManagementSystemProgram_Impl> impl)
    : ModelObject(std::move(impl)) {}

  IddObjectType EnergyManagementSystemProgram::iddObjectType() {
    return IddObjectType::EnergyManagementSystem_Program;
  }

  std::string EnergyManagementSystemProgram::body() const {
    return getImpl<detail::EnergyManagementSystemProgram_Impl>()->body();
  }

  bool EnergyManagementSystemProgram::setBody(const std::string& body) {
    return getImpl<detail::EnergyManagementSystemProgram_Impl>()->setBody(body);
  }

  bool EnergyManagementSystemProgram::resetBody() {
    return getImpl<detail::EnergyManagementSystemProgram_Impl>()->resetBody();
  }

  std::vector<std::string> EnergyManagementSystemProgram::lines() const {
    return getImpl<detail::EnergyManagementSystemProgram_Impl>()->lines();
  }

  bool EnergyManagementSystemProgram::addLine(const std::string& line) {
    return getImpl<detail::EnergyManagementSystemProgram_Impl>()->addLine(line);
  }

  bool EnergyManagementSystemProgram::setLines(const std::vector<std::string>& lines) {
    return getImpl<detail::EnergyManagementSystemProgram_Impl>()->setLines(lines);
  }

  std::vector<EnergyManagementSystemMeteredOutputVariable> EnergyManagementSystemProgram::energyManagementSystemMeteredOutputVariables() const {
    return getImpl<detail::EnergyManagementSystemProgram_Impl>()->energyManagementSystemMeteredOutputVariables();
  }

}  // namespace epmodel
}  // namespace openstudio

namespace openstudio {
namespace epmodel {
  namespace detail {

    std::string EnergyManagementSystemProgram_Impl::body() const {
      std::string result;
      for (const auto& line : lines()) {
        result += line;
      }
      return result;
    }

    bool EnergyManagementSystemProgram_Impl::setBody(const std::string& body) {
      if (body.empty()) {
        return false;
      }
      resetBody();

      // Like OpenStudio Model: split on newlines, keep the text after the first '!' as the field comment, and skip
      // lines that are blank once trimmed. Later '!' sections stay in the comment.
      std::string cleanBody = body;
      boost::erase_all(cleanBody, "\r");
      bool result = false;
      for (const auto& bodyLine : splitString(cleanBody, '\n')) {
        std::vector<std::string> parts = splitString(bodyLine, '!');
        if (parts.empty()) {
          continue;  // a blank line splits into no parts
        }
        boost::trim(parts[0]);
        boost::erase_all(parts[0], ",");
        if (parts[0].empty()) {
          continue;
        }
        auto group = getObject<ModelObject>().pushExtensibleGroup().cast<WorkspaceExtensibleGroup>();
        result = group.setString(openstudio::EnergyManagementSystem_ProgramExtensibleFields::ProgramLine, parts[0]);
        if (!result) {
          return false;
        }
        if (parts.size() > 1) {
          std::string comment = parts[1];
          for (size_t i = 2; i < parts.size(); ++i) {
            comment.append("!" + parts[i]);
          }
          group.setFieldComment(openstudio::EnergyManagementSystem_ProgramExtensibleFields::ProgramLine, comment);
        }
      }
      return result;
    }

    bool EnergyManagementSystemProgram_Impl::resetBody() {
      return !clearExtensibleGroups().empty();
    }

    std::vector<std::string> EnergyManagementSystemProgram_Impl::lines() const {
      std::vector<std::string> result;
      for (const auto& group : extensibleGroups()) {
        const auto line = group.getString(openstudio::EnergyManagementSystem_ProgramExtensibleFields::ProgramLine, true);
        OS_ASSERT(line);
        std::string wholeLine = *line;
        // The stored field comment starts with "! "; drop the space so the comment reads as it was written.
        if (auto comment = group.fieldComment(openstudio::EnergyManagementSystem_ProgramExtensibleFields::ProgramLine, false)) {
          boost::erase_first(*comment, " ");
          if (!comment->empty()) {
            wholeLine += " " + *comment;
          }
        }
        wholeLine += '\n';
        result.push_back(wholeLine);
      }
      return result;
    }

    bool EnergyManagementSystemProgram_Impl::addLine(const std::string& line) {
      // A carriage return, line feed or comma would split the IDF field, so remove them.
      std::string cleanLine = line;
      boost::erase_all(cleanLine, "\r");
      boost::erase_all(cleanLine, "\n");

      auto group = getObject<ModelObject>().pushExtensibleGroup().cast<WorkspaceExtensibleGroup>();

      // Text after the first '!' is the line's comment.
      std::vector<std::string> parts = splitString(cleanLine, '!');
      if (parts.empty()) {
        return false;
      }
      boost::trim(parts[0]);
      boost::erase_all(parts[0], ",");
      const bool result = group.setString(openstudio::EnergyManagementSystem_ProgramExtensibleFields::ProgramLine, parts[0]);
      if (parts.size() > 1) {
        // Like OpenStudio Model, later '!' sections are joined with ", ".
        std::string comment = parts[1];
        for (size_t i = 2; i < parts.size(); ++i) {
          comment.append(", " + parts[i]);
        }
        group.setFieldComment(openstudio::EnergyManagementSystem_ProgramExtensibleFields::ProgramLine, comment);
      }
      return result;
    }

    bool EnergyManagementSystemProgram_Impl::setLines(const std::vector<std::string>& lines) {
      if (lines.empty()) {
        return false;
      }
      resetBody();
      for (const auto& line : lines) {
        if (!addLine(line)) {
          return false;
        }
      }
      return true;
    }

    std::vector<EnergyManagementSystemMeteredOutputVariable> EnergyManagementSystemProgram_Impl::energyManagementSystemMeteredOutputVariables() const {
      // EnergyPlus refers to the program by name; the field is not an object reference.
      std::vector<EnergyManagementSystemMeteredOutputVariable> result;
      const std::string programName = nameString();
      if (programName.empty()) {
        return result;
      }
      for (const auto& variable : model().getConcreteModelObjects<EnergyManagementSystemMeteredOutputVariable>()) {
        if (openstudio::istringEqual(variable.emsProgramOrSubroutineName(), programName)) {
          result.push_back(variable);
        }
      }
      return result;
    }

  }  // namespace detail
}  // namespace epmodel
}  // namespace openstudio
