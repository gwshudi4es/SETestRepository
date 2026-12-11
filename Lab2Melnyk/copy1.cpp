// again bro?

#include <iostream> // Input/Output Stream
#include <sstream>  // String streams: parsing numbers from a line of text
#include <iomanip>  // Input/Output Manipulators
#include <cmath>    // C++ Math
#include <string>   // std::string
#include <vector>   // std::vector: table of results
#include <stdexcept> // Standard exceptions: invalid_argument, runtime_error

using namespace std;

// ---------------------------------------------------------------
// Constants
// ---------------------------------------------------------------
const double BRANCH_BORDER = -4.0; // border between the two branches of the formula
const double EPSILON = 1e-9;       // tolerance for comparing real numbers

// One row of the result table
struct ResultRow {
	int number;        // number of the row (starts from 1)
	double x;          // value of x
	double y;          // value of y
	bool firstBranch;  // true: branch "x < -4", false: branch "x >= -4"
};

// ---------------------------------------------------------------
// Parsing of numbers. They throw invalid_argument with a message
// ---------------------------------------------------------------

// Converts a line to a real number. The line must contain exactly one number.
double parseDouble(const string& line, const string& errorMessage) {
	istringstream iss(line);
	double value = 0.0;
	char leftover;
	if (!(iss >> value) || (iss >> leftover)) {
		throw invalid_argument(errorMessage);
	}
	return value;
}

// Converts a line to an integer. The line must contain exactly one integer.
int parseInt(const string& line, const string& errorMessage) {
	istringstream iss(line);
	int value = 0;
	char leftover;
	if (!(iss >> value) || (iss >> leftover)) {
		throw invalid_argument(errorMessage);
	}
	return value;
}

// ---------------------------------------------------------------
// Validation of parameters. They throw invalid_argument with a message
// ---------------------------------------------------------------

// b must be greater than or equal to a
void checkRange(double a, double b) {
	if (b < a) {
		ostringstream message;
		message << "'b' must be greater than or equal to 'a' (" << a << ").";
		throw invalid_argument(message.str());
	}
}

// step must be strictly greater than 0
void checkStep(double step) {
	if (!(step > 0.0)) {
		throw invalid_argument("Step must be strictly greater than 0.");
	}
}

// n must be an integer >= 5
void checkN(int n) {
	if (n < 5) {
		throw invalid_argument("'n' must be an integer >= 5.");
	}
}

// Checks all parameters together
void checkValidParams(double a, double b, double step, int n) {
	checkRange(a, b);
	checkStep(step);
	checkN(n);
}

// ---------------------------------------------------------------
// Mathematical part for Variant #14
// ---------------------------------------------------------------

// true: x belongs to the first branch (x < -4), with the tolerance EPSILON
bool isFirstBranch(double x) {
	return x < BRANCH_BORDER - EPSILON;
}

double calculateY(double x, int n) {
	if (isFirstBranch(x)) {
		// Branch 1
		double prodPart = 1.0;
		for (int j = -1; j <= 3; j++) {
			prodPart *= (static_cast<double>(j + 2) * x);
		}

		double sumPart = 0.0;
		for (int i = 3; i <= n; i++) {
			sumPart += (12.0 * static_cast<double>(i) + (1.0 / x));
		}

		return prodPart + 3.0 * sumPart;
	}
	else {
		// Branch 2
		double totalSum = 0.0;
		for (int i = 0; i <= n + 1; i++) {
			double innerProd = 1.0;
			for (int j = 1; j <= n - 3; j++) {
				double term = static_cast<double>(i) + static_cast<double>(j) + (static_cast<double>(i) / static_cast<double>(j));
				innerProd *= pow(term, 2);
			}
			totalSum += innerProd;
		}
		return totalSum;
	}
}

// Calculates y for every x of the range [a, b] with the given step.
// x is calculated as a + k * step, so the rounding error does not grow.
vector<ResultRow> calculateRange(double a, double b, double step, int n) {
	checkValidParams(a, b, step, n);

	vector<ResultRow> rows;
	for (int k = 0; ; k++) {
		double x = a + k * step;
		if (x > b + EPSILON) {
			break;
		}
		ResultRow row;
		row.number = k + 1;
		row.x = x;
		row.y = calculateY(x, n);
		row.firstBranch = isFirstBranch(x);
		rows.push_back(row);
	}
	return rows;
}

// ---------------------------------------------------------------
// Input from the keyboard
// ---------------------------------------------------------------

// Reads one line. If the input is closed, it throws runtime_error.
string readLine() {
	string line;
	if (!getline(cin, line)) {
		throw runtime_error("The input stream is closed.");
	}
	return line;
}

// Reads one integer. Returns false if the line is not an integer.
bool readInt(int& value) {
	try {
		value = parseInt(readLine(), "Invalid integer.");
		return true;
	}
	catch (const invalid_argument&) {
		return false;
	}
}

// When user inputs invalid character, program gives him a choice:
// Retry to enter the parameter or return to Main Menu
// Return true to retry, false to return to Main Menu
bool askRetryOrExit() {
	int choice = 0;
	while (true) {
		cout << "\nDo you want to retry, or exit to main menu?\n";
		cout << "1. Retry\n";
		cout << "2. Exit to the main menu\n";
		cout << "Select option [1-2]: ";

		if (readInt(choice)) {
			if (choice == 1) {
				return true; // Retry
			}
			else if (choice == 2) {
				return false; // Exit to the main menu
			}
		}
		cout << "[!] Invalid choice. Please enter 1 or 2.\n";
	}
}

// First parameter: Range start 'a'
bool inputParamA(double& outA) {
	while (true) {
		cout << "\nEnter range start (a): ";
		try {
			outA = parseDouble(readLine(), "Value of 'a' must be a valid number.");
			cout << "[OK] a = " << outA << "\n";
			return true;
		}
		catch (const invalid_argument& error) {
			cout << "[!] Error: " << error.what() << "\n";
			if (!askRetryOrExit()) {
				return false;
			}
		}
	}
}

// Second Parameter: Range end 'b'
bool inputParamB(double a, double& outB) {
	while (true) {
		cout << "\nEnter range end (b) [b >= a]: ";
		try {
			outB = parseDouble(readLine(), "Value of 'b' must be a valid number.");
			checkRange(a, outB);
			cout << "[OK] b = " << outB << "\n";
			return true;
		}
		catch (const invalid_argument& error) {
			cout << "[!] Error: " << error.what() << "\n";
			if (!askRetryOrExit()) {
				return false;
			}
		}
	}
}

// Third Parameter: Step
bool inputParamStep(double& outStep) {
	while (true) {
		cout << "\nEnter step (step > 0): ";
		try {
			outStep = parseDouble(readLine(), "Step must be a valid number.");
			checkStep(outStep);
			cout << "[OK] Step = " << outStep << "\n";
			return true;
		}
		catch (const invalid_argument& error) {
			cout << "[!] Error: " << error.what() << "\n";
			if (!askRetryOrExit()) {
				return false;
			}
		}
	}
}

// Fourth Parameter: Parameter 'n'
bool inputParamN(int& outN) {
	while (true) {
		cout << "\nEnter parameter n (n >= 5): ";
		try {
			outN = parseInt(readLine(), "'n' must be an integer.");
			checkN(outN);
			cout << "[OK] n = " << outN << "\n";
			return true;
		}
		catch (const invalid_argument& error) {
			cout << "[!] Error: " << error.what() << "\n";
			if (!askRetryOrExit()) {
				return false;
			}
		}
	}
}

// ---------------------------------------------------------------
// Output
// ---------------------------------------------------------------

// Prints the table of results
void printResults(const vector<ResultRow>& rows) {
	cout << "\n=======================================================\n";
	cout << "                  CALCULATION RESULTS                  \n";
	cout << "=======================================================\n";
	cout << setw(8) << "Step"
		<< setw(14) << "x"
		<< setw(20) << "y"
		<< setw(12) << "Branch" << "\n";
	cout << "-------------------------------------------------------\n";

	for (const ResultRow& row : rows) {
		string branch = row.firstBranch ? "x < -4" : "x >= -4";
		cout << setw(8) << row.number
			<< setw(14) << fixed << setprecision(4) << row.x
			<< setw(20) << fixed << setprecision(4) << row.y
			<< setw(12) << branch << "\n";
	}
	cout << "-------------------------------------------------------\n";
	cout << "Calculation completed.\n";
}

// Execution of Option 1 "Calculate function in a range [a,b]"
void calculateFunction() {
	while (true) {
		cout << "\n=======================================================\n";
		cout << "                    INPUT PARAMETERS                   \n";
		cout << "=======================================================\n";

		double a = 0.0;
		double b = 0.0;
		double step = 0.0;
		int n = 0;

		// Step-by-step input with individual validation
		if (!inputParamA(a)) return;
		if (!inputParamB(a, b)) return;
		if (!inputParamStep(step)) return;
		if (!inputParamN(n)) return;

		printResults(calculateRange(a, b, step, n));

		// Question: "Do you want to retry, or exit to the main menu?"
		if (!askRetryOrExit()) {
			return; // Go back to the Main Menu
		}
	}
}

// Execution of Option 2 "View formula info & constraints"
void showFormulaInfo() {
	cout << "\n=======================================================\n";
	cout << "                  FORMULA INFORMATION                  \n";
	cout << "=======================================================\n";
	cout << " Variant 14 Task:\n";
	cout << " If x < -4:\n";
	cout << "    y = Prod(j=-1..3, (j+2)*x) + 3 * Sum(i=3..n, 12i + 1/x)\n";
	cout << " If x >= -4:\n";
	cout << "    y = Sum(i=0..n+1, Prod(j=1..n-3, (i + j + i/j)^2))\n\n";
	cout << " Constraints:\n";
	cout << " - 'a' and 'b' must be real numbers with b >= a\n";
	cout << " - 'step' must be strictly greater than 0\n";
	cout << " - 'n' must be an integer >= 5\n";
	cout << "=======================================================\n";
	cout << "Press Enter to go to the main menu...";
	readLine(); // the previous line is already read, so one Enter is enough
}

int main() {
	int option = 0;

	try {
		while (true) {
			cout << "\n=======================================================\n";
			cout << "                       MAIN MENU                       \n";
			cout << "=======================================================\n";
			cout << " Welcome to My Function Tabulation Program!\n";
			cout << " This software calculates and tabulates a piecewise\n";
			cout << " mathematical function according to My Variant of #14\n";
			cout << " over a given range [a, b] with a fixed step.\n";
			cout << "\n";
			cout << " Features:\n";
			cout << " - Validates user input (range, step and parameter n)\n";
			cout << " - Computes sums and products for branched (x < -4 and x >= -4)\n";
			cout << " - Displays detailed step-by-step results in a formatted table\n";
			cout << "-------------------------------------------------------\n";
			cout << " Please choose an option:\n";
			cout << " (It's recommended to choose option #2 for the first time)\n";
			cout << " 1. Calculate function in a range [a, b]\n";
			cout << " 2. View formula info & constraints\n";
			cout << " 3. Exit\n";
			cout << "-------------------------------------------------------\n";
			cout << "Select option [1-3]: ";

			if (!readInt(option)) {
				cout << "[!] Error: Please, select an option between 1 and 3.\n";
				continue;
			}

			switch (option) {
			case 1:
				calculateFunction();
				break;
			case 2:
				showFormulaInfo();
				break;
			case 3:
				cout << "\n=======================================================\n";
				cout << " Thank You for using My program. I hope You had a great experience.\n";
				cout << " Have a nice day!\n";
				cout << "=======================================================\n";
				return 0; // Terminate program
			default:
				cout << "[!] Error: Invalid choice. Select 1, 2, or 3.\n";
				break;
			}
		}
	}
	catch (const exception& error) {
		cout << "\n[!] Fatal error: " << error.what() << "\n";
		return 1;
	}
}