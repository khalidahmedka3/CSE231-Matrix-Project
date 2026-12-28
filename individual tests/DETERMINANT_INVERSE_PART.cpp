// Determinant & Inverse PART - Bilal
#include <iostream>
#include <cmath>
using namespace std;

const int MAX_SIZE = 100;

struct Matrix {
    int rows;
    int cols;
    float re[MAX_SIZE][MAX_SIZE];   // real parts
    float im[MAX_SIZE][MAX_SIZE];   // imaginary parts
};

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

bool sameValue(double x, double y) {
    return fabs(x - y) < 0.0001;
}

// TEST MAIN
Matrix a, res;   // global: each matrix is about 80 KB

int main() {
    double re, im;

    // 1) Real determinant: [1 -2.5;4 5.2] = 15.2
    a.rows = 2; a.cols = 2;
    a.re[0][0] = 1; a.re[0][1] = -2.5f;
    a.re[1][0] = 4; a.re[1][1] = 5.2f;

    if (determinant(a, re, im) && sameValue(re, 15.2) && sameValue(im, 0))
        cout << "PASS real determinant = " << re << endl;
    else
        cout << "FAIL real determinant" << endl;

    // 2) Inverse of the same matrix: [0.3421 0.1645;-0.2632 0.0658]
    if (inverse(a, res) &&
        sameValue(res.re[0][0], 0.3421) && sameValue(res.re[0][1], 0.1645) &&
        sameValue(res.re[1][0], -0.2632) && sameValue(res.re[1][1], 0.0658))
        cout << "PASS real inverse" << endl;
    else
        cout << "FAIL real inverse" << endl;

    // 3) Complex determinant: [1+i 2;3 4-i] = -1+3i
    a.re[0][0] = 1; a.im[0][0] = 1;
    a.re[0][1] = 2;
    a.re[1][0] = 3;
    a.re[1][1] = 4; a.im[1][1] = -1;

    if (determinant(a, re, im) && sameValue(re, -1) && sameValue(im, 3))
        cout << "PASS complex determinant" << endl;
    else
        cout << "FAIL complex determinant" << endl;

    // 4) Complex inverse: [-0.7-1.1i 0.2+0.6i;0.3+0.9i 0.2-0.4i]
    if (inverse(a, res) &&
        sameValue(res.re[0][0], -0.7) && sameValue(res.im[0][0], -1.1) &&
        sameValue(res.re[0][1], 0.2) && sameValue(res.im[0][1], 0.6) &&
        sameValue(res.re[1][0], 0.3) && sameValue(res.im[1][0], 0.9) &&
        sameValue(res.re[1][1], 0.2) && sameValue(res.im[1][1], -0.4))
        cout << "PASS complex inverse" << endl;
    else
        cout << "FAIL complex inverse" << endl;

    // 5) Singular matrix [1 2;2 4]: determinant is 0, no inverse
    a.re[0][0] = 1; a.im[0][0] = 0;
    a.re[0][1] = 2;
    a.re[1][0] = 2;
    a.re[1][1] = 4; a.im[1][1] = 0;

    if (determinant(a, re, im) && re == 0 && im == 0 && !inverse(a, res))
        cout << "PASS singular" << endl;
    else
        cout << "FAIL singular" << endl;

    // 6) Not square (2x3) -> false
    a.cols = 3;
    if (!determinant(a, re, im) && !inverse(a, res))
        cout << "PASS not square" << endl;
    else
        cout << "FAIL not square" << endl;

    return 0;
}
