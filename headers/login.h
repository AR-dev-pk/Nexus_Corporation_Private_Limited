#pragma once
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>

using namespace std;

struct user{
    string username;
    string password;
    string department;

};

struct staff{
    string username;
    string password;
    string role;
    string department;
};

extern string currentStaffUsername;
extern string currentUserUsername;



bool userlogin(string department);
bool userlogout();
bool userforgotpassword(string department);
bool userdeleteaccount(string department);
bool displayuseraccounts(string department);


bool staffnewlogin(string department, string role);
// Allows retrying a failed login or changing the password before retrying.
bool stafflogin(string department, string role);
bool staffforgotpassword(string department, string role);
bool staffdeleteaccount(string department, string role);
bool displaystaffaccounts(string department);
