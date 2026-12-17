#include <iostream>
#include <vector>


using namespace std;
using Matrix = vector<vector<int>>;




// why add & is because to not copy, but directly use
// Matrix multiplication with 2d structure rather than 1d
Matrix mat_mul(const Matrix& A, const Matrix& B) {
	int rowsA = A.size();
	int colsB = B[0].size();

	Matrix result(rowsA, vector<int>(colsB, 0));

	for (int row_A = 0; row_A < A.size(); row_A++) {
		for (int col_A = 0; col_A < A[0].size(); col_A++) {
			for (int col_B = 0; col_B < B[0].size(); col_B++) {
				result[row_A][col_B] += A[row_A][col_A] * B[col_A][col_B];
			}
		}
	}
	return result;
}






int main() {
	int rows = 3;
	int cols = 4;
	Matrix matrix1 = {
		{1, 2, 5},
		{3, 1, 9},
		{9, 1, 4}
	};

	Matrix matrix2 = {
		{9, 2, 1},
		{8, 4, 6},
		{7, 7, 3}
	};

	for (const auto& row : matrix1) {
		for (int val : row) {
			cout << val << " ";
		}
		cout << "\n";
	}
	cout << "\n";
	for (const auto& row : matrix2) {
		for (int val : row) {
			cout << val << " ";
		}
		cout << "\n";
	}
	cout << "\n";
	Matrix product = mat_mul(matrix1, matrix2);
	for (const auto& row : product) {
		for (int val : row) {
			cout << val << " ";
		}
		cout << "\n";
	}
	return 0;
	}
		
