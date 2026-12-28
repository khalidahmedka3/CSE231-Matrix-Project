import os
import subprocess

BASE_DIR = os.path.dirname(os.path.abspath(__file__))
TEST_DIR = os.path.join(BASE_DIR, "tests")
EXECUTABLE = os.path.join(BASE_DIR, "matrix")


os.makedirs(TEST_DIR, exist_ok=True)

tests = [
    ("01", "+", "[1 -2.5 3;4 5.25 6;7 8 9.12]\n+\n[3 4.2 10.2;12 -1 0;67 2 13]\n", "[4 1.7 13.2;16 4.25 6;74 10 22.12]"),
    ("02", "+", "[1+i 2-i;-i 3]\n+\n[2-i i;4+i 1]\n", "[3 2;4 4]"),
    ("03", "+", "[1.5 -2;0 4]\n+\n[-1.5 2;3 -4]\n", "[0 0;3 0]"),
    ("04", "+", "[1 2;3 4]\n+\n[1 2]\n", "ERROR"),
    ("05", "+", "[1 2;3]\n+\n[1 2;3 4]\n", "ERROR"),

    ("06", "-", "[5 3;2 -1]\n-\n[1 1;4 2]\n", "[4 2;-2 -3]"),
    ("07", "-", "[3+i 2-i]\n-\n[1-i 4+i]\n", "[2+2i -2-2i]"),
    ("08", "-", "[0 -2.5;4 5.2]\n-\n[1 2.5;-4 5.2]\n", "[-1 -5;8 0]"),
    ("09", "-", "[1 2]\n-\n[1;2]\n", "ERROR"),
    ("10", "-", "[1 2;3]\n-\n[1 2;3 4]\n", "ERROR"),

    ("11", "*", "[1 2;3 4]\n*\n[5 6;7 8]\n", "[19 22;43 50]"),
    ("12", "*", "[1+i 2-i]\n*\n[3-i;4+i]\n", "[13]"),
    ("13", "*", "[1 0 2;0 1 1]\n*\n[1 2;3 4;5 6]\n", "[11 14;8 10]"),
    ("14", "*", "[1 2;3 4]\n*\n[1 2]\n", "ERROR"),
    ("15", "*", "[1 2 3;4 5 6]\n*\n[1 2;3 4]\n", "ERROR"),

    ("16", "^", "[1 -2.5;4 5.2]\n^\n2\n", "[-9 -15.5;24.8 17.04]"),
    ("17", "^", "[1 0;0 1]\n^\n4\n", "[1 0;0 1]"),
    ("18", "^", "[i 0;0 i]\n^\n2\n", "[-1 0;0 -1]"),
    ("19", "^", "[1 2;3 4]\n^\n0\n", "ERROR"),
    ("20", "^", "[1 2;3 4]\n^\n2.5\n", "ERROR"),

    ("21", "T", "[1 -2.5;4 5.2]\nT\n", "[1 4;-2.5 5.2]"),
    ("22", "T", "[1+i 2-i]\nT\n", "[1+1i;2-1i]"),
    ("23", "T", "[1 2 3]\nT\n", "[1;2;3]"),
    ("24", "T", "[1 2;3]\nT\n", "ERROR"),
    ("25", "T", "[1 2;;3 4]\nT\n", "ERROR"),

    ("26", "D", "[1 -2.5;4 5.2]\nD\n", "15.2"),
    ("27", "D", "[1+i]\nD\n", "1+1i"),
    ("28", "D", "[2 0 1;0 3 0;1 0 2]\nD\n", "9"),
    ("29", "D", "[1 -2.5 10;4 5.2 12]\nD\n", "ERROR"),
    ("30", "D", "[1 2;3]\nD\n", "ERROR"),

    ("31", "I", "[1 -2.5;4 5.2]\nI\n", "[0.342105 0.164474;-0.263158 0.0657895]"),
    ("32", "I", "[2 0;0 4]\nI\n", "[0.5 0;0 0.25]"),
    ("33", "I", "[i 0;0 i]\nI\n", "[-i 0;0 -i]"),
    ("34", "I", "[1 2;2 4]\nI\n", "ERROR"),
    ("35", "I", "[1 2 3;4 5 6]\nI\n", "ERROR"),

    ("36", "/", "[1 2;3 4]\n/\n[2 0;0 2]\n", "[0.5 1;1.5 2]"),
    ("37", "/", "[1+i 2-i]\n/\n[1-i]\n", "ERROR"),
    ("38", "/", "[1 0;0 1]\n/\n[2 1;1 2]\n", "[0.666667 -0.333333;-0.333333 0.666667]"),
    ("39", "/", "[1 2]\n/\n[1]\n", "ERROR"),
    ("40", "/", "[1 2;3 4]\n/\n[1 2;2 4]\n", "ERROR"),
]

for number, operator_name, input_text, expected in tests:
    with open(os.path.join(TEST_DIR, f"{number}_input.txt"), "w", newline="\n") as f:
        f.write(input_text)
    with open(os.path.join(TEST_DIR, f"{number}_expected.txt"), "w", newline="\n") as f:
        f.write(expected)

print("Test Operator Result")
passed = 0
for number, operator_name, input_text, expected in tests:
    try:
        actual = subprocess.run(
            [EXECUTABLE],
            input=input_text,
            text=True,
            capture_output=True,
            check=True,
        ).stdout.strip()
    except Exception as error:
        actual = f"RUN_ERROR: {error}"

    ok = actual == expected
    if ok:
        passed += 1
    print(f"{number}    {operator_name:<8} {'PASS' if ok else 'FAIL'}")
    if not ok:
        print(f"  expected: {expected}")
        print(f"  got:      {actual}")

print(f"Summary: {passed} / {len(tests)} passed")
