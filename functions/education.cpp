// Member name : Jahanziab Ather
// Roll no     : BSSE-26026
// Module      : Nexus Eduational System
// Functions for Nexus Educational System will written here

#include "../headers/education.h"
#include "../headers/login.h"

void education()
{
    int choice;

do{
    cout << "===================================" << endl;
    cout << "         Nexus Educational System" << endl;
    cout << "===================================" << endl;
    cout << endl;
    cout << "Welcome to Nexus Educational System!" << endl;
    cout << "This is the main hub for managing all educational operations." << endl;
    cout << "You can perform administrative tasks and oversee educational services." << endl;

    cout << "Please select an option:" << endl;
    cout << "1. login as principal"<<endl;
    cout << "2. login as staff"<<endl;
    cout << "3. Login as Student" << endl;
    cout << "4. Login as Teacher" << endl;    
    cout << "5. Exit" << endl;

    cout << "Enter your choice: ";
    cin >> choice;

    switch (choice)
    {
        case 1:
            {
                string department = "Principal";
             if(stafflogin(department))   {
                  void educationadmin(); // Call the educationadmin function to display the admin menu               
                }
            break;
            }
            
        
        case 2:
            {
                string department = "School_Staff";
             if(stafflogin(department))   {
                    // Login successful
                }
           
            break;
            }
        case 3:
            {
                string department = "Student";
             if(userlogin(department))   {
                    // Login successful
                }
            break;
            }
        case 4:
            {
                string department = "Teacher";
             if(userlogin(department))   {
                    // Login successful
                }
            break;
            }
        case 5:
            {
                cout << "Exiting Nexus Educational System. Goodbye!" << endl;
            break;
            }
        default:
            {
                cout<<"Invalid choice. Please try again."<<endl;
            break;
            }
    }
}
 while (choice != 5);
}



void educationadmin()
{
    int option;
    do {
        cout << "===================================" << endl;
        cout << "         Nexus Educational Admin" << endl;
        cout << "===================================" << endl;
        cout << endl;
        cout << "Welcome to Nexus Educational Admin!" << endl;
        cout << "This is the main hub for managing all educational administrative operations." << endl;
        cout << "You can perform administrative tasks and oversee educational services." << endl;

         cout<<"1. New Staff Login"<<endl;
         cout<<"2. New Teacher Login"<<endl;
         cout<<"3. Delete School_Staff Login"<<endl;
         cout<<"4. Delete Teacher Login"<<endl;
         cout<<"5. Display School_Staff Login"<<endl;
         cout<<"6. Display Teacher Login"<<endl;
         cout<<"7. Back"<<endl;
         
         cout << "Enter your choice: ";
         cin >> option;

         switch (option) {

            case 1:
            {
                string department = "School_Staff";
                if(staffnewlogin(department))   {
                    // New Staff login successful
                }
                        
            break;
            }

            case 2:
            {
                string department = "Teacher";
                if(staffnewlogin(department))   {
                // New Teacher login successful
                 }
                        
            break;
            }

            case 3:
            {
                string department = "School_Staff";
                if(staffdeleteaccount(department))   {
                // School_Staff account deleted successfully
                }
                        
            break;
            }
            
            case 4:
            {
                string department = "Teacher";
                if(staffdeleteaccount(department))   {
                // Teacher account deleted successfully
                }
                        
            break;
            }
            
            case 5:
            {
                string department = "School_Staff";
                if(displaystaffaccounts(department))   {
                // Display School_Staff accounts successful
            }
            break;
            }
            
            case 6:
            {
                string department = "Teacher";
                if(displaystaffaccounts(department))   {
                // Display Teacher accounts successful
                 }
            break;
            }
            
            case 7:
            {
                cout << "Going back to the main menu." << endl;
                education(); // Call the education function again to display the main menu
                break;
            } 
            
            default:
            {
                cout<<"Invalid choice. Please try again."<<endl;
            break;
            }
        }
    }
    while (option != 7);
}  