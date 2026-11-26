#pragma once
#include <iostream>
#include <string>
#include <fstream>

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



bool usernewlogin(string department);
bool userlogin(string department);
bool userlogout();
bool userforgotpassword();
bool userchangepassword();
bool userdeleteaccount(string department);
bool displayuseraccounts(string department);


bool staffnewlogin(string department, string role);
bool stafflogin(string department, string role);
bool stafflogout();
bool staffforgotpassword(string department, string role);
bool staffchangepassword(string department, string role);
bool staffdeleteaccount(string department, string role);
bool displaystaffaccounts(string department);