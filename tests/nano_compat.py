#!/usr/bin/env python3
"""Compare separate GCC and Crunch builds of a supplied GNU nano source tree."""

import argparse
import os
import pathlib
import shlex
import shutil
import subprocess
import sys
import tempfile


def run_stage(label, stage, args, directory, env, timeout):
    """Run one build stage and report its result.

    Args:
        label: Compiler name for diagnostics.
        stage: Stage name for diagnostics.
        args: Command and arguments.
        directory: Working directory.
        env: Child environment.
        timeout: Maximum duration in seconds.
    Returns:
        Captured output on success, or None on failure.
    """
    print(f"{label}: {stage}", flush=True)
    try:
        result = subprocess.run(args, cwd=directory, env=env, text=True,
                                stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                                errors="replace", timeout=timeout)
    except (OSError, subprocess.TimeoutExpired) as exc:
        print(f"{label}: {stage} failed: {exc}", file=sys.stderr, flush=True)
        return None
    if result.returncode:
        print(f"{label}: {stage} failed (exit {result.returncode}):\n"
              + "\n".join(result.stdout.splitlines()[-100:]), file=sys.stderr, flush=True)
        config_log = directory / "config.log"
        if stage == "configure" and config_log.is_file():
            try:
                lines = config_log.read_text(errors="replace").splitlines()
                print(f"{label}: config.log (last 100 lines):\n" + "\n".join(lines[-100:]),
                      file=sys.stderr, flush=True)
            except OSError as exc:
                print(f"{label}: unable to read config.log: {exc}", file=sys.stderr, flush=True)
        return None
    return result.stdout


def build_nano(label, compiler, source, directory, env):
    """Configure and build nano using one compiler.

    Args:
        label: Compiler name for diagnostics.
        compiler: Compiler command and arguments.
        source: Clean nano source directory.
        directory: Dedicated build directory.
        env: Base child environment.
    Returns:
        The executable's version output, or None when a stage fails.
    """
    directory.mkdir()
    build_env = dict(env, CC=shlex.join(compiler))
    configure = run_stage(label, "configure", [str(source / "configure")],
                          directory, build_env, 1800)
    if configure is None:
        return None
    built = run_stage(label, "build", ["make", "-j1"], directory, build_env, 3600)
    if built is None:
        return None
    return run_stage(label, "version", [str(directory / "src/nano"), "--version"],
                     directory, build_env, 30)


def main():
    """Run the opt-in comparison and return its exit status.

    Returns:
        Zero if both builds succeed and their version banners agree, otherwise one.
    """
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", help="clean, unconfigured nano source directory")
    parser.add_argument("--crunch", required=True, help="path to the built Crunch driver")
    options = parser.parse_args()
    source = pathlib.Path(options.source).expanduser().resolve()
    crunch = pathlib.Path(options.crunch).expanduser().resolve()
    missing = [name for name in ("configure", "configure.ac", "src/nano.c", "lib/Makefile.in")
               if not (source / name).is_file()]
    if missing or (source / "config.status").exists():
        print(f"invalid or configured nano source tree {source}: "
              + (f"missing {', '.join(missing)}" if missing else "config.status exists"),
              file=sys.stderr)
        return 1
    gcc = shutil.which("gcc")
    if not gcc or not crunch.is_file() or not os.access(crunch, os.X_OK):
        print("gcc and an executable Crunch driver are required", file=sys.stderr)
        return 1
    env = os.environ.copy()
    for name in ("CC", "CFLAGS", "CPPFLAGS", "LDFLAGS", "LIBS", "MAKEFLAGS", "MFLAGS", "MAKELEVEL",
                 "GNUMAKEFLAGS", "CONFIG_SITE", "CPATH", "C_INCLUDE_PATH",
                 "CPLUS_INCLUDE_PATH", "LIBRARY_PATH", "CRUNCH_INCLUDE_PATH",
                 "CRUNCH_CONF_FILE"):
        env.pop(name, None)
    env.update(LC_ALL="C", TERM="dumb", CONFIG_SITE=os.devnull)
    with tempfile.TemporaryDirectory(prefix="crunch-nano-") as temporary:
        root = pathlib.Path(temporary)
        reference = build_nano("GCC", [gcc], source, root / "gcc", env)
        actual = build_nano("Crunch", [str(crunch), "--glibc"], source, root / "crunch", env)
        if reference is None or actual is None:
            return 1
        if not reference.splitlines() or not actual.splitlines():
            print("nano version output is empty", file=sys.stderr)
            return 1
        if reference.splitlines()[0] != actual.splitlines()[0]:
            print(f"nano version banners differ: GCC={reference.splitlines()[0]!r}, "
                  f"Crunch={actual.splitlines()[0]!r}", file=sys.stderr)
            return 1
        print(f"nano comparison passed: {actual.splitlines()[0]}")
        return 0


if __name__ == "__main__":
    sys.exit(main())
