

#include "../headers/welfarefund.h"
#include "../headers/login.h"
#include "../headers/hq.h"
#include "../headers/helperfunctions.h"

void welfareFundManagement() {
    int choice;
    string department = "Welfare Fund" , role;

    cout << "=============================" << endl;
    cout << "   Welfare Fund Management" << endl;
    cout << "=============================" << endl;
    cout << endl;
    cout << "Welcome to the Welfare Fund Management module!" << endl;
    cout << "Here you can manage and oversee the welfare fund operations." << endl;

     cout<<endl<<endl;

    cout<<"Select an option:"<<endl;
    cout<<"1. Head Manager"<<endl;
    cout<<"2. Hospital Branch Manager"<<endl;
    cout<<"3. School Branch Manager"<<endl;
    cout<<"4. Back to Main Menu"<<endl;
    cin >> choice;

    clearScreen();

    switch(choice){
        case 1:{
            role = "Head Manager";
            if(stafflogin(department, role))
            headManager();
            break;

        }
        case 2:  {
            role = "Hospital Branch Manager";
            if(stafflogin(department, role))
            branchManager(role);
            break;
        }
        case 3:  {
            role = "School Branch Manager";
            if(stafflogin(department, role))
            branchManager(role);
            break;
        }
        case 4:  {
            hq();
            break;
        }
        default:  {
            cout << "Invalid choice. Please try again." << endl;
            welfareFundManagement();
            break;
        }
    }
    
}

void headManager() {
    cout << "=============================" << endl;
    cout << "       Head Manager" << endl;
    cout << "=============================" << endl;
    cout << endl;
    cout << "Welcome Head Manager!" << endl;
    cout << "Here you can manage and oversee the welfare fund operations at the head level." << endl;

    

    cout<<endl<<endl;
    cout<<"Select an option:"<<endl;
    cout<<"1. View Welfare Fund Status"<<endl;
    cout<<"2. Approve/Reject Fund Requests"<<endl;
    cout<<"3. Back to Welfare Fund Management"<<endl;
    int option;
    cin >> option;

    clearScreen();

    switch(option){
        case 1:
            viewWelfareFundStatus("Head Manager");
            break;
        case 2: {
            approveRejectFundRequests();
            break;
        }
        case 3:
            welfareFundManagement();
            break; 
        default:  {
            cout << "Invalid choice. Please try again." << endl;
            headManager();
            break;
        }
    }
}

void branchManager(string role) {
    cout << "=============================" << endl;
    cout << "     Branch Manager" << endl;
    cout << "=============================" << endl;
    cout << endl;
    cout << "Welcome Branch Manager!" << endl;
    cout << "Here you can manage and oversee the welfare fund operations at the branch level." << endl;

    cout<<endl<<endl;
    cout<<"Select an option:"<<endl;
    cout<<"1. Approve/Reject Help Fund Requests"<<endl;
    cout<<"2. Submit Fund Requests"<<endl;
    cout<<"3. Back to Welfare Fund Management"<<endl;
    int option;
    cin >> option;
    
    clearScreen();

    switch(option){
        case 1:  {
            viewWelfareFundStatus(role);
            break;
        }
        case 2:  {
           submitFundRequest(role);
            break;
        }
        case 3: {
            welfareFundManagement();
            break;
        }
        default:  {
            cout << "Invalid choice. Please try again." << endl;
            branchManager(role);
            break;
        }
    }
}

void viewWelfareFundStatus(string role) {
    cout << "=============================" << endl;
    cout << "    Welfare Fund Status" << endl;
    cout << "=============================" << endl;
    cout << endl;
    cout << "Here you can view the current status of the welfare fund." << endl;

   

    cout<<endl<<endl;
     
    if(role == "Head Manager" || role == "Admin" || role == "CEO") {
        ifstream file("data/welfarefund.txt");
        
        if(file.is_open()){

            string line;

            while(getline(file, line)){
            stringstream ss(line);

            getline(ss, line, '|');
            string name = line;
            getline(ss, line, '|');
            string fundAmount = line;

            cout << "Name: " << name << ", Fund Amount: " << fundAmount << endl;

        }
        
     }
     else {
            cout << "Unable to open Welfare Fund file." << endl;
        }
         
        pauseScreen();
        clearScreen();

        cout<<"1. Back to Head Manager Menu"<<endl;
        cout<<"2. Back to welfare fund management"<<endl;
        int choice;
        cin>>choice;

        switch(choice){
            case 1: {
                headManager();
                break;
            }
            case 2: {
                welfareFundManagement();
                break;
            }
            default: {
                cout << "Invalid choice. Please try again." << endl;
                viewWelfareFundStatus(role);
                break;
            }
        }
        
    } 
}

void helpFundRequest(string role) {

    if (role == "Hospital Branch Manager") {

        ofstream welfarefile("data/welfarefund.txt" , ios::app);
       ifstream file("data/hospital/hospital_fund.txt");

        if (file.is_open() && welfarefile.is_open()) {
            string line;
            while (getline(file, line)) {
                stringstream ss(line);
            getline(ss, line, '|');
                string hospitalName = line;
                getline(ss, line, '|');
                string fundAmount = line;
                getline(ss, line, '|');
                string status = line;

                cout << "Hospital: " << hospitalName << ", Fund Amount: " << fundAmount << ", Status: " << status << endl;

                if (status != "Pending") {
                    cout << "This fund status has already been processed." << endl;
                    continue;
                }

                
                welfarefile << hospitalName << "|" << fundAmount << "|" << status << endl;
                
            }
            file.close();
            welfarefile.close();

            if(welfarefile.fail()) {
                cout << "Error writing to Welfare Fund file." << endl;
            }
        } 
        else {
            cout << "Unable to open hospital fund status file." << endl;
        }

        pauseScreen();
        clearScreen();

       back(role);
    }



  

    else if (role == "School Branch Manager") {

         ofstream welfarefile("data/welfarefund.txt" , ios::app);
       ifstream file("data/education/school_fund.txt");

        if (file.is_open() && welfarefile.is_open()) {
            string line;
            while (getline(file, line)) {
                stringstream ss(line);
            getline(ss, line, '|');
                string schoolName = line;
                getline(ss, line, '|');
                string fundAmount = line;
                getline(ss, line, '|');
                string status = line;

                cout << "School: " << schoolName << ", Fund Amount: " << fundAmount << ", Status: " << status << endl;

                if (status != "Pending") {
                    cout << "This fund status has already been processed." << endl;
                    continue;
                }

                welfarefile << schoolName << "|" << fundAmount << "|" << status << endl;
                
            }
            file.close();
            welfarefile.close();

            if(welfarefile.fail()) {
                cout << "Error writing to Welfare Fund file." << endl;
            }
        } 
        else {
            cout << "Unable to open School fund status file." << endl;
        }

        pauseScreen();
        clearScreen();

        back(role);
    }

    }
   

    void back(string role) {
         cout << "1. Back to Branch Manager Menu" << endl;
        cout <<"2. Back to welfare fund management"<< endl;
        int choice;
        cin>>choice;

        clearScreen();

        switch(choice){
            case 1: {
                branchManager(role);
                break;
            }
            case 2: {
                welfareFundManagement();
                break;
            }
            default:
                cout << "Invalid choice. Please try again." << endl;
                viewWelfareFundStatus(role);
                break;
        }
    }




 void submitFundRequest(string role) {
    cout << "=============================" << endl;
    cout << "   Submit Fund Request" << endl;
    cout << "=============================" << endl;
    cout << endl;
    cout << "Here you can submit a fund request for your branch." << endl;

    string branchName, fundAmount;

    cout << "Enter Branch Name: ";
    cin.ignore();
    getline(cin, branchName);

    cout << "Enter Fund Amount: ";
    getline(cin, fundAmount);
    string status = "Pending";

    ofstream requestFile("data/welfarefund_requests.txt", ios::app);
    if (requestFile.is_open()) {
        requestFile << branchName << "|" << fundAmount << "|" << status << endl;
        requestFile.close();
        cout << "Fund request submitted successfully!" << endl;
    } else {
        cout << "Unable to open fund request file." << endl;
    }

    pauseScreen();
    clearScreen();

    back(role);
}


void approveRejectFundRequests() {
    cout << "=============================" << endl;
    cout << "   Approve/Reject Fund Requests" << endl;
    cout << "=============================" << endl;
    cout << endl;
    cout << "Here you can approve or reject fund requests submitted by branch managers." << endl;

    ifstream requestFile("data/welfarefund_requests.txt");
    if (requestFile.is_open()) {
        string line;
        int requestNumber = 1;
        while (getline(requestFile, line)) {
            stringstream ss(line);
            string branchName, fundAmount, status;
            getline(ss, branchName, '|');
            getline(ss, fundAmount, '|');
            getline(ss, status, '|');

            cout << "Request #" << requestNumber << ": " << endl;
            cout << "Branch Name: " << branchName << endl;
            cout << "Fund Amount: " << fundAmount << endl;
            cout << "Status: " << status << endl;
            if (status != "Pending") {
                cout << "This request has already been processed." << endl;
                requestNumber++;
                continue;
            }

            char decision;
            cout << "Approve (A) / Reject (R): ";
            cin >> decision;

            if (decision == 'A' || decision == 'a') {
                string status = "Approved";
                cout << "Request approved." << endl;
                ofstream fundFile("data/welfarefund.txt", ios::app);
                if (fundFile.is_open()) {
                    fundFile << branchName << "|" << fundAmount << "|" << status << endl;
                    fundFile.close();
                } 
                
                
                else {
                    cout << "Unable to open welfare fund file." << endl;
                }
            }
            
            
            else if (decision == 'R' || decision == 'r') {
                string status = "Rejected";
                cout << "Request rejected." << endl;
                ofstream fundFile("data/welfarefund.txt", ios::app);
                if (fundFile.is_open()) {
                    fundFile << branchName << "|" << fundAmount << "|" << status << endl;
                    fundFile.close();
                }
                else {
                    cout << "Unable to open welfare fund file." << endl;
                }
            } 
            
            
            else {
                cout << "Invalid input. Skipping this request." << endl;
            }

            requestNumber++;
        }
        requestFile.close();
    } else {
        cout << "Unable to open fund requests file." << endl;
    }

    pauseScreen();
    clearScreen();

    headManager();
}
