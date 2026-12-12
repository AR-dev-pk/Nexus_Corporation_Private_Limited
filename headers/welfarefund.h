#pragma once


#include <iostream>
#include <string>
#include <fstream>

using namespace std;

void welfareFundManagement();
void headManager();
void branchManager(string role);
void viewWelfareFundStatus(string role);
void submitFundRequest(string role);
void approveRejectFundRequests(string role);





string generateWelfareRequestId();
