#pragma once

// Member name : Muhammad Hassan Nisar
// Roll no     : BSSE-26030
// module      : Nexus Bank 
// Functions declarations for bank.cpp file


#include <string>
using namespace std;

struct Account {
    int accountNumber;
    string accountName;
    string accountType;
    double balance;
};



void bankMenu();

void displayAccounts();
void createAccount();
void depositMoney();
void withdrawMoney();
void transferMoney();
void checkBalance();
void calculateInterest();
void displayTransactions();

bool payHospitalBillFromWelfare(double amount, string requestId);
bool payEducationScholarshipFromWelfare(double amount, string requestId);
bool recordEducationFeePayment(double amount, int studentID, int paymentNumber);
bool recordAirlineTicketPayment(double amount, int ticketID, bool refund);

double getWelfareFundBalance();
double getBankAccountBalance(int accountNumber);
double getBankRevenue();
double getBankExpenses();
double getBankProfit();
