"""Inventory named callbacks and check constant argv references against registrations."""
from collections import defaultdict
from pathlib import Path
from xml.etree import ElementTree
import re

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
VM_CONSTANTS = frozenset(('true', 'false', 'pi'))


def strip_comments(text):
    pattern = r'''"(?:[^"\\]|\\.)*"|'(?:[^'\\\n]|\\.)*'|//[^\n]*|/\*.*?\*/'''
    return re.sub(pattern, lambda m: "\n" * m[0].count("\n") if m[0].startswith("/") else m[0],
                  text, flags=re.S)


def project_sources():
    projects = defaultdict(set)
    # The retired project can still be present in a full development checkout.
    for name in ('DnhExecutor', 'DnhConfig', 'FileArchiver'):
        project = ROOT / (name + '.vcxproj')
        for node in ElementTree.parse(project).findall('.//{*}ClCompile[@Include]'):
            projects[ROOT / node.attrib['Include'].replace('\\', '/')].add(project.name)
    return projects


def inventory(*, include_vm_constants=False, constants=None):
    functions = {}
    sources = {path: strip_comments(path.read_text(encoding="cp932"))
               for path in sorted((ROOT / "source").rglob("*.cpp"))}
    projects = project_sources()
    definitions = defaultdict(list)
    for path, code in sources.items():
        for match in re.finditer(r'\bvalue\s+([\w:]+)\s*\([^)]*\)\s*\n\{(.*?)\n\}', code, re.S):
            definitions[match[1]].append((path, match))

    for path, code in sources.items():
        for table in re.finditer(r'\bfunction\s+(?:const\s+)?(\w+)\[\]\s*=\s*\{(.*?)\};', code, re.S):
            for match in re.finditer(r'\{\s*"([^"]+)"\s*,\s*([^,]+),\s*(\d+)\s*\}', table[2]):
                name, callback, n = match.groups()
                if name in VM_CONSTANTS:
                    if table[1] != 'operations' or n != '0':
                        raise ValueError((name, table[1], n))
                    if not include_vm_constants:
                        continue
                elif 'constant<' in callback:
                    if constants is not None:
                        if n != '0' or path not in projects:
                            raise ValueError((path, name, n))
                        constants.append((name, table[1]))
                    continue
                key = callback.strip()
                # Bare VM callbacks are local to their registration unit.
                defs = [(p, m) for p, m in definitions[key] if p == path or '::' in key]
                if len(defs) != 1:
                    raise ValueError((path, name, key, len(defs)))
                implementation, definition = defs[0]
                if implementation != path:
                    missing = projects[path] - projects[implementation]
                    if not projects[path] or missing:
                        raise ValueError((implementation, 'missing from projects', sorted(missing)))
                body = definition[2]
                args = {int(i) for i in re.findall(r'\bargv\s*\[\s*(\d+)\s*\]', body)}
                # itoa delegates the full argument vector to IntToString.
                if args != set(range(int(n))) and not (
                    name == "itoa" and n == "1" and not args and
                    "return Func_IntToString(machine, argc, argv);" in body
                ):
                    raise ValueError((path, name, n, sorted(args)))
                if name in functions:
                    raise ValueError(name)
                # The baseline tracks the table location, even for split implementations.
                line = sources[implementation].count('\n', 0, definition.start()) + 1
                functions[name] = (table[1], int(n), key, str(path.relative_to(ROOT)),
                                   (str(implementation.relative_to(ROOT)), line), args)
    return functions
