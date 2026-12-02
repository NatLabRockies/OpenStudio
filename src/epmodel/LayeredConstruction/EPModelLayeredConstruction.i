#ifndef EPMODEL_LayeredConstruction_I
#define EPMODEL_LayeredConstruction_I

#ifdef SWIGPYTHON
  %module openstudioepmodellayeredconstruction
#endif

%include <epmodel/EPModel_Common_Include.i>
%import <epmodel/EPModel.i>
%import <epmodel/ConstructionBase/EPModelConstructionBase.i>
%import <epmodel/Material/EPModelMaterial.i>

// std::vector<T> for types wrapped in submodules this one does not %import. Without a local %template, SWIG mangles
// it with the default std::allocator<T> argument (swig/swig#3553), so it never merges with the owning submodule's
// vector: methods return an opaque pointer, and the stray type can shadow TVector in SWIG's by-name lookup.
EPMODELOBJECT_TEMPLATES(FenestrationMaterial, 0)
EPMODELOBJECT_TEMPLATES(OpaqueMaterial, 0)

EPMODELOBJECT_WRAP(LayeredConstruction, <epmodel/LayeredConstruction/LayeredConstruction.hpp>, 0, 0)
EPMODELOBJECT_WRAP(Construction, <epmodel/LayeredConstruction/Construction.hpp>, 0, 1)
EPMODELOBJECT_WRAP(ConstructionWithInternalSource, <epmodel/LayeredConstruction/ConstructionWithInternalSource.hpp>, 0, 1)

#endif
