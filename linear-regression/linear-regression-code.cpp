#include <iostream>
#include <sstream>
#include <fstream>
#include <string> //js in case
using namespace std;


int main() {
	// train csv
	ifstream file("./data/train.csv");

	if (!file.is_open()) {
		cerr << "Error, the csv file could not be opened";
		return 1;
	}
	string line;
	int count = 0;
	while (count < 10 && getline(file, line)) {
		stringstream ss(line);
		string cell;
		while (getline(ss, cell, ',')) {
			cout << cell << " | ";
		}
		cout << "\n";
		count++;
	}
	return 0;

}
