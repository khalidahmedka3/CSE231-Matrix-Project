/// multiply PATR
#include <iostream>
#include <cmath>
using namespace std;

const int MAX_SIZE = 100;

struct Matrix {
    int rows;
    int cols;
    float re[MAX_SIZE][MAX_SIZE];
    float im[MAX_SIZE][MAX_SIZE];
};
// FIRST CHECK DIMENTIONS AND NO OF COLM& ROW (VALIDATION)
bool multiplyMatrix(const Matrix& a, const Matrix& b, Matrix& result) { 
    if (a.cols != b.rows) return false;
    if (a.rows <= 0 || a.rows > MAX_SIZE ||
        a.cols <= 0 || a.cols > MAX_SIZE ||  
        b.rows <= 0 || b.rows > MAX_SIZE ||
        b.cols <= 0 || b.cols > MAX_SIZE) {
        return false;
    }

    // Use temp so passing result as &a or &b doesn't overwrite inputs
    Matrix temp;
    temp.rows = a.rows;
    temp.cols = b.cols;

    for (int i = 0; i < a.rows; i++) {
        for (int j = 0; j < b.cols; j++) {
            float sumRe = 0.0;
            float sumIm = 0.0;
            for (int k = 0; k < a.cols; k++) {
                // Complex & REAL multiply: (aRe + i*aIm)(bRe + i*bIm)
                sumRe += a.re[i][k] * b.re[k][j] - a.im[i][k] * b.im[k][j];
                sumIm += a.re[i][k] * b.im[k][j] + a.im[i][k] * b.re[k][j];
            }
            temp.re[i][j] = sumRe;
            temp.im[i][j] = sumIm;
        }
    }

    result = temp; 
    return true;
}

static bool sameFloat(float x, float y) {
    return fabs(x - y) < 0.001f;
}
// TEST MAIN
int main() {
    Matrix a = {}, b = {}, res = {};

    // 1) Real 2x2 * 2x2
    a.rows = 2; a.cols = 2;
    a.re[0][0] = 1; a.re[0][1] = 2;
    a.re[1][0] = 3; a.re[1][1] = 4;

    b.rows = 2; b.cols = 2;
    b.re[0][0] = 2; b.re[0][1] = 0;
    b.re[1][0] = 1; b.re[1][1] = 2;

    if (multiplyMatrix(a, b, res) &&
        sameFloat(res.re[0][0], 4) && sameFloat(res.re[0][1], 4) &&
        sameFloat(res.re[1][0], 10) && sameFloat(res.re[1][1], 8)) {
        cout << "PASS real 2x2" << endl;
    }
    else {
        cout << "FAIL real 2x2" << endl;
    }

    // 2) Complex: (1 + 2i) * (3 - i) = 5 + 5i
    Matrix c1 = {}, c2 = {};
    c1.rows = 1; c1.cols = 1; c1.re[0][0] = 1; c1.im[0][0] = 2;
    c2.rows = 1; c2.cols = 1; c2.re[0][0] = 3; c2.im[0][0] = -1;

    if (multiplyMatrix(c1, c2, res) &&
        sameFloat(res.re[0][0], 5) && sameFloat(res.im[0][0], 5)) {
        cout << "PASS complex" << endl;
    }
    else {
        cout << "FAIL complex" << endl;
    }

    // 3) Aliasing: A = A * A
    if (multiplyMatrix(a, a, a) &&
        sameFloat(a.re[0][0], 7) && sameFloat(a.re[0][1], 10) &&
        sameFloat(a.re[1][0], 15) && sameFloat(a.re[1][1], 22)) {
        cout << "PASS aliasing" << endl;
    }
    else {
        cout << "FAIL aliasing" << endl;
    }

    // 4) Dimension mismatch -> false
    Matrix bad = {};
    bad.rows = 3; bad.cols = 2;
    if (!multiplyMatrix(b, bad, res)) {
        cout << "PASS mismatch" << endl;
    }
    else {
        cout << "FAIL mismatch" << endl;
    }

    return 0;
}