//Personal Budget and Expense Tracking System
#define _CRT_SECURE_NO_WARNINGS
#include<stdio.h>
#include<string.h>
#include<stdlib.h> //used to format the menu

//Create a txt.file to store the users information
//Use structures
//Use arrays
//Create different functions that are called in main
//Loops and conditional statements to gather information
//Switch statements to give the user options to chose
//Create a memnu system

//**********Structure******************
//Group several related variables into one place
struct transactions { //Structure declaration
	float amount; //A variable declaration that uses floating point numbers representing the amount the user spent on an item
	char type[20]; //Holds the type of item purchased
	char category[30]; //Holds the categories in an array character value
	char date[15]; //An array that holds the date 

};

//Array to hold 100 transactions
struct transactions transactions[100];

	int count = 0; //count used for loop
	float budget = 0; //Initialize variable for budget to zero
	float income = 0; //variable that holds users income


//Function declarations
	void saveData();
	void addIncome();
	void addExpenses();
	void viewTransaction();
	void calculateBalance();
	void loadData();

	//***********Create a file for storing information**************
	void saveData() {

		FILE* fptr; //declaring a pointer type file

		fptr = fopen("budget.txt", "w"); //Creates and opens a txt file that holds the users budget information, w is for writing on the file
										//The file can be overwritten
		if (fptr == NULL) {
			printf("Error openening file!");
			return;
		}

		fprintf(fptr, "%.2f\n", income);
		fprintf(fptr, "%d\n", count);

		for (int i = 0; i < count; i++) {

			fprintf(fptr, "%.2f %s %s %s\n",
				transactions[i].amount,
				transactions[i].type,
				transactions[i].category,
				transactions[i].date);
		}

		fclose(fptr); //Closes the txt file

		printf("File saved successfully!\n");

	}

//Load previously saved information
	void loadData() {

		FILE* fptr;

		fptr = fopen("budget.txt", "r");

		if (fptr == NULL) {
			printf("No saved information found.\n");
			return;
		}
		//Read monthly income
		if (fscanf_s(fptr, "%f", &income) != 1) {
			printf("Error reading income.\n");
			fclose(fptr);
			return;
		}

		//read number of transactions
		if (fscanf_s(fptr, "%d", &count) != 1) {
			printf("Error reading transaction count.\n");
			count = 0;
			fclose(fptr);
			return;
		}
		
		//check transaction limit
		if (count < 0 || count > 100) {
			printf("Invalid transaction count.\n");
			count = 0;
			income = 0;
			fclose(fptr);
			return;
		}


//read saved transactions
		for (int i = 0; i < count; i++) {

			int result = fscanf_s(fptr, "%f %19s %29s %14s",
				&transactions[i].amount,
				transactions[i].type, (unsigned)sizeof(transactions[i].type),
				transactions[i].category, (unsigned)sizeof(transactions[i].category),
				transactions[i].date, (unsigned)sizeof(transactions[i].date));

			if (result != 4) {
				printf("Error reading transaction.\n");
				count = i;
				break;
			}
		}

		fclose(fptr);

		printf("Information loaded successfully!\n");
	}
//Add income
void addIncome() {

	printf("Enter your monthly income: $");
	scanf_s("%f", &income);

	if (income < 0) {
		printf("Invalid income ammount! Please try again\n");
		income = 0;
		return;
	}

	budget = income;

	saveData();

	printf("Income successfully saved!\n");
}

//Add expenses
void addExpenses() {

	if (count >= 100) {
		printf("You have reached the transaction limit.\n");
		return;
	}

	printf("\nEnter expense amount: $");
	scanf_s("%f", &transactions[count].amount);

	if (transactions[count].amount <= 0) {
		printf("Invalid amount\n");
		return;
	}

	strcpy_s(transactions[count].type,
		sizeof(transactions[count].type), "Expenses");

	printf("Enter expense category (Food/Bills/Transportaion/Other): ");
	scanf_s("%29s", transactions[count].category,
		(unsigned)sizeof(transactions[count].category));

	printf("Enter data (MM/DD/YYYY): ");
	scanf_s("%14s", transactions[count].date, (unsigned)sizeof(transactions[count].date));

	count++;

	saveData();

	printf("\Expenses saved\n");
}

//Display transactions
void viewTransaction() {

	if (count == 0) {
		printf("\nNo expenses recorded yet.\n");
		return;
	}

	printf("\n====== Transaction History ========\n");

	for (int i = 0; i < count; i++) {

		printf("\nTransaction #%d\n", i + 1);
		printf("Type: %s\n", transactions[i].type);
		printf("Amount: $%.2f\n", transactions[i].amount);
		printf("Category: %s\n", transactions[i].category);
		printf("Date: %s", transactions[i].date);
	}

	printf("\n====================================\n");
}

//Calculate the balance
void calculateBalance() {

	float totalExpenses = 0;
	float balance;

	for (int i = 0; i < count; i++) {
		totalExpenses += transactions[i].amount;

	}

	balance = income - totalExpenses;

	printf(" Budget Summary");

	printf("Monthly Income: $%.2f\n", income);
	printf("Total Expenses: $%.2f\n", totalExpenses);
	printf("Remaining Balance: $%.2f\n", balance);

	if (balance > 0) {
		printf("You are within your budget\n");
	}
	else if (balance == 0) {
		printf("You have used your entire budget.\n");
	}
	else {
		printf("You surpased your budget.\n");
	}

	printf("===================================\n");
}

int main()
{
	int choice;

	loadData();

	do {

		printf("Personal Budget And Expense Tracker\n");

		printf("1. Add Monthly Income\n");
		printf("2. Add Expense\n");
		printf("3. View Transaction History\n");
		printf("4. Calculate Remainig Balance\n");
		printf("5. Exit\n");

		printf("Please select an option: ");
		scanf_s("%d", &choice);

		switch (choice) {

		case 1:
			addIncome();
			break;

		case 2:
			addExpenses();
			break;

		case 3:
			viewTransaction();
			break;

		case 4:
			calculateBalance();
			break;

		case 5:
			saveData();
			printf("Thank you for using the personal budget tracker");
			break;

		default:
			printf("Invalid choice. Please try again\n");
		}

	} while (choice != 5);

	return 0;
}