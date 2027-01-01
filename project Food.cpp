#include <iostream>
#include <fstream>
#include <string> 
#include <iomanip>
#include <cstdlib>
#include <cmath>
#include <sstream>
using namespace std;

// Global constants
const int FOOD = 15;					
const int COL = 4;					

// Function prototype
void mainMenu(int[FOOD]);
void menuView(string[][COL], int&);
void saveMenu(string[][COL], int);
void printMenu(string[][COL], int, string);
void clearScreen();
void pauseScreen();

void managerView(string[][COL], int);
void menuUpdate(string[][COL], int);
void priceUpdate(string[][COL], int);
bool acceptOrder(string[][COL], int, int, int[FOOD]);
double totalPayments(string[][COL], int, double, double &);
int deliveryTime(string[][COL], int, int, int&);
void totalSalesDay(double, double&);
int popularDish(string[][COL], int, int, int[FOOD]);

void customerView(string[][COL], int, int[FOOD]);
void makeOrder(string[][COL], int, int[FOOD]);
void payment(string[][COL], int, double, int[FOOD], int, int);
void displayMessage (string[][COL], int, double, int);

// Main function	
int main(){					
		
	int popularFood[FOOD];						// initialise the popularFood array
	
	for (int i = 0; i < FOOD; i++){	
			
		popularFood[i] = 0;						
		
	}

	mainMenu(popularFood);					

	return 0;
}

void mainMenu(int popularFood[FOOD]){
	
	int num_food = 0;						
	
	string nameFoodPrice[FOOD][COL];			
												
												
	int choice;									

    cout << " \t\t ||WELCOME TO THE FAST FOOD RESTAURANT || " << endl ;

	cout << "\t		  Burger Restaurant	" << endl << endl;				
	cout << "1. Restaurant Manager" << endl;
	cout << "2. Customer " << endl;
	cout << "3. Exit" << endl << endl;
	cout << "Please enter the number to select the user or enter 3 to exit: ";
	cin >> choice;																
	
	while (choice != 1 && choice != 2 && choice != 3){					
		cout << "Invalid number. Please try again!" << endl;			
		cin >> choice;												
	}
	
		if (choice == 1){								
			cout << endl << endl;										
			pauseScreen();								
			clearScreen();
			managerView(nameFoodPrice, num_food);				

		}
			
		if (choice == 2){										
			cout << endl << endl;	
			pauseScreen();										
			clearScreen();
			menuView(nameFoodPrice, num_food);					
			customerView(nameFoodPrice, num_food, popularFood); 

		}

		if (choice == 3){										
			cout << "Thank you! Please come again! " << endl;	
			cin.ignore();
		}	

}

void managerView(string nameFoodPrice[][COL], int num_food){			
	
	int managerChoice;											
	
	cout << "\t\t Manager Access " << endl << endl;			
	cout << "1. Create / Update Menu " << endl;
	cout << "2. Update Prices " << endl << endl;
	
	cout << "Please select a number for further details: ";	
	cin >> managerChoice;										

	while(managerChoice != 1 && managerChoice !=2){			
		cout << endl;
		cout << "Invalid number! Please try again! " << endl;	
		cin >> managerChoice;									
		}	
		
		if(managerChoice == 1){								
			cin.ignore();
			cout << endl << endl;
			pauseScreen();								
			clearScreen();
			menuUpdate(nameFoodPrice, num_food);				
		}
		else{
			cout << endl << endl;
			pauseScreen();								
			clearScreen();
			menuView(nameFoodPrice, num_food);				
			priceUpdate(nameFoodPrice, num_food);				
		}

	
}

// Clear the screen on both Windows and Linux
void clearScreen(){
#ifdef _WIN32
	system("cls");
#else
	system("clear");
#endif
}

// Wait for a key press on both Windows and Linux
void pauseScreen(){
#ifdef _WIN32
	system("pause");
#else
	system("bash -c 'read -n 1 -s -r -p \"Press any key to continue...\"'");
#endif
}

// Load the menu from the file. Each line is: name<TAB>price<TAB>delivery time<SPACE>stock
void menuView(string nameFoodPrice[][COL], int &num_food){	
	
	num_food = 0;
	
	ifstream inFile;								
	inFile.open("MenuFood.txt");	
	
	if (!inFile){
		cout << "Error when opening the file " << endl;
		return;
	}
	
	string line;
	
	while (num_food < FOOD && getline(inFile, line)){
		
		size_t start = line.find_first_not_of(" \t\r");
		if (start == string::npos){					// skip blank lines
			continue;
		}
		
		istringstream row(line.substr(start));
		string name, price, delivery, stock;
		
		getline(row, name, '\t');
		getline(row, price, '\t');
		row >> delivery >> stock;
		
		if (!row){									// skip incomplete lines
			continue;
		}
		
		nameFoodPrice[num_food][0] = name;
		nameFoodPrice[num_food][1] = price;
		nameFoodPrice[num_food][2] = delivery;
		nameFoodPrice[num_food][3] = stock;
		num_food++;
	}
}

// Write the whole menu back to the file
void saveMenu(string nameFoodPrice[][COL], int num_food){
	
	ofstream outFile;
	outFile.open("TempMenuFood.txt");
	
	for (int i = 0; i < num_food; i++){
		outFile << ' ' << nameFoodPrice[i][0] << '\t' << nameFoodPrice[i][1] << '\t'
		<< nameFoodPrice[i][2] << ' ' << nameFoodPrice[i][3] << '\n';
	}
	
	outFile.close();
	
	if (!outFile){									// keep the old menu if writing failed
		cout << "Error when saving the menu " << endl;
		return;
	}
	
	remove("MenuFood.txt");
	rename("TempMenuFood.txt", "MenuFood.txt");
}

// Display the name and price of every food
void printMenu(string nameFoodPrice[][COL], int num_food, string currency){
	
	for (int x = 0; x < num_food; x++){
		cout << "Food " << x + 1 << ": " << nameFoodPrice[x][0] << "\t\t"
		<< currency << " " << nameFoodPrice[x][1] << endl;
	}
}

void menuUpdate(string nameFoodPrice[][COL], int num_food){
	
	int timeDelivery, stockFood;						 
													
	char choice;
	string newFoodName;
	double newFoodPrice;
		
	ofstream outFile;									
	outFile.open("MenuFood.txt", ios_base::app);			// append
	
	menuView(nameFoodPrice, num_food);						// count the foods already in the menu
	
	if (num_food >= FOOD){
		cout << "The menu is full! Maximum number of foods is " << FOOD << endl;
		return;
	}
		
	do{
	cout << endl << "Please enter a new food name: " ;							// Ask the user to enter a new food name
	getline(cin, newFoodName); 													// Enter the new food name
	
	cout << "Please enter the price of the food: RM ";							
	cin >> newFoodPrice;														
	cout << endl;
	
	while (newFoodPrice < 1 || newFoodPrice > 1000){								
		
		cout << "The price of the food must be set in the range from rupees 1 to  1000 " << endl; 
		cout << "Please set the price of the food again:  ";					
		cin >> newFoodPrice;													// Enter the food price again
		cout << endl;
	}
	
	cout << "Please enter the estimated delivery time of the food (in minutes): ";	
	cin >> timeDelivery;														
	
	while (timeDelivery < 5 || timeDelivery > 30){								
		
		cout << "The delivery time for the food must be set in the range from " 	
		<< "5 minutes to 30 minutes " << endl; 
		cout << "Please set the delivery time again: ";
		cin >> timeDelivery;													
		cout << endl;
		
	}
	
	cout << "Please enter the stock of the food: ";									
	cin >> stockFood;																
	cout << endl;
	 
	outFile << setprecision(2) << fixed << showpoint;
	outFile << '\n';
	outFile << ' ' << newFoodName << '\t' << newFoodPrice << '\t' << timeDelivery << ' ' << stockFood;	// Write all the information into the file
	
	cout << "Would you like to add another food? (Y/N) Your choice: ";			
	cin >> choice;
	
	while(choice != 'Y' && choice != 'y' && choice != 'N' && choice != 'n'){	
		cout << "Invalid ! Please try again! " << endl;								
		cin >> choice;															
		}
		
	cin.ignore();
	num_food++;
	
	if (num_food >= FOOD && (choice == 'Y' || choice == 'y')){
		cout << "The menu is full! Maximum number of foods is " << FOOD << endl;
		choice = 'N';
	}
		
	} while (choice == 'Y' || choice == 'y');
	
	cout << endl << "Update Successfully! Please check the updated menu " << endl;	
}

void priceUpdate(string nameFoodPrice[][COL], int num_food){	

	if (num_food == 0){
		cout << "The menu is empty! Please add some food first." << endl;
		return;
	}
	
	cout << "--------------------------------------------------" << endl;			// Display the food menu
	cout<<"          _____\n";
    cout<<"         /     \\   ____   ____    __ __\n";
    cout<<"        /  \\ /  \\_/ __ \\ /     \\ |  |  |\n";
    cout<<"       /    Y    \\  ___/|   |   \\|  |  |\n";
    cout<<"       \\____|____/\\____>____|____|_____|\n\n";
	cout << "--------------------------------------------------" << endl;
	
	printMenu(nameFoodPrice, num_food, "Rupees");
	cout << endl;

	int updateChoice;															
	double updatePrice;

	cout << "Please enter the number available in order to update the food price: Food ";	
	cin >> updateChoice;																
	
	while (updateChoice < 1 || updateChoice > num_food){						
		
		cout << "Invalid number. Please enter again: Food ";					
		cin >> updateChoice; 
	}
	
	cout << "Please enter the new price for the dish: RM ";							
	cin >> updatePrice;
	
	while (updatePrice < 1 || updatePrice > 1000){								
		
		cout << "The price of the dish must be updated in the range from " 			
		<< "RM 1 to RM 1000 " << endl; 
		cout << "Please update the price of the dish again: RM ";
		cin >> updatePrice;														
		cout << endl;
	}
	
	updateChoice--;																	
		
	ostringstream newPrice;
	newPrice << setprecision(2) << fixed << updatePrice;
	nameFoodPrice[updateChoice][1] = newPrice.str();
	saveMenu(nameFoodPrice, num_food);
	
	cout << "Update Successfully! Kindly check the updated menu " << endl;			
}

bool acceptOrder(string nameFoodPrice[][COL], int num_food, int arrFoodChoice, int stockFood[FOOD]){
	
	bool status = true;												
	

	for (int i = 0; i < FOOD; i++){
			
		if (i == arrFoodChoice){									
			stockFood[i]--;												
				
			if (stockFood[i] < 0){									
				status = false;											
			}
				
			else{
				status = true;										
			}
		}
			
	}

	return status;													
}

double totalPayments(string nameFoodPrice[][COL], int arrFoodChoice, double orderPrice, double &newOrderPrice){
	

	orderPrice = strtod(nameFoodPrice[arrFoodChoice][1].c_str(), NULL);		
//																				
	newOrderPrice += orderPrice;					
	
	return newOrderPrice;						
	
}

int deliveryTime(string nameFoodPrice[][COL], int arrFoodChoice, int estimatedTime, int &newEstimatedTime){
	
	estimatedTime = strtod(nameFoodPrice[arrFoodChoice][2].c_str(), NULL);		
	newEstimatedTime += estimatedTime;							
	
	return newEstimatedTime;					
}

void customerView(string nameFoodPrice[][COL], int num_food, int popularFood[FOOD]){
	
	if (num_food == 0){
		cout << "Sorry, the menu is empty! Please ask the manager to add some food." << endl;
		return;
	}
	
	char orderFoodChoice;								
	
	cout << "--------------------------------------------------" << endl;			
	cout<<"          _____\n";
    cout<<"         /     \\   ____   ____    __ __\n";
    cout<<"        /  \\ /  \\_/ __ \\ /     \\ |  |  |\n";
    cout<<"       /    Y    \\  ___/|   |   \\|  |  |\n";
    cout<<"       \\____|____/\\____>____|____|_____|\n\n";
	cout << "--------------------------------------------------" << endl;
	
	printMenu(nameFoodPrice, num_food, "RM");
	cout << endl << "Welcome! New Customer! :)" << endl;					
	cout << "Would you like to make food order? (Y/N) " << endl;				
	cout << "Press Y or to make food order or press N to exit. Your choice: ";	
	cin >> orderFoodChoice;
		
		while(orderFoodChoice != 'Y' && orderFoodChoice != 'y' && orderFoodChoice != 'N' && orderFoodChoice != 'n'){  
		cout << "Invalid choice ! Please try again! Your choice: ";											
		cin >> orderFoodChoice;
		}
		
		if (orderFoodChoice == 'Y' || orderFoodChoice == 'y'){					
			makeOrder(nameFoodPrice, num_food, popularFood);					
		}
		
		else {
		cout << endl << "Thank you! Please come again! :D" << endl;				
		}
	
}

void makeOrder(string nameFoodPrice[][COL], int num_food, int popularFood[FOOD]){
	
	// Declaration of variable
	const int NUM_ORDER = 15;
	char confirm, paymentChoice;
	int foodChoice, arrFoodChoice;
	int totalDeliveryTime, estimatedTime, newEstimatedTime = 0;
	static int num_customers = 0;
	int num_orders_customers = 0;
	double orderPrice, newOrderPrice = 0, totalPay;
	bool orderFlag;
	int num_most_popular_dish;
	int stockFood[FOOD];
		
	for (int i = 0; i < num_food; i++){						
	
		if (i < num_food){	
		
			stockFood[i] = stoi(nameFoodPrice[i][3]);	
		}
		
		else{
			stockFood[i] = 0;					
		}
	}

	do{	
		cout << endl;
		cout << "Please enter the number as shown in menu to order the food: "; 	
		cin >> foodChoice;
	
		while (foodChoice < 1 || foodChoice > num_food){						
		
		cout << "Invalid number. Please enter the number again: Food ";			
		cin >> foodChoice; 
		}
		
		arrFoodChoice = foodChoice - 1;									
	
		cout << setprecision(2) << fixed << showpoint;
		cout << "You order of food is " << nameFoodPrice[arrFoodChoice][0] << endl;	
		
		orderFlag = acceptOrder(nameFoodPrice, num_food, arrFoodChoice, stockFood);						
	
		if (orderFlag == true){										
		cout << "Order Accepted! " << endl;						
		}
		
		else{
		cout << "Out of stock! You will be returned to main menu " << endl;	
		pauseScreen();
		clearScreen();				
		mainMenu(popularFood);			
		return;
		}
		
		totalPay = totalPayments(nameFoodPrice, arrFoodChoice, orderPrice, newOrderPrice);				
		totalDeliveryTime = deliveryTime(nameFoodPrice, arrFoodChoice, estimatedTime, newEstimatedTime);	
		num_most_popular_dish = popularDish(nameFoodPrice, num_food, arrFoodChoice, popularFood);			
		
		cout << "The total price is RM" << totalPay << endl << endl;		
		cout << "Would you like to add more? (Y/N)" << endl;					
		cin >> confirm;
		
		while(confirm != 'Y' && confirm != 'y' && confirm != 'N' && confirm != 'n'){  
		cout << "Invalid ! Please try again! " << endl;							
		cin >> confirm;
		
		}
		
		num_orders_customers++;													
		} while (confirm == 'Y' || confirm == 'y');
		
		num_customers++;													
		
		cout << endl << "You have ordered " << num_orders_customers << " dish(es) " << endl;	
		cout << "Estimated delivery time is " << totalDeliveryTime << " minutes" << endl;		 
		cout << "The total payment is RM " << totalPay << endl << endl;								
		cout << "Press P to make your payment: ";								
		cin >> paymentChoice;
		
		while(paymentChoice != 'P' && paymentChoice != 'p'){						
			cout << "Invalid! Please try again! " << endl;			
			cin >> paymentChoice;
		}
		
		cout << endl << endl;
		pauseScreen();
		clearScreen();													
		
		for (int i = 0; i < num_food; i++){							// save the remaining stock
			nameFoodPrice[i][3] = to_string(stockFood[i]);
		}
		saveMenu(nameFoodPrice, num_food);
		
		payment(nameFoodPrice, num_food, totalPay, popularFood, num_customers, num_most_popular_dish);	
}

void payment(string nameFoodPrice[][COL], int num_food, double totalPay, int popularFood[FOOD], int num_customers, int num_most_popular_dish){
	
	double pay; 														
	static double sales = 0;
	
	cout << "Please enter the amount of your payment: RM ";		
	cin >> pay;
	
	while (fabs(pay - totalPay) >= 0.005){										
		
		cout << "Invalid amount! Please enter the exact amount of your payment: RM ";	
		cin >> pay; 
	}
	
	totalSalesDay(totalPay, sales);													
	displayMessage(nameFoodPrice, num_customers, sales, num_most_popular_dish);			
	
	cout << "Payment successful! " << endl;								
	cout << "Please come again! :D " << endl;
	
	cout << endl << endl;
	pauseScreen();
	clearScreen();													
	customerView(nameFoodPrice, num_food, popularFood);				
	
}


void totalSalesDay(double totalPay, double &sales){
	
	sales += totalPay;										
		
}

int popularDish(string nameFoodPrice[][COL], int num_food, int arrFoodChoice, int popularFood[FOOD]){	
	
	int mostPopular, numMostPopular = 0;				
	
	
	popularFood[arrFoodChoice]++;						
		
	mostPopular = popularFood[0];						
	
	
	for (int x = 1; x < FOOD; x++){
			
		if (mostPopular < popularFood[x]){				
				
			mostPopular = popularFood[x];				
			numMostPopular = x;							
				
			}
			
	}
	
	return numMostPopular;							
}

void displayMessage (string nameFoodPrice[][COL], int num_customers, double sales, int num_most_popular_dish){
	
	ofstream outFile;								
	outFile.open("OutputFile.txt");
	
	outFile << "Number of customers for the day: " << num_customers << endl;					
	outFile << setprecision(2) << fixed << showpoint;
	outFile << "The total sales is RM " << sales << endl;									
	outFile << "The most popular dish is " << nameFoodPrice[num_most_popular_dish][0] << endl;	
	
	outFile.close();								
}
