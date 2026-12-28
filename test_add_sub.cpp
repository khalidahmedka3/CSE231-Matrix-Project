#include <iostream>
#include <cmath>
#include "Matrix.h"
using namespace std;

void showSimpleMatrix(const Matrix& m) {
    cout << "[";
    for (int i = 0; i < m.rows; i++) {
        for (int j = 0; j < m.cols; j++) {
            if (m.im[i][j] == 0) {
                cout << m.re[i][j];
            }
            else if (m.re[i][j] == 0) {
                cout << m.im[i][j] << "i";
            }
            else if (m.im[i][j] > 0) {
                cout << m.re[i][j] << "+" << m.im[i][j] << "i";
            }
            else {
                cout << m.re[i][j] << m.im[i][j] << "i";
            }
            if (j < m.cols - 1) {
                cout << " ";
            }
        }
        if (i < m.rows - 1) {
            cout << ";";
        }
    }
    cout << "]" << endl;
}

int main() {
    Matrix a, b, r;

    a.rows = 3;
    a.cols = 3;
    float a1[3][3] = {
        { 1, -2.5f, 3 },
        { 4, 5.25f, 6 },
        { 7, 8, 9.12f }
    };
    b.rows = 3;
    b.cols = 3;
    float b1[3][3] = {
        { 3, 4.2f, 10.2f },
        { 12, -1, 0 },
        { 67, 2, 13 }
    };
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            a.re[i][j] = a1[i][j];
            a.im[i][j] = 0;
            b.re[i][j] = b1[i][j];
            b.im[i][j] = 0;
        }
    }

    cout << "Test 1 (Add Real - Example 1)" << endl;
    cout << "Expected: [4 1.7 13.2;16 4.25 6;74 10 22.12]" << endl;
    bool ok1 = addMatrices(a, b, r);
    cout << "Actual:   ";
    showSimpleMatrix(r);
    if (ok1 &&
        fabs(r.re[0][0] - 4.0f) < 0.001f &&
        fabs(r.re[0][1] - 1.7f) < 0.001f &&
        fabs(r.re[0][2] - 13.2f) < 0.001f &&
        fabs(r.re[1][0] - 16.0f) < 0.001f &&
        fabs(r.re[1][1] - 4.25f) < 0.001f &&
        fabs(r.re[1][2] - 6.0f) < 0.001f &&
        fabs(r.re[2][0] - 74.0f) < 0.001f &&
        fabs(r.re[2][1] - 10.0f) < 0.001f &&
        fabs(r.re[2][2] - 22.12f) < 0.001f) {
        cout << "PASS" << endl << endl;
    }
    else {
        cout << "FAIL" << endl << endl;
    }

    a.rows = 2;
    a.cols = 2;
    b.rows = 2;
    b.cols = 2;
    a.re[0][0] = 2; a.im[0][0] = 3;
    a.re[0][1] = 1; a.im[0][1] = -1;
    a.re[1][0] = 0; a.im[1][0] = 4;
    a.re[1][1] = 5; a.im[1][1] = 0;

    b.re[0][0] = 1; b.im[0][0] = 1;
    b.re[0][1] = -1; b.im[0][1] = 2;
    b.re[1][0] = 2; b.im[1][0] = -1;
    b.re[1][1] = 3; b.im[1][1] = 0;

    cout << "Test 2 (Add Complex)" << endl;
    cout << "Expected: [3+4i 1i;2+3i 8]" << endl;
    bool ok2 = addMatrices(a, b, r);
    cout << "Actual:   ";
    showSimpleMatrix(r);
    if (ok2 &&
        r.re[0][0] == 3 && r.im[0][0] == 4 &&
        r.re[0][1] == 0 && r.im[0][1] == 1 &&
        r.re[1][0] == 2 && r.im[1][0] == 3 &&
        r.re[1][1] == 8 && r.im[1][1] == 0) {
        cout << "PASS" << endl << endl;
    }
    else {
        cout << "FAIL" << endl << endl;
    }

    a.re[0][0] = 5; a.im[0][0] = 3;
    a.re[0][1] = 2; a.im[0][1] = -1;
    a.re[1][0] = 0; a.im[1][0] = 0;
    a.re[1][1] = 0; a.im[1][1] = 4;

    b.re[0][0] = 2; b.im[0][0] = 1;
    b.re[0][1] = 2; b.im[0][1] = 1;
    b.re[1][0] = -1; b.im[1][0] = 0;
    b.re[1][1] = 0; b.im[1][1] = 3;

    cout << "Test 3 (Subtract Complex)" << endl;
    cout << "Expected: [3+2i -2i;1 1i]" << endl;
    bool ok3 = subtractMatrices(a, b, r);
    cout << "Actual:   ";
    showSimpleMatrix(r);
    if (ok3 &&
        r.re[0][0] == 3 && r.im[0][0] == 2 &&
        r.re[0][1] == 0 && r.im[0][1] == -2 &&
        r.re[1][0] == 1 && r.im[1][0] == 0 &&
        r.re[1][1] == 0 && r.im[1][1] == 1) {
        cout << "PASS" << endl << endl;
    }
    else {
        cout << "FAIL" << endl << endl;
    }

    a.rows = 2;
    a.cols = 2;
    b.rows = 2;
    b.cols = 3;

    cout << "Test 4 (Size Mismatch)" << endl;
    bool ok4Add = addMatrices(a, b, r);
    bool ok4Sub = subtractMatrices(a, b, r);
    if (!ok4Add && !ok4Sub) {
        cout << "Expected: ERROR (false)" << endl;
        cout << "Actual:   ERROR (false)" << endl;
        cout << "PASS" << endl;
    }
    else {
        cout << "FAIL" << endl;
    }

    return 0;
}