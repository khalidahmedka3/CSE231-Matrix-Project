#include <iostream>
#include <string>
#include <cmath>
#include <cstdlib>

using namespace std;


const int MAX_SIZE = 100;

struct Matrix {
    int rows;
    int cols;
    float re[MAX_SIZE][MAX_SIZE];   // real parts
    float im[MAX_SIZE][MAX_SIZE];   // imaginary parts
};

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
    for (int i = 0; i < m.rows; i++) {
        cout << "[ ";
        for (int j = 0; j < m.cols; j++) {
            float r = m.re[i][j];
            float im = m.im[i][j];
            if (fabs(r) < 1e-6f) r = 0.0f;
            if (fabs(im) < 1e-6f) im = 0.0f;

            cout << r;
            if (im > 0.0f) cout << "+" << im << "i";
            else if (im < 0.0f) cout << im << "i";

            if (j + 1 < m.cols) cout << "  ";
        }
        cout << " ]" << (i + 1 < m.rows ? ";\n" : "\n");
    }
}


//  Test


int main() {
    Matrix A;
    A.rows = 2;
    A.cols = 2;

    // A = [ 1+i   2 ; 0   1-i ]
    A.re[0][0] = 1;  A.im[0][0] = 1;
    A.re[0][1] = 2;  A.im[0][1] = 0;
    A.re[1][0] = 0;  A.im[1][0] = 0;
    A.re[1][1] = 1;  A.im[1][1] = -1;

    Matrix T, P0, P3;
    string err;

    cout << "A:\n";
    printMatrix(A);

    if (transposeMatrix(A, T)) {
        cout << "\nTranspose (T):\n";
        printMatrix(T);
    }

    if (matrixPower(A, 0, P0, err)) {
        cout << "\nA^0:\n";
        printMatrix(P0);
    } else {
        cout << err << "\n";
    }

    if (matrixPower(A, 3, P3, err)) {
        cout << "\nA^3:\n";
        printMatrix(P3);
    } else {
        cout << err << "\n";
    }

    // Test invalid case: non-square matrix
    Matrix rect;
    rect.rows = 2;
    rect.cols = 3;
    if (!matrixPower(rect, 2, P3, err)) {
        cout << "\nInvalid Power test -> " << err << "\n";
    }

    return 0;
}
