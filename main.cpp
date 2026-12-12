// member : Abdul Rehman
// Roll no : Bsse-26001
// This will be main file file for integration and starting program


#include "headers/login.h"
#include "headers/hq.h"
#include "headers/helperfunctions.h"
#include "headers/hospital.h"
#include "headers/education.h"
#include "headers/welfarefund.h"
#include "headers/airline.h"
#include "headers/bank.h"

int main() {
    int choice;
    while (true) {
        clearScreen();
        cout << "===================================" << endl;
        cout << "       NEXUS CORPORATION" << endl;
        cout << "===================================" << endl;
        cout << "1. Headquarters / Executive Login" << endl;
        cout << "2. HQ Account Office" << endl;
        cout << "3. Hospital" << endl;
        cout << "4. Education" << endl;
        cout << "5. Welfare Fund" << endl;
        cout << "6. Airline" << endl;
        cout << "7. Bank" << endl;
        cout << "8. Exit" << endl;
        cout << "Choose a module: ";
        readChoice(choice);

        if (choice >= 1 && choice <= 7) clearScreen();
        switch (choice) {
            case 1:
                hq();
                break;
            case 2:
                accountOfficeLogin();
                break;
            case 3:
                hospital();
                break;
            case 4:
                education();
                break;
            case 5:
                welfareFundManagement();
                break;
            case 6:
                airline();
                break;
            case 7:
                bankMenu();
                break;
            case 8:
                return 0;
            default:
                cout << "Invalid choice." << endl;
                pauseScreen();
        }

}
}
