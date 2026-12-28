// test_transpose_det.cpp
// Written by Abdullah Mohamed
// Tests the transposeOf (T) and determinantOf (D) functions of the matrix class
#include "Matrix1.h"
int main() {
    static matrix m, r;

    // ==================== 1. transposeOf (T) Tests ====================
    cout << "=== 1. Testing transposeOf() ===" << endl;

    // Test 1.1: PDF Example 3 (2x2 real matrix)
    cout << "Test 1.1 (PDF Example 3): [1 -2.5;4 5.2]" << endl;
    cout << "Expected: [1 4;-2.5 5.2]" << endl;
    cout << "Actual:   ";
    if (m.isValidMatrix("[1 -2.5;4 5.2]")) {
        r.transposeOf(m);
        r.printMatrix();
        bool pass = (fabs(r.getReal(0, 0) - 1.0f) < 1e-4f &&
                     fabs(r.getReal(0, 1) - 4.0f) < 1e-4f &&
                     fabs(r.getReal(1, 0) - (-2.5f)) < 1e-4f &&
                     fabs(r.getReal(1, 1) - 5.2f) < 1e-4f);
        cout << (pass ? " -> PASS" : " -> FAIL") << endl;
    }
    else {
        cout << "ERROR -> FAIL" << endl;
    }

    // Test 1.2: Rectangular matrix (2x3 -> 3x2)
    cout << "Test 1.2 (Rectangular 2x3): [1 2 3;4 5 6]" << endl;
    cout << "Expected: [1 4;2 5;3 6]" << endl;
    cout << "Actual:   ";
    if (m.isValidMatrix("[1 2 3;4 5 6]")) {
        r.transposeOf(m);
        r.printMatrix();
        bool pass = (fabs(r.getReal(0, 1) - 4.0f) < 1e-4f &&
                     fabs(r.getReal(1, 0) - 2.0f) < 1e-4f &&
                     fabs(r.getReal(2, 1) - 6.0f) < 1e-4f);
        cout << (pass ? " -> PASS" : " -> FAIL") << endl;
    }
    else {
        cout << "ERROR -> FAIL" << endl;
    }

    // Test 1.3: Complex matrix (2x2)
    cout << "Test 1.3 (Complex 2x2): [1+2i 3-i;4i 5]" << endl;
    cout << "Expected: [1+2i 4i;3-i 5]" << endl;
    cout << "Actual:   ";
    if (m.isValidMatrix("[1+2i 3-i;4i 5]")) {
        r.transposeOf(m);
        r.printMatrix();
        bool pass = (fabs(r.getReal(0, 1) - 0.0f) < 1e-4f &&
                     fabs(r.getImaginary(0, 1) - 4.0f) < 1e-4f &&
                     fabs(r.getReal(1, 0) - 3.0f) < 1e-4f &&
                     fabs(r.getImaginary(1, 0) - (-1.0f)) < 1e-4f);
        cout << (pass ? " -> PASS" : " -> FAIL") << endl;
    }
    else {
        cout << "ERROR -> FAIL" << endl;
    }

    // Test 1.4: Single row matrix (1x3 -> 3x1)
    cout << "Test 1.4 (Row vector 1x3): [7 -2 i]" << endl;
    cout << "Expected: [7;-2;i]" << endl;
    cout << "Actual:   ";
    if (m.isValidMatrix("[7 -2 i]")) {
        r.transposeOf(m);
        r.printMatrix();
        bool pass = (fabs(r.getReal(0, 0) - 7.0f) < 1e-4f &&
                     fabs(r.getReal(1, 0) - (-2.0f)) < 1e-4f &&
                     fabs(r.getImaginary(2, 0) - 1.0f) < 1e-4f);
        cout << (pass ? " -> PASS" : " -> FAIL") << endl;
    }
    else {
        cout << "ERROR -> FAIL" << endl;
    }

    cout << endl;

    // ==================== 2. determinantOf (D) Tests ====================
    cout << "=== 2. Testing determinantOf() ===" << endl;

    // Test 2.1: PDF Example 4 (2x2 real matrix)
    cout << "Test 2.1 (PDF Example 4): [1 -2.5;4 5.2]" << endl;
    cout << "Expected: 15.2" << endl;
    cout << "Actual:   ";
    if (m.isValidMatrix("[1 -2.5;4 5.2]")) {
        m.determinantOf();
        cout << endl;
    }

    // Test 2.2: 3x3 real matrix
    cout << "Test 2.2 (Real 3x3): [2 1 3;0 4 5;1 0 6]" << endl;
    cout << "Expected: 41" << endl;
    cout << "Actual:   ";
    if (m.isValidMatrix("[2 1 3;0 4 5;1 0 6]")) {
        m.determinantOf();
        cout << endl;
    }

    // Test 2.3: Complex 2x2 matrix
    cout << "Test 2.3 (Complex 2x2): [1+i 2;1 3-i]" << endl;
    cout << "Expected: 2+2i" << endl;
    cout << "Actual:   ";
    if (m.isValidMatrix("[1+i 2;1 3-i]")) {
        m.determinantOf();
        cout << endl;
    }

    // Test 2.4: Singular matrix (determinant = 0)
    cout << "Test 2.4 (Singular 2x2): [1 2;2 4]" << endl;
    cout << "Expected: 0" << endl;
    cout << "Actual:   ";
    if (m.isValidMatrix("[1 2;2 4]")) {
        m.determinantOf();
        cout << endl;
    }

    // Test 2.5: PDF Example 7 (Non-square matrix -> ERROR)
    cout << "Test 2.5 (PDF Example 7 - Non-square): [1 -2.5 10;4 5.2 12]" << endl;
    cout << "Expected: ERROR" << endl;
    cout << "Actual:   ";
    if (m.isValidMatrix("[1 -2.5 10;4 5.2 12]")) {
        m.determinantOf();
        cout << endl;
    }

    return 0;
}
