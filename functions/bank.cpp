// // Member name : Muhammad Hassan Nisar 
// // Roll no     : BSSE-26030
// // Module      : Nexus Bank
// // Functions for Nexus Bank will written here

// #include "../headers/bank.h"
// #include "../headers/login.h"

// void bank()
// {
//     int choice;

// do{
//     cout << "===================================" << endl;
//     cout << "         Nexus Bank" << endl;
//     cout << "===================================" << endl;
//     cout << endl;
//     cout << "Welcome to Nexus Bank!" << endl;
//     cout << "This is the main hub for managing all banking operations." << endl;
//     cout << "You can perform administrative tasks and oversee financial services." << endl;

//     cout << "Please select an option:" << endl;
//     cout << "1. Login as Banker" << endl;  
//     cout <<"2. Login as Chief Financial Officer (CFO)"<<endl;  
//     cout << "3. Exit" << endl;

//     cout << "Enter your choice: ";
//     cin >> choice;
//     cin.ignore(); // Ignore the newline character left in the buffer

//     switch (choice)
//     {
//         case 1:
//             {
//                 string department = "Nexus Bank";
//                 string role = "banker";
//              if(stafflogin(department, role))   {
//                     // Login successful
//                 }
//             break;
//             }
//         case 2:
//             {
//                 string department = "Nexus Bank";
//                 string role = "Chief_Financial_Officer (CFO)";
//              if(stafflogin(department, role))   {
//                     // Login successful
//                     bankadmin(); // Call the bankadmin function to display the admin menu
//                 }
//             break;
//             }
        
//         case 3:
//             {
//                 cout << "Exiting the program. Goodbye!" << endl;
//                 break;
//             }
//         default:
//             {
//                 cout<<"Invalid choice. Please try again."<<endl;
//             }
//         }
// }
// while (choice != 3);
// }



// void bankadmin()
// {
//     int choice;
//     do {
//         cout << "===================================" << endl;
//         cout << "         Nexus Bank Admin" << endl;
//         cout << "===================================" << endl;
//         cout << endl;
//         cout << "Welcome to Nexus Bank Admin!" << endl;
//         cout << "This is the main hub for managing all banking administrative operations." << endl;
//         cout << "You can perform administrative tasks and oversee banking services." << endl;

//         cout << "Please select an option:" << endl;
//         cout << "1. New Banker Login" << endl;  
//         cout <<"2. Delete Banker Login"<<endl;  
//         cout << "3. Display Banker Login" << endl;
//         cout << "4. Back" << endl;

//         cout << "Enter your choice: ";
//         cin >> choice;
//         cin.ignore(); // Ignore the newline character left in the buffer

//         switch (choice)
//         {
//             case 1:
//                 {
//                     string department = "Nexus Bank";
//                     string role = "Banker";
//                  if(staffnewlogin(department, role))   {
//                         // New Banker login successful
//                     }
//                 break;
//                 }
//             case 2:
//                 {
//                     string department = "Nexus Bank";
//                     string role = "Banker";
//                  if(staffdeleteaccount(department, role))   {
//                         // Banker account deleted successfully
//                     }
//                 break;
//                 }
//             case 3:
//                 {
//                     string department = "Nexus Bank";
//                  if(displaystaffaccounts(department))   {
//                         // Display Banker accounts successful
//                     }
//                 break;
//                 }
//             case 4:
//                 {
//                     cout << "Going back to the main menu." << endl;
//                     bank(); // Call the bank function again to display the main menu
//                 break;
//                 }
//             default:
//                 {
//                     cout<<"Invalid choice. Please try again."<<endl;
//                 }
//         }
//     } while (choice != 4);
// }
    


#include <iostream>
#include <fstream>
#include <string>
#include "headers/bank.h"

using namespace std;

const int SIZE = 20;

struct Account {
    int accountNumber;
    string accountName;
    string accountType;
    double balance;
};

Account accounts[SIZE];

int accountCount = 0;

double bankRevenue = 0;
double bankExpenses = 0;

bool loaded = false;

// Find account
int findAccount(int number) {

    for(int i = 0; i < accountCount; i++) {

        if(accounts[i].accountNumber == number) {
            return i;
        }
    }

    return -1;
}

// Save accounts
void saveAccounts() {

    ofstream file("Data/bank.txt");

    for(int i = 0; i < accountCount; i++) {

        file << accounts[i].accountNumber << " "
             << accounts[i].accountName << " "
             << accounts[i].accountType << " "
             << accounts[i].balance << endl;
    }

    file.close();
}

// Save financial data
void saveFinance() {

    ofstream file("Data/bank_finance.txt");

    file << bankRevenue << endl;
    file << bankExpenses << endl;

    file.close();
}

// Load bank data
void loadBankData() {

    if(loaded == true) {
        return;
    }

    ifstream file("Data/bank.txt");

    if(file) {

        while(file >> accounts[accountCount].accountNumber
                   >> accounts[accountCount].accountName
                   >> accounts[accountCount].accountType
                   >> accounts[accountCount].balance) {

            accountCount++;

            if(accountCount == SIZE) {
                break;
            }
        }

        file.close();
    }

    // Default accounts
    if(accountCount == 0) {

        accounts[0] = {1000, "HQ_Welfare", "Welfare", 50000};
        accounts[1] = {1001, "HQ_Main", "Corporate", 100000};
        accounts[2] = {2001, "Hospital", "Hospital", 0};
        accounts[3] = {3001, "Education", "Education", 0};

        accountCount = 4;

        saveAccounts();
    }

    ifstream finance("Data/bank_finance.txt");

    if(finance) {
        finance >> bankRevenue;
        finance >> bankExpenses;
        finance.close();
    }

    loaded = true;
}

// Record transaction
void recordTransaction(int number, string type, double amount) {

    ofstream file("Data/transactions.txt", ios::app);

    file << number << " "
         << type << " "
         << amount << endl;

    file.close();
}

// Display accounts
void displayAccounts() {

    loadBankData();

    cout << "\n===== BANK ACCOUNTS =====\n";

    for(int i = 0; i < accountCount; i++) {

        cout << "\nAccount Number: "
             << accounts[i].accountNumber;

        cout << "\nAccount Name: "
             << accounts[i].accountName;

        cout << "\nAccount Type: "
             << accounts[i].accountType;

        cout << "\nBalance: Rs. "
             << accounts[i].balance << endl;
    }
}

// Create account
void createAccount() {

    loadBankData();

    if(accountCount == SIZE) {
        cout << "Account limit reached!\n";
        return;
    }

    int number;

    cout << "Enter account number: ";
    cin >> number;

    if(findAccount(number) != -1) {
        cout << "Account already exists!\n";
        return;
    }

    accounts[accountCount].accountNumber = number;

    cout << "Enter account name (no spaces): ";
    cin >> accounts[accountCount].accountName;

    cout << "Enter account type: ";
    cin >> accounts[accountCount].accountType;

    accounts[accountCount].balance = 0;

    accountCount++;

    saveAccounts();

    cout << "Account created successfully!\n";
}

// Deposit money
void depositMoney() {

    loadBankData();

    int number;
    double amount;

    cout << "Enter account number: ";
    cin >> number;

    int index = findAccount(number);

    if(index == -1) {
        cout << "Account not found!\n";
        return;
    }

    cout << "Enter amount: ";
    cin >> amount;

    if(amount <= 0) {
        cout << "Invalid amount!\n";
        return;
    }

    accounts[index].balance += amount;

    recordTransaction(number, "Deposit", amount);

    saveAccounts();

    cout << "Money deposited successfully!\n";
}

// Withdraw money
void withdrawMoney() {

    loadBankData();

    int number;
    double amount;

    cout << "Enter account number: ";
    cin >> number;

    int index = findAccount(number);

    if(index == -1) {
        cout << "Account not found!\n";
        return;
    }

    cout << "Enter amount: ";
    cin >> amount;

    if(amount <= 0) {
        cout << "Invalid amount!\n";
    }
    else if(amount > accounts[index].balance) {
        cout << "Insufficient balance!\n";
    }
    else {

        accounts[index].balance -= amount;

        recordTransaction(number, "Withdrawal", amount);

        saveAccounts();

        cout << "Withdrawal successful!\n";
    }
}

// Transfer money
void transferMoney() {

    loadBankData();

    int sender, receiver;
    double amount;

    cout << "Enter sender account number: ";
    cin >> sender;

    cout << "Enter receiver account number: ";
    cin >> receiver;

    int s = findAccount(sender);
    int r = findAccount(receiver);

    if(s == -1 || r == -1) {
        cout << "Invalid account!\n";
        return;
    }

    if(s == r) {
        cout << "Same account transfer is not allowed!\n";
        return;
    }

    cout << "Enter transfer amount: ";
    cin >> amount;

    double fee = 10;

    if(amount <= 0) {
        cout << "Invalid amount!\n";
    }
    else if(accounts[s].balance < amount + fee) {
        cout << "Insufficient balance!\n";
    }
    else {

        accounts[s].balance -= amount + fee;
        accounts[r].balance += amount;

        bankRevenue += fee;

        recordTransaction(sender, "Transfer_Out", amount);
        recordTransaction(receiver, "Transfer_In", amount);

        saveAccounts();
        saveFinance();

        cout << "Transfer successful!\n";
        cout << "Transfer fee: Rs. " << fee << endl;
    }
}

// Check balance
void checkBalance() {

    loadBankData();

    int number;

    cout << "Enter account number: ";
    cin >> number;

    int index = findAccount(number);

    if(index == -1) {
        cout << "Account not found!\n";
    }
    else {

        cout << "Account Name: "
             << accounts[index].accountName << endl;

        cout << "Available Balance: Rs. "
             << accounts[index].balance << endl;
    }
}

// Calculate simple interest
void calculateInterest() {

    loadBankData();

    int number;
    double rate, years;

    cout << "Enter account number: ";
    cin >> number;

    int index = findAccount(number);

    if(index == -1) {
        cout << "Account not found!\n";
        return;
    }

    cout << "Enter interest rate: ";
    cin >> rate;

    cout << "Enter time in years: ";
    cin >> years;

    if(rate < 0 || years <= 0) {
        cout << "Invalid information!\n";
        return;
    }

    double interest =
        (accounts[index].balance * rate * years) / 100;

    accounts[index].balance += interest;

    bankExpenses += interest;

    recordTransaction(number, "Interest", interest);

    saveAccounts();
    saveFinance();

    cout << "Interest: Rs. " << interest << endl;

    cout << "New Balance: Rs. "
         << accounts[index].balance << endl;
}

// Display transaction history
void displayTransactions() {

    ifstream file("Data/transactions.txt");

    if(!file) {
        cout << "No transactions available!\n";
        return;
    }

    int number;
    string type;
    double amount;

    cout << "\n===== TRANSACTION HISTORY =====\n";

    while(file >> number >> type >> amount) {

        cout << "\nAccount Number: " << number;
        cout << "\nTransaction: " << type;
        cout << "\nAmount: Rs. " << amount << endl;
    }

    file.close();
}

// Hospital welfare payment
bool payHospitalBillFromWelfare(double amount) {

    loadBankData();

    int fund = findAccount(1000);
    int hospital = findAccount(2001);

    if(fund == -1 || hospital == -1 || amount <= 0) {
        return false;
    }

    if(accounts[fund].balance < amount) {
        return false;
    }

    accounts[fund].balance -= amount;
    accounts[hospital].balance += amount;

    recordTransaction(1000, "Hospital_Welfare", amount);
    recordTransaction(2001, "Hospital_Payment", amount);

    saveAccounts();

    return true;
}

// Education scholarship payment
bool payEducationScholarshipFromWelfare(double amount) {

    loadBankData();

    int fund = findAccount(1000);
    int education = findAccount(3001);

    if(fund == -1 || education == -1 || amount <= 0) {
        return false;
    }

    if(accounts[fund].balance < amount) {
        return false;
    }

    accounts[fund].balance -= amount;
    accounts[education].balance += amount;

    recordTransaction(1000, "Education_Welfare", amount);
    recordTransaction(3001, "Education_Scholarship", amount);

    saveAccounts();

    return true;
}

// Bank revenue
double getBankRevenue() {

    loadBankData();

    return bankRevenue;
}

// Bank expenses
double getBankExpenses() {

    loadBankData();

    return bankExpenses;
}

// Bank profit
double getBankProfit() {

    return getBankRevenue() - getBankExpenses();
}

// Bank menu
void bankMenu() {

    loadBankData();

    int choice;

    do {

        cout << "\n==============================\n";
        cout << "        NEXUS BANK\n";
        cout << "==============================\n";

        cout << "1. Display Accounts\n";
        cout << "2. Create Account\n";
        cout << "3. Deposit Money\n";
        cout << "4. Withdraw Money\n";
        cout << "5. Transfer Money\n";
        cout << "6. Check Balance\n";
        cout << "7. Calculate Interest\n";
        cout << "8. Transaction History\n";
        cout << "9. Financial Summary\n";
        cout << "0. Back to Headquarters\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch(choice) {

            case 1:
                displayAccounts();
                break;

            case 2:
                createAccount();
                break;

            case 3:
                depositMoney();
                break;

            case 4:
                withdrawMoney();
                break;

            case 5:
                transferMoney();
                break;

            case 6:
                checkBalance();
                break;

            case 7:
                calculateInterest();
                break;

            case 8:
                displayTransactions();
                break;

            case 9:
                cout << "Revenue: Rs. "
                     << getBankRevenue() << endl;

                cout << "Expenses: Rs. "
                     << getBankExpenses() << endl;

                cout << "Profit: Rs. "
                     << getBankProfit() << endl;
                break;

            case 0:
                cout << "Returning to Headquarters...\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while(choice != 0);
}