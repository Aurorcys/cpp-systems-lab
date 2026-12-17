#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>




using namespace std;

int main() {
	string user_input;
	string line;	
	int max_tries;
	int tries;

	max_tries = 5;
	tries = 0;

	fstream pass_file("google_gatekeeper_pass.txt");
	getline(pass_file, line);

	while (line != user_input && tries < max_tries) {
		cout << "Tries left: " << max_tries-tries << "\n";
		cout << "Enter password to open Google Chrome: " << "\n";
		getline(cin, user_input);
		cout << "You typed: " << user_input << "\n";
		
		if (line == user_input) {
			cout << "Correct!" << "\n";
		} else if (line != user_input) {
			cout << "Incorrect!" << "\n";
			tries++;
		}
	}


	if (line == user_input) {
		cout << "Hooray!" << "\n";
		int system_out = system("open -a \"Google Chrome\"");

		if (system_out == 0) {
			cout << "Operation Sucessful!" << "\n";
		} else {
			cerr << "Operation Failed! Code:" << system_out << "\n";
		}
	} else if (line != user_input) {
		cout << "You've run out of tries!" << "\n";
	}

	return 0;
}
