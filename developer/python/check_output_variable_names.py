#!/usr/bin/env python3
"""Check the outputVariableNames() lists of OpenStudio model/ and epmodel/ against EnergyPlus.

Uses the JSON index built by EnergyPlus' doc/tools/output_variables_index.py, which lists every SetupOutputVariable
call (with runtime-formatted names stored as patterns) and every output documented in the Input Output Reference.

Example:
  python3 $ep_root/doc/tools/output_variables_index.py index -o /tmp/output_variables_index.json
  python3 developer/python/check_output_variable_names.py --index /tmp/output_variables_index.json
  python3 developer/python/check_output_variable_names.py --index /tmp/output_variables_index.json --folders src/epmodel --compare-model
"""

from __future__ import annotations

import argparse
import difflib
import json
import re
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]

STRING_RE = re.compile(r'"((?:[^"\\]|\\.)*)"')
OVN_RE = re.compile(r"const std::vector<std::string>& (\w+)_Impl::outputVariableNames\(\) const\s*\{")


def strip_comments(text: str) -> str:
    text = re.sub(r"/\*.*?\*/", lambda m: re.sub(r"[^\n]", " ", m.group(0)), text, flags=re.S)
    return "\n".join(STRING_RE.sub(lambda m: m.group(0).replace("//", "\0"), line).split("//")[0].replace("\0", "//") for line in text.split("\n"))


def body_end(text: str, i: int) -> int:
    depth = 1
    while depth:
        if text.startswith("//", i):
            i = text.index("\n", i)
            continue
        if text.startswith("/*", i):
            i = text.index("*/", i) + 2
            continue
        c = text[i]
        if c == '"':
            i += 1
            while text[i] != '"':
                i += 2 if text[i] == "\\" else 1
        elif c == "{":
            depth += 1
        elif c == "}":
            depth -= 1
        i += 1
    return i


def output_variable_names(folder: Path) -> dict[str, dict]:
    """{class: {file, line, names}} for every outputVariableNames() override under folder."""
    result = {}
    for cpp in sorted(folder.rglob("*.cpp")):
        text = cpp.read_text(encoding="utf-8")
        for m in OVN_RE.finditer(text):
            body = strip_comments(text[m.end() : body_end(text, m.end()) - 1])
            names = []
            for lit in STRING_RE.finditer(body):
                # "Foo Month " + std::to_string(i): the literal is only a prefix
                names.append(lit.group(1) + ("{}" if body[lit.end() :].lstrip().startswith("+") else ""))
            result[m.group(1)] = {"file": str(cpp.relative_to(ROOT)), "line": text.count("\n", 0, m.start()) + 1, "names": names}
    return result


class Index:
    def __init__(self, path: Path):
        data = json.loads(path.read_text())
        self.energyplus = data["energyplus"]
        self.docs = data["docs"]
        self.literals = defaultdict(list)
        self.patterns = []
        for e in data["source"]:
            if e["kind"] == "literal":
                self.literals[e["name"].lower()].append(e)
            elif e["kind"] == "pattern":
                rx = e.get("regex") or "^" + "([^ ]+)".join(re.escape(p) for p in e["name"].split("{}")) + "$"
                self.patterns.append((re.compile(rx, re.I), e))
        self.source = data["source"]
        self.unresolved = [e for e in data["source"] if e["kind"] == "unresolved"]
        self.doc_objects = defaultdict(set)
        for e in self.docs:
            self.doc_objects[e["name"].lower()].add(e["object"])
        self.known = sorted({e["name"] for e in data["source"] if e["kind"] == "literal"} | {e["name"] for e in self.docs if "<" not in e["name"]})

    def lookup(self, name: str) -> list[dict]:
        return list(self.literals.get(name.lower(), [])) + [e for rx, e in self.patterns if rx.match(name)]


IDD_TYPE_RE = re.compile(r"IddObjectType (\w+)::iddObjectType\(\)\s*\{\s*(?:IddObjectType result\(\s*)?(?:return )?IddObjectType::(\w+)")


def epmodel_idd_objects() -> dict[str, str]:
    """{class: IddObjectType enum value} from epmodel, whose classes wrap EnergyPlus objects directly."""
    result = {}
    for cpp in (ROOT / "src" / "epmodel").rglob("*.cpp"):
        for m in IDD_TYPE_RE.finditer(cpp.read_text(encoding="utf-8")):
            result[m.group(1)] = m.group(2)
    return result


def enum_key(idd_name: str) -> str:
    return re.sub(r"[^A-Za-z0-9]", "_", idd_name).lower()


def documented_by_object(index: "Index") -> dict[str, dict[str, set[str]]]:
    """Like expected_by_object, but only the names documented under the object in the Input Output Reference."""
    result = defaultdict(dict)
    for e in index.docs:
        if e["object"] and "<" not in e["name"]:
            files = {s["file"] for s in index.lookup(e["name"])}
            if files:
                result[enum_key(e["object"])].setdefault(e["name"], set()).update(files)
    return result


def expected_by_object(index: "Index") -> dict[str, dict[str, set[str]]]:
    """{enum_key(IDD object): {name: source files producing it}} from the CurrentModuleObject guess in the source and from the
    documented Outputs sections. Documented names are kept only if some SetupOutputVariable call produces them."""
    result = defaultdict(dict)
    for e in index.source:
        if e["kind"] == "literal" and e.get("object"):
            result[enum_key(e["object"])].setdefault(e["name"], set()).add(e["file"])
    for e in index.docs:
        if e["object"] and "<" not in e["name"]:
            files = {s["file"] for s in index.lookup(e["name"])}
            if files:
                result[enum_key(e["object"])].setdefault(e["name"], set()).update(files)
    return result


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--index", required=True, help="JSON from EnergyPlus doc/tools/output_variables_index.py")
    parser.add_argument("--folders", nargs="+", default=["src/model"], help="Folders to scan, relative to the OpenStudio root")
    parser.add_argument("--compare-model", action="store_true", help="Also report classes whose list differs from the same-name class in src/model")
    parser.add_argument("--suggest", action="store_true", help="Also list outputs EnergyPlus produces for the class' object that are missing from its list")
    parser.add_argument("--documented-only", action="store_true", help="With --suggest, only suggest outputs documented under the object (fewer false positives)")
    parser.add_argument("--json", help="Write the suggestions as JSON {class: [names]} to this file")
    args = parser.parse_args()

    index = Index(Path(args.index))
    print(f"EnergyPlus: {index.energyplus['version']} ({index.energyplus['path']})\n")
    model = output_variable_names(ROOT / "src" / "model") if args.compare_model else {}
    idd_objects = epmodel_idd_objects() if args.suggest else {}
    expected = (documented_by_object(index) if args.documented_only else expected_by_object(index)) if args.suggest else {}
    suggestions = []
    suggestions_json = {}
    missing = 0
    for folder in args.folders:
        for cls, info in sorted(output_variable_names(ROOT / folder).items()):
            if args.compare_model and cls in model and model[cls]["names"] != info["names"] and info["file"] != model[cls]["file"]:
                print(f"{info['file']}:{info['line']}: {cls}: list differs from {model[cls]['file']}")
            if args.suggest and cls in idd_objects:
                have = {n.lower() for n in info["names"]}
                # Only suggest names produced by the source files that already produce this class' valid names
                files = {s["file"] for n in info["names"] for s in index.lookup(n.replace("{}", "1"))}
                candidates = expected.get(idd_objects[cls].lower(), {})
                extra = sorted(n for n, f in candidates.items() if n.lower() not in have and (not files or f & files))
                if extra:
                    suggestions_json[cls] = extra
                    suggestions.append(f"{info['file']}:{info['line']}: {cls} ({idd_objects[cls]}): missing {extra}")
            hits = {name: index.lookup(name.replace("{}", "1")) for name in info["names"]}
            for name in info["names"]:
                if hits[name]:
                    continue
                missing += 1
                close = [c for c in difflib.get_close_matches(name, index.known, n=4, cutoff=0.75) if c.lower() != name.lower() and index.lookup(c)][:3]
                documented = sorted(index.doc_objects.get(name.lower(), []))
                print(
                    f"{info['file']}:{info['line']}: {cls}: '{name}' not produced by EnergyPlus"
                    + (f" (still documented under {documented})" if documented else "")
                    + (f" (close: {close})" if close else "")
                )
    if index.unresolved:
        print(f"\nNote: {len(index.unresolved)} SetupOutputVariable calls have names that can't be resolved statically: "
              + ", ".join(sorted({f"{e['file']}:{e['line']}" for e in index.unresolved})))
    print(f"\n{missing} names not produced by EnergyPlus")
    if args.json:
        Path(args.json).write_text(json.dumps(suggestions_json, indent=1) + "\n")
    if suggestions:
        print("\nOutputs EnergyPlus documents or produces for the object but missing from the list:\n" + "\n".join(suggestions))
    return 1 if missing else 0


if __name__ == "__main__":
    sys.exit(main())
