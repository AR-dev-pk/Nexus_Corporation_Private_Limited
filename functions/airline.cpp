// Member name : Zunaira Anwar 
// Roll no     : BSSE-26005
// Module      : Nexus Airline
// Functions for Nexus Airline will written here

#include "../headers/airline.h"
#include "../headers/login.h"

void airline()
{
     
    int choice;
    do {
        cout << "===================================" << endl;
        cout << "         Nexus Airline" << endl;
        cout << "===================================" << endl;
        cout << endl;
        cout << "Welcome to Nexus Airline!" << endl;
        cout << "This is the main hub for managing all airline operations." << endl;
        cout << "You can perform administrative tasks and oversee airline services." << endl;

        cout << "Please select an option:" << endl;
        cout << "1. Login as Chief Aviation Officer (CAO)" << endl;  
        cout <<"2. Login as Airline_Staff"<<endl;  
        cout << "3. Exit" << endl;

        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore(); // Ignore the newline character left in the buffer

        switch (choice)
        {
            case 1:
                {
                    string department = "Nexus Airline";
                    string role = "Chief_Aviation_Officer (CAO)";
                 if(stafflogin(department, role))   {
                        // Login successful
                     void airlineadmin(); // Call the airlineadmin function to display the admin menu
                    }
                break;
                }
            case 2:
                {
                   string department = "Nexus Airline";
                    string role = "Airline_Staff";
                 if(stafflogin(department, role))   {
                        // Login successful
                    }
                break;
                }
            case 3:
                {
                    cout << "Exiting the program. Goodbye!" << endl;
                    break;
                }
            default:
                {
                    cout<<"Invalid choice. Please try again."<<endl;
                }
        }
    } while (choice != 3);
}

void airlineadmin()
{
    int choice;
    do {
        cout << "===================================" << endl;
        cout << "         Nexus Airline Admin" << endl;
        cout << "===================================" << endl;
        cout << endl;
        cout << "Welcome to Nexus Airline Admin!" << endl;
        cout << "This is the main hub for managing all airline administrative operations." << endl;
        cout << "You can perform administrative tasks and oversee airline services." << endl;

        cout << "Please select an option:" << endl;
        cout << "1. New Staff Login" << endl;  
        cout <<"2. Delete Staff Login"<<endl;  
        cout << "3. Display Staff Login" << endl;
        cout << "4. Back" << endl;

        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore(); // Ignore the newline character left in the buffer

        switch (choice)
        {
            case 1:
                {
                    string role = "Airline_Staff";
                    string department = "Nexus Airline";
                 if(staffnewlogin(department, role))   {
                        // New Staff login successful
                    }
                break;
                }
            case 2:
                {
                    string role = "Airline_Staff";
                    string department = "Nexus Airline";    
                 if(staffdeleteaccount(department, role))   {
                        // Staff account deleted successfully
                    }
                break;
                }
            case 3:
                {
                    string department = "Nexus Airline";
                    string role = "Airline_Staff";
                 if(displaystaffaccounts(department))   {
                        // Display Staff accounts successful
                    }
                break;
                }
            case 4:
                {
                    cout << "Going back to the main menu." << endl;
                    airline(); // Call the airline function again to display the main menu
                break;
                }
            default:
                {
                    cout<<"Invalid choice. Please try again."<<endl;
                }
        }
    } while (choice != 4);
}

