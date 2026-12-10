//#pragma once 

// Member name : Muhammad Hassan Nisar
// Roll no     : BSSE-26030
// module      : Nexus Bank 
// Functions declarations for bank.cpp file

// #include <iostream>
// #include <string>
// using namespace std;

// void bank();
// void bankadmin();



// #ifndef BANK_H
// #define BANK_H

// #include <string>
// using namespace std;

// // Bank menu and account operations
// void bankMenu();
// void displayAccounts();
// void createAccount();
// void depositMoney();
// void withdrawMoney();
// void transferMoney();
// void checkBalance();
// void calculateInterest();
// void displayTransactions();

// // Hospital and Education integration
// bool payHospitalBillFromWelfare(int amount);
// bool payEducationScholarshipFromWelfare(int amount);

// // Financial functions for Headquarters
// double getBankRevenue();
// double getBankExpenses();
// double getBankProfit();

// #endif



#ifndef BANK_H
#define BANK_H

void bankMenu();

void displayAccounts();
void createAccount();
void depositMoney();
void withdrawMoney();
void transferMoney();
void checkBalance();
void calculateInterest();
void displayTransactions();

bool payHospitalBillFromWelfare(double amount);
bool payEducationScholarshipFromWelfare(double amount);

double getBankRevenue();
double getBankExpenses();
double getBankProfit();

#endif