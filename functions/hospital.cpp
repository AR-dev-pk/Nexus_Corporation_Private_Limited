// Member name : Muhammad Aadil Asghar 
// Roll no     : BSSE-26034
// Module      : Nexus Hospitals
// Functions for Nexus Hospitals will written here

#include "../headers/hospital.h"
#include "../headers/login.h"

void hospital()
{
    int choice;

do{
    cout << "===================================" << endl;
    cout << "         Nexus Hospitals" << endl;
    cout << "===================================" << endl;
    cout << endl;
    cout << "Welcome to Nexus Hospitals!" << endl;
    cout << "This is the main hub for managing all hospital operations." << endl;
    cout << "You can perform administrative tasks and oversee medical services." << endl;

    cout << "Please select an option:" << endl;
    cout << "1. Login as Doctor" << endl;
    cout << "2. Login as Hospital_Admin" << endl;    
    cout << "3. login as Hospital_Staff"<<endl;
    cout << "4. Exit" << endl;

    cout << "Enter your choice: ";
    cin >> choice;

    switch (choice)
    {
        case 1:
            {
                string department = "Doctor";
             if(stafflogin(department))   {
                    // Login successful
                }
            }
            break;
        case 2:
            {
                string department = "Hospital_Admin";
             if(stafflogin(department))   {
                    // Login successful
                    hospitaladmin(); // Call the hospitaladmin function to display the admin menu
                }

            break;
        }
        case 3:
            {
                string department = "Hospital_Staff";
             if(stafflogin(department))   {
                    // Login successful
                }
            }
            break;
    
        case 4:
            cout << "Exiting Nexus Hospitals. Goodbye!" << endl;
            break;
        default:
            cout << "Invalid choice!" << endl;
    }
}
while (choice != 4);
}


void hospitaladmin()
{
    int option;
    do {
        cout << "===================================" << endl;
        cout << "         Nexus Hospitals Admin" << endl;
        cout << "===================================" << endl;
        cout << endl;
        cout << "Welcome to Nexus Hospitals Admin!" << endl;
        cout << "This is the main hub for managing all hospital administrative operations." << endl;
        cout << "You can perform administrative tasks and oversee medical services." << endl;

        cout<<"1. New Staff Login"<<endl;
        cout<<"2. New doctor Login"<<endl;
        cout<<"3. Delete Hospital_Staff Login"<<endl;
        cout<<"4. Delete Doctor Login"<<endl;
        cout<<"5. Display Hospital_Staff Login"<<endl;
        cout<<"6. Display Doctor Login"<<endl;
        cout<<"7. Back"<<endl;
        
        cout << "Enter your choice: ";
        cin >> option;
        switch(option) {
            case 1:
                {
                    string department = "Hospital_Staff";
                    if(staffnewlogin(department))   {
                        // New Staff login successful
                    }
                        
                break;
                }

            case 2:
                {
                    string department = "Doctor";
                    if(staffnewlogin(department))   {
                        // New Doctor login successful
                    }
                        
                break;
                }

            case 3:
                {
                    string department = "Hospital_Staff";
                    if(staffdeleteaccount(department))   {
                        // Hospital_Staff account deleted successfully
                    }
                        
                break;
                }
                
            case 4:
                {
                    string department = "Doctor";
                    if(staffdeleteaccount(department))   {
                        // Doctor account deleted successfully
                    }
                        
                break;
                }
                
            case 5:
                {
                    string department = "Hospital_Staff";
                    if(displaystaffaccounts(department))   {
                        // Display Hospital_Staff accounts successful
                    }
                break;
                }
                
            case 6:
                {
                    string department = "Doctor";
                    if(displaystaffaccounts(department))   {
                        // Display Doctor accounts successful
                     }
                break;
                }
                
            case 7:
                {
                    cout << "Going back to the main menu." << endl;
                    hospital(); // Call the hospital function again to display the main menu
                    break;
                } 
                
            default:
                {
                    cout<<"Invalid choice. Please try again."<<endl;
                break;
                }
        }
    } while (option != 7);
}
