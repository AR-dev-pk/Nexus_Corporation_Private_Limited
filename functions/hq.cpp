// Member name : Abdul Rehman 
// Roll no     : BSSE-26001
// Module      : Nexus Cenral Headquarter
// Functions for Nexus Cenral Headquarter will written here

#include "../headers/hq.h"
#include "../headers/login.h"
#include "../headers/welfarefund.h"
#include "../headers/helperfunctions.h"
#include "../headers/hospital.h"
#include "../headers/education.h"
#include "../headers/airline.h"
#include "../headers/bank.h"
#include <fstream>
#include <sstream>

void hq(){
    int choice;
    while (true) {
        cout<<"============================="<<endl;
        cout<<"  Nexus Central Headquarter"<<endl;
        cout<<"============================="<<endl;
        cout << "1. Login as CEO" << endl;
        cout << "2. Login as Admin" << endl;
        cout << "3. Login as Staff" << endl;
        cout << "4. Back to Main Menu" << endl;
        readChoice(choice);

        string department = "HQ", role;
        switch(choice){
            case 1:
                role = "Chief Executive Officer (CEO)";
                if (stafflogin(department, role)) {
                    clearScreen();
                    ceo();
                }
                break;
            case 2:
                role = "Admin";
                if (stafflogin(department, role)) {
                    clearScreen();
                    admin();
                }
                break;
            case 3:
                role = "Staff";
                if (stafflogin(department, role)) {
                    clearScreen();
                    staff();
                }
                break;
            case 4:
                return;
            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    }
}

void accountOfficeLogin() {
    if (stafflogin("HQ", "Account Officer")) {
        clearScreen();
        accountOffice();
    }
}

void ceo() {
    int option;
    while (true) {
        cout << "=============================" << endl;
        cout << "          CEO Menu" << endl;
        cout << "=============================" << endl;
        cout << "1. View and manage company operations" << endl;
        cout << "2. Assign staff task" << endl;
        cout << "3. Back to Main Menu" << endl;
        readChoice(option);

        switch(option){
            case 1:
                clearScreen();
                viewCompanyOperations();
                break;
            case 2: assignTask(); break;
            case 3: return;
            default: cout << "Invalid choice. Please try again." << endl;
        }
    }
}

void admin() {
    int option;
    while (true) {
        cout << "=============================" << endl;
        cout << "         Admin Menu" << endl;
        cout << "=============================" << endl;
        cout << "1. Manage staff accounts" << endl;
        cout << "2. View company reports" << endl;
        cout << "3. Back to Main Menu" << endl;
        readChoice(option);

        switch(option){
            case 1: manageStaffAccounts(); break;
            case 2: viewCompanyReports(); break;
            case 3: return;
            default: cout << "Invalid choice. Please try again." << endl;
        }
    }
}

void staff() {
    int option;
    while (true) {
        cout << "=============================" << endl;
        cout << "         Staff Menu" << endl;
        cout << "=============================" << endl;
        cout << "1. View assigned tasks" << endl;
        cout << "2. Update task status" << endl;
        cout << "3. Back to Main Menu" << endl;
        readChoice(option);

        switch(option){
            case 1: viewAssignedTasks(); break;
            case 2: updateTaskStatus(); break;
            case 3: return;
            default: cout << "Invalid choice. Please try again." << endl;
        }
    }
}

void viewCompanyOperations() {
    int choice;
    while (true) {
        cout << "=============================" << endl;
        cout << "   Company Operations" << endl;
        cout << "=============================" << endl;
        cout << "1. Appoint Managers" << endl;
        cout << "2. View Welfare Fund Operations" << endl;
        cout << "3. Appoint Company Executives" << endl;
        cout << "4. Open a Company Module" << endl;
        cout << "5. Back to CEO Menu" << endl;
        readChoice(choice);

        switch(choice){
        case 1:
            appointManagers();
            break;
        case 2:
            viewWelfareFundStatus("CEO");
            break;
        case 3:
            appointExecutives();
            break;
        case 4: {
            int moduleChoice;
            cout << "1. Hospital" << endl;
            cout << "2. Education" << endl;
            cout << "3. Welfare Fund" << endl;
            cout << "4. Airline" << endl;
            cout << "5. Bank" << endl;
            cout << "6. Back to Company Operations" << endl;
            cout << "Choose a module: ";
            readChoice(moduleChoice);

            if (moduleChoice >= 1 && moduleChoice <= 5) clearScreen();
            switch (moduleChoice) {
                case 1: hospital(); break;
                case 2: education(); break;
                case 3: welfareFundManagement(); break;
                case 4: airline(); break;
                case 5: bankMenu(); break;
                case 6: break;
                default:
                    cout << "Invalid choice." << endl;
            }
            break;
        }
        case 5:
            return;
        default:
            cout << "Invalid choice. Please try again." << endl;
        }
    }
}

void appointManagers() {
    cout << "=============================" << endl;
    cout << "   Appoint Managers" << endl;
    cout << "=============================" << endl;
    cout << endl;
    cout << "Here you can appoint managers for various departments and branches." << endl;

    cout <<"1. Appoint Admin"<<endl;
    cout <<"2. Appoint Head Manager For Welfare Fund"<<endl;
    cout <<"3. Appoint Account Officer"<<endl;
    cout <<"4. Appoint Hospital Branch Manager"<<endl;
    cout <<"5. Appoint School Branch Manager"<<endl;
    cout <<"6. Back to Company Operations"<<endl;
    int choice;
    readChoice(choice);

    clearScreen();
    string department, role;
    switch(choice){
        case 1: {
            department = "HQ";
            role = "Admin";
            staffnewlogin(department, role);
            break;
        }
        case 2: {
            department = "Welfare Fund";
            role = "Head Manager";
            staffnewlogin(department, role);
            break;
        }
        case 3: {
            department = "HQ";
            role = "Account Officer";
            staffnewlogin(department, role);
            break;
        }
        case 4: {
            department = "Welfare Fund"; role = "Hospital Branch Manager";
            staffnewlogin(department, role); break;
        }
        case 5: {
            department = "Welfare Fund"; role = "School Branch Manager";
            staffnewlogin(department, role); break;
        }
        case 6:
            return;
        default:
            cout << "Invalid choice. Please try again." << endl;
            return;
    }
}

void appointExecutives() {
    cout << "=============================" << endl;
    cout << "   Appoint Company Executives" << endl;
    cout << "=============================" << endl;
    cout << endl;
    cout << "Here you can appoint executives for various departments and branches." << endl;

    cout <<"1. Appoint Chief Educational Officer (CEdO)"<<endl;
    cout <<"2. Appoint Chief Medical Officer (CMO)"<<endl;
    cout <<"3. Appoint Chief Financial Officer (CFO)"<<endl;
    cout <<"4. Appoint Chief Aviation Officer (CAO)"<<endl;
    cout <<"5. Back to Company Operations"<<endl;
    int choice;
    readChoice(choice);

    clearScreen();
    string department, role;
    switch(choice){
        case 1: {
            department = "Nexus Educational System";
            role = "Chief Educational Officer (CEdO)";
            staffnewlogin(department, role);
            break;
        }
        case 2: {
            department = "Nexus Medical System";
            role = "Chief Medical Officer (CMO)";
            staffnewlogin(department, role);
            break;
        }
        case 3: {
            department = "Nexus Financial System";
            role = "Chief Financial Officer (CFO)";
            staffnewlogin(department, role);
            break;
        }
        case 4: {
            department = "Nexus Aviation System";
            role = "Chief Aviation Officer (CAO)";
            staffnewlogin(department, role);
            break;
        }
        case 5:
            return;
        default:
            cout << "Invalid choice. Please try again." << endl;
            return;
    }
}


void manageStaffAccounts() {
    int choice;
    while (true) {
        cout << "=============================" << endl;
        cout << "   Manage Staff Accounts" << endl;
        cout << "=============================" << endl;
        cout << "1. Add HQ staff account" << endl;
        cout << "2. View HQ accounts" << endl;
        cout << "3. Delete HQ staff account" << endl;
        cout << "4. Back" << endl;
        readChoice(choice);

        switch (choice) {
            case 1: staffnewlogin("HQ", "Staff"); break;
            case 2: displaystaffaccounts("HQ"); break;
            case 3: staffdeleteaccount("HQ", "Staff"); break;
            case 4: return;
            default: cout << "Invalid choice." << endl;
        }
        pauseScreen();
    }
}

void accountOffice() {
    int choice;
    while (true) {
        cout << "=============================" << endl;
        cout << "        Account Office" << endl;
        cout << "=============================" << endl;
        cout << "1. Add HQ employee account" << endl;
        cout << "2. View HQ employee and CEO accounts" << endl;
        cout << "3. Approve welfare fund requests" << endl;
        cout << "4. Back to Main Menu" << endl;
        readChoice(choice);

        switch (choice) {
            case 1:
                staffnewlogin("HQ", "Staff");
                break;
            case 2:
                displaystaffaccounts("HQ");
                pauseScreen();
                break;
            case 3:
                approveRejectFundRequests("Account Officer");
                break;
            case 4:
                return;
            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    }
}

void viewCompanyReports() {
    cout << "=============================" << endl;
    cout << "   Company Reports" << endl;
    cout << "=============================" << endl;
    cout << endl;
    cout << "Here you can view various reports related to the Nexus Corporation's performance and operations." << endl;

    cout << "Company staff accounts:" << endl;
    ifstream staffFile("data/login/staff.txt");
    string line;
    bool staffFound = false;
    while (getline(staffFile, line)) {
        stringstream ss(line);
        string username, password, role, department;
        getline(ss, username, '|'); getline(ss, password, '|');
        getline(ss, role, '|'); getline(ss, department, '|');
        if (username != "Username") {
            cout << username << " | " << role << " | " << department << endl;
            staffFound = true;
        }
    }
    if (!staffFound) cout << "No staff accounts." << endl;
    cout << "Welfare Bank Balance: Rs. " << getWelfareFundBalance() << endl;
    cout << "Welfare requests:" << endl;
    ifstream requestFile("data/welfare/welfarefund_requests.txt");
    bool requestFound = false;
    while (getline(requestFile, line)) { cout << line << endl; requestFound = true; }
    if (!requestFound) cout << "No welfare requests." << endl;
    cout << "Tasks:" << endl;
    ifstream taskFile("data/hq/tasks.txt");
    bool taskFound = false;
    while (getline(taskFile, line)) { cout << line << endl; taskFound = true; }
    if (!taskFound) cout << "No assigned tasks." << endl;

    pauseScreen();
}


void viewAssignedTasks() {
    cout << "=============================" << endl;
    cout << "   Assigned Tasks" << endl;
    cout << "=============================" << endl;
    cout << endl;
    cout << "Here you can view the tasks assigned to you." << endl;

    string username = currentStaffUsername, line;
    ifstream taskFile("data/hq/tasks.txt");
    bool found = false;
    while (getline(taskFile, line)) {
        stringstream ss(line);
        string assignedUser;
        getline(ss, assignedUser, '|');
        if (assignedUser == username) { cout << line << endl; found = true; }
    }
    if (!found) cout << "No tasks found." << endl;

    pauseScreen();
}

void updateTaskStatus() {
    cout << "=============================" << endl;
    cout << "   Update Task Status" << endl;
    cout << "=============================" << endl;
    cout << endl;
    cout << "Here you can update the status of your assigned tasks." << endl;

    string username = currentStaffUsername, taskName, line;
    cout << "Enter task name: "; getline(cin, taskName);
    ifstream taskFile("data/hq/tasks.txt");
    if (!taskFile) { cout << "Unable to open task file." << endl; return; }
    stringstream updatedData;
    bool found = false;
    while (getline(taskFile, line)) {
        stringstream ss(line);
        string taskUser, oldTask, status;
        getline(ss, taskUser, '|'); getline(ss, oldTask, '|'); getline(ss, status);
        if (taskUser == username && oldTask == taskName) { status = "Complete"; found = true; }
        updatedData << taskUser << "|" << oldTask << "|" << status << endl;
    }
    taskFile.close();
    ofstream updatedFile("data/hq/tasks.txt");
    if (!updatedFile) {
        cout << "Unable to save task update." << endl;
        return;
    }
    updatedFile << updatedData.str();
    updatedFile.close();
    if (!found) cout << "Task not found." << endl;

    pauseScreen();
}

void assignTask() {
    string username, taskName;
    cout << "Staff username: "; getline(cin, username);
    cout << "Task: "; getline(cin, taskName);
    ifstream staffFile("data/login/staff.txt");
    string line; bool found = false;
    while (getline(staffFile, line)) {
        stringstream ss(line); string staffName;
        getline(ss, staffName, '|');
        if (staffName == username) found = true;
    }
    staffFile.close();
    if (!found) { cout << "Staff username not found." << endl; return; }
    ofstream file("data/hq/tasks.txt", ios::app);
    if (file.is_open()) {
        file << username << "|" << taskName << "|Pending" << endl;
        cout << "Task assigned." << endl;
    } else cout << "Unable to open tasks file." << endl;
    pauseScreen();
}
