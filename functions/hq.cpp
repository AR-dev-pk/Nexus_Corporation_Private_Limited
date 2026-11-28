// Member name : Abdul Rehman 
// Roll no     : BSSE-26001
// Module      : Nexus Cenral Headquarter
// Functions for Nexus Cenral Headquarter will written here

#include "../headers/hq.h"
#include "../headers/login.h"
#include "../headers/welfarefund.h"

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
    

}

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

    switch(choice){
        case 1:{
            role = "Head Manager";
            if(stafflogin(department, role))
                       headManager();
            break;

        }
        case 2:
            role = "Hospital Branch Manager";
            if(stafflogin(department, role))
                    branchManager(role);
            break;
        case 3:
            role = "School Branch Manager";
            if(stafflogin(department, role))
                    branchManager(role);
            break;
        case 4:
            hq();
            break;
        default:
            cout << "Invalid choice. Please try again." << endl;
            welfareFundManagement();
            break;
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

    switch(option){
        case 1:
            viewWelfareFundStatus("Head Manager");
            break;
        case 2:
            // Add functionality for approving/rejecting fund requests
            break;
        case 3:
            welfareFundManagement();
            break;
        default:
            cout << "Invalid choice. Please try again." << endl;
            headManager();
            break;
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
    cout<<"1. View Branch Welfare Fund Status"<<endl;
    cout<<"2. Submit Fund Requests"<<endl;
    cout<<"3. Back to Welfare Fund Management"<<endl;
    int option;
    cin >> option;

    switch(option){
        case 1:
            viewWelfareFundStatus(role);
            break;
        case 2:
            // Add functionality for submitting fund requests
            break;
        case 3:
            welfareFundManagement();
            break;
        default:
            cout << "Invalid choice. Please try again." << endl;
            branchManager(role);
            break;
    }
}

void viewWelfareFundStatus(string role) {
    cout << "=============================" << endl;
    cout << "   Welfare Fund Status" << endl;
    cout << "=============================" << endl;
    cout << endl;
    cout << "Here you can view the current status of the welfare fund." << endl;

    // Add functionality to display welfare fund status

    cout<<endl<<endl;
     
    if(role == "Head Manager") {
        cout << "1. Back to Head Manager Menu" << endl;
    } 



    else if (role == "Hospital Branch Manager") {

        ofstream welfarefile("data/welfarefund.txt" , ios::app);
       ifstream file("data/hospital/hospital_fund.txt");

        if (file.is_open() && welfarefile.is_open()) {
            string line;
            while (getline(file, line)) {
                cout << line << endl;
                welfarefile<<line <<endl;
            }
            file.close();
            welfarefile.close();

            if(welfarefile.fail()) {
                cout << "Error writing to Welfare Fund file." << endl;
                return;
            }
            

        

        } 
        else {
            cout << "Unable to open hospital fund status file." << endl;
        }
        cout << "1. Back to Branch Manager Menu" << endl;
    }



  

    else if (role == "School Branch Manager") {
        cout << "1. Back to Branch Manager Menu" << endl;
    }
   
}


