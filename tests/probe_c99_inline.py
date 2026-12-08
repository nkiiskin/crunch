#!/usr/bin/env python3
"""Probe C99 external-inline linkage without executing target code."""

import argparse
import pathlib
import subprocess
import sys
import tempfile


def main():
    """Compile, link, and optionally run external-inline cases.

    Returns:
        Zero when the compiler passes the probe, otherwise one.
    """
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--run", action="store_true",
                        help="also execute the linked program (native builds only)")
    parser.add_argument("compiler", nargs=argparse.REMAINDER,
                        help="compiler command and arguments")
    args = parser.parse_args()
    if not args.compiler:
        parser.error("a compiler command is required")
    with tempfile.TemporaryDirectory(prefix="crunch-inline-probe-") as directory:
        root = pathlib.Path(directory)
        (root / "inline.h").write_text(
            "inline int probe_leaf(int x) { return x + 1; }\n"
            "inline int probe_inline(int x) { return probe_leaf(x); }\n")
        sources = {
            "first": '#include "inline.h"\n'
                     "int (*first_address)(int) = probe_inline;\n"
                     "int (*first_leaf)(int) = probe_leaf;\n"
                     "int same_inline(int (*p)(int)) { return p == first_address && p == probe_inline; }\n"
                     "int same_leaf(int (*p)(int)) { return p == first_leaf && p == probe_leaf; }\n"
                     "int first(void) { return first_address(1) + first_leaf(1); }\n",
            "second": '#include "inline.h"\n'
                      "int (*second_address)(int) = probe_inline;\n"
                      "int first(void);\n"
                      "int same_inline(int (*p)(int)); int same_leaf(int (*p)(int));\n"
                      "int main(void) { return first() + second_address(2) != 7 || "
                      "!same_inline(second_address) || !same_leaf(probe_leaf); }\n",
            "provider": "extern inline int probe_leaf(int x) { return x + 1; }\n"
                        "extern inline int probe_inline(int x) { return probe_leaf(x); }\n",
            "duplicate": "extern inline int probe_leaf(int x) { return x + 1; }\n"
                         "extern inline int probe_inline(int x) { return probe_leaf(x); }\n",
        }
        objects = {}
        try:
            for name, text in sources.items():
                source, obj = root / (name + ".c"), root / (name + ".o")
                source.write_text(text)
                result = subprocess.run([*args.compiler, "-c", str(source), "-o", str(obj)],
                                        stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True,
                                        errors="replace", timeout=60)
                if result.returncode:
                    print(f"inline probe: compiling {name} failed:\n{result.stdout}",
                          file=sys.stderr)
                    return 1
                objects[name] = obj
            executable = root / "probe"
            for label, inputs, success in (
                    ("one external definition", ("first", "second", "provider"), True),
                    ("missing external definition", ("first", "second"), False),
                    ("duplicate external definitions",
                     ("first", "second", "provider", "duplicate"), False)):
                result = subprocess.run(
                    [*args.compiler, *(str(objects[name]) for name in inputs),
                     "-o", str(executable)], stdout=subprocess.PIPE,
                    stderr=subprocess.STDOUT, text=True, errors="replace", timeout=60)
                if (result.returncode == 0) != success:
                    print(f"inline probe: unexpected link result for {label}:\n{result.stdout}",
                          file=sys.stderr)
                    return 1
                if success and args.run:
                    result = subprocess.run([str(executable)], stdout=subprocess.PIPE,
                                            stderr=subprocess.STDOUT, text=True,
                                            errors="replace", timeout=60)
                    if result.returncode:
                        print(f"inline probe: executing {label} failed "
                              f"(exit {result.returncode}):\n{result.stdout}", file=sys.stderr)
                        return 1
        except (OSError, subprocess.TimeoutExpired) as exc:
            print(f"inline probe: {exc}", file=sys.stderr)
            return 1
    print("C99 external-inline linkage probe passed")
    return 0


if __name__ == "__main__":
    sys.exit(main())
