

#include "../headers/welfarefund.h"
#include "../headers/login.h"
#include "../headers/helperfunctions.h"
#include "../headers/bank.h"
#include <limits>


// Generating welfare fund request and its number
string generateWelfareRequestId() {
    ifstream in("data/welfare/welfarefund_requests.txt");
    string line, id;
    unsigned long long highest = 0;
    while (getline(in, line)) {
        stringstream row(line);
        string field;
        for (int i = 0; i < 4; ++i) getline(row, field, '|');
        if (getline(row, id, '|') && id.rfind("NXR-", 0) == 0) {
            try { unsigned long long n = stoull(id.substr(4)); if (n > highest) highest = n; }
            catch (...) {}
        }
    }
    stringstream out; out << "NXR-" << (highest + 1);
    return out.str();
}


 // Welfare Fund Management Menu
void welfareFundManagement() {
    int choice;
    string department = "Welfare Fund" , role;
    while (true) {
        cout<< "=============================" << endl;
        cout<< "   Welfare Fund Management" << endl;
        cout<< "=============================" << endl;
        cout<< "1. Head Manager" << endl;
        cout<< "2. Hospital Branch Manager" << endl;
        cout<< "3. School Branch Manager" << endl;
        cout<< "4. Back to Main Menu" << endl;
        readChoice(choice);

        switch(choice){
            case 1:
                role = "Head Manager";
                  if (stafflogin(department, role)) {
                    clearScreen();
                    headManager();
                 }
                break;
            case 2:
                role = "Hospital Branch Manager";
                 if (stafflogin(department, role)) {
                    clearScreen();
                    branchManager(role);
                 }
                break;
            case 3:
                role = "School Branch Manager";
                 if (stafflogin(department, role)) {
                    clearScreen();
                    branchManager(role);
                 }
                break;
            case 4:
                return;
            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    }
}

 // Head Manager Menu
void headManager() {
    int option;
    while (true) {
        cout<< "=============================" << endl;
        cout<< "       Head Manager" << endl;
        cout<< "=============================" << endl;
        cout<< "1. View Welfare Fund Status" << endl;
        cout<< "2. Back to Welfare Fund Management" << endl;
        readChoice(option);

        switch(option){
            case 1:
                viewWelfareFundStatus("Head Manager");
                break;
            case 2:
                return;
            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    }
}

 // Branch Manager Menu
void branchManager(string role) {
    int option;
    while (true) {
        cout<< "=============================" << endl;
        cout<< "     Branch Manager" << endl;
        cout<< "=============================" << endl;
        cout<< "1. View branch fund status" << endl;
        cout<< "2. Submit Fund Requests" << endl;
        cout<< "3. Back to Welfare Fund Management" << endl;
        readChoice(option);

        switch(option){
            case 1:
                viewWelfareFundStatus(role);
                break;
            case 2:
                submitFundRequest(role);
                break;
            case 3:
                return;
            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    }
}

 // View Welfare Fund Status
void viewWelfareFundStatus(string role) {
    cout<< "=============================" << endl;
    cout<< "    Welfare Fund Status" << endl;
    cout<< "=============================" << endl;
    cout<< endl;
    cout<< "Here you can view the current status of the welfare fund." << endl;

   

    cout<<endl<<endl;
     
    if(role == "Head Manager" || role == "Admin" || role == "CEO") {
        cout << "Welfare Bank Balance: Rs. " << getWelfareFundBalance() << endl;
        ifstream requestFile("data/welfare/welfarefund_requests.txt");
        string requestLine;
        bool requestFound = false;


        while (getline(requestFile, requestLine)) {
            cout << requestLine << endl;
            requestFound = true;
        }

        if (!requestFound) cout << "No welfare requests." << endl;
        pauseScreen();
        }
        
        else if (role == "Hospital Branch Manager" || role == "School Branch Manager") {
        string branchType = "Hospital";
        int accountNumber = 2001;

        if (role == "School Branch Manager") {
            branchType = "Education";
            accountNumber = 3001;
        }

        cout << branchType << " Bank Balance: Rs. "
             << getBankAccountBalance(accountNumber) << endl;

        ifstream requestFile("data/welfare/welfarefund_requests.txt");
        string requestLine, requestSource, requestType;
        bool requestFound = false;

        while (getline(requestFile, requestLine)) {
            stringstream requestStream(requestLine);
            getline(requestStream, requestSource, '|');
            stringstream sourceStream(requestSource);
            sourceStream >> requestType;

            if (requestType == branchType) {
                cout << requestLine << endl;
                requestFound = true;
            }
        }

        if (!requestFound) cout << "No branch welfare requests." << endl;
        pauseScreen();
    }
}
  // Submit Fund Request 
 void submitFundRequest(string role) {
    cout<< "=============================" << endl;
    cout<< "   Submit Fund Request" << endl;
    cout<< "=============================" << endl;
    cout<< endl;
    cout<< "Here you can submit a fund request for your branch." << endl;

    string branchName;
    double fundAmount;

    cout << "Enter Branch Name: ";
    getline(cin, branchName);
    bool invalidBranchName = branchName.empty();
    for (size_t i = 0; i < branchName.length(); i++)
        if (branchName[i] == '|') invalidBranchName = true;
    if (invalidBranchName)
    {
        cout << "Enter a branch name without the | character." << endl;
        cout << "Returning to " << role << " menu." << endl;
        pauseScreen();
        return;
    }

    cout << "Enter Fund Amount: ";
    while (!(cin >> fundAmount) || fundAmount <= 0) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter a positive fund amount: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string status = "Pending";

    ofstream requestFile("data/welfare/welfarefund_requests.txt", ios::app);

    if (requestFile.is_open()) {
        string requestSource = role == "Hospital Branch Manager" ? "Hospital branch: " : "Education branch: ";
        requestFile << requestSource << branchName << "|" << fundAmount << "|" << status << "||" << generateWelfareRequestId() << endl;
        requestFile.close();
        cout << "Fund request submitted successfully!" << endl;
    }
    
    else {
        cout << "Unable to open fund request file." << endl;
    }

    cout << "Returning to " << role << " menu." << endl;
    pauseScreen();
    clearScreen();
}

// Approve or Reject Fund Requests
void approveRejectFundRequests(string role) {
    cout<< "=============================" << endl;
    cout<< "   Approve/Reject Fund Requests" << endl;
    cout<< "=============================" << endl;
    cout<< endl;
    cout<< "Here you can approve or reject fund requests submitted by branch managers." << endl;

    if (role != "Account Officer") {
        cout << "Only the Account Office can decide request amounts." << endl;
        pauseScreen();
        clearScreen();
        return;
    }

    ifstream requestFile("data/welfare/welfarefund_requests.txt");
    if (!requestFile.is_open()) {
        cout << "Unable to open fund requests file." << endl;
        pauseScreen();
        clearScreen();
        return;
    }

    string line;
    stringstream savedRequests;
    while (getline(requestFile, line)) savedRequests << line << endl;
    requestFile.close();

    ofstream updatedFile("data/welfare/welfarefund_requests.txt");
    if (!updatedFile.is_open()) {
        cout << "Unable to open fund requests file for writing." << endl;
        pauseScreen();
        clearScreen();
        return;
    }

    stringstream requestData(savedRequests.str());
    int requestNumber = 1;
    while (getline(requestData, line)) {
        stringstream ss(line);
        string branchName, fundAmount, status, approvedAmount, requestId;
        getline(ss, branchName, '|');
        getline(ss, fundAmount, '|');
        getline(ss, status, '|');
        getline(ss, approvedAmount, '|');
        getline(ss, requestId, '|');


        if (requestId.empty()) { stringstream legacy; legacy << "NXR-LEGACY-" << requestNumber; requestId = legacy.str(); }

        cout << "Request #" << requestNumber << ": " << endl;
        cout << "Branch Name: " << branchName << endl;
        cout << "Fund Amount: " << fundAmount << endl;
        cout << "Status: " << status << endl;

        
        if (status != "Pending") {
            cout << "This request has already been processed." << endl;
            updatedFile << branchName << "|" << fundAmount << "|" << status << "|" << approvedAmount << "|" << requestId << endl;
            requestNumber++;
            continue;
        }

        char decision;
        cout << "Approve (A) / Reject (R): ";
        cin >> decision;

        switch (decision) {
            case 'A':
            case 'a': {
                double approvedAmountValue, requestedAmount = 0;
                stringstream amountParser(fundAmount);
                amountParser >> requestedAmount;
                if (!amountParser || requestedAmount <= 0) {
                    cout << "This request has an invalid amount and remains pending." << endl;
                    updatedFile << branchName << "|" << fundAmount << "|Pending||" << requestId << endl;
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    requestNumber++;
                    continue;
                }
                cout << "Approved welfare amount: ";
                while (!(cin >> approvedAmountValue) || approvedAmountValue <= 0 || approvedAmountValue > requestedAmount) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Enter an amount greater than zero and no more than Rs. "
                         << requestedAmount << ": ";
                }
                stringstream sourceStream(branchName);
                string sourceType;
                sourceStream >> sourceType;
                bool paid = sourceType == "Education"
                    ? payEducationScholarshipFromWelfare(approvedAmountValue, requestId)
                    : payHospitalBillFromWelfare(approvedAmountValue, requestId);
                if (paid) {
                    status = "Approved";
                    cout << "Request approved and payment transferred by the bank." << endl;
                    updatedFile << branchName << "|" << fundAmount << "|" << status << "|"
                                << approvedAmountValue << "|" << requestId << endl;
                } else {
                    cout << "Bank transfer failed. The request remains pending." << endl;
                    updatedFile << branchName << "|" << fundAmount << "|Pending||" << requestId << endl;
                }
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                requestNumber++;
                continue;
            }
            case 'R':
            case 'r':
                status = "Rejected";
                cout << "Request rejected." << endl;
                break;
            default:
                cout << "Invalid input. Skipping this request." << endl;
                break;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        updatedFile << branchName << "|" << fundAmount << "|" << status << "|" << approvedAmount << "|" << requestId << endl;
        requestNumber++;
    }
    updatedFile.close();

    pauseScreen();
    clearScreen();
}
