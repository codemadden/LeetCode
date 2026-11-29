"""Discover and run the repository's solution checks."""

import shutil
import subprocess
import sys
from pathlib import Path
from tempfile import TemporaryDirectory

ROOT = Path(__file__).resolve().parents[1]
LANGUAGES = {
    ".c": "C", ".cpp": "C++", ".py": "Python", ".go": "Go", ".rs": "Rust",
}
HARNESSES = {
    "validate.py": ("Python",),
    "validate.c": ("C",),
    "validate.cpp": ("C++",),
    "validate_test.go": ("Go",),
    "validate.rs": ("Rust",),
}


def problem_folders():
    return sorted(path.parent for path in ROOT.glob("problems/[0-9]*/[0-9]*/PROBLEM.md"))


def harnesses(folder):
    for name, languages in HARNESSES.items():
        path = folder / name
        if not path.is_file():
            continue
        with path.open(encoding="utf-8") as source:
            first_line = source.readline()
        # A shared harness can declare additional languages on its first line.
        if first_line.startswith(("# Validates: ", "// Validates: ")):
            languages = tuple(item.strip() for item in first_line.split(":", 1)[1].split(","))
        yield path, languages


def run_harness(path, build):
    if path.name == "validate.py":
        subprocess.run([sys.executable, "-B", path], check=True, timeout=120)
        return
    if path.name == "validate_test.go":
        solution = shutil.copyfile(path.parent / "solutions/solution.go", build / "solution.go")
        test = shutil.copyfile(path, build / path.name)
        subprocess.run(["go", "test", "-v", "-count=1", solution, test], cwd=build,
                       check=True, timeout=120)
        return

    binary = build / "check"
    if path.name == "validate.rs":
        command = ["rustc", "--edition=2021", "--test", path, "-o", binary]
    else:
        compiler, standard = ("cc", "c11") if path.suffix == ".c" else ("g++", "c++17")
        command = [compiler, f"-std={standard}", "-Wall", "-Wextra", path, "-o", binary]
    subprocess.run(command, check=True, timeout=120)
    subprocess.run([binary], check=True, timeout=120)


def main():
    failures = []
    total = 0
    for folder in problem_folders():
        expected = {LANGUAGES[path.suffix] for path in (folder / "solutions").glob("solution.*")}
        covered = set()
        for path, languages in harnesses(folder):
            covered.update(languages)
            total += 1
            label = path.relative_to(ROOT).as_posix()
            print(f"\n{label} ({', '.join(languages)})", flush=True)
            try:
                with TemporaryDirectory() as directory:
                    run_harness(path, Path(directory))
            except (OSError, subprocess.SubprocessError) as error:
                failures.append(f"{label}: {error}")

        if not expected or expected != covered:
            failures.append(f"{folder.relative_to(ROOT)}: solutions {sorted(expected)}, "
                            f"harnesses {sorted(covered)}")

    for failure in failures:
        print(f"FAIL: {failure}", file=sys.stderr)
    if failures or not total:
        print(f"Validation failed after running {total} harnesses.", file=sys.stderr)
        return 1
    print(f"\nAll {total} harnesses passed.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
