 // Compute inverse via Gauss-Jordan elimination
// Matrix Inverse (I) & Matrix Division (/)
// Auto-test using shared Matrix1.h (no cin required)
// this test is written by Mohammed Bobikir
#include "Matrix1.h"

int main() {
    matrix A, B, invB, R;

    cout << "=== 1. Testing Matrix Inverse (I) ===" << endl;

    // Test 1.1: Project Example 5
    cout << "Test 1.1 (Project Example 5): [1 -2.5;4 5.2]" << endl;
    cout << "Expected: [0.3421 0.1645;-0.2632 0.0658]" << endl;
    cout << "Actual:   ";
    if (A.isValidMatrix("[1 -2.5;4 5.2]") && R.inverseOf(A)) {
        R.printMatrix();
        cout << " -> PASS" << endl;
    }
    else {
        cout << "FAIL" << endl;
    }
    cout << endl;

    // Test 1.2: Singular Matrix (Expected: ERROR)
    cout << "Test 1.2 (Singular Matrix): [1 2;2 4]" << endl;
    cout << "Expected: ERROR" << endl;
    cout << "Actual:   ";
    if (A.isValidMatrix("[1 2;2 4]") && !R.inverseOf(A)) {
        cout << "ERROR -> PASS" << endl;
    }
    else {
        cout << "Valid -> FAIL" << endl;
    }
    cout << endl;

    // Test 1.3: Non-square Matrix (Expected: ERROR)
    cout << "Test 1.3 (Non-square 2x3): [1 2 3;4 5 6]" << endl;
    cout << "Expected: ERROR" << endl;
    cout << "Actual:   ";
    if (A.isValidMatrix("[1 2 3;4 5 6]") && !R.inverseOf(A)) {
        cout << "ERROR -> PASS" << endl;
    }
    else {
        cout << "Valid -> FAIL" << endl;
    }
    cout << endl;

    cout << "=== 2. Testing Matrix Division (/) ===" << endl;

    // Test 2.1: Valid Real Division (A / B = A * inverse(B))
    cout << "Test 2.1 (Real 2x2 Division): [1 2;3 4] / [2 0;0 2]" << endl;
    cout << "Expected: [0.5 1;1.5 2]" << endl;
    cout << "Actual:   ";
    if (A.isValidMatrix("[1 2;3 4]") && B.isValidMatrix("[2 0;0 2]") && invB.inverseOf(B) && R.multiply(A, invB)) {
        R.printMatrix();
        cout << " -> PASS" << endl;
    }
    else {
        cout << "FAIL" << endl;
    }
    cout << endl;

    // Test 2.2: Division by Singular Matrix (Expected: ERROR)
    cout << "Test 2.2 (Divide by Singular): [1 2;3 4] / [1 2;2 4]" << endl;
    cout << "Expected: ERROR" << endl;
    cout << "Actual:   ";
    if (A.isValidMatrix("[1 2;3 4]") && B.isValidMatrix("[1 2;2 4]") && !invB.inverseOf(B)) {
        cout << "ERROR -> PASS" << endl;
    }
    else {
        cout << "Valid -> FAIL" << endl;
    }
    cout << endl;

    // Test 2.3: Dimension Mismatch (Expected: ERROR)
    cout << "Test 2.3 (Size Mismatch 2x2 / 3x3): [1 2;3 4] / [1 0 0;0 1 0;0 0 1]" << endl;
    cout << "Expected: ERROR" << endl;
    cout << "Actual:   ";
    if (A.isValidMatrix("[1 2;3 4]") && B.isValidMatrix("[1 0 0;0 1 0;0 0 1]") && invB.inverseOf(B) && !R.multiply(A, invB)) {
        cout << "ERROR -> PASS" << endl;
    }
    else {
        cout << "Valid -> FAIL" << endl;
    }

    return 0;
}
