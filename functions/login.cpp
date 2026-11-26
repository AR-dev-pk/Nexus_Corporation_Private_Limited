
#include "../headers/login.h"

bool usernewlogin(string department){
    user login;
    ofstream file("data/user.txt", ios::app);
    if (!file) {
        cout << "Error opening file for writing." << endl;
        return false;
    }
    cout << "Enter username: ";
    cin >> login.username;
    cout << "Enter password: ";
    cin >> login.password;
    login.department = department;
    file << login.username << " " << login.password << " " << login.department << endl;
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
    cin >> login.username;
    cout << "Enter password: ";
    cin >> login.password;
    
    login.department = department;

    string storedUsername, storedPassword, storedDepartment;
    bool found = false;
    while (file >> storedUsername >> storedPassword >> storedDepartment) {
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

bool userforgotpassword(){
    user login;
    ifstream file("data/user.txt");
    if (!file) {
        cout << "Error opening file for reading." << endl;
        return false;
    }
    cout << "Enter username: ";
    cin >> login.username;

    string storedUsername, storedPassword, storedDepartment;
    bool found = false;
    while (file >> storedUsername >> storedPassword >> storedDepartment ) {
        if (storedUsername == login.username) {
            found = true;
            break;
        }
    }
    file.close();

    if (found) {
        cout << "Your password is: " << storedPassword << endl;
        return true;
       
    } else {
        cout << "Username not found." << endl;
        return false;
    
    }
}

bool userchangepassword(){
    user login;
    ifstream file("data/user.txt");
    if (!file) {
        cout << "Error opening file for reading." << endl;
        return false;
    }
    cout << "Enter username: ";
    cin >> login.username;
    cout << "Enter old password: ";
    cin >> login.password;

    string storedUsername, storedPassword, storedDepartment;
    bool found = false;
    while (file >> storedUsername >> storedPassword >> storedDepartment) {
        if (storedUsername == login.username && storedPassword == login.password) {
            found = true;
            break;
        }
    }
    file.close();

    if (found) {
        cout << "Enter new password: ";
        cin >> login.password;

       
        ofstream tempFile("data/temp.txt");
        ifstream originalFile("data/user.txt");
        while (originalFile >> storedUsername >> storedPassword >> storedDepartment) {
            if (storedUsername == login.username) {
                tempFile << storedUsername << " " << login.password << " " << storedDepartment << endl;
            } else {
                tempFile << storedUsername << " " << storedPassword << " " << storedDepartment << endl;
            }
        }
        originalFile.close();
        tempFile.close();

        
        remove("data/user.txt");
        rename("data/temp.txt", "data/user.txt");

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
    cin >> login.username;
    cout << "Enter password: ";
    cin >> login.password;

    string storedUsername, storedPassword, storedDepartment;
    bool found = false;
    while (file >> storedUsername >> storedPassword >> storedDepartment) {
        if (storedUsername == login.username && storedPassword == login.password && storedDepartment == department) {
            found = true;
            break;
        }
    }
    file.close();

    if (found) {
        ofstream tempFile("data/temp.txt");
        ifstream originalFile("data/user.txt");
        while (originalFile >> storedUsername >> storedPassword >> storedDepartment) {
            if (!(storedUsername == login.username && storedPassword == login.password && storedDepartment == department)) {
                tempFile << storedUsername << " " << storedPassword << " " << storedDepartment << endl;
            }
        }
        originalFile.close();
        tempFile.close();

        
        remove("data/user.txt");
        rename("data/temp.txt", "data/user.txt");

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
    while (file >> storedUsername >> storedPassword >> storedDepartment) {
        if (storedDepartment == department) {
            cout << "Username: " << storedUsername << ", Password: " << storedPassword << endl;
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
    cin >> login.username;
    cout << "Enter password: ";
    cin >> login.password;
    login.role = role;
    login.department = department;
    file << login.username << " " << login.password << " " << login.role << " " << login.department << endl;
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
    cin >> login.username;
    cout << "Enter password: ";
    cin >> login.password;
    login.role = role;
    login.department = department;

    string storedUsername, storedPassword, storedRole, storedDepartment;
    bool found = false;
    while (file >> storedUsername >> storedPassword >> storedRole >> storedDepartment) {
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
    cin >> login.username;

    string storedUsername, storedPassword, storedRole, storedDepartment;
    bool found = false;
    while (file >> storedUsername >> storedPassword >> storedRole >> storedDepartment) {
        if (storedUsername == login.username && storedRole == role && storedDepartment == department) {
            found = true;
            break;
        }
    }
    file.close();

    if (found) {
        cout << "Your password is: " << storedPassword << endl;
        return true;
    } else {
        cout << "Username not found." << endl;
        return false;
    }
}

bool staffchangepassword(string department, string role){
    staff login;
    ifstream file("data/staff.txt");
    if (!file) {
        cout << "Error opening file for reading." << endl;
        return false;
    }
    cout << "Enter username: ";
    cin >> login.username;
    cout << "Enter old password: ";
    cin >> login.password;
    login.department = department;
    login.role = role;

    string storedUsername, storedPassword, storedRole, storedDepartment;
    bool found = false;
    while (file >> storedUsername >> storedPassword >> storedRole >> storedDepartment) {
        if (storedUsername == login.username && storedPassword == login.password && storedRole == login.role && storedDepartment == login.department) {
            found = true;
            break;
        }
    }
    file.close();

    if (found) {
        cout << "Enter new password: ";
        cin >> login.password;

       
        ofstream tempFile("data/temp.txt");
        ifstream originalFile("data/staff.txt");
        while (originalFile >> storedUsername >> storedPassword >> storedRole >> storedDepartment) {
            if (storedUsername == login.username && storedRole == login.role && storedDepartment == login.department) {
                tempFile << storedUsername << " " << login.password << " " << storedRole << " " << storedDepartment << endl;
            } else {
                tempFile << storedUsername << " " << storedPassword << " " << storedRole << " " << storedDepartment << endl;
            }
        }
        originalFile.close();
        tempFile.close();

        
        remove("data/staff.txt");
        rename("data/temp.txt", "data/staff.txt");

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
    cin >> login.username;
    login.department = department;
    login.role = role;

    string storedUsername, storedPassword, storedRole, storedDepartment;
    bool found = false;
    while (file >> storedUsername >> storedPassword >> storedRole >> storedDepartment) {
        if (storedUsername == login.username && storedRole == login.role && storedDepartment == login.department) {
            found = true;
            break;
        }
    }
    file.close();

    if (found) {
        ofstream tempFile("data/temp.txt");
        ifstream originalFile("data/staff.txt");
        while (originalFile >> storedUsername >> storedPassword >> storedRole >> storedDepartment) {
            if (!(storedUsername == login.username && storedPassword == login.password && storedRole == login.role && storedDepartment == login.department)) {
                tempFile << storedUsername << " " << storedPassword << " " << storedRole << " " << storedDepartment << endl;
            }
        }
        originalFile.close();
        tempFile.close();

        
        remove("data/staff.txt");
        rename("data/temp.txt", "data/staff.txt");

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
    while (file >> storedUsername >> storedPassword >> storedRole >> storedDepartment) {
        if (storedDepartment == department) {
            cout << "Username: " << storedUsername << ", Password: " << storedPassword << ", Role: " << storedRole << endl;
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

