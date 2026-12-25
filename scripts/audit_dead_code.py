#!/usr/bin/env python3
"""
Aggressive C/C++ dead/stub function auditor for unity-shell-wayland.

Reports (read-only):
  1. Empty functions / methods (body is empty or comments only)
  2. Constant-returning functions / methods (candidates for constexpr constants)
  3. Possibly uncalled functions / methods (name appears <= 1 time across repo)

Usage:
  ./audit_dead_code.py
  ./audit_dead_code.py --dir Nux
  ./audit_dead_code.py --include-overrides
  ./audit_dead_code.py --json
"""

from __future__ import annotations

import argparse
import json
import re
import sys
from dataclasses import asdict, dataclass
from pathlib import Path

SOURCE_EXTS = {".h", ".hpp", ".cpp", ".cc", ".cxx"}
EXCLUDE_DIRS = {".git", "build", "CMakeFiles", "resources", "protocols"}
EXCLUDE_FILES = {"stb_image.h", "stb_truetype.h", "StbImpl.cpp"}

# Matches a C++ function/method definition opening brace:
#   [qualifiers/return] [Class::]Name(params) [const] [noexcept] [override] {
FUNC_DEF_RE = re.compile(
    r"""
    (?P<prefix>[^\n;{}]*?)
    \b(?P<name>(?:[A-Za-z_]\w*::)?~?[A-Za-z_]\w*)
    \s*\((?P<params>[^;{}()]*)\)
    (?P<quals>(?:\s+(?:const|noexcept|override|final))*)
    \s*\{
    """,
    re.VERBOSE,
)

CONTROL_KEYWORDS = {"if", "for", "while", "switch", "catch", "else", "do", "try"}

CONST_RETURN_RE = re.compile(
    r"""
    ^\s*return\s+
    (?P<val>
        true | false | nullptr | NULL |
        -?\d+(?:\.\d+)?[fFuUlL]* |
        0[xX][0-9a-fA-F]+[uUlL]* |
        "(?:\\.|[^"\\])*" |
        '(?:\\.|[^'\\])*'
    )
    \s*;\s*$
    """,
    re.VERBOSE,
)


@dataclass
class Finding:
    kind: str  # "empty" | "constant" | "uncalled"
    file: str
    line: int
    name: str
    detail: str
    is_override: bool = False
    is_virtual: bool = False
    is_ctor_dtor: bool = False


def strip_comments(src: str) -> str:
    # Preserve newlines so line numbers stay accurate
    def repl(match: re.Match[str]) -> str:
        text = match.group(0)
        if text.startswith('"') or text.startswith("'"):
            return text
        return "\n" * text.count("\n")

    pattern = re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'', re.DOTALL)
    return pattern.sub(repl, src)


def find_matching_brace(text: str, open_idx: int) -> int:
    depth = 0
    in_str: str | None = None
    escaped = False
    for i in range(open_idx, len(text)):
        ch = text[i]
        if in_str:
            if escaped:
                escaped = False
            elif ch == "\\":
                escaped = True
            elif ch == in_str:
                in_str = None
            continue
        if ch in ('"', "'"):
            in_str = ch
        elif ch == "{":
            depth += 1
        elif ch == "}":
            depth -= 1
            if depth == 0:
                return i
    return -1


def iter_source_files(root: Path, sub_dir: str | None) -> list[Path]:
    base = root / sub_dir if sub_dir else root
    files: list[Path] = []
    for path in sorted(base.rglob("*")):
        if not path.is_file() or path.suffix not in SOURCE_EXTS:
            continue
        if any(part in EXCLUDE_DIRS for part in path.relative_to(root).parts):
            continue
        if path.name in EXCLUDE_FILES:
            continue
        files.append(path)
    return files


def main() -> int:
    parser = argparse.ArgumentParser(description="Audit empty, constant, and uncalled C++ functions.")
    parser.add_argument("--dir", help="Limit reporting to a subdirectory (e.g. Nux, dash, launcher)")
    parser.add_argument("--include-overrides", action="store_true", help="Include override/virtual methods")
    parser.add_argument("--include-ctor-dtor", action="store_true", help="Include empty ctors/dtors")
    parser.add_argument("--json", action="store_true", help="Emit findings as JSON")
    args = parser.parse_args()

    root = Path(__file__).resolve().parent.parent
    all_files = iter_source_files(root, None)
    report_files = set(iter_source_files(root, args.dir))

    # Build global identifier occurrence count for uncalled check
    id_counts: dict[str, int] = {}
    cleaned_cache: dict[Path, str] = {}
    word_re = re.compile(r"\b[A-Za-z_]\w*\b")

    for path in all_files:
        raw = path.read_text(encoding="utf-8", errors="ignore")
        cleaned = strip_comments(raw)
        cleaned_cache[path] = cleaned
        for m in word_re.finditer(cleaned):
            w = m.group(0)
            id_counts[w] = id_counts.get(w, 0) + 1

    # Also count header declarations for .cpp definitions
    decl_counts: dict[str, int] = {}
    for path in all_files:
        if path.suffix in {".h", ".hpp"}:
            for m in word_re.finditer(cleaned_cache[path]):
                w = m.group(0)
                decl_counts[w] = decl_counts.get(w, 0) + 1

    findings: list[Finding] = []

    for path in sorted(report_files):
        text = cleaned_cache[path]
        rel = str(path.relative_to(root))

        for m in FUNC_DEF_RE.finditer(text):
            full_name = m.group("name")
            short_name = full_name.split("::")[-1]
            prefix = m.group("prefix").strip()
            quals = m.group("quals")

            if short_name in CONTROL_KEYWORDS or short_name.startswith("operator"):
                continue
            if prefix.startswith("#") or "class " in prefix or "struct " in prefix or "namespace " in prefix:
                continue
            # Skip constructor member initializer lists like `: a_(1), b_(2) {}`
            if prefix.rstrip().endswith(",") or re.search(r"(?<!:):(?!:)", prefix):
                continue
            if "=" in prefix and "default" not in prefix:
                continue
            if short_name == "main":
                continue

            open_idx = m.end() - 1
            close_idx = find_matching_brace(text, open_idx)
            if close_idx == -1:
                continue

            body = text[open_idx + 1 : close_idx].strip()
            line = text.count("\n", 0, m.start("name")) + 1

            is_ctor_dtor = short_name.startswith("~") or (
                "::" in full_name and short_name == full_name.split("::")[0]
            )
            if not is_ctor_dtor and prefix == "" and "::" not in full_name:
                # Likely an inline ctor or control block
                is_ctor_dtor = True

            is_override = "override" in quals
            is_virtual = "virtual" in prefix

            if (is_override or is_virtual) and not args.include_overrides:
                continue
            if is_ctor_dtor and not args.include_ctor_dtor:
                continue

            # 1. Empty function
            if body == "":
                findings.append(
                    Finding(
                        kind="empty",
                        file=rel,
                        line=line,
                        name=full_name,
                        detail="empty body {}",
                        is_override=is_override,
                        is_virtual=is_virtual,
                        is_ctor_dtor=is_ctor_dtor,
                    )
                )
                continue

            # 2. Constant-returning function
            cm = CONST_RETURN_RE.match(body)
            if cm:
                val = cm.group("val")
                findings.append(
                    Finding(
                        kind="constant",
                        file=rel,
                        line=line,
                        name=full_name,
                        detail=f"always returns {val}",
                        is_override=is_override,
                        is_virtual=is_virtual,
                        is_ctor_dtor=is_ctor_dtor,
                    )
                )
                continue

            # 3. Possibly uncalled (exclude header declarations from call count)
            total = id_counts.get(short_name, 0)
            decls = decl_counts.get(short_name, 0)
            # 1 definition in .cpp + 1 declaration in .h = 2 max with zero callers
            expected_max = 1 if path.suffix in {".h", ".hpp"} else (1 + min(decls, 1))
            if total <= expected_max and not is_ctor_dtor:
                findings.append(
                    Finding(
                        kind="uncalled",
                        file=rel,
                        line=line,
                        name=full_name,
                        detail=f"identifier seen {total}x (no callers found)",
                        is_override=is_override,
                        is_virtual=is_virtual,
                        is_ctor_dtor=is_ctor_dtor,
                    )
                )

    if args.json:
        print(json.dumps([asdict(f) for f in findings], indent=2))
        return 0

    groups = [
        ("empty", "EMPTY FUNCTIONS (safe candidates to remove if not required by ABI/interface)"),
        ("constant", "CONSTANT-RETURNING FUNCTIONS (candidates for constexpr constants)"),
        ("uncalled", "POSSIBLY UNCALLED FUNCTIONS (verify before deleting)"),
    ]

    for key, title in groups:
        items = [f for f in findings if f.kind == key]
        print(f"\n=== {title} [{len(items)}] ===")
        for f in items:
            print(f"  {f.file}:{f.line}: {f.name} -> {f.detail}")

    print(
        f"\nSummary: empty={sum(f.kind == 'empty' for f in findings)}, "
        f"constant={sum(f.kind == 'constant' for f in findings)}, "
        f"uncalled={sum(f.kind == 'uncalled' for f in findings)}"
    )
    return 0


if __name__ == "__main__":
    sys.exit(main())
