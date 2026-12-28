// test_main1 which teests the readPart, isValidMatrix, and printMatrix functions of the matrix class
// this test is written by Abdulrahman Amro
#include "Matrix1.h"
    int main() {
        matrix m;

        // ==================== 1. readPart Tests ====================
        cout << "=== 1. Testing readPart() ===" << endl;
        float r = 0, im = 0;
        bool isImag = false;

        // Test 1.1: Pure real
        r = 0; im = 0;
        bool ok1 = m.readPart("-3.5", r, im, isImag);
        cout << "Input: -3.5 | Expected: valid, real=-3.5, isImag=0 | Actual: "
            << (ok1 && r == -3.5f && !isImag ? "PASS" : "FAIL") << endl;

        // Test 1.2: Unit imaginary (i)
        r = 0; im = 0;
        bool ok2 = m.readPart("i", r, im, isImag);
        cout << "Input: i    | Expected: valid, imag=1, isImag=1    | Actual: "
            << (ok2 && im == 1.0f && isImag ? "PASS" : "FAIL") << endl;

        // Test 1.3: Negative unit imaginary (-i)
        r = 0; im = 0;
        bool ok3 = m.readPart("-i", r, im, isImag);
        cout << "Input: -i   | Expected: valid, imag=-1, isImag=1   | Actual: "
            << (ok3 && im == -1.0f && isImag ? "PASS" : "FAIL") << endl;

        // Test 1.4: Invalid text
        r = 0; im = 0;
        bool ok4 = m.readPart("abc", r, im, isImag);
        cout << "Input: abc  | Expected: invalid (false)            | Actual: "
            << (!ok4 ? "PASS" : "FAIL") << endl;

        cout << endl;

        // ==================== 2. isValidMatrix Tests ====================
        cout << "=== 2. Testing isValidMatrix() ===" << endl;

        // Test 2.1: Valid complex matrix
        cout << "Test 2.1 (Valid Complex): [1+2i -3i;4.5 0]" << endl;
        cout << "Expected: Valid -> [1+2i -3i;4.5 0]" << endl;
        cout << "Actual:   ";
        if (m.isValidMatrix("[1+2i -3i;4.5 0]")) {
            m.printMatrix();
            cout << " -> PASS" << endl;
        }
        else {
            cout << "ERROR -> FAIL" << endl;
        }

        // Test 2.2: Inconsistent columns (ERROR)
        cout << "Test 2.2 (Inconsistent cols): [1 -2.5 10;4 5.2]" << endl;
        cout << "Expected: ERROR" << endl;
        cout << "Actual:   " << (!m.isValidMatrix("[1 -2.5 10;4 5.2]") ? "ERROR -> PASS" : "Valid -> FAIL") << endl;

        // Test 2.3: Double signs (ERROR)
        cout << "Test 2.3 (Double sign ++): [1++2i 3;4 5]" << endl;
        cout << "Expected: ERROR" << endl;
        cout << "Actual:   " << (!m.isValidMatrix("[1++2i 3;4 5]") ? "ERROR -> PASS" : "Valid -> FAIL") << endl;

        // Test 2.4: Missing brackets (ERROR)
        cout << "Test 2.4 (Missing bracket): 1 2;3 4]" << endl;
        cout << "Expected: ERROR" << endl;
        cout << "Actual:   " << (!m.isValidMatrix("1 2;3 4]") ? "ERROR -> PASS" : "Valid -> FAIL") << endl;

        cout << endl;

        // ==================== 3. printMatrix Tests ====================
        cout << "=== 3. Testing printMatrix() ===" << endl;

        // Test 3.1: Special formatting (0, +i, -i, pure imag, complex)
        cout << "Test 3.1 (Formatting): [0 i -i;2+i 3-i -2i]" << endl;
        cout << "Expected: [0 i -i;2+i 3-i -2i]" << endl;
        cout << "Actual:   ";
        if (m.isValidMatrix("[0 i -i;2+i 3-i -2i]")) {
            m.printMatrix();
            cout << " -> PASS" << endl;
        }
        else {
            cout << "ERROR -> FAIL" << endl;
        }

        // Test 3.2: Tiny float near zero (avoiding -0 or 1e-7)
        m.setElement(0, 0, -1e-7f, 1e-7f);
        cout << "Test 3.2 (Near zero cleanup): -1e-7 + 1e-7i" << endl;
        cout << "Expected: First element prints as 0" << endl;
        cout << "Actual:   ";
        m.printMatrix();
        cout << endl;

        return 0;
    }
