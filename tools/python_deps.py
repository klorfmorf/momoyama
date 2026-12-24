import ast
from functools import cache
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def python_deps(*modules: str) -> list[str]:
    seen: set[str] = set()
    pending = list(modules)
    while pending:
        module = pending.pop()
        if module not in seen and module_path(module):
            seen.add(module)
            pending += imports(module)
            pending.append(module.rpartition(".")[0])
    return sorted(str(path.relative_to(ROOT)) for path in map(module_path, seen) if path)


@cache
def module_path(module: str) -> Path | None:
    if not module:
        return None
    base = ROOT.joinpath(*module.split("."))
    return next((path for path in (base.with_suffix(".py"), base / "__init__.py") if path.is_file()), None)


@cache
def imports(module: str) -> tuple[str, ...]:
    path = module_path(module)
    assert path is not None
    found = []
    for node in ast.walk(ast.parse(path.read_bytes())):
        if isinstance(node, ast.Import):
            found += [alias.name for alias in node.names]
        elif isinstance(node, ast.ImportFrom) and node.module:
            found += [node.module, *(f"{node.module}.{alias.name}" for alias in node.names)]
    return tuple(found)
