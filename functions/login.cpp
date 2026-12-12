
#include "../headers/login.h"
#include "../headers/helperfunctions.h"
#include <limits>

string currentStaffUsername;
string currentUserUsername;


 // User login functions
bool userlogin(string department){
    currentUserUsername = "";
    while (true) {
        user login;
        ifstream file("data/login/user.txt");
        if (!file) {
            cout << "Error opening file for reading." << endl;
            return false;
        }
        cout << "Enter username: ";
        getline(cin, login.username);
        cout << "Enter password: ";
        cin >> login.password;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        login.department = department;

        string line, storedUsername, storedPassword, storedDepartment;
        bool found = false;
        while (getline(file, line)) {
            stringstream ss(line);
            getline(ss, storedUsername, '|');
            getline(ss, storedPassword, '|');
            getline(ss, storedDepartment);
            if (storedUsername == login.username && storedPassword == login.password &&
                storedDepartment == login.department) {
                found = true;
                break;
            }
        }
        file.close();

        if (found) {
            currentUserUsername = login.username;
            cout << "Login successful!" << endl;
            return true;
        }

        cout << "Invalid username or password." << endl;
        cout << "1. Try again" << endl;
        cout << "2. Forgot password" << endl;
        cout << "3. Back" << endl;
        int choice;
        readChoice(choice);
        switch (choice) {
            case 1:
                break;
            case 2:
                userforgotpassword(department);
                break;
            case 3:
                return false;
            default:
                cout << "Invalid choice. Returning to menu." << endl;
                return false;
        }
    }
}
 
 // User new login function
bool userlogout(){
    cout << "You have been logged out." << endl;
    currentUserUsername = "";
    return true;
}

  // user forgot password function
bool userforgotpassword(string department){
    user login;
    ifstream file("data/login/user.txt");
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
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

       
        ifstream originalFile("data/login/user.txt");
        if (!originalFile) {
            cout << "Error opening user file." << endl;
            return false;
        }

        stringstream updatedData;
        while (getline(originalFile, line)) {
            stringstream ss(line);
            getline(ss, storedUsername, '|');
            getline(ss, storedPassword, '|');
            getline(ss, storedDepartment);
            if (storedUsername == login.username && storedDepartment == login.department) {
                updatedData << storedUsername << "|" << login.password << "|" << storedDepartment << endl;
            } else {
                updatedData << storedUsername << "|" << storedPassword << "|" << storedDepartment << endl;
            }
        }
        originalFile.close();
        ofstream updatedFile("data/login/user.txt");
        if (!updatedFile) {
            cout << "Error opening user file for writing." << endl;
            return false;
        }
        updatedFile << updatedData.str();
        updatedFile.close();

        cout << "Password changed successfully!" << endl;
        return true;
    } else {
        cout << "Invalid username or old password." << endl;
        return false;
    }
}

 // user delete account function
bool userdeleteaccount(string department){
    user login;
    ifstream file("data/login/user.txt");
    if (!file) {
        cout << "Error opening file for reading." << endl;
        return false;
    }
    cout << "Enter username: ";
    getline(cin, login.username);
    cout << "Enter password: ";
    cin >> login.password;
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Ignore the newline character left in the buffer

    string storedUsername, storedPassword, storedDepartment;
    bool found = false;

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        getline(ss, storedUsername, '|');
        getline(ss, storedPassword, '|');
        getline(ss, storedDepartment);
        if (storedUsername == login.username && storedPassword == login.password && storedDepartment == department) {
            found = true;
            break;
        }
    }
    file.close();

    if (found) {
        ifstream originalFile("data/login/user.txt");
        if (!originalFile) {
            cout << "Error opening user file." << endl;
            return false;
        }

        stringstream updatedData;
        while (getline(originalFile, line)) {
            stringstream ss(line);
            getline(ss, storedUsername, '|');
            getline(ss, storedPassword, '|');
            getline(ss, storedDepartment);
            if (!(storedUsername == login.username && storedPassword == login.password && storedDepartment == department)) {
                updatedData << storedUsername << "|" << storedPassword << "|" << storedDepartment << endl;
            }
        }
        originalFile.close();
        ofstream updatedFile("data/login/user.txt");
        if (!updatedFile) {
            cout << "Error opening user file for writing." << endl;
            return false;
        }
        updatedFile << updatedData.str();
        updatedFile.close();

        cout << "Account deleted successfully!" << endl;
        return true;
    } else {
        cout << "Invalid username, password, or department." << endl;
        return false;
    }
}

  // Display user accounts in a department
bool displayuseraccounts(string department) {
    ifstream file("data/login/user.txt");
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
        getline(ss, storedDepartment);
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


bool staffnewlogin(string department, string role){
    staff login;
    cout << "Enter username: ";
    getline(cin, login.username);
    cout << "Enter password: ";
    cin >> login.password;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    login.role = role;
    login.department = department;
    ifstream accounts("data/login/staff.txt");
    string line, storedUsername, storedPassword, storedRole, storedDepartment;
    while (getline(accounts, line)) {
        stringstream ss(line);
        getline(ss, storedUsername, '|'); getline(ss, storedPassword, '|');
        getline(ss, storedRole, '|'); getline(ss, storedDepartment);
        if (storedUsername == login.username && storedDepartment == department) {
            cout << "That username already exists in this department." << endl;
            return false;
        }
    }
    accounts.close();
    ofstream file("data/login/staff.txt", ios::app);
    if (!file) {
        cout << "Error opening file for writing." << endl;
        return false;
    }
    file << login.username << "|" << login.password << "|" << login.role << "|" << login.department << endl;
    file.close();
    return true;
}


bool stafflogin(string department, string role){
    while (true) {
        staff login;
        ifstream file("data/login/staff.txt");
        if (!file) {
            cout << "Error opening file for reading." << endl;
            return false;
        }
        cout << "Enter username: ";
        getline(cin, login.username);
        cout << "Enter password: ";
        cin >> login.password;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        string storedUsername, storedPassword, storedRole, storedDepartment;
        bool found = false;
        string line;
        while (getline(file, line)) {
            stringstream ss(line);
            getline(ss, storedUsername, '|');
            getline(ss, storedPassword, '|');
            getline(ss, storedRole, '|');
            getline(ss, storedDepartment);
            if (storedUsername == login.username && storedPassword == login.password &&
                storedRole == role && storedDepartment == department) {
                found = true;
                break;
            }
        }
        file.close();

        if (found) {
            currentStaffUsername = login.username;
            cout << "Staff login successful!" << endl;
            return true;
        }

        cout << "Invalid username or password." << endl;
        cout << "1. Try again" << endl;
        cout << "2. Forgot password" << endl;
        cout << "3. Back" << endl;
        int choice;
        readChoice(choice);
        switch (choice) {
            case 1:
                break;
            case 2:
                staffforgotpassword(department, role);
                break;
            case 3:
                return false;
            default:
                cout << "Invalid choice. Returning to menu." << endl;
                return false;
        }
    }
}

bool staffforgotpassword(string department, string role){
    staff login;
    ifstream file("data/login/staff.txt");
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
        getline(ss, storedDepartment);
        if (storedUsername == login.username && storedRole == login.role && storedDepartment == login.department) {
            found = true;
            break;
        }
    }
    file.close();

    if (found) {
        cout << "Enter new password: ";
        cin >> login.password;
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Ignore the newline character left in the buffer

       
        ifstream originalFile("data/login/staff.txt");
        if (!originalFile) {
            cout << "Error opening staff file." << endl;
            return false;
        }

        stringstream updatedData;
        while (getline(originalFile, line)) {
            stringstream ss(line);
            getline(ss, storedUsername, '|');
            getline(ss, storedPassword, '|');
            getline(ss, storedRole, '|');
            getline(ss, storedDepartment);
            if (storedUsername == login.username && storedRole == login.role && storedDepartment == login.department) {
                updatedData << storedUsername << "|" << login.password << "|" << storedRole << "|" << storedDepartment << endl;
            } else {
                updatedData << storedUsername << "|" << storedPassword << "|" << storedRole << "|" << storedDepartment << endl;
            }
        }
        originalFile.close();
        ofstream updatedFile("data/login/staff.txt");
        if (!updatedFile) {
            cout << "Error opening staff file for writing." << endl;
            return false;
        }
        updatedFile << updatedData.str();
        updatedFile.close();

        cout << "Password changed successfully!" << endl;
        return true;
    } else {
        cout << "Invalid username or old password." << endl;
        return false;
    }
}

bool staffdeleteaccount(string department, string role){
    staff login;
    ifstream file("data/login/staff.txt");
    if (!file) {
        cout << "Error opening file for reading." << endl;
        return false;
    }
    cout << "Enter username: ";
    getline(cin, login.username);
    cout << "Enter password: ";
    cin >> login.password;
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Ignore the newline character left in the buffer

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
        getline(ss, storedDepartment);
        if (storedUsername == login.username && storedRole == login.role && storedDepartment == login.department && storedPassword == login.password) {
            found = true;
            break;
        }
    }
    file.close();

    if (found) {
        ifstream originalFile("data/login/staff.txt");
        if (!originalFile) {
            cout << "Error opening staff file." << endl;
            return false;
        }

        stringstream updatedData;
        while (getline(originalFile, line)) {
            stringstream ss(line);
            getline(ss, storedUsername, '|');
            getline(ss, storedPassword, '|');
            getline(ss, storedRole, '|');
            getline(ss, storedDepartment);
            if (!(storedUsername == login.username && storedPassword == login.password && storedRole == login.role && storedDepartment == login.department)) {
                updatedData << storedUsername << "|" << storedPassword << "|" << storedRole << "|" << storedDepartment << endl;
            }
        }
        originalFile.close();
        ofstream updatedFile("data/login/staff.txt");
        if (!updatedFile) {
            cout << "Error opening staff file for writing." << endl;
            return false;
        }
        updatedFile << updatedData.str();
        updatedFile.close();

        cout << "Staff account deleted successfully!" << endl;
        return true;
    } else {
        cout << "Invalid username, password, or department." << endl;
        return false;
    }
}


bool displaystaffaccounts(string department) {
    ifstream file("data/login/staff.txt");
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
        getline(ss, storedDepartment);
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
