import os
import random
import subprocess
import sys


BASE_DIR = os.path.dirname(os.path.abspath(__file__))
TEST_DIR = os.path.join(BASE_DIR, "stress_tests")
EXECUTABLE = os.path.join(BASE_DIR, "matrix.exe" if os.name == "nt" else "matrix")
RANDOM = random.Random(231232131)
OPS = ["+", "-", "*", "^", "T", "D", "I", "/"]


def clean(value):
    return 0 if abs(value) < 1e-6 else value


def number_text(value):
    value = clean(value)
    if value == 0:
        return "0"
    return format(value, ".6g")


def value_text(value):
    real = clean(value.real)
    imag = clean(value.imag)
    if imag == 0:
        return number_text(real)
    if real == 0:
        if imag == 1:
            return "i"
        if imag == -1:
            return "-i"
        return number_text(imag) + "i"
    return number_text(real) + ("+" if imag > 0 else "") + number_text(imag) + "i"


def matrix_text(matrix):
    return "[" + ";".join(" ".join(value_text(value) for value in row) for row in matrix) + "]"


def read_matrix_output(text):
    if not text.startswith("[") or not text.endswith("]"):
        raise ValueError("matrix output needs surrounding brackets")
    body = text[1:-1]
    rows = []
    for row in body.split(";"):
        if not row:
            raise ValueError("empty output row")
        rows.append([complex(token.replace("i", "j")) for token in row.split()])
    if any(len(row) != len(rows[0]) for row in rows):
        raise ValueError("output rows have different lengths")
    return rows


def matrix_close(actual, expected):
    if len(actual) != len(expected):
        return False
    if any(len(a) != len(e) for a, e in zip(actual, expected)):
        return False
    for actual_row, expected_row in zip(actual, expected):
        for actual_value, expected_value in zip(actual_row, expected_row):
            tolerance = 3e-4 * max(1.0, abs(expected_value))
            if abs(actual_value - expected_value) > tolerance:
                return False
    return True


def random_value():
    real = RANDOM.randint(-3, 3)
    imag = RANDOM.randint(-2, 2)
    return complex(real, imag)


def random_matrix(rows, cols):
    return [[random_value() for _ in range(cols)] for _ in range(rows)]


def diagonal_matrix(size, choices=None):
    choices = choices or [1, -1, 2, -2, 1 + 1j, 1 - 1j, 1j, -1j]
    result = [[0j for _ in range(size)] for _ in range(size)]
    for index in range(size):
        result[index][index] = complex(RANDOM.choice(choices))
    return result


def multiply(left, right):
    return [
        [
            sum(left[i][k] * right[k][j] for k in range(len(right)))
            for j in range(len(right[0]))
        ]
        for i in range(len(left))
    ]


def add_or_subtract(left, right, sign):
    return [
        [left[i][j] + sign * right[i][j] for j in range(len(left[0]))]
        for i in range(len(left))
    ]


def expected_string(value):
    if isinstance(value, str):
        return value
    if isinstance(value, list):
        return matrix_text(value)
    return value_text(value)


tests = []


def add_test(operator, input_text, expected):
    tests.append((operator, input_text, expected))


def add_operation_case(operator, left, right, expected):
    add_test(operator, f"{matrix_text(left)}\n{operator}\n{matrix_text(right)}\n", expected)


for case in range(50):
    rows = RANDOM.randint(1, 4)
    cols = RANDOM.randint(1, 4)
    left = random_matrix(rows, cols)
    right = random_matrix(rows, cols)
    add_operation_case("+", left, right, add_or_subtract(left, right, 1))

    left = random_matrix(rows, cols)
    right = random_matrix(rows, cols)
    add_operation_case("-", left, right, add_or_subtract(left, right, -1))

    rows = RANDOM.randint(1, 4)
    inner = RANDOM.randint(1, 4)
    cols = RANDOM.randint(1, 4)
    left = random_matrix(rows, inner)
    right = random_matrix(inner, cols)
    add_operation_case("*", left, right, multiply(left, right))

    size = RANDOM.randint(1, 4)
    diagonal = diagonal_matrix(size, [1, -1, 2, -2, 1j, -1j, 1 + 1j, 1 - 1j])
    exponent = RANDOM.randint(1, 5)
    powered = [[diagonal[i][i] ** exponent if i == j else 0j
                for j in range(size)] for i in range(size)]
    add_test("^", f"{matrix_text(diagonal)}\n^\n{exponent}\n", powered)

    rows = RANDOM.randint(1, 4)
    cols = RANDOM.randint(1, 4)
    original = random_matrix(rows, cols)
    transposed = [[original[i][j] for i in range(rows)] for j in range(cols)]
    add_test("T", f"{matrix_text(original)}\nT\n", transposed)

    size = RANDOM.randint(1, 4)
    diagonal = diagonal_matrix(size)
    determinant = 1 + 0j
    for index in range(size):
        determinant *= diagonal[index][index]
    add_test("D", f"{matrix_text(diagonal)}\nD\n", determinant)

    size = RANDOM.randint(1, 4)
    diagonal = diagonal_matrix(size)
    inverted = [[1 / diagonal[i][i] if i == j else 0j
                 for j in range(size)] for i in range(size)]
    add_test("I", f"{matrix_text(diagonal)}\nI\n", inverted)

    size = RANDOM.randint(1, 4)
    left = diagonal_matrix(size, [-3, -2, -1, 1, 2, 3, 1 + 1j, 1 - 1j])
    divisor = diagonal_matrix(size, [1, -1, 2, -2, 1j, -1j, 1 + 1j, 1 - 1j])
    quotient = [[left[i][i] / divisor[i][i] if i == j else 0j
                 for j in range(size)] for i in range(size)]
    add_operation_case("/", left, divisor, quotient)

assert len(tests) == 400

# Boundary-size valid cases, including 100 rows and 100 columns.
identity_100 = [[complex(i == j) for j in range(100)] for i in range(100)]
twice_identity_100 = [[2 * value for value in row] for row in identity_100]
add_operation_case("+", identity_100, identity_100, twice_identity_100)
row_100 = [list(map(complex, range(100)))]
add_test("T", f"{matrix_text(row_100)}\nT\n", [[complex(i)] for i in range(100)])
add_test("^", f"[1 0;0 1]\n^\n2147483647\n", [[1 + 0j, 0j], [0j, 1 + 0j]])
add_test("D", "[0]\nD\n", 0j)
add_test("I", "[1]\nI\n", [[1 + 0j]])
add_test("/", "[1]\n/\n[1]\n", [[1 + 0j]])

# Malformed matrices and invalid operator-specific dimensions/values.
bad_matrices = [
    "", "1 2", "[1 2", "1 2]", "[]", "[ ]", "[;1]", "[1;]",
    "[1;;2]", "[1,2]", "[1 2,3]", "[1 2;3]", "[1 2;3 4]]",
    "[[1 2]]", "[1a]", "[NaN]", "[inf]", "[1e]", "[+]", "[i2]",
    "[1 + 2]", "[1 2] trailing", "[1 2\n;3 4]", "[--1]", "[1..2]",
]
for bad in bad_matrices:
    add_test("T", f"{bad}\nT\n", "ERROR")

matrix_101_cols = "[" + " ".join("1" for _ in range(101)) + "]"
matrix_101_rows = "[" + ";".join("1" for _ in range(101)) + "]"
add_test("T", f"{matrix_101_cols}\nT\n", "ERROR")
add_test("T", f"{matrix_101_rows}\nT\n", "ERROR")

for bad_power in ["", "0", "-1", "+1", "1.0", "1.5", "abc", "2147483648", "999999999999999999999", "2 3"]:
    add_test("^", f"[1]\n^\n{bad_power}\n", "ERROR")
for bad_matrix in ["[1 2]", "[1 2;3 4;5 6]"]:
    add_test("^", f"{bad_matrix}\n^\n2\n", "ERROR")
    add_test("I", f"{bad_matrix}\nI\n", "ERROR")
    add_test("D", f"{bad_matrix}\nD\n", "ERROR")
add_test("I", "[1 2;2 4]\nI\n", "ERROR")
add_test("/", "[1 2;3 4]\n/\n[1 2;2 4]\n", "ERROR")
add_test("/", "[1]\n/\n[1 2;3 4]\n", "ERROR")
add_test("+", "[1 2]\n+\n[1;2]\n", "ERROR")
add_test("-", "[1]\n-\n[1 2]\n", "ERROR")
add_test("*", "[1 2]\n*\n[1 2]\n", "ERROR")
add_test("?", "[1]\n?\n", "ERROR")
add_test("+", "[1]\n+\n", "ERROR")
add_test("^", "[1]\n^\n", "ERROR")
add_test("T", "[1]\n", "ERROR")

bad_second_matrices = [
    "", "[]", "[1 2", "[1 2;3]", "[1,2]", "[NaN]", "[1;]",
    "[;1]", "[1 2]x", "[1 2;3 4]]",
]
for operator in ["+", "-", "*", "/"]:
    for bad in bad_second_matrices:
        add_test(operator, f"[1]\n{operator}\n{bad}\n", "ERROR")

add_test("T", "[1;2 3]\nT\n", "ERROR")

assert len(tests) == 500, f"Expected 500 cases, got {len(tests)}"
os.makedirs(TEST_DIR, exist_ok=True)

passed = 0
failures = []
print(f"Running {len(tests)} tests using: {EXECUTABLE}")

for index, (operator, input_text, expected) in enumerate(tests, start=1):
    expected_text = expected_string(expected)
    input_path = os.path.join(TEST_DIR, f"{index:03d}_input.txt")
    expected_path = os.path.join(TEST_DIR, f"{index:03d}_expected.txt")
    with open(input_path, "w", encoding="utf-8", newline="\n") as file:
        file.write(input_text)
    with open(expected_path, "w", encoding="utf-8", newline="\n") as file:
        file.write(expected_text)

    try:
        completed = subprocess.run(
            [EXECUTABLE],
            input=input_text,
            text=True,
            capture_output=True,
            check=False,
            timeout=10,
        )
        actual = completed.stdout.strip()
        if completed.returncode != 0:
            ok = False
        elif expected == "ERROR":
            ok = actual == "ERROR"
        elif isinstance(expected, list):
            ok = matrix_close(read_matrix_output(actual), expected)
        else:
            actual_value = complex(actual.replace("i", "j"))
            ok = abs(actual_value - expected) <= 3e-4 * max(1.0, abs(expected))
    except (OSError, ValueError, subprocess.TimeoutExpired) as error:
        actual = str(error)
        ok = False

    print(f"{index:03d} {operator:<8} {'PASS' if ok else 'FAIL'}")
    if ok:
        passed += 1
    else:
        failures.append(index)
        print(f"  expected: {expected_text}")
        print(f"  got:      {actual}")

print(f"Summary: {passed} / {len(tests)} passed")
if failures:
    print("Failed test numbers: " + ", ".join(f"{number:03d}" for number in failures))
    sys.exit(1)
