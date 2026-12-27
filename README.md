# cpp-systems-lab
A repo where i make and break fun stuff to learn and get better at cpp. This is gonna be fun



# Projects:
* Google Gatekeeper
* Matrix multiplication benchmark
* Linear Regressin in C++



### 1. Google Gatekeeper | Dec 14-15
Uses a fstream to get the password from a separate txt file in the same dir. Then runs a while loop to allow the user to try and type in the correct password. Checking user input and the correct password. And then if the user correctly inputs the password, using system(), the program runs a terminal command to open -a "Google Chrome". which opens the app

### 2. Matrix Multiplication Benchmark | Dec 15-17
Two algorithms. Using (include <vector>) and the other one using a int* 1d array which uses the ikj method utilizing the prefetcher. Which will be benchmarked with <chrono> to motivate and validate why existing methods use 1d arrays, like CUDA
vector<vector<int>> method: 2420ns. int* method: 740ns

### 3. Linear Regression in C++ | Dec 18-
Parsing CSV, making the linear regression. Currently only the parsing CSV is completed, but the pred and training should come smoothly too
