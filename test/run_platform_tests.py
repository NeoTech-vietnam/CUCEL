#!/usr/bin/env python3
"""Compile the CUCEL platform contract and exercise rejected compiler profiles."""
import argparse
import os
from pathlib import Path
import re
import shlex
import shutil
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
FLAGS = ["-std=c11", "-Wall", "-Wextra", "-Werror", "-pedantic", "-fsyntax-only"]
PREINCLUDES = "#include <stdint.h>\n#include <limits.h>\n"


def compiler_command(value):
    # An unquoted Windows executable path is valid when it is the whole value.
    if Path(value).is_file():
        command = [value]
    else:
        command = shlex.split(value, posix=os.name != "nt")
        if os.name == "nt":
            command = [item[1:-1] if len(item) >= 2 and item[0] == item[-1] == '"'
                       else item for item in command]
    if not command:
        raise ValueError("Choose a C compiler with --cc or CC")
    executable = shutil.which(command[0])
    if executable is None:
        raise ValueError(f"C compiler not found: {command[0]}")
    command[0] = str(Path(executable).resolve())
    return command


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cc", default=os.environ.get("CC", "cc"),
                        help="C compiler command; defaults to CC or cc")
    parser.add_argument("--include", type=Path, default=ROOT / "Platform",
                        help="Directory containing the Platform_Types.h under test")
    args = parser.parse_args()
    try:
        command = compiler_command(args.cc)
        include = args.include.resolve()
        if not (include / "Platform_Types.h").is_file():
            raise ValueError(f"Platform_Types.h not found in {include}")
        environment = dict(os.environ)
        if os.name == "nt":
            environment["PATH"] = str(Path(command[0]).parent) + os.pathsep + environment.get("PATH", "")
        base = [*command, *FLAGS, "-I" + str(include)]

        def compile_source(source=None):
            arguments = [str(ROOT / "test/test_platform_types.c")] if source is None else ["-x", "c", "-"]
            return subprocess.run([*base, *arguments], input=source, cwd=ROOT,
                                  env=environment, capture_output=True, text=True,
                                  encoding="utf-8", errors="replace", timeout=30)

        result = compile_source()
        if result.returncode:
            sys.stderr.write(result.stdout + result.stderr)
            return 1
        print("PASS platform widths, signedness, limits and printf contracts", flush=True)

        # Parse the actual compiler ABI first. These preincludes ensure later
        # deliberate macro changes cannot break libc before reaching our guard.
        unknown_target = "\n".join("#undef " + name for name in (
            "__XTENSA__", "__xtensa__", "__MINGW32__", "__MINGW64__",
            "_WIN32", "_WIN64", "__linux__", "__x86_64__", "__LP64__")) + "\n"
        cases = (
            ("Clang compatibility marker", "#define __clang__ 1\n",
             r"CUCEL Platform_Types\.h: unsupported compiler; GCC is required"),
            ("non-GCC compiler", "#undef __GNUC__\n",
             r"CUCEL Platform_Types\.h: unsupported compiler; GCC is required"),
            ("unknown target", unknown_target,
             r"CUCEL Platform_Types\.h: unsupported GCC target/ABI"),
            ("incorrect target ABI", "#undef LONG_MAX\n#define LONG_MAX 0L\n",
             r"CUCEL Platform_Types\.h: unsupported (?:Xtensa|MinGW x64|Linux x64 LP64) ABI"),
            ("incorrect native range", "#undef CHAR_BIT\n#define CHAR_BIT 16\n",
             r"CUCEL Platform_Types\.h: unsupported native integer ranges"),
        )
        for label, changes, diagnostic in cases:
            result = compile_source(PREINCLUDES + changes + '#include "Platform_Types.h"\n')
            if result.returncode == 0 or not re.search(diagnostic, result.stderr):
                sys.stderr.write(f"FAIL rejection check: {label}\n" + result.stdout + result.stderr)
                return 1
            print(f"PASS rejection: {label}", flush=True)
        return 0
    except (OSError, ValueError, subprocess.TimeoutExpired) as error:
        parser.exit(1, f"Platform test setup failed: {error}\n")


if __name__ == "__main__":
    sys.exit(main())
