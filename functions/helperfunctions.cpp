 #include "../headers/helperfunctions.h"


void clearScreen() {
    // Clear the console screen
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void pauseScreen() {
    // Pause the console screen
    cout << "Press Enter to continue...";
    cin.ignore( numeric_limits<streamsize>::max(), '\n');
    cin.get();
}