// Member name : Muhammad Hassan Nisar 
// Roll no     : BSSE-26030
// Module      : Nexus Bank
// Functions for Nexus Bank will written here

#include "../headers/bank.h"
#include "../headers/login.h"

void bank()
{
    int choice;

do{
    cout << "===================================" << endl;
    cout << "         Nexus Bank" << endl;
    cout << "===================================" << endl;
    cout << endl;
    cout << "Welcome to Nexus Bank!" << endl;
    cout << "This is the main hub for managing all banking operations." << endl;
    cout << "You can perform administrative tasks and oversee financial services." << endl;

    cout << "Please select an option:" << endl;
    cout << "1. Login as Banker" << endl;  
    cout <<"2. Login as Chief Financial Officer (CFO)"<<endl;  
    cout << "3. Exit" << endl;

    cout << "Enter your choice: ";
    cin >> choice;
    cin.ignore(); // Ignore the newline character left in the buffer

    switch (choice)
    {
        case 1:
            {
                string department = "Nexus Bank";
                string role = "banker";
             if(stafflogin(department, role))   {
                    // Login successful
                }
            break;
            }
        case 2:
            {
                string department = "Nexus Bank";
                string role = "Chief_Financial_Officer (CFO)";
             if(stafflogin(department, role))   {
                    // Login successful
                    bankadmin(); // Call the bankadmin function to display the admin menu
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
}
while (choice != 3);
}



void bankadmin()
{
    int choice;
    do {
        cout << "===================================" << endl;
        cout << "         Nexus Bank Admin" << endl;
        cout << "===================================" << endl;
        cout << endl;
        cout << "Welcome to Nexus Bank Admin!" << endl;
        cout << "This is the main hub for managing all banking administrative operations." << endl;
        cout << "You can perform administrative tasks and oversee banking services." << endl;

        cout << "Please select an option:" << endl;
        cout << "1. New Banker Login" << endl;  
        cout <<"2. Delete Banker Login"<<endl;  
        cout << "3. Display Banker Login" << endl;
        cout << "4. Back" << endl;

        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore(); // Ignore the newline character left in the buffer

        switch (choice)
        {
            case 1:
                {
                    string department = "Nexus Bank";
                    string role = "Banker";
                 if(staffnewlogin(department, role))   {
                        // New Banker login successful
                    }
                break;
                }
            case 2:
                {
                    string department = "Nexus Bank";
                    string role = "Banker";
                 if(staffdeleteaccount(department, role))   {
                        // Banker account deleted successfully
                    }
                break;
                }
            case 3:
                {
                    string department = "Nexus Bank";
                 if(displaystaffaccounts(department))   {
                        // Display Banker accounts successful
                    }
                break;
                }
            case 4:
                {
                    cout << "Going back to the main menu." << endl;
                    bank(); // Call the bank function again to display the main menu
                break;
                }
            default:
                {
                    cout<<"Invalid choice. Please try again."<<endl;
                }
        }
    } while (choice != 4);
}
    
