
#include "../headers/login.h"

bool usernewlogin(string department){
    user login;
    ofstream file("data/user.txt", ios::app);
    if (!file) {
        cout << "Error opening file for writing." << endl;
        return false;
    }
    cout << "Enter username: ";
    getline(cin, login.username);
    cout << "Enter password: ";
    cin >> login.password;
    cin.ignore(); // Ignore the newline character left in the buffer

    login.department = department;
    file << login.username << "|" << login.password << "|" << login.department << endl;
    file.close();

    return true;

}

bool userlogin(string department){
    user login;
    ifstream file("data/user.txt");
    if (!file) {
        cout << "Error opening file for reading." << endl;
        return false;
    }
    cout << "Enter username: ";
    getline(cin, login.username);
    cout << "Enter password: ";
    cin >> login.password;
    cin.ignore(); // Ignore the newline character left in the buffer

    login.department = department;

    string line, storedUsername, storedPassword, storedDepartment;
    bool found = false;
    while (getline(file, line)) {
        stringstream ss(line);
        getline(ss, storedUsername, '|');
        getline(ss, storedPassword, '|');
        getline(ss, storedDepartment);
        if (storedUsername == login.username && storedPassword == login.password && storedDepartment == login.department) {
            found = true;
            break;
        }
    }
    file.close();

    if (found) {
        cout << "Login successful!" << endl;
        return true;
    } else {
        cout << "Invalid username, password, or department." << endl;
        return false;
    }


}

bool userlogout(){
    cout << "You have been logged out." << endl;
    // Perform any necessary cleanup or session termination
    return true;
}

bool userforgotpassword(string department){
    user login;
    ifstream file("data/user.txt");
    if (!file) {
        cout << "Error opening file for reading." << endl;
        return false;
    }
    cout << "Enter username: ";
    getline(cin, login.username);
    login.department = department;

    string line, storedUsername, storedPassword, storedDepartment;
    bool found = false;
    while (getline(file, line)) {
        stringstream ss(line);
        getline(ss, storedUsername, '|');
        getline(ss, storedPassword, '|');
        getline(ss, storedDepartment);
        if (storedUsername == login.username && storedDepartment == login.department) {
            found = true;
            break;
        }
    }
    file.close();

    if (found) {
        cout << "Enter new password: ";
        cin >> login.password;
        cin.ignore(); // Ignore the newline character left in the buffer

       
        ofstream tempFile("data/temp.txt");
        ifstream originalFile("data/user.txt");

        if(!tempFile || !originalFile) {
            cout << "Error opening temporary or original file." << endl;
            return false;
        }

        string line;
        while (getline(originalFile, line)) {
            stringstream ss(line);
            getline(ss, storedUsername, '|');
            getline(ss, storedPassword, '|');
            getline(ss, storedDepartment, '|');
            if (storedUsername == login.username && storedDepartment == login.department) {
                tempFile << storedUsername << "|" << login.password << "|" << storedDepartment << endl;
            } else {
                tempFile << storedUsername << "|" << storedPassword << "|" << storedDepartment << endl;
            }
        }
        originalFile.close();
        tempFile.close();


if (rename("data/user.txt", "data/user_backup.txt") != 0)
{
    cout << "Error creating backup file. Original file is safe.\n";
    remove("data/temp.txt");
    return false;
}

if (rename("data/temp.txt", "data/user.txt") != 0)
{
    cout << "Error updating user file. Restoring backup...\n";

    if (rename("data/user_backup.txt", "data/user.txt") != 0)
    {
        cout << "CRITICAL ERROR: Backup restoration failed!\n";
        cout << "Your original accounts are still in user_backup.txt\n";
    }

    remove("data/temp.txt");
    return false;
}

if (remove("data/user_backup.txt") != 0)
{
    cout << "Warning: Updated successfully, but backup could not be deleted.\n";
}
else
{
    cout << "File updated successfully.\n";
}

        cout << "Password changed successfully!" << endl;
        return true;
    } else {
        cout << "Invalid username or old password." << endl;
        return false;
    }
}


bool userdeleteaccount(string department){
    user login;
    ifstream file("data/user.txt");
    if (!file) {
        cout << "Error opening file for reading." << endl;
        return false;
    }
    cout << "Enter username: ";
    getline(cin, login.username);
    cout << "Enter password: ";
    cin >> login.password;
    cin.ignore(); // Ignore the newline character left in the buffer

    string storedUsername, storedPassword, storedDepartment;
    bool found = false;

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        getline(ss, storedUsername, '|');
        getline(ss, storedPassword, '|');
        getline(ss, storedDepartment, '|');
        if (storedUsername == login.username && storedPassword == login.password && storedDepartment == department) {
            found = true;
            break;
        }
    }
    file.close();

    if (found) {
        ofstream tempFile("data/temp.txt");
        ifstream originalFile("data/user.txt");

        if(!tempFile || !originalFile) {
            cout << "Error opening temporary or original file." << endl;
            return false;
        }

        string line;
        while (getline(originalFile, line)) {
            stringstream ss(line);
            getline(ss, storedUsername, '|');
            getline(ss, storedPassword, '|');
            getline(ss, storedDepartment, '|');
            if (!(storedUsername == login.username && storedPassword == login.password && storedDepartment == department)) {
                tempFile << storedUsername << "|" << storedPassword << "|" << storedDepartment << endl;
            }
        }
        originalFile.close();
        tempFile.close();



if (rename("data/user.txt", "data/user_backup.txt") != 0)
{
    cout << "Error creating backup file. Original file is safe.\n";
    remove("data/temp.txt");
    return false;
}

if (rename("data/temp.txt", "data/user.txt") != 0)
{
    cout << "Error updating user file. Restoring backup...\n";

    if (rename("data/user_backup.txt", "data/user.txt") != 0)
    {
        cout << "CRITICAL ERROR: Backup restoration failed!\n";
        cout << "Your original accounts are still in user_backup.txt\n";
    }

    remove("data/temp.txt");
    return false;
}

if (remove("data/user_backup.txt") != 0)
{
    cout << "Warning: Updated successfully, but backup could not be deleted.\n";
}
else
{
    cout << "File updated successfully.\n";
}

        cout << "Account deleted successfully!" << endl;
        return true;
    } else {
        cout << "Invalid username, password, or department." << endl;
        return false;
    }
}


bool displayuseraccounts(string department) {
    ifstream file("data/user.txt");
    if (!file) {
        cout << "Error opening file for reading." << endl;
        return false;
    }

    string storedUsername, storedPassword, storedDepartment;
    bool found = false;
    cout << "User Accounts in Department: " << department << endl;

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        getline(ss, storedUsername, '|');
        getline(ss, storedPassword, '|');
        getline(ss, storedDepartment, '|');
        if (storedDepartment == department) {
            cout << "Username: "<< storedUsername << endl;
            found = true;
        }
    }
    file.close();

    if (!found) {
        cout << "No user accounts found in this department." << endl;
        return false;
    }
    return true;
}



// Additional functions for staff login can be implemented similarly, following the same structure as user login functions.

bool staffnewlogin(string department, string role){
    staff login;
    ofstream file("data/staff.txt", ios::app);
    if (!file) {
        cout << "Error opening file for writing." << endl;
        return false;
    }
    cout << "Enter username: ";
    getline(cin, login.username);
    cout << "Enter password: ";
    cin >> login.password;
    cin.ignore(); // Ignore the newline character left in the buffer

    login.role = role;
    login.department = department;
    file << login.username << "|" << login.password << "|" << login.role << "|" << login.department << endl;
    file.close();
    return true;
}


bool stafflogin(string department, string role){
    staff login;
    ifstream file("data/staff.txt");
    if (!file) {
        cout << "Error opening file for reading." << endl;
        return false;
    }
    cout << "Enter username: ";
    getline(cin, login.username);
    cout << "Enter password: ";
    cin >> login.password;
    cin.ignore(); // Ignore the newline character left in the buffer

    login.role = role;
    login.department = department;

    string storedUsername, storedPassword, storedRole, storedDepartment;
    bool found = false;

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        getline(ss, storedUsername, '|');
        getline(ss, storedPassword, '|');
        getline(ss, storedRole, '|');
        getline(ss, storedDepartment, '|');
        if (storedUsername == login.username && storedPassword == login.password && storedRole == login.role && storedDepartment == login.department) {
            found = true;
            break;
        }
    }
    file.close();

    if (found) {
        cout << "Staff login successful!" << endl;
        // Proceed with the application logic
        return true;
    } else {
        cout << "Invalid username, password, role, or department." << endl;
        // Handle failed login attempt
        return false;
    }
}

bool stafflogout(){
    cout << "Staff has been logged out." << endl;
    // Perform any necessary cleanup or session termination
    return true;
}



bool staffforgotpassword(string department, string role){
    staff login;
    ifstream file("data/staff.txt");
    if (!file) {
        cout << "Error opening file for reading." << endl;
        return false;
    }
    cout << "Enter username: ";
    getline(cin, login.username);
    login.department = department;
    login.role = role;

    string storedUsername, storedPassword, storedRole, storedDepartment;
    bool found = false;

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        getline(ss, storedUsername, '|');
        getline(ss, storedPassword, '|');
        getline(ss, storedRole, '|');
        getline(ss, storedDepartment, '|');
        if (storedUsername == login.username && storedRole == login.role && storedDepartment == login.department) {
            found = true;
            break;
        }
    }
    file.close();

    if (found) {
        cout << "Enter new password: ";
        cin >> login.password;
        cin.ignore(); // Ignore the newline character left in the buffer

       
        ofstream tempFile("data/temp.txt");
        ifstream originalFile("data/staff.txt");

        if(!tempFile || !originalFile) {
            cout << "Error opening temporary or original file." << endl;
            return false;
        }

        string line;
        while (getline(originalFile, line)) {
            stringstream ss(line);
            getline(ss, storedUsername, '|');
            getline(ss, storedPassword, '|');
            getline(ss, storedRole, '|');
            getline(ss, storedDepartment, '|');
            if (storedUsername == login.username && storedRole == login.role && storedDepartment == login.department) {
                tempFile << storedUsername << "|" << login.password << "|" << storedRole << "|" << storedDepartment << endl;
            } else {
                tempFile << storedUsername << "|" << storedPassword << "|" << storedRole << "|" << storedDepartment << endl;
            }
        }
        originalFile.close();
        tempFile.close();


if (rename("data/staff.txt", "data/staff_backup.txt") != 0)
{
    cout << "Error creating backup file. Original file is safe.\n";
    remove("data/temp.txt");
    return false;
}

if (rename("data/temp.txt", "data/staff.txt") != 0)
{
    cout << "Error updating staff file. Restoring backup...\n";

    if (rename("data/staff_backup.txt", "data/staff.txt") != 0)
    {
        cout << "CRITICAL ERROR: Backup restoration failed!\n";
        cout << "Your original accounts are still in staff_backup.txt\n";
    }

    remove("data/temp.txt");
    return false;
}

if (remove("data/staff_backup.txt") != 0)
{
    cout << "Warning: Updated successfully, but backup could not be deleted.\n";
}
else
{
    cout << "File updated successfully.\n";
}

        cout << "Password changed successfully!" << endl;
        return true;
    } else {
        cout << "Invalid username or old password." << endl;
        return false;
    }
}

bool staffdeleteaccount(string department, string role){
    staff login;
    ifstream file("data/staff.txt");
    if (!file) {
        cout << "Error opening file for reading." << endl;
        return false;
    }
    cout << "Enter username: ";
    getline(cin, login.username);
    cout << "Enter password: ";
    cin >> login.password;
    cin.ignore(); // Ignore the newline character left in the buffer

    login.department = department;
    login.role = role;

    string storedUsername, storedPassword, storedRole, storedDepartment;
    bool found = false;

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        getline(ss, storedUsername, '|');
        getline(ss, storedPassword, '|');
        getline(ss, storedRole, '|');
        getline(ss, storedDepartment, '|');
        if (storedUsername == login.username && storedRole == login.role && storedDepartment == login.department && storedPassword == login.password) {
            found = true;
            break;
        }
    }
    file.close();

    if (found) {
        ofstream tempFile("data/temp.txt");
        ifstream originalFile("data/staff.txt");

        if(!tempFile || !originalFile) {
            cout << "Error opening temporary or original file." << endl;
            return false;
        }
        
        while (getline(originalFile, line)) {
            stringstream ss(line);
            getline(ss, storedUsername, '|');
            getline(ss, storedPassword, '|');
            getline(ss, storedRole, '|');
            getline(ss, storedDepartment, '|');
            if (!(storedUsername == login.username && storedPassword == login.password && storedRole == login.role && storedDepartment == login.department)) {
                tempFile << storedUsername << "|" << storedPassword << "|" << storedRole << "|" << storedDepartment << endl;
            }
        }
        originalFile.close();
        tempFile.close();

        
if (rename("data/staff.txt", "data/staff_backup.txt") != 0)
{
    cout << "Error creating backup file. Original file is safe.\n";
    remove("data/temp.txt");
    return false;
}

if (rename("data/temp.txt", "data/staff.txt") != 0)
{
    cout << "Error updating staff file. Restoring backup...\n";

    if (rename("data/staff_backup.txt", "data/staff.txt") != 0)
    {
        cout << "CRITICAL ERROR: Backup restoration failed!\n";
        cout << "Your original accounts are still in staff_backup.txt\n";
    }

    remove("data/temp.txt");
    return false;
}

if (remove("data/staff_backup.txt") != 0)
{
    cout << "Warning: Updated successfully, but backup could not be deleted.\n";
}
else
{
    cout << "File updated successfully.\n";
}

        cout << "Staff account deleted successfully!" << endl;
        return true;
    } else {
        cout << "Invalid username, password, or department." << endl;
        return false;
    }
}


bool displaystaffaccounts(string department) {
    ifstream file("data/staff.txt");
    if (!file) {
        cout << "Error opening file for reading." << endl;
        return false;
    }

    string storedUsername, storedPassword, storedRole, storedDepartment;
    bool found = false;
    cout << "Staff Accounts in Department: " << department << endl;
    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        getline(ss, storedUsername, '|');
        getline(ss, storedPassword, '|');
        getline(ss, storedRole, '|');
        getline(ss, storedDepartment, '|');
        if (storedDepartment == department) {
            cout << "Username: "<< storedUsername << ", Role: " << storedRole << endl;
            found = true;
        }
    }
    file.close();

    if (!found) {
        cout << "No staff accounts found in this department." << endl;
        return false;
    }
    return true;
}

