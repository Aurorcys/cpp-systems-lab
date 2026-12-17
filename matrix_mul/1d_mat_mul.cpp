#include <iostream>
#include <chrono>

using namespace std;
using namespace chrono;

// 1D matmul algorithm
int* mat_mul(int* A, int* B, int A_rows, int A_cols, int B_rows, int B_cols) {
	if (A_cols != B_rows) {
		cerr << "Dimension mismatch!\n";
		return nullptr;
	}
	
	int* result = new int[A_rows*B_cols]();
	
	for (int A_row=0; A_row < A_rows; A_row++) {
		for (int A_col=0; A_col < A_cols; A_col++) {
			for (int B_col=0; B_col < B_cols; B_col++) {
				result[A_row*B_cols + B_col] += A[A_row*A_cols + A_col] * B[A_col*B_cols + B_col];
			}
		}
	}
	return result;
}	




int main() {
	int matrix1[] = {4, 1, 6, 7, 4, 2, 6, 9, 8};
	int matrix1_rows = 3;
	int matrix1_cols = 3;

	int matrix2[] = {6, 5, 8, 3, 5, 5, 9, 0, 1};
	int matrix2_rows = 3;
	int matrix2_cols = 3;
	//printing of matrices first
	for (int mat1_row=0; mat1_row < matrix1_rows; mat1_row++) {
		for (int mat1_col=0; mat1_col < matrix1_cols; mat1_col++) {
			cout << matrix1[mat1_row* matrix1_cols + mat1_col] << " ";
		}
		cout << "\n";
	}
	cout << "\n";
	for (int mat2_row=0; mat2_row < matrix2_rows; mat2_row++) {
		for (int mat2_col=0; mat2_col < matrix2_cols; mat2_col++) {
			cout << matrix2[mat2_row* matrix2_cols + mat2_col] << " ";
		}
		cout << "\n";
	}
	// stopwatch start
	auto start = steady_clock::now();

	//function call for mat_mul
	int* product = mat_mul(matrix1, matrix2, matrix1_rows, matrix1_cols, matrix2_rows, matrix2_cols);
	
	auto end = steady_clock::now();
	auto elapsed = duration_cast<nanoseconds>(end - start);

	if (product == nullptr) {
		return 1;
	}
	cout << "\n";
	
	for (int product_row=0; product_row < matrix1_rows; product_row++) {
		for (int product_col=0; product_col < matrix2_cols; product_col++) {
			cout << product[product_row* matrix2_cols + product_col] << " ";
		}
		cout << "\n";
	}
	cout << "\n" << "Took: " << elapsed.count() << "ns" << "\n"; 
	cout << "YESSSS" << "\n";
	delete[] product;
	return 0;
}
