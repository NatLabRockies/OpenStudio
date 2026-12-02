########################################################################################################################
#  OpenStudio(R), Copyright (c) Alliance for Energy Innovation, LLC.
#  See also https://openstudio.net/license
########################################################################################################################

"""Every epmodel class must cross the SWIG boundary as its own wrapper type, in every submodule.

std::vector<T> conversions (both directions) look the element type up by its human-readable name in SWIG's shared
type table. Each type gets ONE shared entry, created by the first loaded module that knows it. A module that %imports
another one knows the imported classes only as cast sources and registers them with no human-readable name, which
SWIG never fills in later. So if a module loads before a module it %imports, vector results come back as opaque
``<Swig Object of type 'unknown'>`` values (a segfault in Ruby) and Python lists are rejected as vector arguments.
Optional and by-handle returns are not affected, which makes the breakage easy to miss.
"""

import inspect
import re
from pathlib import Path

import openstudio
import pytest

EPMODEL_CLASSES = {
    name: cls
    for name, cls in vars(openstudio.epmodel).items()
    if inspect.isclass(cls) and issubclass(cls, openstudio.epmodel.ModelObject)
}

SOURCE_ROOT = Path(__file__).resolve().parents[2]
EPMODEL_SOURCE_DIR = SOURCE_ROOT / "src" / "epmodel"


@pytest.fixture(scope="module")
def populated_model():
    """A Model holding an instance of every epmodel class constructible from the Model (and vertices, for surfaces).

    Also returns those instances, keyed by class name: constructors return correctly wrapped objects
    even when vector conversions are broken.
    """
    model = openstudio.epmodel.Model()
    vertices = openstudio.Point3dVector(
        [openstudio.Point3d(0, 0, 0), openstudio.Point3d(0, 1, 0), openstudio.Point3d(1, 1, 0), openstudio.Point3d(1, 0, 0)]
    )
    constructed = {}
    for name, cls in EPMODEL_CLASSES.items():
        for args in [(model,), (vertices, model)]:
            try:
                constructed[name] = cls(*args)
                break
            except TypeError:
                # No such constructor (abstract base, or a parent object is required)
                pass
    return model, constructed


def test_epmodel_straight_component_getters_return_wrapped_objects():
    model = openstudio.epmodel.Model()
    openstudio.epmodel.FanConstantVolume(model)

    fans = model.getFanConstantVolumes()
    assert len(fans) == 1
    assert isinstance(fans[0], openstudio.epmodel.FanConstantVolume)

    straight_components = model.getStraightComponents()
    assert straight_components
    assert all(isinstance(c, openstudio.epmodel.StraightComponent) for c in straight_components)


def test_epmodel_model_getters_return_wrapped_objects(populated_model):
    model, _ = populated_model
    checked = []
    opaque = {}
    for name, cls in sorted(EPMODEL_CLASSES.items()):
        getter = getattr(openstudio.epmodel.Model, f"get{name}s", None)
        if getter is None:
            continue
        objects = getter(model)
        if not objects:
            continue
        checked.append(name)
        wrong_types = sorted({type(o).__name__ for o in objects if not isinstance(o, cls)})
        if wrong_types:
            opaque[name] = wrong_types

    # Guard against a vacuous pass if the model population step stops building objects
    assert len(checked) > 300
    assert not opaque, f"{len(opaque)} Model.get<Type>s() getters return unwrapped objects: {opaque}"


def test_epmodel_vectors_accept_python_lists(populated_model):
    _, constructed = populated_model
    checked = []
    rejected = []
    for name, cls in sorted(EPMODEL_CLASSES.items()):
        vector_cls = getattr(openstudio.epmodel, f"{name}Vector", None)
        if vector_cls is None:
            continue
        # Abstract element types (HVACComponentVector, SetpointManagerVector...) get any constructed derived object
        obj = constructed.get(name) or next((o for o in constructed.values() if isinstance(o, cls)), None)
        if obj is None:
            continue
        checked.append(name)
        try:
            # Indexing dispatches on `self` through the same by-name type lookup, so it is part of the check
            item = vector_cls([obj])[0]
        except TypeError:
            rejected.append(name)
            continue
        if not isinstance(item, cls):
            rejected.append(name)

    assert len(checked) > 300
    # These vectors are used across submodules, so a broken one surfaces in some other submodule's methods
    for cross_module_type in ["AvailabilityManager", "HVACComponent", "SetpointManager", "Space", "Surface", "WaterUseEquipment"]:
        assert cross_module_type in checked
    assert not rejected, f"{len(rejected)} <Type>Vector classes cannot round-trip a list of their own objects: {rejected}"


def test_epmodel_table_lookup_and_independent_variable_vectors_cross_modules():
    """TableLookup (Curve module) and TableIndependentVariable (ResourceObject module) return vectors of each other.

    A module that only forward-declares T mangles std::vector<T> differently from the module that %template's it
    (swig/swig#3553), so the two never merge and the method returns an opaque vector pointer.
    """
    model = openstudio.epmodel.Model()
    table = openstudio.epmodel.TableLookup(model)
    independent_variable = openstudio.epmodel.TableIndependentVariable(model)
    assert table.addIndependentVariable(independent_variable)

    independent_variables = table.independentVariables()
    assert isinstance(independent_variables, tuple)
    assert len(independent_variables) == 1
    assert isinstance(independent_variables[0], openstudio.epmodel.TableIndependentVariable)

    table_lookups = independent_variable.tableLookups()
    assert isinstance(table_lookups, tuple)
    assert len(table_lookups) == 1
    assert isinstance(table_lookups[0], openstudio.epmodel.TableLookup)


def _epmodel_submodule_imports():
    """Map each epmodel SWIG submodule (lowercase, as in openstudioepmodel<name>) to the submodules it %imports."""
    imports = {}
    for interface_file in sorted(EPMODEL_SOURCE_DIR.glob("*/EPModel*.i")):
        content = interface_file.read_text()
        if "%module" not in content:
            continue
        imported = re.findall(r"^\s*%import\s+<epmodel/(\w+)/EPModel\w+\.i>", content, re.MULTILINE)
        imports[interface_file.parent.name.lower()] = {d.lower() for d in imported}
    return imports


@pytest.mark.parametrize(
    "language, load_order_file, load_order_pattern",
    [
        ("Python", SOURCE_ROOT / "src/epmodel/EPModel_Python_Submodules.i", r"^\s*from openstudioepmodel(\w+) import \*"),
        ("Ruby", SOURCE_ROOT / "ruby/bindings/InitEPModelRubyBindings.cpp", r"^\s*Init_openstudioepmodel(\w+)\(\);"),
    ],
    ids=["Python", "Ruby"],
)
def test_epmodel_submodules_load_after_the_submodules_they_import(language, load_order_file, load_order_pattern):
    """A submodule must load after every submodule it %imports, so each type's first registration names it.

    This is what the SWIG runtime needs for the by-name lookups exercised above. It also rules out %import cycles,
    which cannot be loaded in a valid order: use EPMODELOBJECT_FORWARD_DECLARE (plus a local
    EPMODELOBJECT_TEMPLATES for any std::vector<T> in signatures) instead of %import'ing a module only for its types.
    """
    imports = _epmodel_submodule_imports()
    load_order = re.findall(load_order_pattern, load_order_file.read_text(), re.MULTILINE)

    assert len(imports) > 30
    assert len(load_order) == len(set(load_order)), f"{language} loads some epmodel submodules twice: {load_order}"
    assert set(load_order) == set(imports), (
        f"{language} load order and epmodel submodules differ. "
        f"Not loaded: {sorted(set(imports) - set(load_order))}, unknown: {sorted(set(load_order) - set(imports))}"
    )

    position = {module: i for i, module in enumerate(load_order)}
    loaded_too_early = sorted(
        f"{module} %imports {imported}"
        for module, imported_modules in imports.items()
        for imported in imported_modules
        if position[imported] > position[module]
    )
    assert not loaded_too_early, f"{language} loads these epmodel submodules before what they %import: {loaded_too_early}"
