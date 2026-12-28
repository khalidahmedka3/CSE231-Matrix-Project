
// Matrix Input & Parsing
#include <iostream>
#include <string>
#include <cmath>
#include <cstdlib>
#include <sstream>
#include <climits>
using namespace std;

// Global: shared by all team members
const int MAX_SIZE = 100;

struct Matrix {
    int rows;
    int cols;
    float re[MAX_SIZE][MAX_SIZE];   // real parts
    float im[MAX_SIZE][MAX_SIZE];   // imaginary parts
};
// Parsing functions
// Converts the whole string to float. Fails on anything left over.
static bool toFloat(const string& s, float& value) {
    if (s.empty() || s.find_first_not_of("0123456789.+-eE") != string::npos)
        return false;
    char* end;
    value = strtof(s.c_str(), &end);
    return *end == '\0' && isfinite(value);
}

// Accepts: 5, -2.5, 3+4i, 3-i, 4i, -i, i
static bool parseValue(string s, float& re, float& im) {
    re = 0;
    im = 0;
    if (s.empty()) return false;
    if (s[s.size() - 1] != 'i') return toFloat(s, re);   // real number only

    s.erase(s.size() - 1);                               // remove the i
    if (s.empty() || s == "+") { im = 1; return true; }
    if (s == "-") { im = -1; return true; }

    size_t separation = string::npos;
    for (size_t k = 1; k < s.size(); k++) {
        if ((s[k] == '+' || s[k] == '-') &&
            s[k - 1] != 'e' && s[k - 1] != 'E')
            separation = k;
    }

    if (separation == string::npos)
        return toFloat(s, im);

    if (!toFloat(s.substr(0, separation), re)) return false;
    string imaginary = s.substr(separation);
    if (imaginary == "+") { im = 1; return true; }
    if (imaginary == "-") { im = -1; return true; }
    return toFloat(imaginary, im);
}

bool parseMatrix(const string& text, Matrix& m) {
    size_t first = text.find_first_not_of(" \t\r\n");
    size_t last = text.find_last_not_of(" \t\r\n");
    if (first == string::npos) return false;
    if (text[first] != '[' || text[last] != ']' || first == last) return false;

    string content = text.substr(first + 1, last - first - 1);
    if (content.find('[') != string::npos || content.find(']') != string::npos)
        return false;
    if (!content.empty() && (content.front() == ';' || content.back() == ';'))
        return false;

    m.rows = 0;
    m.cols = 0;
    stringstream rows(content);
    string rowText;
    while (getline(rows, rowText, ';')) {
        if (m.rows >= MAX_SIZE || rowText.empty()) return false;

        stringstream values(rowText);
        string token;
        int col = 0;
        while (values >> token) {
            if (col >= MAX_SIZE) return false;
            if (!parseValue(token, m.re[m.rows][col], m.im[m.rows][col]))
                return false;
            col++;
        }
        if (col == 0) return false;
        if (m.rows == 0) m.cols = col;
        else if (col != m.cols) return false;
        m.rows++;
    }
    if (m.rows == 0) return false;
    return true;
}

bool addMatrices(const Matrix& a, const Matrix& b, Matrix& result) {
    if (a.rows != b.rows || a.cols != b.cols) {
        return false;
    }
    result.rows = a.rows;
    result.cols = a.cols;
    for (int i = 0; i < a.rows; i++) {
        for (int j = 0; j < a.cols; j++) {
            result.re[i][j] = a.re[i][j] + b.re[i][j];
            result.im[i][j] = a.im[i][j] + b.im[i][j];
        }
    }
    return true;
}
bool subtractMatrices(const Matrix& a, const Matrix& b, Matrix& result) {
    if (a.rows != b.rows || a.cols != b.cols) {
        return false;
    }
    result.rows = a.rows;
    result.cols = a.cols;
    for (int i = 0; i < a.rows; i++) {
        for (int j = 0; j < a.cols; j++) {
            result.re[i][j] = a.re[i][j] - b.re[i][j];
            result.im[i][j] = a.im[i][j] - b.im[i][j];
        }
    }
    return true;
}

// Helper functions for Complex Matrix Math

static void makeIdentity(Matrix& I, int n) {
    I.rows = n;
    I.cols = n;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            I.re[i][j] = (i == j) ? 1.0f : 0.0f;
            I.im[i][j] = 0.0f;
        }
    }
}

static void copyMatrix(const Matrix& src, Matrix& dst) {
    dst.rows = src.rows;
    dst.cols = src.cols;
    for (int i = 0; i < src.rows; i++) {
        for (int j = 0; j < src.cols; j++) {
            dst.re[i][j] = src.re[i][j];
            dst.im[i][j] = src.im[i][j];
        }
    }
}

static bool multiplyComplex(const Matrix& A, const Matrix& B, Matrix& C) {
    if (A.rows <= 0 || A.cols <= 0 || B.rows <= 0 || B.cols <= 0) return false;
    if (A.cols != B.rows) return false;
    if (A.rows > MAX_SIZE || B.cols > MAX_SIZE) return false;

    Matrix temp;
    temp.rows = A.rows;
    temp.cols = B.cols;

    for (int i = 0; i < A.rows; i++) {
        for (int j = 0; j < B.cols; j++) {
            float sumRe = 0.0f;
            float sumIm = 0.0f;
            for (int k = 0; k < A.cols; k++) {
                float a = A.re[i][k], b = A.im[i][k];
                float c = B.re[k][j], d = B.im[k][j];
                sumRe += (a * c - b * d);
                sumIm += (a * d + b * c);
            }
            temp.re[i][j] = sumRe;
            temp.im[i][j] = sumIm;
        }
    }

    copyMatrix(temp, C);
    return true;
}


// Transpose (T) & Power (^)


// Standard Transpose: out[j][i] = in[i][j]
// conjugate = true only if it is wanted
bool transposeMatrix(const Matrix& m, Matrix& out, bool conjugate = false) {
    if (m.rows <= 0 || m.cols <= 0) return false;
    if (m.rows > MAX_SIZE || m.cols > MAX_SIZE) return false;

    Matrix temp;
    temp.rows = m.cols;
    temp.cols = m.rows;

    for (int i = 0; i < m.rows; i++) {
        for (int j = 0; j < m.cols; j++) {
            temp.re[j][i] = m.re[i][j];
            temp.im[j][i] = conjugate ? -m.im[i][j] : m.im[i][j];
        }
    }

    copyMatrix(temp, out);
    return true;
}

// Matrix Power (^)

bool matrixPower(const Matrix& m, int exp, Matrix& result, string& errorMsg) {
    if (m.rows <= 0 || m.cols <= 0) {
        errorMsg = "Error: Empty matrix.";
        return false;
    }
    if (m.rows != m.cols) {
        errorMsg = "Error: Matrix power requires a square matrix (rows == cols).";
        return false;
    }
    if (exp < 0) {
        errorMsg = "Error: Negative exponent is not supported directly in Power (use Inverse first).";
        return false;
    }

    int n = m.rows;
    Matrix acc;
    makeIdentity(acc, n);

    if (exp == 0) {
        copyMatrix(acc, result);
        return true;
    }

    Matrix base;
    copyMatrix(m, base);

    int e = exp;
    while (e > 0) {
        if (e & 1) {
            if (!multiplyComplex(acc, base, acc)) {
                errorMsg = "Error: Multiplication failed during matrix power.";
                return false;
            }
        }
        e >>= 1;
        if (e > 0) {
            if (!multiplyComplex(base, base, base)) {
                errorMsg = "Error: Squaring failed during matrix power.";
                return false;
            }
        }
    }

    copyMatrix(acc, result);
    return true;
}


// Printing


static void printMatrix(const Matrix& m) {
    cout << "[";

    for (int i = 0; i < m.rows; i++) {
        for (int j = 0; j < m.cols; j++) {
            float r = m.re[i][j];
            float im = m.im[i][j];

            if (fabs(r) < 1e-6f) r = 0.0f;
            if (fabs(im) < 1e-6f) im = 0.0f;

            if (j > 0) cout << " ";
            if (im == 0.0f) {
                cout << r;
            }
            else if (r == 0.0f) {
                if (im == 1.0f) cout << "i";
                else if (im == -1.0f) cout << "-i";
                else cout << im << "i";
            }
            else {
                cout << r;
                if (im > 0.0f) cout << "+" << im << "i";
                else cout << im << "i";
            }
        }

        if (i < m.rows - 1) cout << ";";
    }

    cout << "]\n";
}

// Determinant & Inverse PART - Bilal
// Paste after the parsing part (it uses struct Matrix and MAX_SIZE from there)

// Work arrays: left half holds A, right half is used only by inverse.
// double is used inside the calculations to reduce rounding errors.
double wr[MAX_SIZE][2 * MAX_SIZE];   // real parts
double wi[MAX_SIZE][2 * MAX_SIZE];   // imaginary parts

// Copies A into the work arrays, so the original matrix is not changed.
void loadWork(const Matrix& a) {
    for (int i = 0; i < a.rows; i++)
        for (int j = 0; j < a.cols; j++) {
            wr[i][j] = a.re[i][j];
            wi[i][j] = a.im[i][j];
        }
}

// Size of a complex number: |re + im i|
double magnitude(double re, double im) {
    return sqrt(re * re + im * im);
}

// Returns the row (from k down) with the largest value in column k,
// or -1 if they are all zero (the matrix is singular).
int findPivot(const Matrix& a, int k) {
    int best = k;
    for (int i = k + 1; i < a.rows; i++)
        if (magnitude(wr[i][k], wi[i][k]) > magnitude(wr[best][k], wi[best][k]))
            best = i;

    // rounding can leave a tiny number instead of 0,
    // so compare with the largest original value in this column
    double largest = 0;
    for (int i = 0; i < a.rows; i++)
        if (magnitude(a.re[i][k], a.im[i][k]) > largest)
            largest = magnitude(a.re[i][k], a.im[i][k]);

    if (magnitude(wr[best][k], wi[best][k]) <= largest * 0.000001) return -1;
    return best;
}

void swapRows(int r1, int r2, int width) {
    for (int j = 0; j < width; j++) {
        double temp = wr[r1][j];     // swap the real parts
        wr[r1][j] = wr[r2][j];
        wr[r2][j] = temp;

        temp = wi[r1][j];            // swap the imaginary parts
        wi[r1][j] = wi[r2][j];
        wi[r2][j] = temp;
    }
}

// row[target] = row[target] - (fr + fi i) * row[source]
void subtractRow(int target, int source, double fr, double fi, int width) {
    for (int j = 0; j < width; j++) {
        double re = fr * wr[source][j] - fi * wi[source][j];
        double im = fr * wi[source][j] + fi * wr[source][j];
        wr[target][j] -= re;
        wi[target][j] -= im;
    }
}

// (a + bi) / (c + di)
void divideComplex(double a, double b, double c, double d,
                          double& re, double& im) {
    double bottom = c * c + d * d;
    re = (a * c + b * d) / bottom;
    im = (b * c - a * d) / bottom;
}

// Returns false (ERROR) if the matrix is not square.
// A singular matrix is valid here: its determinant is 0.
bool determinant(const Matrix& a, double& detRe, double& detIm) {
    if (a.rows != a.cols) return false;
    int n = a.rows;
    loadWork(a);
    detRe = 1;
    detIm = 0;

    for (int k = 0; k < n; k++) {
        int p = findPivot(a, k);
        if (p == -1) { detRe = 0; detIm = 0; return true; }
        if (p != k) {
            swapRows(p, k, n);
            detRe = -detRe;          // each swap flips the sign
            detIm = -detIm;
        }

        // make everything below the pivot zero
        for (int i = k + 1; i < n; i++) {
            double fr, fi;
            divideComplex(wr[i][k], wi[i][k], wr[k][k], wi[k][k], fr, fi);
            subtractRow(i, k, fr, fi, n);
        }

        // det = det * pivot
        double re = detRe * wr[k][k] - detIm * wi[k][k];
        double im = detRe * wi[k][k] + detIm * wr[k][k];
        detRe = re;
        detIm = im;
    }
    return true;
}

// Returns false (ERROR) if the matrix is not square or has no inverse.
bool inverse(const Matrix& a, Matrix& result) {
    if (a.rows != a.cols) return false;
    int n = a.rows;
    loadWork(a);

    // put the identity matrix on the right: [A | I]
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            wr[i][n + j] = (i == j) ? 1 : 0;
            wi[i][n + j] = 0;
        }

    for (int k = 0; k < n; k++) {
        int p = findPivot(a, k);
        if (p == -1) return false;   // singular
        if (p != k) swapRows(p, k, 2 * n);

        // divide the pivot row by the pivot, so the pivot becomes 1
        double pr = wr[k][k], pi = wi[k][k];
        for (int j = 0; j < 2 * n; j++) {
            double re, im;
            divideComplex(wr[k][j], wi[k][j], pr, pi, re, im);
            wr[k][j] = re;
            wi[k][j] = im;
        }

        // make the rest of the column zero (above and below)
        for (int i = 0; i < n; i++)
            if (i != k) subtractRow(i, k, wr[i][k], wi[i][k], 2 * n);
    }

    // now it is [I | inverse]: copy the right half
    result.rows = n;
    result.cols = n;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            result.re[i][j] = (float)wr[i][n + j];
            result.im[i][j] = (float)wi[i][n + j];
        }
    return true;
}

// Prints the determinant (one number, possibly complex)
void printValue(double re, double im) {
    if (fabs(re) < 1e-6) re = 0;
    if (fabs(im) < 1e-6) im = 0;
    if (im == 0) {
        cout << re;
    }
    else if (re == 0) {
        if (im == 1) cout << "i";
        else if (im == -1) cout << "-i";
        else cout << im << "i";
    }
    else {
        cout << re;
        if (im > 0) cout << "+" << im << "i";
        else cout << im << "i";
    }
}

//  Division
bool divide(const Matrix& a, const Matrix& b, Matrix& result) {
    static Matrix inv;
    if(!inverse(b,inv))
        return false;
    if(!multiplyComplex(a, inv, result))
        return false;
    return true;
}

int main() {
    static Matrix A, B, C;
    string line, op;

    if (!getline(cin, line) || !parseMatrix(line, A)) { cout << "ERROR"; return 0; }

    if (!getline(cin, op)) { cout << "ERROR"; return 0; }

    bool ok = false;

    if (op == "+" || op == "-" || op == "*" || op == "/") {
        if (!getline(cin, line) || !parseMatrix(line, B)) { cout << "ERROR"; return 0; }

        if (op == "+") ok = addMatrices(A, B, C);
        else if (op == "-") ok = subtractMatrices(A, B, C);
        else if (op == "*") ok = multiplyComplex(A, B, C);
        else ok = divide(A, B, C);
    }
    else if (op == "^") {
        if (!getline(cin, line)) { cout << "ERROR"; return 0; }

        size_t first = line.find_first_not_of(" \t\r\n");
        size_t last = line.find_last_not_of(" \t\r\n");
        if (first == string::npos) { cout << "ERROR"; return 0; }
        string powerText = line.substr(first, last - first + 1);
        if (powerText.empty() ||
            powerText.find_first_not_of("0123456789") != string::npos) {
            cout << "ERROR"; return 0;
        }

        char* end = nullptr;
        unsigned long long powerValue = strtoull(powerText.c_str(), &end, 10);
        if (end == nullptr || *end != '\0' || powerValue == 0 ||
            powerValue > (unsigned long long)INT_MAX) {
            cout << "ERROR"; return 0;
        }

        string msg;   // required by matrixPower, not printed
        ok = matrixPower(A, (int)powerValue, C, msg);
    }
    else if (op == "T") ok = transposeMatrix(A, C);
    else if (op == "I") ok = inverse(A, C);
    else if (op == "D") {
        double re, im;
        if (!determinant(A, re, im)) { cout << "ERROR"; return 0; }
        printValue(re, im);
        return 0;
    }

    if (!ok) { cout << "ERROR"; return 0; }
    printMatrix(C);
    return 0;
}
