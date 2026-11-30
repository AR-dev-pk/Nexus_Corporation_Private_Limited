// Member name : Abdul Rehman 
// Roll no     : BSSE-26001
// Module      : Nexus Cenral Headquarter
// Functions for Nexus Cenral Headquarter will written here

#include "../headers/hq.h"
#include "../headers/login.h"
#include "../headers/welfarefund.h"
#include "../headers/helperfunctions.h"

void hq(){
    cout<<"============================="<<endl;
    cout<<"  Nexus Central Headquarter"<<endl;
    cout<<"============================="<<endl;
    cout<<endl;
    cout << "Welcome to Nexus Central Headquarter!" << endl;
    cout << "This is the main hub for managing all Nexus modules." << endl;
    cout << "You can perform administrative tasks and oversee operations." << endl;

    cout << "Please select an option:" << endl;
    cout << "1. Login as CEO" << endl;
    cout << "2. Login as Admin" << endl;
    cout << "3. Login as Staff" << endl;
    cout<<"4. Welfare fund Management"<<endl;
    cout << "5. Exit" << endl;
    
    int choice;
    cin >> choice;
    cin.ignore(); // Ignore the newline character left in the buffer
    clearScreen();

     string department = "HQ", role;

    switch(choice){
        case 1: {
            role = "Chief Executive Officer (CEO)";
            if(stafflogin(department, role))
                ceo();
            break;
        }
        case 2: {
            role = "Admin";
            if(stafflogin(department, role))
                admin();
            break;
        }
        case 3: {
            role = "Staff";
            if(stafflogin(department, role))
                staff();
            break;
        }
        case 4: {
            welfareFundManagement();
            break;
        }
        case 5: {
            cout << "Exiting the program. Goodbye!" << endl;
            exit(0);
        }
        default: {
            cout << "Invalid choice. Please try again." << endl;
            hq();
            break;
        }
    }

}

void ceo() {
    cout << "=============================" << endl;
    cout << "          CEO Menu" << endl;
    cout << "=============================" << endl;
    cout << endl;
    cout << "Welcome CEO!" << endl;
    cout << "Here you can manage and oversee the entire Nexus Corporation." << endl;

    cout<<endl<<endl;
    cout<<"Select an option:"<<endl;
    cout<<"1. View and manage company operations"<<endl;
    cout<<"2. Approve or reject fund requests"<<endl;
    cout<<"3. Back to Main Menu"<<endl;
    int option;
    cin >> option;
    cin.ignore(); // Ignore the newline character left in the buffer

    clearScreen();

    switch(option){
        case 1: {
            viewCompanyOperations();
            break;
        }
        case 2: {
            approveRejectFundRequests();
            break;
        }
        case 3: {
            hq();
            break;
        }
        default: {
            cout << "Invalid choice. Please try again." << endl;
            ceo();
            break;
        }
    }

}

void admin() {
    cout << "=============================" << endl;
    cout << "         Admin Menu" << endl;
    cout << "=============================" << endl;
    cout << endl;
    cout << "Welcome Admin!" << endl;
    cout << "Here you can manage and oversee the administrative tasks of the Nexus Corporation." << endl;

    cout<<endl<<endl;
    cout<<"Select an option:"<<endl;
    cout<<"1. Manage staff accounts"<<endl;
    cout<<"2. View company reports"<<endl;
    cout<<"3. Back to Main Menu"<<endl;
    int option;
    cin >> option;
    cin.ignore(); // Ignore the newline character left in the buffer

    clearScreen();

    switch(option){
        case 1: {
            manageStaffAccounts();
            break;
        }
        case 2: {
            viewCompanyReports();
            break;
        }
        case 3: {
            hq();
            break;
        }
        default: {
            cout << "Invalid choice. Please try again." << endl;
            admin();
            break;
        }
    }

}

void staff() {
    cout << "=============================" << endl;
    cout << "         Staff Menu" << endl;
    cout << "=============================" << endl;
    cout << endl;
    cout << "Welcome Staff!" << endl;
    cout << "Here you can manage and oversee your assigned tasks and responsibilities." << endl;

    cout<<endl<<endl;
    cout<<"Select an option:"<<endl;
    cout<<"1. View assigned tasks"<<endl;
    cout<<"2. Update task status"<<endl;
    cout<<"3. Back to Main Menu"<<endl;
    int option;
    cin >> option;
    cin.ignore(); // Ignore the newline character left in the buffer

    clearScreen();

    switch(option){
        case 1: {
            viewAssignedTasks();
            break;
        }
        case 2: {
            updateTaskStatus();
            break;
        }
        case 3: {
            hq();
            break;
        }
        default: {
            cout << "Invalid choice. Please try again." << endl;
            staff();
            break;
        }
    }

}

void viewCompanyOperations() {
    cout << "=============================" << endl;
    cout << "   Company Operations" << endl;
    cout << "=============================" << endl;
    cout << endl;
    cout << "Here you can view the current operations of the Nexus Corporation." << endl;

    cout << "1. Appoint Managers" << endl;
    cout << "2. View Welfare Fund Operations" << endl;
    cout<< "3. Appoint Company Executives" << endl;
    cout <<"4. Back to CEO Menu"<<endl;
    int choice;
    cin >> choice;
    cin.ignore(); // Ignore the newline character left in the buffer

    pauseScreen();
    clearScreen();

    switch(choice){
        case 1: {
            appointManagers();
            break;
        }
        case 2: {
            viewWelfareFundStatus("CEO");
            break;
        }
        case 3: {
            appointExecutives();
            break;
        }
        case 4: {
            ceo();
            break;
        }
        default: {
            cout << "Invalid choice. Please try again." << endl;
            viewCompanyOperations();
            break;
        }
    }

    ceo();
}

void appointManagers() {
    cout << "=============================" << endl;
    cout << "   Appoint Managers" << endl;
    cout << "=============================" << endl;
    cout << endl;
    cout << "Here you can appoint managers for various departments and branches." << endl;

    cout <<"1. Appoint Admin"<<endl;
    cout <<"2. Appoint Head Manager For Welfare Fund"<<endl;
    cout <<"3. Back to Company Operations"<<endl;
    int choice;
    cin >> choice;

    pauseScreen();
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
            viewCompanyOperations();
            break;
        }
        default: {
            cout << "Invalid choice. Please try again." << endl;
            appointManagers();
            break;
        }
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
    cin >> choice;

    pauseScreen();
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
        case 5: {
            viewCompanyOperations();
            break;
        }
        default: {
            cout << "Invalid choice. Please try again." << endl;
            appointExecutives();
            break;
        }
    }
}


void approveRejectfundRequests() {
    cout << "=============================" << endl;
    cout << "   Fund Requests" << endl;
    cout << "=============================" << endl;
    cout << endl;
    cout << "Here you can approve or reject fund requests submitted by branches." << endl;

    // Add code to display and manage fund requests here

    pauseScreen();
    clearScreen();

    ceo();
}


void manageStaffAccounts() {
    cout << "=============================" << endl;
    cout << "   Manage Staff Accounts" << endl;
    cout << "=============================" << endl;
    cout << endl;
    cout << "Here you can manage staff accounts, including adding, removing, or updating staff information." << endl;

    // Add code to manage staff accounts here

    pauseScreen();
    clearScreen();

    admin();
}

void viewCompanyReports() {
    cout << "=============================" << endl;
    cout << "   Company Reports" << endl;
    cout << "=============================" << endl;
    cout << endl;
    cout << "Here you can view various reports related to the Nexus Corporation's performance and operations." << endl;

    // Add code to display company reports here

    pauseScreen();
    clearScreen();

    admin();
}


void viewAssignedTasks() {
    cout << "=============================" << endl;
    cout << "   Assigned Tasks" << endl;
    cout << "=============================" << endl;
    cout << endl;
    cout << "Here you can view the tasks assigned to you." << endl;

    // Add code to display assigned tasks here

    pauseScreen();
    clearScreen();

    staff();
}

void updateTaskStatus() {
    cout << "=============================" << endl;
    cout << "   Update Task Status" << endl;
    cout << "=============================" << endl;
    cout << endl;
    cout << "Here you can update the status of your assigned tasks." << endl;

    // Add code to update task status here

    pauseScreen();
    clearScreen();

    staff();
}


