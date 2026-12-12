"""Compile and run the actual portable firmware logic, without ESP32 hardware."""
from pathlib import Path
import importlib.util
import os
import shutil
import subprocess
import sys

root = Path(__file__).resolve().parents[1]
build = root / ".pio" / "native-tests"
build.mkdir(parents=True, exist_ok=True)
binary = build / ("game_tests.exe" if os.name == "nt" else "game_tests")
compiler = shutil.which("g++") or shutil.which("clang++")
zig = shutil.which("zig")
isolated = Path.home() / ".platformio" / "packages" / "tool-zig-tests" / "ziglang" / ("zig.exe" if os.name == "nt" else "zig")
if compiler:
    command = [compiler]
elif zig:
    command = [zig, "c++"]
elif isolated.is_file():
    command = [str(isolated), "c++"]
elif importlib.util.find_spec("ziglang"):
    command = [sys.executable, "-m", "ziglang", "c++"]
else:
    raise SystemExit("Instale g++/clang++ ou: python -m pip install ziglang==0.14.1")
for source in sorted((root / "tests").glob("test_*.cpp")):
    target = build / (source.stem + (".exe" if os.name == "nt" else ""))
    subprocess.run(command + [
        "-std=c++11", "-Wall", "-Wextra", "-Werror", "-pedantic",
        "-I", str(root / "tests" / "fakes"),
        "-I", str(root / "include"),
        str(source), "-o", str(target)
    ], check=True, cwd=root)
    subprocess.run([str(target)], check=True, cwd=root)
