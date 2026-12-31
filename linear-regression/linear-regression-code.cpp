#include <iostream>
#include <sstream>
#include <fstream>
#include <string> //js in case
#include <vector> //1d is fine they say
#include <random>
#include <variant>
#include <stdexcept>
#include <unordered_map>
using namespace std;
using CellValue = variant<monostate, int, double, string>;


// helper function
CellValue ParseTypes(const string& RawText) {
	if (RawText.empty()) {
		return monostate{};
	}
	try {
		size_t pos = 0;
		int num = stoi(RawText, &pos);
		if (pos == RawText.size()) {
			return num;
		}
	} catch (...) {
	}
	try {
		size_t pos = 0;
		double num = stod(RawText, &pos); 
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
	string file_path;
	
	void load_csv(const string& filename, bool remove_column_name) {
		bool toggle_rm_col_name = remove_column_name;
		file_path = filename;
		ifstream file(filename);
		if (!file.is_open()) {
			throw runtime_error("Could not open the CSV file");
		}
		string line;
		while (getline(file, line)) {
			if (toggle_rm_col_name) {
				toggle_rm_col_name = false;
				continue;
			}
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
	Data_Matrix edit_cols(vector<string>& col_names, string select_or_remove) {
		// edit is 1 if selecting, and 0 if removing
		bool edit;
		if (select_or_remove == "select") {
			cout << "Selecting columns" << "\n";
			edit = true;
		} else if (select_or_remove == "remove") {
			cout << "Removing columns" << "\n";
			edit = false;
		} else {
			throw runtime_error(select_or_remove + " is not valid. Please select a valid select_or_remove variable, select or remove");
		}

		// finding column indices to remove or keep from given column names
		// checking if there is a file_path
		if (file_path.empty()) {
			throw runtime_error("The file_path variable is empty, please give a file_path using load_csv");
		}
		
		// reading the csv
		ifstream file(file_path);
		if (!file.is_open()) {
			throw runtime_error("Could not open the CSV file");
		}
		string line;
		getline(file, line);
		stringstream ss(line);
		string cell;
		vector<int> edit_col_indices;
		int counting_idx = 0;
		while (getline(ss, cell, ',')) {
			if (find(col_names.begin(), col_names.end(), cell) != col_names.end()) {
				cout << "Found col: " << cell << "\n";
				edit_col_indices.push_back(counting_idx);
			}
			counting_idx++;
		}

		// checking if columns chosen were found
		if (edit_col_indices.empty()) {
			cout << "No columns found! please check the column names" << "\n";
		}
		
		// making to_edit_indces
		// init
		int length = data.size();
		int num_samples = length / counting_idx;
		unordered_map<int, int> to_edit_indices;

		// main
		for (int i=0; i<num_samples; i++) {
			for (const auto& idx: edit_col_indices) {
				to_edit_indices.insert({idx+i*counting_idx, true});
			}
		}
			
		// make the new matrix
		Data_Matrix new_mat;
		for (int i=0; i<length; i++) {
			if (to_edit_indices.count(i) && edit) {
				new_mat.data.push_back(data[i]);
			} else if (!to_edit_indices.count(i) && !edit) {
				new_mat.data.push_back(data[i]);
			}
		}

		return new_mat;
	}
};

struct Weight_Matrix {
	size_t hidden_size = 0;
	size_t dim = 0;
	vector<double> weight;

	void init_weight(size_t hid_dim, size_t inp_dim, string init_type) {
		hidden_size = hid_dim;
		dim = inp_dim;
		random_device rd;
		mt19937 gen(rd());
		if (init_type == "gaussian") {
			double mean = 0.0;
			double stddev = 1.0;
			normal_distribution<double> dist(mean, stddev);
			for (int i=0; i < inp_dim*hid_dim; i++) {
				double sample = dist(gen);
				weight.push_back(sample);
			}
		}
		
	}
};	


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
	int num_cols = 0;
	try {
		Data_Matrix train_df;
		Data_Matrix test_df;
	
		train_df.load_csv("./data/train.csv", true);
		test_df.load_csv("./data/test.csv", true);
		num_cols = train_df.num_cols;
		int print_count = 10;
		for (int i=0; i < print_count; i++) {
			print_cell(train_df.data[i]);
			print_cell(test_df.data[i]);
		}

	} catch (const exception& e) {
		cerr << "Error: " << e.what() << "\n";
		return 1;
	}
	cout << "Now for weights: " << "\n";
	try {
		int hid_dim = 20;
		string init_type = "gaussian";
		Weight_Matrix w_mat;

		w_mat.init_weight(hid_dim, num_cols, init_type);

		int print_count = 10;
		for (int i = 0; i < print_count; i++) {
			print_cell(w_mat.weight[i]);
		}
	} catch (const exception& e) {
		cerr << "Error: " << e.what() << "\n";
		return 1;
	}




	// real training starts here
	
	try {
		int* ans_col_index;
		Data_Matrix train_df;
		Data_Matrix test_df;

		train_df.load_csv("./data/train.csv", false);
		test_df.load_csv("./data/test.csv", false);
		
		vector<string> to_rm_cols = {"y"};

		// splitting train_df to X and y
		Data_Matrix X_train = train_df.edit_cols(to_rm_cols, "remove"); 
		
		cout << "Now we've removed the col y" << "\n";
		int print_count = 10;
		for (int i=0; i < print_count; i++) {
			print_cell(X_train.data[i]);
		}
		int hid_dim = 10;
		string init_type = "gaussian";
		Weight_Matrix w_mat;
		
		w_mat.init_weight(hid_dim, num_cols, init_type);

	} catch (const exception& e) {
		cerr << "Error: " << e.what() << "\n";
		return 1;
	}

	return 0;

}
