#include <iostream>
#include <sstream>
#include <fstream>
#include <string> //js in case
#include <vector> //1d is fine they say
#include <random>
#include <variant>
#include <stdexcept>
using namespace std;
using CellValue = variant<monostate, int, double, string>;


// helper function
CellValue ParseTypes(const string& RawText) {
	if (RawText.empty()) {
		return monostate{};
	}
	try {
		size_t pos = 0;
		double num = stod(RawText, &pos); 
		if (pos == RawText.size()) {
			return num;
		}
	} catch (...) {
	}
	try {
		size_t pos = 0;
		int num = stoi(RawText, &pos);
		if (pos == RawText.size()) {
			return num;
		}
	} catch (...) {
	}
	return RawText;
}




struct Data_Matrix {
	size_t num_cols = 0;
	size_t dim = 0;
	int stop_col_count = 0;
	vector<CellValue> data;

	void load_csv(const string& filename) {
		ifstream file(filename);
		if (!file.is_open()) {
			throw runtime_error("Could not open the CSV file");
		}
		string line;
		while (getline(file, line)) {
			stringstream ss(line);
			string cell;
			dim++;
			while (getline(ss, cell, ',')) {
				data.push_back(ParseTypes(cell));
				if (stop_col_count != 1) {
					num_cols++;
				}
				stop_col_count = 1;
			}
		}
	}
};

/*
struct Weight_Matrix {
	size_t hidden_size = 0;
	size_t dim = 0;
	vector<double> weight;

	void init_weight(size_t hid_dim, size_t inp_dim, string init_type) {
		hidden_size = hid_dim;
		dim = inp_dim;
		if (init_type = "gaussian") {
			
		}
		
	}

	void init_gaussian(size_t rows, size_t cols, double mean=0.0, double stddev = 1.0) {
		
	}

};	
*/

void print_cell(CellValue tmp) {
	if (tmp.index() == 0) {
			cout << "Empty" << "\n";
	} else if (tmp.index() == 1) {
			cout << get<int>(tmp) << "\n";
	} else if (tmp.index() == 2) {
			cout << get<double>(tmp) << "\n";
	} else if (tmp.index() == 3) {
			cout << get<string>(tmp) << "\n";
	}
}



int main() {
	try {
		Data_Matrix train_df;
		Data_Matrix test_df;
	
		train_df.load_csv("./data/train.csv");
		test_df.load_csv("./data/test.csv");
		
		int print_count = 10;
		for (int i=0; i < print_count; i++) {
			print_cell(train_df.data[i]);
			print_cell(test_df.data[i]);
		}

	} catch (const exception& e) {
		cerr << "Error: " << e.what() << "\n";
		return 1;
	}
	return 0;

}
