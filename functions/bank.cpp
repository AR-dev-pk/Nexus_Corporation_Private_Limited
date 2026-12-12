// // Member name : Muhammad Hassan Nisar 
// // Roll no     : BSSE-26030
// // Module      : Nexus Bank
// // Functions for Nexus Bank will written here




#include "../headers/bank.h"
#include "../headers/login.h"
#include "../headers/helperfunctions.h"
#include <sstream>
#include <limits>


const int SIZE = 20;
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

bool addDefaultAccount(int number, string name, string type, double balance)
{
    if (findAccount(number) != -1) return false;
    if (accountCount >= SIZE) return false;
    accounts[accountCount] = {number, name, type, balance};
    accountCount++;
    return true;
}

bool transactionExists(string reference)
{
    ifstream file("data/bank/bank_transactions.txt");
    string line;
    while (getline(file, line))
    {
        stringstream ss(line);
        int number;
        string type, savedReference;
        double amount;
        ss >> number >> type >> amount >> savedReference;
        if (savedReference == reference) return true;
    }
    return false;
}

// Save accounts
bool saveAccounts() {

    ofstream file("data/bank/bank_accounts.txt");
    if (!file.is_open()) {
        cout << "Unable to save bank accounts." << endl;
        return false;
    }

    for(int i = 0; i < accountCount; i++) {

        file << accounts[i].accountNumber << " "
             << accounts[i].accountName << " "
             << accounts[i].accountType << " "
             << accounts[i].balance << endl;
    }

    file.close();
    return true;
}

// Save financial data
bool saveFinance() {

    ofstream file("data/bank/bank_finance.txt");
    if (!file.is_open()) {
        cout << "Unable to save bank finance." << endl;
        return false;
    }

    file << bankRevenue << endl;
    file << bankExpenses << endl;

    file.close();
    return true;
}

// Load bank data
void loadBankData() {

    if(loaded == true) {
        return;
    }

    ifstream file("data/bank/bank_accounts.txt");

    if(file) {

        while(accountCount < SIZE && file >> accounts[accountCount].accountNumber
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

    bool accountsChanged = false;
    accountsChanged = addDefaultAccount(1000, "HQ_Welfare", "Welfare", 0) || accountsChanged;
    accountsChanged = addDefaultAccount(1001, "HQ_Main", "Corporate", 0) || accountsChanged;
    accountsChanged = addDefaultAccount(2001, "Hospital", "Hospital", 0) || accountsChanged;
    accountsChanged = addDefaultAccount(3001, "Education", "Education", 0) || accountsChanged;
    accountsChanged = addDefaultAccount(4001, "Airline", "Airline", 0) || accountsChanged;
    if (accountsChanged) saveAccounts();

    ifstream finance("data/bank/bank_finance.txt");

    if(finance) {
        finance >> bankRevenue;
        finance >> bankExpenses;
        finance.close();
    }

    loaded = true;
}

// Record transaction
bool recordTransaction(int number, string type, double amount, string reference = "") {

    ofstream file("data/bank/bank_transactions.txt", ios::app);
    if (!file.is_open()) {
        cout << "Unable to record bank transaction." << endl;
        return false;
    }

    file << number << " "
         << type << " "
         << amount;
    if (!reference.empty()) file << " " << reference;
    file << endl;

    file.close();
    return file.good();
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

    if(accountCount >= SIZE) {
        cout << "Account limit reached!\n";
        return;
    }

    int number;

    cout << "Enter account number: ";
    readChoice(number);

    if (number <= 0) {
        cout << "Account number must be positive!\n";
        return;
    }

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

    if (!saveAccounts()) {
        accountCount--;
        cout << "Unable to save the new account." << endl;
        return;
    }

    cout << "Account created successfully!\n";
}

// Deposit money
void depositMoney() {

    loadBankData();

    int number;
    double amount;

    cout << "Enter account number: ";
    readChoice(number);

    int index = findAccount(number);

    if(index == -1) {
        cout << "Account not found!\n";
        return;
    }

    cout << "Enter amount: ";
    while (!(cin >> amount) || amount <= 0) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter a positive amount: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    accounts[index].balance += amount;
    if (!saveAccounts()) {
        accounts[index].balance -= amount;
        cout << "Unable to save the deposit." << endl;
        return;
    }
    if (!recordTransaction(number, "Deposit", amount)) {
        accounts[index].balance -= amount;
        saveAccounts();
        cout << "Unable to record the deposit." << endl;
        return;
    }

    cout << "Money deposited successfully!\n";
}

// Withdraw money
void withdrawMoney() {

    loadBankData();

    int number;
    double amount;

    cout << "Enter account number: ";
    readChoice(number);

    int index = findAccount(number);

    if(index == -1) {
        cout << "Account not found!\n";
        return;
    }

    cout << "Enter amount: ";
    while (!(cin >> amount) || amount <= 0) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter a positive amount: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if(amount > accounts[index].balance) {
        cout << "Insufficient balance!\n";
    }
    else {

        accounts[index].balance -= amount;
        if (!saveAccounts()) {
            accounts[index].balance += amount;
            cout << "Unable to save the withdrawal." << endl;
            return;
        }
        if (!recordTransaction(number, "Withdrawal", amount)) {
            accounts[index].balance += amount;
            saveAccounts();
            cout << "Unable to record the withdrawal." << endl;
            return;
        }

        cout << "Withdrawal successful!\n";
    }
}

// Transfer money
void transferMoney() {

    loadBankData();

    int sender, receiver;
    double amount;

    cout << "Enter sender account number: ";
    readChoice(sender);

    cout << "Enter receiver account number: ";
    readChoice(receiver);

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
    while (!(cin >> amount) || amount <= 0) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter a positive amount: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    double fee = 10;

    if(accounts[s].balance < amount + fee) {
        cout << "Insufficient balance!\n";
    }
    else {

        double oldRevenue = bankRevenue;
        accounts[s].balance -= amount + fee;
        accounts[r].balance += amount;

        bankRevenue += fee;

        if (!saveAccounts() || !saveFinance()) {
            accounts[s].balance += amount + fee;
            accounts[r].balance -= amount;
            bankRevenue = oldRevenue;
            saveAccounts();
            saveFinance();
            cout << "Unable to save the transfer." << endl;
            return;
        }

        if (!recordTransaction(sender, "Transfer_Out", amount) ||
            !recordTransaction(receiver, "Transfer_In", amount)) {
            accounts[s].balance += amount + fee;
            accounts[r].balance -= amount;
            bankRevenue = oldRevenue;
            saveAccounts();
            saveFinance();
            cout << "Unable to record the transfer." << endl;
            return;
        }

        cout << "Transfer successful!\n";
        cout << "Transfer fee: Rs. " << fee << endl;
    }
}

// Check balance
void checkBalance() {

    loadBankData();

    int number;

    cout << "Enter account number: ";
    readChoice(number);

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
    readChoice(number);

    int index = findAccount(number);

    if(index == -1) {
        cout << "Account not found!\n";
        return;
    }

    cout << "Enter interest rate: ";
    while (!(cin >> rate) || rate < 0) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter a non-negative rate: ";
    }

    cout << "Enter time in years: ";
    while (!(cin >> years) || years <= 0) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter a positive number of years: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    double interest =
        (accounts[index].balance * rate * years) / 100;

    double oldExpenses = bankExpenses;
    accounts[index].balance += interest;
    bankExpenses += interest;
    if (!saveAccounts() || !saveFinance()) {
        accounts[index].balance -= interest;
        bankExpenses = oldExpenses;
        saveAccounts();
        saveFinance();
        cout << "Unable to save the interest calculation." << endl;
        return;
    }
    if (!recordTransaction(number, "Interest", interest)) {
        accounts[index].balance -= interest;
        bankExpenses = oldExpenses;
        saveAccounts();
        saveFinance();
        cout << "Unable to record the interest." << endl;
        return;
    }

    cout << "Interest: Rs. " << interest << endl;

    cout << "New Balance: Rs. "
         << accounts[index].balance << endl;
}

// Display transaction history
void displayTransactions() {

    ifstream file("data/bank/bank_transactions.txt");

    if(!file) {
        cout << "No transactions available!\n";
        return;
    }

    string line;
    bool found = false;

    cout << "\n===== TRANSACTION HISTORY =====\n";

    while(getline(file, line)) {
        stringstream ss(line);
        int number;
        string type, reference;
        double amount;
        if (ss >> number >> type >> amount) {
            ss >> reference;
            cout << "\nAccount Number: " << number;
            cout << "\nTransaction: " << type;
            cout << "\nAmount: Rs. " << amount;
            if (!reference.empty()) cout << "\nReference: " << reference;
            cout << endl;
            found = true;
        }
    }

    if (!found) cout << "No transactions recorded." << endl;

    file.close();
}

// Hospital welfare payment
bool payHospitalBillFromWelfare(double amount, string requestId) {

    loadBankData();

    string reference = requestId.empty() ? "" : "WELFARE_" + requestId;
    if (!reference.empty() && transactionExists(reference)) return true;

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

    if (!saveAccounts()) {
        accounts[fund].balance += amount;
        accounts[hospital].balance -= amount;
        return false;
    }
    if (!recordTransaction(1000, "Hospital_Welfare_Transfer_2001", amount, reference)) {
        accounts[fund].balance += amount;
        accounts[hospital].balance -= amount;
        saveAccounts();
        return false;
    }

    return true;
}

// Education scholarship payment
bool payEducationScholarshipFromWelfare(double amount, string requestId) {

    loadBankData();

    string reference = requestId.empty() ? "" : "WELFARE_" + requestId;
    if (!reference.empty() && transactionExists(reference)) return true;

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

    if (!saveAccounts()) {
        accounts[fund].balance += amount;
        accounts[education].balance -= amount;
        return false;
    }
    if (!recordTransaction(1000, "Education_Welfare_Transfer_3001", amount, reference)) {
        accounts[fund].balance += amount;
        accounts[education].balance -= amount;
        saveAccounts();
        return false;
    }

    return true;
}

bool educationFeeTransactionMatches(string reference, double amount)
{
    stringstream amountStream;
    amountStream << amount;
    string expectedAmount;
    amountStream >> expectedAmount;

    ifstream file("data/bank/bank_transactions.txt");
    string line;
    while (getline(file, line))
    {
        stringstream ss(line);
        int accountNumber;
        string type, savedAmount, savedReference;
        ss >> accountNumber >> type >> savedAmount >> savedReference;
        if (savedReference == reference)
            return accountNumber == 3001 && type == "Education_Fee" && savedAmount == expectedAmount;
    }
    return false;
}

bool recordEducationFeePayment(double amount, int studentID, int paymentNumber)
{
    loadBankData();
    int education = findAccount(3001);
    if (education == -1 || amount <= 0 || studentID <= 0 || paymentNumber <= 0) return false;

    stringstream referenceStream;
    referenceStream << "EDUCATION_FEE_" << studentID << "_" << paymentNumber;
    string reference = referenceStream.str();
    if (transactionExists(reference))
        return educationFeeTransactionMatches(reference, amount);

    accounts[education].balance += amount;
    if (!saveAccounts())
    {
        accounts[education].balance -= amount;
        return false;
    }

    if (!recordTransaction(3001, "Education_Fee", amount, reference))
    {
        if (educationFeeTransactionMatches(reference, amount)) return true;
        accounts[education].balance -= amount;
        if (!saveAccounts())
            cout << "Warning: unable to restore the Education account after the transaction failed." << endl;
        return false;
    }

    return true;
}

bool recordAirlineTicketPayment(double amount, int ticketID, bool refund)
{
    loadBankData();
    int airline = findAccount(4001);
    if (airline == -1 || amount <= 0) return false;

    stringstream saleStream, refundStream;
    saleStream << "AIRLINE_" << ticketID << "_SALE";
    refundStream << "AIRLINE_" << ticketID << "_REFUND";
    string saleReference = saleStream.str();
    string refundReference = refundStream.str();
    if (refund)
    {
        if (!transactionExists(saleReference)) return false;
        if (transactionExists(refundReference)) return true;
        if (accounts[airline].balance < amount) return false;
        accounts[airline].balance -= amount;
        if (!saveAccounts()) {
            accounts[airline].balance += amount;
            return false;
        }
        recordTransaction(accounts[airline].accountNumber, "Ticket_Refund", amount, refundReference);
        if (!transactionExists(refundReference)) {
            accounts[airline].balance += amount;
            saveAccounts();
            return false;
        }
        return true;
    }

    if (transactionExists(saleReference)) return true;
    accounts[airline].balance += amount;
    if (!saveAccounts()) {
        accounts[airline].balance -= amount;
        return false;
    }
    recordTransaction(accounts[airline].accountNumber, "Ticket_Sale", amount, saleReference);
    if (!transactionExists(saleReference)) {
        accounts[airline].balance -= amount;
        saveAccounts();
        return false;
    }
    return true;
}

double getWelfareFundBalance()
{
    loadBankData();
    int fund = findAccount(1000);
    if (fund == -1) return 0;
    return accounts[fund].balance;
}

double getBankAccountBalance(int accountNumber)
{
    loadBankData();
    int index = findAccount(accountNumber);
    if (index == -1) return 0;
    return accounts[index].balance;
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

    cout << "Bank login requires the HQ appointed Chief Financial Officer." << endl;
    if (!stafflogin("Nexus Financial System", "Chief Financial Officer (CFO)")) {
        return;
    }

    clearScreen();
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
        cout << "0. Back to Main Menu\n";

        cout << "Enter choice: ";
        readChoice(choice);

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
