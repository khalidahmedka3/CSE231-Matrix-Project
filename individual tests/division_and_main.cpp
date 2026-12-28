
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

        if (line.empty() || line.size() > 9 ||
            line.find_first_not_of("0123456789") != string::npos ||
            atoi(line.c_str()) == 0) { cout << "ERROR"; return 0; }

        string msg;   // required by matrixPower, not printed
        ok = matrixPower(A, atoi(line.c_str()), C, msg);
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
