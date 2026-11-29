# Validates: C, Python
"""Run the submitted Python and C solutions on the same inputs."""

import ctypes
import runpy
import subprocess
from pathlib import Path
from tempfile import TemporaryDirectory

SOLUTIONS = Path(__file__).resolve().parent / "solutions"

CASES = (
    ("first example", [2, 7, 11, 15], 9, (0, 1)),
    ("second example", [3, 2, 4], 6, (1, 2)),
    ("duplicate values", [3, 3], 6, (0, 1)),
    ("negative values", [-8, -3, 4, 10], -11, (0, 1)),
    ("C hash collision", [1, 20_012, 8], 20_020, (1, 2)),
    ("constraint boundary", [10**9, -10**9, 0], -10**9, (1, 2)),
)


def check_cases(language, solve):
    for name, nums, target, expected in CASES:
        actual = solve(nums.copy(), target)
        if tuple(sorted(actual)) != expected:
            raise AssertionError(
                f"{language}, {name}: got {actual}, expected {expected}"
            )
    print(f"{language}: {len(CASES)} cases passed", flush=True)


def check_c():
    with TemporaryDirectory() as directory:
        library_path = Path(directory) / "solution.so"
        subprocess.run(
            ["cc", "-std=c11", "-Wall", "-Wextra", "-Werror", "-shared",
             "-fPIC", str(SOLUTIONS / "solution.c"), "-o", str(library_path)],
            check=True,
        )

        int_pointer = ctypes.POINTER(ctypes.c_int)
        two_sum = ctypes.CDLL(str(library_path)).twoSum
        two_sum.argtypes = [int_pointer, ctypes.c_int, ctypes.c_int, int_pointer]
        two_sum.restype = int_pointer
        free = ctypes.CDLL(None).free
        free.argtypes = [ctypes.c_void_p]
        free.restype = None

        def solve(nums, target):
            values = (ctypes.c_int * len(nums))(*nums)
            size = ctypes.c_int()
            result = two_sum(values, len(nums), target, ctypes.byref(size))
            try:
                if not result or size.value != 2:
                    raise AssertionError(f"C returned {size.value} indices")
                return result[:size.value]
            finally:
                free(result)

        check_cases("C", solve)


if __name__ == "__main__":
    solution = runpy.run_path(str(SOLUTIONS / "solution.py"))["Solution"]
    check_cases("Python", solution().twoSum)
    check_c()
