// Member name : Jahanziab Ather
// Roll no     : BSSE-26026
// Module      : Nexus Eduational System
// Functions for Nexus Educational System will written here

#include "../headers/education.h"
#include "../headers/login.h"


using namespace std;

void education()
{
    int choice;

    do {
        cout << "===================================" << endl;
        cout << "    NEXUS EDUCATIONAL SYSTEM" << endl;
        cout << "===================================" << endl;
        cout << endl;

        cout << "Welcome to Nexus Educational System!" << endl;
        cout << "Please select your login type:" << endl;
        cout << endl;

        cout << "1. Login as Principal" << endl;
        cout << "2. Login as Coordinator" << endl;
        cout << "3. Login as Class Teacher" << endl;
        cout << "4. Login as Registration Office" << endl;
        cout << "5. Login as Accounts Office" << endl;
        cout << "6. Login as Student" << endl;
        cout << "7. Exit" << endl;

        cout << endl;
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice)
        {
            case 1:
            {
                string department = "Nexus_Educational_System";
                string role = "Principal";

                if (stafflogin(department, role))
                {
                    principalmenu();
                }
                break;
            }

            case 2:
            {
                string department = "Nexus_Educational_System";
                string role = "Coordinator";

                if (stafflogin(department, role))
                {
                    coordinatormenu();
                }
                break;
            }

            case 3:
            {
                string department = "Nexus_Educational_System";
                string role = "Teacher";

                if (stafflogin(department, role))
                {
                    classteachermenu();
                }
                break;
            }

            case 4:
            {
                string department = "Nexus_Educational_System";
                string role = "Registration_Office";

                if (stafflogin(department, role))
                {
                    registrationofficemenu();
                }
                break;
            }

            case 5:
            {
                string department = "Nexus_Educational_System";
                string role = "Accounts_Office";

                if (stafflogin(department, role))
                {
                    accountsmenu();
                }
                break;
            }

            case 6:
            {
            string department = "Nexus_Educational_System";

            if(userlogin(department))
                {
                    studentmenu();
                }

                break;
}

            case 7:
            {
                cout << "Exiting Nexus Educational System. Goodbye!" << endl;
                break;
            }

            default:
            {
                cout << "Invalid choice. Please try again." << endl;
                break;
            }
        }

    } while (choice != 7);
}



void educationadmin()
{
    int option;
    do
    {
        cout << "===================================" << endl;
        cout << "       Nexus Educational Admin" << endl;
        cout << "===================================" << endl;
        cout << endl;

        cout << "1. Create Coordinator Login" << endl;
        cout << "2. Create Class Teacher Login" << endl;
        cout << "3. Create Registration Office Login" << endl;
        cout << "4. Create Accounts Office Login" << endl;
        cout << "5. Delete Coordinator Login" << endl;
        cout << "6. Delete Class Teacher Login" << endl;
        cout << "7. Delete Registration Office Login" << endl;
        cout << "8. Delete Accounts Office Login" << endl;
        cout << "9. Display All Staff Accounts" << endl;
        cout << "10. Back to Principal Menu" << endl;

        cout << "\nEnter your choice: ";
        cin >> option;
        cin.ignore();

        string department = "Nexus Educational System";
        string role;

        switch (option)
        {
            case 1:
                role = "Coordinator";
                staffnewlogin(department, role);
                break;

            case 2:
                role = "Class Teacher";
                staffnewlogin(department, role);
                break;

            case 3:
                role = "Registration Office";
                staffnewlogin(department, role);
                break;

            case 4:
                role = "Accounts Office";
                staffnewlogin(department, role);
                break;

            case 5:
                role = "Coordinator";
                staffdeleteaccount(department, role);
                break;

            case 6:
                role = "Class Teacher";
                staffdeleteaccount(department, role);
                break;

            case 7:
                role = "Registration Office";
                staffdeleteaccount(department, role);
                break;

            case 8:
                role = "Accounts Office";
                staffdeleteaccount(department, role);
                break;

            case 9:
                displaystaffaccounts(department);
                break;

            case 10:
                cout << "Returning to Principal Menu..." << endl;
                break;

            default:
                cout << "Invalid choice. Please try again." << endl;
        }

    } while (option != 10);
}

  

   void principalmenu()
{
    int option;
    do {
        cout << "\n===================================" << endl;
        cout << "          PRINCIPAL MENU" << endl;
        cout << "===================================" << endl;

        cout << "1. Assign Class Teacher" << endl;
        cout << "2. View Class Teacher Assignments" << endl;
        cout << "3. View All 10 Classes" << endl;
        cout << "4. Manage Staff Accounts" << endl;
        cout << "5. Back" << endl;

        cout << "Enter your choice: ";
        cin >> option;
        cin.ignore();

        switch(option)
        {
            case 1:
                // Assign class teacher
                break;

            case 2:
                // Display teacher assignments
                break;

            case 3:
                // Display all 10 classes
                break;

            case 4:
                educationadmin();
                break;

            case 5:
                cout << "Returning to Main Menu." << endl;
                break;

            default:
                cout << "Invalid choice." << endl;
        }

    } while(option != 5);
}

void coordinatormenu()
{
    int option;

    do {
        cout << "\n===================================" << endl;
        cout << "         COORDINATOR MENU" << endl;
        cout << "===================================" << endl;

        cout << "1. Create Class Timetable" << endl;
        cout << "2. Update Class Timetable" << endl;
        cout << "3. View Class Timetable" << endl;
        cout << "4. View All Timetables" << endl;
        cout << "5. Back" << endl;

        cout << "Enter your choice: ";
        cin >> option;
        cin.ignore();

        switch(option)
        {
            case 1:
                // Create timetable
                break;

            case 2:
                // Update timetable
                break;

            case 3:
                // View selected class timetable
                break;

            case 4:
                // View all timetables
                break;

            case 5:
                cout << "Returning to Main Menu." << endl;
                break;

            default:
                cout << "Invalid choice." << endl;
        }

    } while(option != 5);
}

void classteachermenu()
{
    int option;

    do {
        cout << "===================================" << endl;
        cout << "        NEXUS CLASS TEACHER" << endl;
        cout << "===================================" << endl;
        cout << endl;

        cout << "Welcome to Class Teacher Portal!" << endl;
        cout << "Manage your assigned class and students." << endl;
        cout << endl;

        cout << "1. View Class Students" << endl;
        cout << "2. Search Student" << endl;
        cout << "3. Mark Student Attendance" << endl;
        cout << "4. View Attendance Records" << endl;
        cout << "5. Enter Student Grades" << endl;
        cout << "6. Update Student Grades" << endl;
        cout << "7. View Student Grades" << endl;
        cout << "8. View Class Result" << endl;
        cout << "9. View Announcements" << endl;
        cout << "10. Logout" << endl;

        cout << endl;
        cout << "Enter your choice: ";
        cin >> option;
        cin.ignore();

        switch(option)
        {
            case 1:
            {
                // View Class Students
                break;
            }

            case 2:
            {
                // Search Student
                break;
            }

            case 3:
            {
                // Mark Student Attendance
                break;
            }

            case 4:
            {
                // View Attendance Records
                break;
            }

            case 5:
            {
                // Enter Student Grades
                break;
            }

            case 6:
            {
                // Update Student Grades
                break;
            }

            case 7:
            {
                // View Student Grades
                break;
            }

            case 8:
            {
                // View Class Result
                break;
            }

            case 9:
            {
                // View Announcements
                break;
            }

            case 10:
            {
                cout << "Logging out from Class Teacher Portal." << endl;
                break;
            }

            default:
            {
                cout << "Invalid choice. Please try again." << endl;
                break;
            }
        }

    } while(option != 10);
}

void registrationofficemenu()
{
    int option;

    do {
        cout << "===================================" << endl;
        cout << "       REGISTRATION OFFICE" << endl;
        cout << "===================================" << endl;
        cout << endl;

        cout << "1. Register New Student" << endl;
        cout << "2. View All Students" << endl;
        cout << "3. Search Student Record" << endl;
        cout << "4. Update Student Information" << endl;
        cout << "5. Transfer Student to Another Class" << endl;
        cout << "6. Withdraw Student Admission" << endl;
        cout << "7. Logout" << endl;

        cout << endl;
        cout << "Enter your choice: ";
        cin >> option;
        cin.ignore();

        switch(option)
        {
            case 1:
                // Register New Student
                break;

            case 2:
                // View All Students
                break;

            case 3:
                // Search Student
                break;

            case 4:
                // Update Student Information
                break;

            case 5:
                // Transfer Student
                break;

            case 6:
                // Withdraw Student Admission
                break;

            case 7:
                cout << "Logging out from Registration Office." << endl;
                break;

            default:
                cout << "Invalid choice. Please try again." << endl;
        }

    } while(option != 7);
}

void accountsmenu()
{
    int option;

    do {
        cout << "===================================" << endl;
        cout << "         ACCOUNTS OFFICE" << endl;
        cout << "===================================" << endl;
        cout << endl;

        cout << "Welcome to Accounts Office!" << endl;
        cout << "Manage class fees and student fee records." << endl;
        cout << endl;

        cout << "1. Define Class Fee" << endl;
        cout << "2. Set Fee Increase Percentage" << endl;
        cout << "3. View Class Fees" << endl;
        cout << "4. View Student Fee Record" << endl;
        cout << "5. View Pending Fee Records" << endl;
        cout << "6. Apply Fee Increase" << endl;
        cout << "7. Logout" << endl;

        cout << endl;
        cout << "Enter your choice: ";
        cin >> option;
        cin.ignore();

        switch(option)
        {
            case 1:
                // Define Class Fee
                break;

            case 2:
                // Set Fee Increase Percentage
                break;

            case 3:
                // View Class Fees
                break;

            case 4:
                // View Student Fee Record
                break;

            case 5:
                // View Pending Fee Records
                break;

            case 6:
                // Apply Fee Increase
                break;

            case 7:
                cout << "Logging out from Accounts Office." << endl;
                break;

            default:
                cout << "Invalid choice. Please try again." << endl;
        }

    } while(option != 7);
}

void studentmenu()
{
    int option;

    do {
        cout << "\n===================================" << endl;
        cout << "           STUDENT PORTAL" << endl;
        cout << "===================================" << endl;

        cout << "1. View Personal Information" << endl;
        cout << "2. View Fee Details" << endl;
        cout << "3. Check Fee Payment Status" << endl;
        cout << "4. View Fee Payment History" << endl;
        cout << "5. View Grades" << endl;
        cout << "6. View Attendance" << endl;
        cout << "7. View Class Timetable" << endl;
        cout << "8. Logout" << endl;

        cout << "Enter your choice: ";
        cin >> option;
        cin.ignore();

        switch(option)
        {
            case 1:
                // Display personal information
                break;

            case 2:
                // Display fee details
                break;

            case 3:
                // Check paid or unpaid status
                break;

            case 4:
                // Display payment history from Bank
                break;

            case 5:
                // Display grades
                break;

            case 6:
                // Display attendance
                break;

            case 7:
                // Display class timetable
                break;

            case 8:
                cout << "Student logged out." << endl;
                break;

            default:
                cout << "Invalid choice." << endl;
        }

    } while(option != 8);
}
int main() {
    education();
    return 0;
}