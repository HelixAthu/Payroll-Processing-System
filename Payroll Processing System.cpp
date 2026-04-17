#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <iomanip>


using namespace std;


const int EXECUTION_SUCCESS_RETURN_VALUE = 0;
const int EXECUTION_ERROR_RETURN_VALUE = 1;
const int LOWERCASE_GAP = 32;
const int NUMBER_OF_MONTHS = 4;
const int NUMBER_OF_LETTERS_IN_ID = 2;
const int NUM_OF_MONTHS_PER_YEAR = 12;
const int MINIMUM_ANNUAL_INCOME = 12570;
const int NO_EXTRA_INCOME = 0;
const int INITIAL_COUNTING_INDEX = 0;
const int MAIN_MENU_CHOICES = 7;
const int MIN_MENU_CHOICE = 0;
const int MAX_MENU_CHOICE = 6;
const int MIN_SORTING_MENU_CHOICE = 1;
const int MONTH_NAME_LENGTH = 3;
const int MONTH_NAME_STARTING_INDEX = 0;
const int ARRAY_INDEX_CHANGER = 1;
const int HOUR_RESOLUTION = 1;
const int CASH_RESOLUTION = 2;
const int TEXT_COUNT_IN_QUIT_COMMAND = 4;
const int LIMIT_ARRAY_INDEX_CHANGER = 1;
const int CHAR_INPUT_LENGTH = 1;
const int FIRST_STRING_VALUE = 0;
const int TERMINATION_SUCCESS_CODE = 0;
const int TYPES_OF_DATA_VIEWS = 2;
const int MIN_DATA_VIEW_CHOICE = 1;
const int NUM_OF_SORTING_METHODS = 3;
const int INITIAL_NUMBER_OF_FILES = 4;
const int MONTH_TEXT_LENGTH = 3;
const int MONTH_TEXT_INITIAL_INDEX = 0;
const int FILE_TEXT_LENGTH = 5;
const char DATATYPE_CONVERTER = '0';
const char QUIT_CHOICE = '0';
const char EXIT_PROGRAM_CHOICE = '0';
const char SHOW_EMPLOYEE_INFO_CHOICE = '1';
const char SEARCH_EMPLOYEE_CHOICE = '2';
const char OPEN_CUSTOM_FILE_CHOICE = '3';
const char WRITE_MONTHLY_RECIEPTS = '4';
const char SORT_EMPLOYEE_INFO_CHOICE = '5';
const char SHOW_PER_MONTH_CHOICE = '1';
const char HOURLY_RATE_CHOICE = '1';
const char HOURS_WORKED_CHOICE = '2';
const char TOTAL_PAY_ACCRUED_CHOICE = '3';
const char PRINT_ALL_ERRORS_CHOICE = '6';
const char SHOW_TOTALS_CHOICE = '2';
const double TAX_PERCENTAGE = 0.2;
const double DEFAULT_PAY = 0.0;
const double DEFAULT_INCOME = 0.0;
const double DEFAULT_NO_VALUE = 0.0;
const double DEFAULT_HOURS_WORKED_PER_MONTH = 0.0;
const string QUIT_COMMAND = "QUIT";
const string EMPLOYEE_DATAFILE = "employees.txt";
const string DATA_VIEW_OPTIONS[TYPES_OF_DATA_VIEWS] = {"Show details for each month", "Show details for all months in total"};
const string SORTING_OPTIONS[NUM_OF_SORTING_METHODS] = {"Hourly rate", "Number of hours worked", "Total pay accrued across all files"};
const string INITIAL_FILE_NAMES[INITIAL_NUMBER_OF_FILES] = {"Jan25.txt", "Feb25.txt", "Mar25.txt", "Apr25.txt"};
const bool DENY_QUIT_OPTION = false;
const bool ALLOW_QUIT_OPTION = true;
const bool WRITING_NEW_RECORD = true;
const bool NOT_WRITING_NEW_RECORD = false;


class employee
{
	public:
		string employeeId;
		string name;
		double pay;
		vector<double> monthlyHoursWorked;

		employee(string employeeId, string name, double pay)
		{
			this->employeeId = employeeId;
			this->name = name;
			this->pay = pay;
			
			for (int i = 0; i < NUMBER_OF_MONTHS; i++)
			{
				monthlyHoursWorked.push_back(DEFAULT_HOURS_WORKED_PER_MONTH);
			}
		}

		double getMonthlyIncome(int month) const
		{
			return pay * monthlyHoursWorked[month];
		}

		double getTaxedMonthlyIncome(int month) const
		{
			double income = getMonthlyIncome(month);
			double annualIncome = income * NUM_OF_MONTHS_PER_YEAR;
			double taxableIncome = annualIncome - MINIMUM_ANNUAL_INCOME;
			
			if (taxableIncome > NO_EXTRA_INCOME)
			{
				double annualTax = taxableIncome * TAX_PERCENTAGE;
				double monthlyTax = annualTax / NUM_OF_MONTHS_PER_YEAR;
				
				return income - monthlyTax;
			}
			
			return income;
		}

		double getTotalIncome() const
		{
			double total = DEFAULT_INCOME;
			
			for (int i = 0; i < monthlyHoursWorked.size(); i++)
			{
				total += getTaxedMonthlyIncome(i);
			}
			
			return total;
		}
};


void showTitleScreen ();
void clearErrorFile ();
void displayMainMenu (vector<employee>& employees, int& executionStatusCode, vector<string>& errors, bool& employeeDataUpdated, vector<string>& payFileNames);
void getEmployeeDetails (vector<employee>& employees, int& executionStatusCode, vector<string>& errors, bool& employeeDataUpdated, vector<string>& payFileNames);
void displayErrorFileBanner ();
void displayAllEmployeeDetails (vector<employee>& employees, vector<string>& payFileNames);
void searchEmployee (vector<employee>& employees, vector<string>& payFileNames);
void getHoursWorkedForMonth (vector<employee>& employees, string filename, int monthNumber, vector<string>& errors, bool writingNewRecord);
void generateMonthlyReciepts (const vector<employee> employees, const vector<string> payFileNames);
void openCustomPayFile (vector<employee>& employees, vector<string>& payFileNames, vector<string>& errors);
void displaySortMenu (const vector<employee> employees);
void sortData (vector<employee> employees, char userChoice);
void printBasicEmployeeInfo (const employee& employee);
void printMonthlyHoursAndIncome (const employee& employee, const vector<string>& payFileNames, bool showMonthlyPays);
void printAllErrors (const vector<string>& errors);
string toUpperCase (string text, int NUMBER_OF_LETTERS);
string toLowerCase (string text, int NUMBER_OF_LETTERS);
char validateMenuUserChoices (int minValidInput, int maxValidInput, bool quitOptionAlowed);
bool getDataViewOption ();
bool validateCustomFile (vector<string>& payFileNames, string customFile, bool& payFileFound);


int main ()
{
	int executionStatusCode = EXECUTION_SUCCESS_RETURN_VALUE;
	bool employeeDataUpdated = false;
	vector<string> payFileNames;
	vector<employee> employees;
	vector<string> errors;
	
	clearErrorFile ();
	
	// Add the initial pay file names to the program to read
	for (int i = 0; i < INITIAL_NUMBER_OF_FILES; i++)
	{
		payFileNames.push_back(INITIAL_FILE_NAMES[i]);
	}

	displayMainMenu (employees, executionStatusCode, errors, employeeDataUpdated, payFileNames);	
	
	return executionStatusCode;
}


void showTitleScreen ()
{
	cout << "\n----------------------------------------------------------\n";
	cout << "||		Payroll Processing System		||\n";
	cout << "----------------------------------------------------------\n";
	cout << "   Welcome to this automated payroll processing system\n";
	cout << "    Please follow the instructions to retrieve data\n";
	cout << "----------------------------------------------------------\n";
	cout << "\n----------------------MAIN MENU---------------------------\n";
	cout << "\nPlease choose from following choices by entering the relevant number";
	cout << "\nYou may exit the program by entering 'quit' or by selecting it from the options";
	cout << "\nFiles from Jan to Apr have been loaded for your convenience";
	cout << "\n----------------------------------------------------------\n";
}


void displayMainMenu (vector<employee>& employees, int& executionStatusCode, vector<string>& errors, bool& employeeDataUpdated, vector<string>& payFileNames)
{
	string mainMenuChoices[MAIN_MENU_CHOICES] =
	{
		"Quit program",
		"Display all employee records",
		"Search for an employee",
		"Read data from a specific file",
		"Write a reciept for each month",
		"Sort employee records",
		"Display all error records in processed files"
	};
	char menuChoice;
	
	showTitleScreen ();
	
	for (int i = 0; i < MAIN_MENU_CHOICES; i++)
	{
		cout << i << ". " << mainMenuChoices[i] << "\n";
	}

	getEmployeeDetails (employees, executionStatusCode, errors, employeeDataUpdated, payFileNames);
	
	menuChoice = validateMenuUserChoices (MIN_MENU_CHOICE, MAX_MENU_CHOICE, ALLOW_QUIT_OPTION);
	
	switch (menuChoice)
	{
		case SHOW_EMPLOYEE_INFO_CHOICE:
			cout << "\n---------------Displaying all employee records-------------\n";
			displayAllEmployeeDetails (employees, payFileNames);
			cout << "\n----------------------------------------------------------\n";
			break;
		case SEARCH_EMPLOYEE_CHOICE:
			cout << "\n----------------Searching for an employee-----------------\n";
			searchEmployee (employees, payFileNames);
			cout << "\n----------------------------------------------------------\n";
			break;
		case OPEN_CUSTOM_FILE_CHOICE:
			cout << "\n-------------Reading data from a specific file------------\n";
			openCustomPayFile (employees, payFileNames, errors);
			cout << "\n----------------------------------------------------------\n";
			break;
		case WRITE_MONTHLY_RECIEPTS:
			cout << "\n-------------Writing a reciept for each month-------------\n";
			generateMonthlyReciepts (employees, payFileNames);
			cout << "\n----------------------------------------------------------\n";
			break;
		case SORT_EMPLOYEE_INFO_CHOICE:
			cout << "\n-----------------Sorting employee records------------------\n";
			displaySortMenu (employees);
			cout << "\n----------------------------------------------------------\n";
			break;
		case PRINT_ALL_ERRORS_CHOICE:
			cout << "\n-------------Displaying all error records-----------------\n";
			printAllErrors (errors);
			cout << "\n----------------------------------------------------------\n";
			break;
		case EXIT_PROGRAM_CHOICE:
			cout << "\nExiting the program...\n";
			cout << "\n----------------------------------------------------------\n";
			exit(TERMINATION_SUCCESS_CODE);
	}
	
	// Loop the program to keep the user engaged
	displayMainMenu (employees, executionStatusCode, errors, employeeDataUpdated, payFileNames);
}


// Function to read the employee file and store their data in the program
void getEmployeeDetails (vector<employee>& employees, int& executionStatusCode, vector<string>& errors, bool& employeeDataUpdated, vector<string>& payFileNames)
{
	int employeeCounter = INITIAL_COUNTING_INDEX;
	
	ifstream employeeDataFile;
	employeeDataFile.open(EMPLOYEE_DATAFILE);
	
	string fileLine;
	
	if (employeeDataFile.fail())
	{
		cout << "\nError occurred: File failed to open [file name: " << EMPLOYEE_DATAFILE <<"]\n";
		executionStatusCode = EXECUTION_ERROR_RETURN_VALUE;
		return;
	}

	// Store the data from each file line to the objects respective attributes
	while (getline(employeeDataFile, fileLine) && !employeeDataUpdated)
	{
		employees.push_back(employee("Not allocated", "Not allocated", DEFAULT_PAY));
		
		istringstream iss(fileLine);
		iss >> employees[employeeCounter].employeeId >> employees[employeeCounter].name >> employees[employeeCounter].pay;
    		
		employeeCounter++;
	}
	
	
	// Setup a banner for the text file after every update to track errors & update the user that errors have been recorded accordingly
	if (!employeeDataUpdated)
	{
		displayErrorFileBanner ();
		cout << "\nErrors & inconcistencies when reading the payfiles have been recorded in the file 'errors.txt'\n";
		
		// Update employee objects with the payfile information
		for (int monthIndex = 0; monthIndex < payFileNames.size(); monthIndex++)
		{
			getHoursWorkedForMonth (employees, payFileNames[monthIndex], monthIndex, errors, NOT_WRITING_NEW_RECORD);
		}
	}
	
	
	employeeDataUpdated = true;	
}


// Prints the all employee details for a chosen view
void displayAllEmployeeDetails(vector<employee>& employees, vector<string>& payFileNames)
{
	bool showMonthlyPays = getDataViewOption();

	for (int i = 0; i < employees.size(); i++)
	{
		printBasicEmployeeInfo(employees[i]);
		printMonthlyHoursAndIncome(employees[i], payFileNames, showMonthlyPays);

		if (!showMonthlyPays)
		{
			cout << fixed << setprecision(CASH_RESOLUTION);
			
			double totalIncome = employees[i].getTotalIncome();
			cout << "\n Total income for all months		: $" << totalIncome << "\n";
		}
	}
}


// Prints the searched employee details for a chosen view
void searchEmployee(vector<employee>& employees, vector<string>& payFileNames)
{
	bool showMonthlyPays = getDataViewOption();
	string employeeIdEntered;

	cout << "\nEnter an employee ID to view its records: ";
	getline(cin, employeeIdEntered);

	for (int i = 0; i < employees.size(); i++)
	{
		if (toUpperCase(employeeIdEntered, employeeIdEntered.size()) == toUpperCase(employees[i].employeeId, employees[i].employeeId.size()))
		{
			printBasicEmployeeInfo(employees[i]);
			printMonthlyHoursAndIncome(employees[i], payFileNames, showMonthlyPays);

			if (!showMonthlyPays)
			{
				cout << fixed << setprecision(CASH_RESOLUTION);
				
				double totalIncome = employees[i].getTotalIncome();
				cout << "\n Total income for all months		: $" << totalIncome << "\n";
			}
			return;
		}
	}

	cout << "\nInvalid employee ID";
	cout << "\nID unavailable";
	cout << "\nPlease ensure you are seaching for the correct employee ID and try again later, thank you for your patience";
	cout << "\nRedirecting to main menu..\n";
}


void printBasicEmployeeInfo(const employee& employee)
{
	cout << fixed << setprecision(CASH_RESOLUTION);
	
	cout << "\n\n Name					: " << employee.name;
	cout << "\n ID					: " << employee.employeeId;
	cout << "\n Wage					: $" << employee.pay;
}


void printMonthlyHoursAndIncome(const employee& employee, const vector<string>& payFileNames, bool showMonthlyPays)
{	
	for (int i = 0; i < employee.monthlyHoursWorked.size(); i++)
	{
		cout << fixed << setprecision(HOUR_RESOLUTION);
		
		cout << "\n " << payFileNames[i].substr(MONTH_NAME_STARTING_INDEX, MONTH_NAME_LENGTH) 
		<< " hours worked			: " << employee.monthlyHoursWorked[i] << " hrs";

		if (showMonthlyPays)
		{
			double income = employee.getMonthlyIncome(i);
			double taxedIncome = employee.getTaxedMonthlyIncome(i);
			
			cout << fixed << setprecision(CASH_RESOLUTION);
			
			cout << "\n Income before tax			: $" << income;
			cout << "\n Income after tax			: $" << taxedIncome << '\n';
		}
	}
}


void openCustomPayFile (vector<employee>& employees, vector<string>& payFileNames, vector<string>& errors)
{
	bool payFileFound = false;
	
	// Keep prompting until a valid, openable pay file is received
	while (!payFileFound)
	{
		string filename;
		
		cout << "\nPlease enter your file name to be processed with its file type extension and correct text cases";
		cout << "\nStick to the naming format [THREE LETTERS FROM MONTH]+[YEAR IN SHORT]+[.txt] for better experiance. [Try May25.txt]";
		cout << "\nFile name: ";
		
		cin.clear();
		
		getline(cin, filename);
		
		bool isValidPayfile = validateCustomFile (payFileNames, filename, payFileFound);
		
		if (isValidPayfile)
		{
			ifstream customFile;
			customFile.open(filename);
			
			if (customFile.fail())
			{
				cout << "\nError: File unable to open, please ensure your file is in the program folder and has the relevant rights";
				cout << "\nNote: Please ensure you add the file name correctly with its specific text cases and extension";
				cout << "\nPlease ensure the following above and retry, thank you for your patience\n";
			}
			else
			{
				int monthIndex;
				
				payFileNames.push_back(filename);
				
				monthIndex = payFileNames.size() - ARRAY_INDEX_CHANGER;
				
				getHoursWorkedForMonth (employees, filename, monthIndex, errors, WRITING_NEW_RECORD);
				
				cout << "\nThe data has been updated from your file, please display employee data to view your data\n";
				cout << "\nErrors that have occured while updating records with the file data have been recorded in the errors.txt file";
				cout << "\nPlease open the errors.txt file to view the errors occurred\n";
				
				payFileFound = true;
			}
			
			customFile.close();
		}
	}
}


// Prompt users to choose if they want to view records monthly, or accrued, and returns their choice
bool getDataViewOption ()
{
	char userChoice;
	bool showPayPerMonth = false;
	cout << "\nPlease select an option to view the employee data\n";
	
	for (int i = MIN_DATA_VIEW_CHOICE; i <= TYPES_OF_DATA_VIEWS; i++)
	{
		cout << i << ". " << DATA_VIEW_OPTIONS[i - ARRAY_INDEX_CHANGER] << "\n";
	}
	
	userChoice = validateMenuUserChoices (MIN_DATA_VIEW_CHOICE, TYPES_OF_DATA_VIEWS, DENY_QUIT_OPTION);
	
	switch (userChoice)
	{
		case SHOW_PER_MONTH_CHOICE:
			showPayPerMonth = true;
			break;
		case SHOW_TOTALS_CHOICE:
			showPayPerMonth = false;
			break;
	}
	
	return showPayPerMonth;
}


// Function to read files to get hours worked for employees, and record any errors in the process
void getHoursWorkedForMonth (vector<employee>& employees, string filename, int monthNumber, vector<string>& errors, bool writingNewRecord)
{
	string employeeIdTemp;
	double hoursWorkedTemp;

	ifstream monthlyWorkHoursFile;
	monthlyWorkHoursFile.open(filename);
	
	ofstream errorsFile;
	errorsFile.open("errors.txt", ios::app);

	string fileLine;

	if (errorsFile.fail())
	{
		cout << "\nError writing to the errors.txt file\n";
	}
	
	// Check for errors when opening the file & stops the function from further execution to avoid unnecessary program behavior
	if (monthlyWorkHoursFile.fail())
	{
		cout << "\nError occurred: Monthly work hours file failed to open\n";
		cout << "Error occurred in file: " << filename << "\n";
		return;
	}

	// Sets an initial hours worked for all employees, in case they aren't in pay files
	if (writingNewRecord)
	{
		for (int i = 0; i < employees.size(); i++)
		{
			employees[i].monthlyHoursWorked.push_back(DEFAULT_HOURS_WORKED_PER_MONTH);
		}
	}

	while (getline(monthlyWorkHoursFile, fileLine))
	{
		istringstream iss(fileLine);

		iss >> employeeIdTemp;
		
		string errorMessage;
		
		// If there's an error reading the ID, we can assume it's missing
		if (iss.fail())
		{
			errorMessage =  "Error occurred: Missing employee ID in file: " + filename;
			errorsFile << errorMessage << endl;
			errors.push_back(errorMessage);
			
			// Show errors occured in newly processed files
			if (writingNewRecord) cout << errorMessage << endl;
		}
		else	// If we successfully read the employee ID, proceed with reading hours worked
		{
			if (!(iss >> hoursWorkedTemp))
			{
				hoursWorkedTemp = DEFAULT_HOURS_WORKED_PER_MONTH;
				errorMessage =	"Error occurred: Employee ID " + employeeIdTemp + " in file " + filename +
						" has an incomplete entry. Their work hours has been set to zero.";
				errorsFile << errorMessage << endl;
				errors.push_back(errorMessage);
				
				if (writingNewRecord) cout << errorMessage << endl;
			}

			// Checks if the employee ID exists in the employees list
			bool employeeIsValid = false;
			for (int i = 0; i < employees.size(); i++)
			{
				if (toUpperCase(employeeIdTemp, NUMBER_OF_LETTERS_IN_ID) == employees[i].employeeId)
				{
					if (writingNewRecord)
					{
						int lastUpdatedMonthIndex = employees[i].monthlyHoursWorked.size() - ARRAY_INDEX_CHANGER;
						employees[i].monthlyHoursWorked[lastUpdatedMonthIndex] = hoursWorkedTemp;
					}
					else
					{
						employees[i].monthlyHoursWorked[monthNumber] = hoursWorkedTemp;
					}
					employeeIsValid = true;
					break;
				}
			}

			if (!employeeIsValid)
			{
				errorMessage = "Error occurred: " + employeeIdTemp + " is not a valid employee ID [file read on: " + filename + "]";
				errorsFile << errorMessage << endl;
				errors.push_back(errorMessage);
				
				if (writingNewRecord) cout << errorMessage << endl;
			}
		}
	}
	
	errorsFile.close();
	monthlyWorkHoursFile.close();
}


// Writes reciepts to text files for each month processed in the program
void generateMonthlyReciepts (const vector<employee> employees, const vector<string> payFileNames)
{
	cout << fixed << setprecision(CASH_RESOLUTION);
	
	for (int i = 0; i < payFileNames.size(); i++)
	{
		// Setup the output file name to [3 Lettered Month] + "25_output.txt" format
		string outputFilename = toLowerCase(payFileNames[i], MONTH_TEXT_LENGTH).substr(MONTH_TEXT_INITIAL_INDEX, FILE_TEXT_LENGTH) + "_output.txt";
		ofstream reciept(outputFilename);
		
		if (reciept.fail())
		{
			cout << "\nError occurred: Failed to create file. [File name: " << outputFilename << "]\n";
		}
		else
		{
			for (int j = 0; j < employees.size(); j++)
			{
				double income = employees[j].getMonthlyIncome(i);
				double taxedIncome = employees[j].getTaxedMonthlyIncome(i);

				reciept << "\n\nEmployee ID	: " << employees[j].employeeId;
				reciept << "\nUntaxed Pay	: $" << income;
				reciept << "\nTaxed Pay	: $" << taxedIncome;
			}

		}
		
		reciept.close();
	}
	
	cout << "\nAll monthly reciepts have been generated";
	cout << "\nPlease review them on your project folder";
}


void displaySortMenu (const vector<employee> employees)
{
	cout << "\nPlease select an option to sort the data";
	
	// Show the sorting options menu
	for (int i = 0; i < NUM_OF_SORTING_METHODS; i++)
	{
		cout << "\n" << i + ARRAY_INDEX_CHANGER << ". " << SORTING_OPTIONS[i];
	}
	
	char userChoice = userChoice = validateMenuUserChoices (MIN_SORTING_MENU_CHOICE, NUM_OF_SORTING_METHODS, DENY_QUIT_OPTION);
	
	switch (userChoice)
	{
		case HOURLY_RATE_CHOICE:
			cout << "\n Employees have been sorted from highest to lowest based on their hourly rates\n";
			sortData (employees, HOURLY_RATE_CHOICE);
			break;
		case HOURS_WORKED_CHOICE:
			cout << "\n Employees have been sorted from highest to lowest based on their total hours worked\n";
			sortData (employees, HOURS_WORKED_CHOICE);
			break;
		case TOTAL_PAY_ACCRUED_CHOICE:
			cout << "\n Employees have been sorted from highest to lowest based on their total pay accrued across all months\n";
			sortData (employees, TOTAL_PAY_ACCRUED_CHOICE);
			break;
	}
}


// Sorts employee data from the processed files based on the users choice
void sortData (vector<employee> employees, char userChoice)
{
	vector<employee> sortedVector;
	sortedVector.clear();
	sortedVector = employees;
	
	double firstEmployeeAttribute;
	double secondEmployeeAttribute;
	
	// Run the bubble sort algorithm based on the attribute to be sorted, chosen by the user
	for (int i = 0; i < sortedVector.size(); i++)
	{
		
		for (int j = 0; j < sortedVector.size() - LIMIT_ARRAY_INDEX_CHANGER - i; j++)
		{
			
			switch (userChoice)
			{
				case HOURLY_RATE_CHOICE:
					firstEmployeeAttribute = sortedVector[j].pay;
					secondEmployeeAttribute = sortedVector[j + ARRAY_INDEX_CHANGER].pay;
					break;
				case HOURS_WORKED_CHOICE:
					firstEmployeeAttribute = DEFAULT_NO_VALUE;
					secondEmployeeAttribute = DEFAULT_NO_VALUE;
					
					for (int k = 0; k < sortedVector[j].monthlyHoursWorked.size(); k++)
					{
						firstEmployeeAttribute += sortedVector[j].monthlyHoursWorked[k];
						secondEmployeeAttribute += sortedVector[j + ARRAY_INDEX_CHANGER].monthlyHoursWorked[k];
					}
					break;
				case TOTAL_PAY_ACCRUED_CHOICE:
					firstEmployeeAttribute = DEFAULT_NO_VALUE;
					secondEmployeeAttribute = DEFAULT_NO_VALUE;
				
					firstEmployeeAttribute += sortedVector[j].getTotalIncome();
					secondEmployeeAttribute += sortedVector[j + ARRAY_INDEX_CHANGER].getTotalIncome();
					break;
					
			}
			
			if (firstEmployeeAttribute < secondEmployeeAttribute)	// Switch positions
			{
				employee tempEmployee = sortedVector[j];
				sortedVector[j] = sortedVector[j + ARRAY_INDEX_CHANGER];
				sortedVector[j + ARRAY_INDEX_CHANGER] = tempEmployee;
			}
		}
	}
	
	// Display the sorted data
	for (int i = 0; i < sortedVector.size(); i++)
	{
		printBasicEmployeeInfo(sortedVector[i]);

		double hoursWorked = DEFAULT_NO_VALUE;
		
		for (int j = 0; j < sortedVector[i].monthlyHoursWorked.size(); j++)
		{
			hoursWorked += sortedVector[i].monthlyHoursWorked[j];
		}
		
		cout << fixed << setprecision(HOUR_RESOLUTION);
		cout << "\n Total hours worked			: " << hoursWorked << " hrs";

		double totalIncome = sortedVector[i].getTotalIncome();
		cout << fixed << setprecision(CASH_RESOLUTION);
		cout << "\n Total pay accrued for all months	: $" << totalIncome << "\n";
	}


}


// Acts as a time stamp to view the latest errors processed in the errors file
void displayErrorFileBanner ()
{
	ofstream errorsFile;
	errorsFile.open("errors.txt", ios::app);
	
	errorsFile << "\n-----ENCOUNTERED ERRORS HAVE BEEN UPDATED BELOW-----\n";
	
	errorsFile.close();
}


void printAllErrors (const vector<string>& errors)
{
	for (int i = 0; i < errors.size(); i++)
	{
		cout << "\n" << (i + ARRAY_INDEX_CHANGER) << ". " << errors[i];
	}
	cout << "\n";
}


// Intitializes an empty errors file
void clearErrorFile ()
{
	ofstream errorsFile("errors.txt");
	errorsFile.close();
}



// Checks if an old file is being read, or if a new file is being processed
bool validateCustomFile (vector<string>& payFileNames, string customFile, bool& payFileFound)
{
	bool isValidFile = true;
	
	for (int i = 0; i < payFileNames.size(); i++)
	{
		if (customFile == payFileNames[i])
		{
			isValidFile = false;
			break;
		}
	}
	
	if (!isValidFile)
	{
		cout << "\nFile has been processed, please view the information for the employees to read the data";
		cout << "\nErrors occured while reading the file have been recorded in the errors.txt file. Please";
		cout << "\nPlease open the errors.txt to view the errors\n";
		
		payFileFound = true;
	}
	
	return isValidFile;
}


string toUpperCase (string text, int NUMBER_OF_LETTERS)
{
	for (int i = 0; i < NUMBER_OF_LETTERS; i++)
	{
		if (text[i] >= 'a' && text[i] <= 'z')
		{
			// Convert to uppercase by subtracting 32 in terms of ASCII
			text[i] -= LOWERCASE_GAP;
		}
	}

    return text;
}


string toLowerCase(string text, int NUMBER_OF_LETTERS)
{
	for (int i = 0; i < NUMBER_OF_LETTERS; i++)
	{
		if (text[i] >= 'A' && text[i] <= 'Z')
		{
			// Convert to lowercase by adding 32 in terms of ASCII
			text[i] += LOWERCASE_GAP;
		}
	}

	return text;
}


// Validates the user choices for all menus in the program
char validateMenuUserChoices (int minValidInput, int maxValidInput, bool quitOptionAlowed)
{
	bool invalidChoice = true;
	bool userHasQuit = false;
	bool invalidInput;
	char userChoice;
	
	while (invalidChoice)
	{
		cout << "\nPlease choose from the following choices (in range " << minValidInput << " - " << maxValidInput << "): ";
		string textUserChoice;
		int intUserChoice;
		
		cin.clear();
		getline(cin, textUserChoice);
		
		if ((toUpperCase(textUserChoice, TEXT_COUNT_IN_QUIT_COMMAND) == QUIT_COMMAND) && quitOptionAlowed)
		{
			userHasQuit = true;
			invalidChoice = false;
			invalidInput = false;
			userChoice = QUIT_CHOICE;
		}
		else
		{
			bool stringValidation = textUserChoice.length() > CHAR_INPUT_LENGTH || !isdigit(textUserChoice[FIRST_STRING_VALUE]);
			
			intUserChoice = textUserChoice[FIRST_STRING_VALUE] - DATATYPE_CONVERTER;	// Convert the char type to an int type
			
			bool intValidation = intUserChoice < minValidInput || intUserChoice > maxValidInput;
			
			invalidInput = intValidation || stringValidation;
		}

		if (invalidInput)
		{
			cout << "\nInvalid input, Please enter a valid input (in range " << minValidInput << " to " << maxValidInput << ")\n";
		}
		else if (!userHasQuit && !invalidInput)
		{
			userChoice = textUserChoice[FIRST_STRING_VALUE];
			invalidChoice = false;
		}
	}
	
	return userChoice;
}
