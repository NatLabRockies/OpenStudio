/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
*  See also https://openstudio.net/license
***********************************************************************************************************************/

#ifndef MODEL_MATERIAL_IMPL_HPP
#define MODEL_MATERIAL_IMPL_HPP

#include "ResourceObject_Impl.hpp"

namespace openstudio {
namespace model {

  // forward declaration
  class Material;
  class StandardsInformationMaterial;

  namespace detail {

    /** Effective (defaults resolved) absorptances of the outside and inside faces of a material. */
    struct FaceAbsorptances
    {
      double thermalOutside;
      double solarOutside;
      double visibleOutside;
      double thermalInside;
      double solarInside;
      double visibleInside;

      /** True if both faces have the same absorptances. */
      bool isSymmetric() const {
        return (thermalOutside == thermalInside) && (solarOutside == solarInside) && (visibleOutside == visibleInside);
      }

      /** The same absorptances with the outside and inside faces swapped. */
      FaceAbsorptances reversed() const {
        return FaceAbsorptances{thermalInside, solarInside, visibleInside, thermalOutside, solarOutside, visibleOutside};
      }

      bool operator==(const FaceAbsorptances& other) const {
        return (thermalOutside == other.thermalOutside) && (solarOutside == other.solarOutside) && (visibleOutside == other.visibleOutside)
               && (thermalInside == other.thermalInside) && (solarInside == other.solarInside) && (visibleInside == other.visibleInside);
      }

      bool operator!=(const FaceAbsorptances& other) const {
        return !(*this == other);
      }
    };

    class MODEL_API Material_Impl : public ResourceObject_Impl
    {

     public:
      /** @name Constructors and Destructors */
      //@{

      // Construct completely new object.
      Material_Impl(const IdfObject& idfObject, Model_Impl* model, bool keepHandle);

      // Construct from existing workspace object (typically when Model is being constructed
      // from Workspace).
      Material_Impl(const openstudio::detail::WorkspaceObject_Impl& other, Model_Impl* model, bool keepHandle);

      // Clone copy constructor.
      Material_Impl(const Material_Impl& other, Model_Impl* model, bool keepHandle);

      virtual ~Material_Impl() override = default;

      //@}
      /** @name Getters */
      //@{

      // return any children objects in the hierarchy
      virtual std::vector<ModelObject> children() const override;

      /** Get the thickness of the material. For some materials, 0.0 is always returned. */
      virtual double thickness() const;

      virtual boost::optional<double> getVisibleTransmittance() const = 0;

      virtual boost::optional<double> interiorVisibleAbsorptance() const;

      virtual boost::optional<double> exteriorVisibleAbsorptance() const;

      StandardsInformationMaterial standardsInformation() const;

      /** Returns the absorptances of the two faces, for materials that support distinct inside face absorptances
       *  (Material and Material:NoMass). Returns none for other materials, whose faces are always the same. */
      virtual boost::optional<FaceAbsorptances> faceAbsorptances() const;

      /** Indices of the fields holding the face absorptances, empty if faceAbsorptances returns none. */
      virtual std::vector<unsigned> faceAbsorptanceFieldIndices() const;

      //@}
      /** @name Setters */
      //@{

      /** Set thickness to value (m). For some materials, false is always returned. */
      virtual bool setThickness(double value);

      /** Sets the absorptances of both faces, entering the inside face ones even when equal to the outside face ones.
       *  Returns false for materials that do not support distinct inside face absorptances. */
      virtual bool setFaceAbsorptances(const FaceAbsorptances& faces);

      //@}
      /** @name Reversal */
      //@{

      /** Returns true if both faces have the same absorptances, so that this material is unchanged when the construction it
       *  is in is reversed. Materials without distinct inside face absorptances are always face symmetric. */
      bool isFaceSymmetric() const;

      /** Returns true if other is a distinct material equal to this one turned around: same type and fields, except the
       *  name and the face absorptances, which are swapped. Attached property objects, such as phase change, must be equal
       *  too. Always false for a material without distinct inside face absorptances. */
      bool isFlipped(const Material& other) const;

      /** Returns this material turned around: itself if it is face symmetric, else a flipped material already in the model
       *  (see isFlipped), else a new clone named "<name> Reversed" with its face absorptances swapped. */
      Material reverseMaterial() const;

      //@}

     private:
      REGISTER_LOGGER("openstudio.model.Material");
    };

  }  // namespace detail

}  // namespace model
}  // namespace openstudio

#endif  // MODEL_MATERIAL_IMPL_HPP
