// test_main2 
// this test is written by Pola Albeir
#include "Matrix1.h"
int main() 
{
	matrix A, B, R;

	// --- PART 1: REAL NUMBER TEST CASES (Example 1 from PDF) ---
	A.setSize(3, 3);
	A.setElement(0, 0, 1.0f, 0.0f); A.setElement(0, 1, -2.5f, 0.0f); A.setElement(0, 2, 3.0f, 0.0f);
	A.setElement(1, 0, 4.0f, 0.0f); A.setElement(1, 1, 5.25f, 0.0f); A.setElement(1, 2, 6.0f, 0.0f);
	A.setElement(2, 0, 7.0f, 0.0f); A.setElement(2, 1, 8.0f, 0.0f);  A.setElement(2, 2, 9.12f, 0.0f);

	B.setSize(3, 3);
	B.setElement(0, 0, 3.0f, 0.0f);  B.setElement(0, 1, 4.2f, 0.0f);  B.setElement(0, 2, 10.2f, 0.0f);
	B.setElement(1, 0, 12.0f, 0.0f); B.setElement(1, 1, -1.0f, 0.0f); B.setElement(1, 2, 0.0f, 0.0f);
	B.setElement(2, 0, 67.0f, 0.0f); B.setElement(2, 1, 2.0f, 0.0f);  B.setElement(2, 2, 13.0f, 0.0f);

	// Test 1: Real Addition
	R.add(A, B);
	cout << "Test 1 Real Add Expected: [4 1.7 13.2;16 4.25 6;74 10 22.12]" << endl;
	cout << "Test 1 Real Add Actual:   "; R.printMatrix(); cout << endl << endl;

	// Test 2: Real Subtraction
	R.subtract(A, B);
	cout << "Test 2 Real Sub Expected: [-2 -6.7 -7.2;-8 6.25 6;-60 6 -3.88]" << endl;
	cout << "Test 2 Real Sub Actual:   "; R.printMatrix(); cout << endl << endl;

	// --- PART 2: COMPLEX NUMBER TEST CASES ---
	A.setSize(2, 2);
	A.setElement(0, 0, 1.0f, 2.0f);  A.setElement(0, 1, 3.0f, 0.0f);
	A.setElement(1, 0, 0.0f, -1.0f); A.setElement(1, 1, 4.0f, 0.0f);

	B.setSize(2, 2);
	B.setElement(0, 0, 2.0f, -1.0f); B.setElement(0, 1, 0.5f, 0.0f);
	B.setElement(1, 0, 0.0f, 3.0f);  B.setElement(1, 1, -2.0f, 0.0f);

	// Test 3: Complex Addition
	R.add(A, B);
	cout << "Test 3 Complex Add Expected: [3+i 3.5;2i 2]" << endl;
	cout << "Test 3 Complex Add Actual:   "; R.printMatrix(); cout << endl << endl;

	// Test 4: Complex Subtraction
	R.subtract(A, B);
	cout << "Test 4 Complex Sub Expected: [-1+3i 2.5;-4i 6]" << endl;
	cout << "Test 4 Complex Sub Actual:   "; R.printMatrix(); cout << endl << endl;

	// --- PART 3: ERROR HANDLING ---
	// Test 5: Dimension Mismatch -> Must fail (ERROR)
	B.setSize(2, 3);
	cout << "Test 5 Size Mismatch -> ERROR: " << (!R.add(A, B) && !R.subtract(A, B) ? "PASS" : "FAIL") << endl;

	return 0;
}
