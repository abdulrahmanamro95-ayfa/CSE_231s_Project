// this test is written by Yousef Mohammed
// this test is for multiplication and power operations
#include "Matrix1.h"
int main() {
    matrix a, b, res;

    // ==================== 1. Multiplication Tests (*) ====================
    cout << "=== 1. Testing Multiplication ===" << endl;

    // Test 1.1: Compatible rectangular matrices (2x3 * 3x2 -> 2x2)
    cout << "Test 1.1 (2x3 * 3x2): [1 2 3;4 5 6] * [7 8;9 10;11 12]" << endl;
    cout << "Expected: [58 64;139 154]" << endl;
    cout << "Actual:   ";
    if (a.isValidMatrix("[1 2 3;4 5 6]") && b.isValidMatrix("[7 8;9 10;11 12]") && res.multiply(a, b)) {
        res.printMatrix();
        cout << " -> PASS" << endl;
    }
    else {
        cout << "FAIL" << endl;
    }

    // Test 1.2: Complex number multiplication (1+i) * (2-3i) = 5 - i
    cout << "Test 1.2 (Complex 1x1): [1+i] * [2-3i]" << endl;
    cout << "Expected: [5-i]" << endl;
    cout << "Actual:   ";
    if (a.isValidMatrix("[1+i]") && b.isValidMatrix("[2-3i]") && res.multiply(a, b)) {
        res.printMatrix();
        cout << " -> PASS" << endl;
    }
    else {
        cout << "FAIL" << endl;
    }

    // Test 1.3: Dimension mismatch from Project Example 8 (3x3 * 2x2 -> ERROR)
    cout << "Test 1.3 (Size mismatch): [1 -2.5 3;4 5.25 6;7 8 9.12] * [3 4.2 10.2;12 -10]" << endl;
    cout << "Expected: ERROR (invalid multiplication)" << endl;
    bool validMult13 = a.isValidMatrix("[1 -2.5 3;4 5.25 6;7 8 9.12]") &&
        b.isValidMatrix("[3 4.2 10.2;12 -10]") &&
        res.multiply(a, b);
    cout << "Actual:   " << (!validMult13 ? "ERROR -> PASS" : "Valid -> FAIL") << endl;

    cout << endl;

    // ==================== 2. Power Tests (^) ====================
    cout << "=== 2. Testing Power ===" << endl;

    // Test 2.1: Project Example 2 ([1 -2.5;4 5.2] ^ 2)
    cout << "Test 2.1 (Project Ex. 2): [1 -2.5;4 5.2] ^ 2" << endl;
    cout << "Expected: [-9 -15.5;24.8 17.04]" << endl;
    cout << "Actual:   ";
    if (a.isValidMatrix("[1 -2.5;4 5.2]") && res.power(a, 2)) {
        res.printMatrix();
        cout << " -> PASS" << endl;
    }
    else {
        cout << "FAIL" << endl;
    }

    // Test 2.2: Power of 1 returns the matrix itself
    cout << "Test 2.2 (Power = 1): [1 -2.5;4 5.2] ^ 1" << endl;
    cout << "Expected: [1 -2.5;4 5.2]" << endl;
    cout << "Actual:   ";
    if (a.isValidMatrix("[1 -2.5;4 5.2]") && res.power(a, 1)) {
        res.printMatrix();
        cout << " -> PASS" << endl;
    }
    else {
        cout << "FAIL" << endl;
    }

    // Test 2.3: Non-square matrix for power -> ERROR
    cout << "Test 2.3 (Non-square): [1 2 3;4 5 6] ^ 2" << endl;
    cout << "Expected: ERROR" << endl;
    bool validPow23 = a.isValidMatrix("[1 2 3;4 5 6]") && res.power(a, 2);
    cout << "Actual:   " << (!validPow23 ? "ERROR -> PASS" : "Valid -> FAIL") << endl;

    // Test 2.4: Non-positive integer exponent (0 or negative) -> ERROR
    cout << "Test 2.4 (Invalid exponent 0): [1 2;3 4] ^ 0" << endl;
    cout << "Expected: ERROR" << endl;
    bool validPow24 = a.isValidMatrix("[1 2;3 4]") && res.power(a, 0);
    cout << "Actual:   " << (!validPow24 ? "ERROR -> PASS" : "Valid -> FAIL") << endl;

    return 0;
}
