// member : Abdul Rehman
// Roll no : Bsse-26001
// This will be main file file for integration and starting program


#include "headers/login.h"

int main() {
     string department = "Department";
     string role = "Role";
     staffnewlogin(department, role);  // Call the staffnewlogin function with department and role

     department = "Nexus Hospitals";
     role = "Chief_Medical_Officer (CMO)";
    staffnewlogin(department, role);  

     department = "Nexus Bank";
     role = "Chief_Financial_Officer (CFO)";
    staffnewlogin(department, role);

    department = "Nexus Educational System";
    role = "Chief_Educational_Officer (CEdO)";
    staffnewlogin(department, role);

    department = "Nexus Airlines";
    role = "Chief_Aviation_Officer (CAO)";
    staffnewlogin(department, role);

    department = "Nexus Hq";
    role = "Chief_Executive_officer (CEO)";
    staffnewlogin(department, role);
    return 0;
}