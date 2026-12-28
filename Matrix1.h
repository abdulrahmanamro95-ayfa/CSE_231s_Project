
#include <iostream>
#include <cmath>
#include <string>
#include <sstream>
#include <vector>
#include <cstdlib>
#include <cctype>
#include <complex>
using namespace std;
class matrix
{
private:
	int rows, colns;
	float re[100][100], im[100][100];

public:
	matrix() : rows(0), colns(0) {}
	void setSize(int r, int c)
	{
		rows = r;
		colns = c;
	}

	void setElement(int i, int j, float real, float imag)
	{
		re[i][j] = real;
		im[i][j] = imag;
	}

	float getReal(int i, int j) const
	{
		return re[i][j];
	}

	float getImaginary(int i, int j) const
	{
		return im[i][j];
	}

	bool readPart(string part, float& real, float& imag, bool& isImagOut)
	{
		if (part.empty())
		{
			return false;
		}
		bool isImag = (part.back() == 'i' || part.back() == 'I');
		isImagOut = isImag;

		if (isImag)
		{
			part.pop_back();
			if (part.empty() || part == "+")
			{
				imag = 1;
				return true;
				// if the part is just "i" or "+i",this code shows just i;
			}
			else if (part == "-")
			{
				imag = -1;
				return true;
				// if the part is just "-i",this code shows -i;
			}
		}

		if (part.empty())
		{
			return false;
			// if the part is empty after removing 'i', it's invalid
		}

		char* end = nullptr;
		float value = strtof(part.c_str(), &end);
		if (*end != '\0' || !isfinite(value))
		{
			return false;
		}

		if (isImag)
		{
			imag = value;
		}
		else
		{
			real = value;
		}
		return true;
	}

	bool isValidMatrix(const string& input)
		// checks if the input string is a valid matrix representation and fills the matrix if valid
	{
		if (input.length() < 3 || input.front() != '[' || input.back() != ']' || input[1] == ';' || input[input.length() - 2] == ';')
		{
			return false;
			// checks the outer shape of the input
		}
		string temporary = input.substr(1, input.length() - 2);
		stringstream ss(temporary);
		string row, tokens;
		int i = 0;

		while (getline(ss, row, ';'))
		{
			stringstream rowStream(row);
			int j = 0;
			while (rowStream >> tokens)
			{
				if (i >= 100 || j >= 100)
				{
					return false;
					//makes sure that maximum size of matrix is not exceeded
				}
				float real = 0, imag = 0;
				int p = -1;
				for (int k = 1; k < static_cast<int>(tokens.size()); k++)
				{
					if (tokens[k] == '+' || tokens[k] == '-')
					{
						if (tokens[k - 1] == '+' || tokens[k - 1] == '-')
						{
							return false;
							// looks for repeated '+' or '-' signs which are invalid in a number representation
						}
						if (tokens[k - 1] != 'e' && tokens[k - 1] != 'E')
						{
							p = k;
						}
					}
				}

				if (p == -1)
				{
					bool isImag = false;
					if (!readPart(tokens, real, imag, isImag))
						return false;
					// if there is no '+' or '-' sign in the middle, it means the number is either real or imaginary, but not both
				}
				else
				{
					bool isImag1 = false, isImag2 = false;
					if (!readPart(tokens.substr(0, p), real, imag, isImag1) ||
						!readPart(tokens.substr(p), real, imag, isImag2))
					{
						return false;
					}
					if (isImag1 == isImag2)
					{
						return false;
					}
				}
				setElement(i, j, real, imag);
				j++;
			}
			if (j == 0)
			{
				return false;
				// if a row is empty, it's invalid
			}
			if (i == 0)
			{
				colns = j;
				// sets the number of columns based on the first row
			}
			else if (j != colns)
			{
				return false;
				// if the number of columns in subsequent rows doesn't match the first row, it's invalid
			}
			i++;
		}
		rows = i;
		return true;
	}

	void printMatrix() const
	{
		// prints the matrix in the specified format
		int i = 0, j = 0;
		cout << "[";
		for (i = 0; i < rows; i++)
		{
			if (i > 0)
			{
				cout << ";";
			}
			for (j = 0; j < colns; j++)
			{
				if (j > 0)
				{
					cout << " ";
				}
				float a = getReal(i, j), b = getImaginary(i, j);
				if (fabs(a) < 1e-5f) a = 0.0f;
				if (fabs(b) < 1e-5f) b = 0.0f;

				if (b == 0)
				{
					cout << a;
				}
				else
				{
					if (a != 0)
					{
						cout << a;
						if (b > 0)
							cout << "+";
					}
					if (b == 1)
					{
						cout << "i";
					}
					else if (b == -1)
					{
						cout << "-i";
					}
					else
					{
						cout << b << "i";
					}
				}
			}
		}
		cout << "]";
	}

	void transposeOf(const matrix& A)
	{
		int i = 0, j = 0;
		rows = A.colns;
		colns = A.rows;
		for (i = 0; i < A.rows; i++)
		{
			for (j = 0; j < A.colns; j++)
			{
				re[j][i] = A.re[i][j];
				im[j][i] = A.im[i][j];
			}
		}
		// transposes the matrix A and stores the result in the current matrix
	}

	void determinantOf() const
	{
		if (colns != rows || rows <= 0)
		{
			cout << "ERROR";
			return;
		}
		int n = rows;
		vector<vector<complex<float>>> mat(n, vector<complex<float>>(n));
		for (int i = 0; i < n; i++)
		{
			for (int j = 0; j < n; j++)
			{
				mat[i][j] = complex<float>(re[i][j], im[i][j]);
			}
		}
		complex<float> det(1, 0);
		for (int k = 0; k < n; k++)
		{
			int pivot = k;
			for (int i = k + 1; i < n; i++)
			{
				if (abs(mat[i][k]) > abs(mat[pivot][k]))
				{
					pivot = i;
				}
			}
			if (abs(mat[pivot][k]) < 1e-6)
			{
				det = 0;
				break;
			}
			if (pivot != k)
			{
				swap(mat[k], mat[pivot]);
				det *= -1;
			}
			det *= mat[k][k];
			for (int i = k + 1; i < n; i++)
			{
				complex<float> factor = mat[i][k] / mat[k][k];
				for (int j = k; j < n; j++)
				{
					mat[i][j] -= factor * mat[k][j];
				}
			}
			// performs Gaussian elimination to compute the determinant of the matrix
		}
		float a = round(det.real() * 10000) / 10000;
		float b = round(det.imag() * 10000) / 10000;
		if (fabs(a) < 1e-5f) a = 0.0f;
		if (fabs(b) < 1e-5f) b = 0.0f;

		if (b == 0)
		{
			cout << a;
		}
		else
		{
			if (a != 0)
			{
				cout << a;
				if (b > 0)
					cout << "+";
			}
			if (b == 1)
			{
				cout << "i";
			}
			else if (b == -1)
			{
				cout << "-i";
			}
			else
			{
				cout << b << "i";
			}
		}
		// prints the determinant in the specified format
	}

	bool inverseOf(const matrix& A)
	{
		if (A.rows != A.colns || A.rows <= 0)
		{
			return false;
		}
		int n = A.rows;
		vector<vector<complex<float>>> mat(n, vector<complex<float>>(2 * n));
		for (int i = 0; i < n; i++)
		{
			for (int j = 0; j < n; j++)
			{
				mat[i][j] = complex<float>(A.re[i][j], A.im[i][j]);
			}
			mat[i][n + i] = complex<float>(1, 0);
		}
		for (int k = 0; k < n; k++)
		{
			int pivot = k;
			for (int i = k + 1; i < n; i++)
			{
				if (abs(mat[i][k]) > abs(mat[pivot][k]))
				{
					pivot = i;
				}
			}
			if (abs(mat[pivot][k]) < 1e-6)
			{
				return false;
			}
			if (pivot != k)
			{
				swap(mat[k], mat[pivot]);
			}
			for (int i = 0; i < n; i++)
			{
				if (i != k)
				{
					complex<float> factor = mat[i][k] / mat[k][k];
					for (int j = k; j < 2 * n; j++)
					{
						mat[i][j] -= factor * mat[k][j];
					}
				}
			}
		}
		rows = colns = n;
		for (int i = 0; i < n; i++)
		{
			for (int j = 0; j < n; j++)
			{
				complex<float> v = mat[i][n + j] / mat[i][i];
				re[i][j] = v.real();
				im[i][j] = v.imag();
			}
		}
		return true;
		// computes the inverse of matrix A using Gaussian elimination and stores the result in the current matrix
	}

	bool add(const matrix& A, const matrix& B)
	{
		if (A.rows != B.rows || A.colns != B.colns)
		{
			return false;
		}
		rows = A.rows;
		colns = A.colns;
		for (int i = 0; i < rows; i++)
		{
			for (int j = 0; j < colns; j++)
			{
				re[i][j] = A.re[i][j] + B.re[i][j];
				im[i][j] = A.im[i][j] + B.im[i][j];
			}
		}
		return true;
		// adds matrices A and B and stores the result in the current matrix
	}

	bool subtract(const matrix& A, const matrix& B)
	{
		if (A.rows != B.rows || A.colns != B.colns)
		{
			return false;
		}
		rows = A.rows;
		colns = A.colns;
		for (int i = 0; i < rows; i++)
		{
			for (int j = 0; j < colns; j++)
			{
				re[i][j] = A.re[i][j] - B.re[i][j];
				im[i][j] = A.im[i][j] - B.im[i][j];
			}
		}
		return true;
		// subtracts matrix B from matrix A and stores the result in the current matrix
	}

	bool multiply(const matrix& A, const matrix& B)
	{
		if (A.colns != B.rows)
		{
			return false;
		}
		rows = A.rows;
		colns = B.colns;
		for (int i = 0; i < A.rows; i++)
		{
			for (int j = 0; j < B.colns; j++)
			{
				re[i][j] = 0;
				im[i][j] = 0;
				for (int k = 0; k < A.colns; k++)
				{
					re[i][j] += A.re[i][k] * B.re[k][j] - A.im[i][k] * B.im[k][j];
					im[i][j] += A.re[i][k] * B.im[k][j] + A.im[i][k] * B.re[k][j];
				}
			}
		}
		return true;
		// multiplies matrices A and B and stores the result in the current matrix
	}

	bool power(const matrix& A, int n)
	{
		if (A.rows != A.colns || n <= 0)
		{
			return false;
		}
		*this = A;
		static matrix temporary;
		for (int i = 1; i < n; i++)
		{
			temporary.multiply(*this, A);
			*this = temporary;
		}
		return true;
		// raises matrix A to the power of n and stores the result in the current matrix
	}
};
// end of matrix class definitionce