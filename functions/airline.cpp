// Member name : Zunaira Anwar 
// Roll no     : BSSE-26005
// Module      : Nexus Airline
// Functions for Nexus Airline will written here

#include "../headers/airline.h"
#include "../headers/login.h"
#include "../headers/helperfunctions.h"
#include "../headers/bank.h"
#include <fstream>
#include <sstream>
#include <limits>

//Maximum Limits 
const int Max_Flights = 50;
const int Max_Passengers = 100;
const int Max_Tickets = 200;
const int Max_Seats = 20;

//Flight arrays 
int flightID[Max_Flights];
string flightSource[Max_Flights];
string flightDestination[Max_Flights];
int totalSeats[Max_Flights];
int availableSeats[Max_Flights];
float ticketFare[Max_Flights];

int flightCount = 0;

//Passenger Arrays 
int passengerID[Max_Passengers];
string passengerName[Max_Passengers];
string passengerPhone[Max_Passengers];
int passengerCount = 0;

//Ticket arrays
int ticketID[Max_Tickets];
int bookedPassengerID[Max_Tickets];
int bookedFlightID[Max_Tickets];
int bookedSeats[Max_Tickets];
float ticketAmount[Max_Tickets];
int ticketStatus[Max_Tickets];

int ticketCount = 0;

//2D array for seat booking 
//0 means empty seat
//1 means booked seat 

int seatmap[Max_Flights][Max_Seats]= {0};

//Helper Function
int findFlightIndex(int ID);
int findPassengerIndex(int ID);
bool saveAirlineData();
void loadAirlineData();

int readInt(string value)
{
    int number = 0;
    stringstream ss(value);
    ss >> number;
    return number;
}

float readFloat(string value)
{
    float number = 0;
    stringstream ss(value);
    ss >> number;
    return number;
}

bool hasPipe(string value)
{
    for (size_t i = 0; i < value.length(); i++)
        if (value[i] == '|') return true;
    return false;
}

bool saveAirlineData()
{
    ofstream flightFile("data/airline/flights.txt");
    ofstream passengerFile("data/airline/passengers.txt");
    ofstream ticketFile("data/airline/tickets.txt");
    if (!flightFile.is_open() || !passengerFile.is_open() || !ticketFile.is_open())
    {
        cout << "Unable to save airline data." << endl;
        return false;
    }
    for (int i = 0; i < flightCount; i++)
        flightFile << flightID[i] << "|" << flightSource[i] << "|" << flightDestination[i]
                   << "|" << totalSeats[i] << "|" << ticketFare[i] << endl;
    for (int i = 0; i < passengerCount; i++)
        passengerFile << passengerID[i] << "|" << passengerName[i] << "|" << passengerPhone[i] << endl;
    for (int i = 0; i < ticketCount; i++)
        ticketFile << ticketID[i] << "|" << bookedPassengerID[i] << "|" << bookedFlightID[i]
                   << "|" << bookedSeats[i] << "|" << ticketAmount[i] << "|" << ticketStatus[i] << endl;
    flightFile.close();
    passengerFile.close();
    ticketFile.close();
    return true;
}

void loadAirlineData()
{
    flightCount = 0;
    passengerCount = 0;
    ticketCount = 0;
    for (int i = 0; i < Max_Flights; i++)
        for (int j = 0; j < Max_Seats; j++) seatmap[i][j] = 0;

    ifstream flightFile("data/airline/flights.txt");
    string line;
    while (getline(flightFile, line) && flightCount < Max_Flights)
    {
        stringstream ss(line);
        string value;
        getline(ss, value, '|'); flightID[flightCount] = readInt(value);
        getline(ss, flightSource[flightCount], '|');
        getline(ss, flightDestination[flightCount], '|');
        getline(ss, value, '|'); totalSeats[flightCount] = readInt(value);
        getline(ss, value, '|'); ticketFare[flightCount] = readFloat(value);
        flightCount++;
    }

    ifstream passengerFile("data/airline/passengers.txt");
    while (getline(passengerFile, line) && passengerCount < Max_Passengers)
    {
        stringstream ss(line);
        string value;
        getline(ss, value, '|'); passengerID[passengerCount] = readInt(value);
        getline(ss, passengerName[passengerCount], '|');
        getline(ss, passengerPhone[passengerCount], '|');
        passengerCount++;
    }

    ifstream ticketFile("data/airline/tickets.txt");
    while (getline(ticketFile, line) && ticketCount < Max_Tickets)
    {
        stringstream ss(line);
        string value;
        getline(ss, value, '|'); ticketID[ticketCount] = readInt(value);
        getline(ss, value, '|'); bookedPassengerID[ticketCount] = readInt(value);
        getline(ss, value, '|'); bookedFlightID[ticketCount] = readInt(value);
        getline(ss, value, '|'); bookedSeats[ticketCount] = readInt(value);
        getline(ss, value, '|'); ticketAmount[ticketCount] = readFloat(value);
        getline(ss, value, '|'); ticketStatus[ticketCount] = readInt(value);
        ticketCount++;
    }

    for (int i = 0; i < flightCount; i++) availableSeats[i] = totalSeats[i];
    for (int i = 0; i < ticketCount; i++)
    {
        if (ticketStatus[i] == 1)
        {
            int index = findFlightIndex(bookedFlightID[i]);
            int seat = bookedSeats[i] - 1;
            if (index >= 0 && seat >= 0 && seat < totalSeats[index])
            {
                seatmap[index][seat] = 1;
                availableSeats[index]--;
            }
        }
    }
}


void airline()
{
    int choice;
    loadAirlineData();

    do {
        cout << "\n===================================" << endl;
        cout << "         Nexus Airline" << endl;
        cout << "===================================" << endl;
        cout << "1. Login as Chief Aviation Officer (CAO)" << endl;
        cout << "2. Login as Airline Staff" << endl;
        cout << "3. Back to Main Menu" << endl;
        readChoice(choice);

        switch (choice)
        {
            case 1:
            {
                string department = "Nexus Aviation System";
                string role = "Chief Aviation Officer (CAO)";

                if (stafflogin(department, role))
                {
                    clearScreen();
                    airlineadmin();
                }
                break;
            }

            case 2:
            {
                string department = "Nexus Airline";
                string role = "Airline_Staff";

                if (stafflogin(department, role))
                {
                    clearScreen();
                    airlineOperationsMenu(0);
                }
                break;
            }

            case 3:
                return;

            default:
                cout << "Invalid choice!" << endl;
        }

    } while (choice != 3);
}


void airlineadmin()
{
    int choice;

    do {
        cout << "\n===================================" << endl;
        cout << "       Nexus Airline Admin" << endl;
        cout << "===================================" << endl;
        cout << "1. New Staff Login" << endl;
        cout << "2. Delete Staff Login" << endl;
        cout << "3. Display Staff Login" << endl;
        cout << "4. Airline Operations" << endl;
        cout << "5. Back" << endl;
        readChoice(choice);

        switch (choice)
        {
            case 1:
            {
                string role = "Airline_Staff";
                string department = "Nexus Airline";

                staffnewlogin(department, role);
                break;
            }

            case 2:
            {
                string role = "Airline_Staff";
                string department = "Nexus Airline";

                staffdeleteaccount(department, role);
                break;
            }

            case 3:
            {
                string department = "Nexus Airline";

                displaystaffaccounts(department);
                break;
            }

            case 4:
                airlineOperationsMenu(1);
                break;

            case 5:
                return;

            default:
                cout << "Invalid choice!" << endl;
        }

    } while (choice != 5);
}
//Find Flight 
int findFlightIndex(int ID)
{
    for(int i = 0; i < flightCount; i++)
    {
        if(flightID[i]==ID)
        {
            return i;
        }
    }

    return -1;
}

//Find Passenger
int findPassengerIndex(int ID)
{
    for(int i = 0; i < passengerCount; i++)
    if(passengerID[i]== ID)
    {
        return i;
    }

    return -1;
}

//Main Airline Operation Menu 
void airlineOperationsMenu(int isCAO)
{
    int choice;
    do{
    cout<<"\n============ Airline Operations ==========="<<endl;
    cout<<"1. Flight Management"<<endl;
    cout<<"2. Passenger Management"<<endl;
    cout<<"3. Ticket Booking"<<endl;
    cout<<"4. Ticket Cancellation"<<endl;

    if(isCAO == 1)
    {
        cout<<"5. Revenue Report"<<endl;
    }

    cout<<"6. Back"<<endl;
    cout<<"Enter choice"<<endl;
    readChoice(choice);

    switch(choice)
    {
        case 1:
        {
            flightManagement();
            break;
        }
        case 2:
        {
            passengerManagement();
            break;
        }
        case 3:
        {
            ticketBooking();
            break;
        }
        case 4:
        {
            ticketCancellation();
            break;
        }
        case 5:
        {
            if(isCAO == 1)
            {
                revenueReports();
            }
            else
            {
                cout<<"Access Denied"<<endl;
            }
            break;
        }
        case 6:
        {
            cout<<"Returning to previous menu."<<endl;
            break;
        }
        default:
        {
            cout<<"Invalid choice!"<<endl;
        }
    }
    }while(choice != 6);
}
//Flight Management Menu 
void flightManagement()
{
    int choice;
    do
    {
        cout<<"\n=========== Flight Management=========="<<endl;
        cout<<"1. Add Flight"<<endl;
        cout<<"2. Display Flight"<<endl;
        cout<<"3. Search Flight by ID"<<endl;
        cout<<"4. Search Flight by Destination"<<endl;
        cout<<"5. Update Flight"<<endl;
        cout<<"6. Back"<<endl;
        cout<<"Enter your choice"<<endl;
        readChoice(choice);

        switch(choice)
        {
            case 1:
            {
                addFlight();
                break;
            }
            case 2:
            {
                displayFlights();
                break;
            }
            case 3:
            {
                int ID;
                cout<<"Enter Flight ID:"<<endl;
                readChoice(ID);
                searchFlight(ID);
                break;
            }
            case 4:
            {
                string destination;
                cout<<"Enter your Flight Destination"<<endl;
                getline(cin, destination);
                searchFlight(destination);
                break;
            }
            case 5:
            {
                updateFlight();
                break;
            }
            case 6:
            {
                break;
            }
            default:
            {
                cout<<"Invalid choice:"<<endl;
            }
        }
    } while (choice!=6);
    
}

//Add Flight

void addFlight()
{
    if (flightCount >= Max_Flights)
    {
        cout << "Flight limit reached!" << endl;
        return;
    }

    int ID;
    string source, destination;
    int seats;
    float fare;

    cout << "Enter Flight ID: ";
    readChoice(ID);
    if (ID <= 0)
    {
        cout << "Flight ID must be positive." << endl;
        return;
    }

    if (findFlightIndex(ID) != -1)
    {
        cout << "Flight ID already exists!" << endl;
        return;
    }

    cout << "Enter Source: ";
    getline(cin, source);

    cout << "Enter Destination: ";
    getline(cin, destination);
    if (source.empty() || destination.empty() || hasPipe(source) || hasPipe(destination))
    {
        cout << "Enter non-empty locations without the | character." << endl;
        return;
    }

    cout << "Enter Total Seats (Maximum 20): ";
    readChoice(seats);

    if (seats < 1 || seats > Max_Seats)
    {
        cout << "Invalid number of seats!" << endl;
        return;
    }

    cout << "Enter Ticket Fare: ";
    while (!(cin >> fare) || fare <= 0)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter a positive ticket fare: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    // Store data after validation
    flightID[flightCount] = ID;
    flightSource[flightCount] = source;
    flightDestination[flightCount] = destination;
    totalSeats[flightCount] = seats;
    availableSeats[flightCount] = seats;
    ticketFare[flightCount] = fare;

    for (int j = 0; j < Max_Seats; j++)
    {
        seatmap[flightCount][j] = 0;
    }

    flightCount++;
    if (!saveAirlineData())
    {
        flightCount--;
        cout << "Unable to save the new flight." << endl;
        return;
    }

    cout << "Flight added successfully!" << endl;
}



// Display Flights
void displayFlights()
{
    if(flightCount == 0)
    {
        cout<<"No Flights Available"<<endl;
        return;
    }
    for(int i = 0; i < flightCount; i++)
    {
        cout << "\nFlight ID: " << flightID[i] << endl;
        cout << "Source: " << flightSource[i] << endl;
        cout << "Destination: " << flightDestination[i] << endl;
        cout << "Total Seats: " << totalSeats[i] << endl;
        cout << "Available Seats: " << availableSeats[i] << endl;
        cout << "Ticket Fare: " << ticketFare[i] << endl;
    }
}

//Search Flight by ID
void searchFlight(int ID)
{
    int index = findFlightIndex(ID);

    if(index == -1)
    {
        cout<<"Flight not found!"<<endl;
    }
    else
    {
        cout << "Flight ID: " << flightID[index] << endl;
        cout << "Source: " << flightSource[index] << endl;
        cout << "Destination: " << flightDestination[index] << endl;
        cout << "Available Seats: " << availableSeats[index] << endl;
        cout << "Ticket Fare: " << ticketFare[index] << endl;
    }
}

//Function Overloading 
//Search Flight by Destination 
void searchFlight(string destination)
{
    int found = 0;

    for(int i = 0; i < flightCount; i++)
    {
        if(flightDestination[i] == destination)
        {
            cout << "\nFlight ID: " << flightID[i] << endl;
            cout << "Source: " << flightSource[i] << endl;
            cout << "Destination: " << flightDestination[i] << endl;
            cout << "Available Seats: " << availableSeats[i] << endl;
            cout << "Ticket Fare: " << ticketFare[i] << endl;

            found = 1;
        }
    }

    if(found == 0)
    {
        cout<<"No flight found for this destination"<<endl;
    }
}

//Update Flight 

void updateFlight()
{
    int ID;

    cout << "Enter Flight ID to update: ";
    readChoice(ID);

    int index = findFlightIndex(ID);

    if (index == -1)
    {
        cout << "Flight not found!" << endl;
        return;
    }

    string newSource, newDestination;
    float newFare;

    cout << "Enter New Source: ";
    getline(cin, newSource);

    cout << "Enter New Destination: ";
    getline(cin, newDestination);
    if (newSource.empty() || newDestination.empty() || hasPipe(newSource) || hasPipe(newDestination))
    {
        cout << "Enter non-empty locations without the | character." << endl;
        return;
    }

    cout << "Enter New Ticket Fare: ";
    while (!(cin >> newFare) || newFare <= 0)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter a positive ticket fare: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string oldSource = flightSource[index];
    string oldDestination = flightDestination[index];
    float oldFare = ticketFare[index];
    flightSource[index] = newSource;
    flightDestination[index] = newDestination;
    ticketFare[index] = newFare;

    if (!saveAirlineData())
    {
        flightSource[index] = oldSource;
        flightDestination[index] = oldDestination;
        ticketFare[index] = oldFare;
        cout << "Unable to save the flight update." << endl;
        return;
    }

    cout << "Flight updated successfully!" << endl;
}


//Passenger Managment Menu
void passengerManagement()
{
    int choice;
    do
    {
        cout<<"\n=========== Passenger Management ========"<<endl;
        cout<<"1. Register Passenger"<<endl;
        cout<<"2. Display Passenger"<<endl;
        cout<<"3. Search Passenger"<<endl;
        cout<<"4. Back"<<endl;
        cout<<"Enter your choice"<<endl;
        readChoice(choice);

        switch(choice)
        {
            case 1:
            {
                registerPassenger();
                break;
            }
            case 2:
            {
                displayPassengers();
                break;
            }
            case 3:
            {
                int ID;
                cout << "Enter Passenger ID: ";
                readChoice(ID);
                searchPassenger(ID);
                break;
            }
            case 4:
            {
                break;
            }
            default:
            {
                cout<<"Invalid choice"<<endl;
            }
        }
    } while (choice != 4);
    
}

// Register Passenger
void registerPassenger()
{
    if (passengerCount >= Max_Passengers)
    {
        cout << "Passenger limit reached!" << endl;
        return;
    }

    int ID;

    cout << "Enter Passenger ID: ";
    readChoice(ID);
    if (ID <= 0)
    {
        cout << "Passenger ID must be positive." << endl;
        return;
    }

    if (findPassengerIndex(ID) != -1)
    {
        cout << "Passenger ID already exists!" << endl;
        return;
    }

    passengerID[passengerCount] = ID;

    cout << "Enter Passenger Name: ";
    getline(cin, passengerName[passengerCount]);

    cout << "Enter Phone Number: ";
    getline(cin, passengerPhone[passengerCount]);
    if (passengerName[passengerCount].empty() || passengerPhone[passengerCount].empty() ||
        hasPipe(passengerName[passengerCount]) || hasPipe(passengerPhone[passengerCount]))
    {
        cout << "Enter a name and phone number without the | character." << endl;
        return;
    }

    passengerCount++;

    if (!saveAirlineData())
    {
        passengerCount--;
        cout << "Unable to save the passenger record." << endl;
        return;
    }

    cout << "Passenger registered successfully!" << endl;
}


// Display Passengers
void displayPassengers()
{
    if (passengerCount == 0)
    {
        cout << "No passengers registered!" << endl;
        return;
    }

    for (int i = 0; i < passengerCount; i++)
    {
        cout << "\nPassenger ID: " << passengerID[i] << endl;
        cout << "Name: " << passengerName[i] << endl;
        cout << "Phone: " << passengerPhone[i] << endl;
    }
}


// Search Passenger
void searchPassenger(int ID)
{
    int index = findPassengerIndex(ID);

    if (index == -1)
    {
        cout << "Passenger not found!" << endl;
    }
    else
    {
        cout << "Passenger ID: " << passengerID[index] << endl;
        cout << "Name: " << passengerName[index] << endl;
        cout << "Phone: " << passengerPhone[index] << endl;
    }
}


// Ticket Booking
void ticketBooking()
{
    if (ticketCount >= Max_Tickets)
    {
        cout << "Ticket limit reached!" << endl;
        return;
    }

    int pID, fID;

    cout << "Enter Passenger ID: ";
    readChoice(pID);

    int pIndex = findPassengerIndex(pID);

    if (pIndex == -1)
    {
        cout << "Passenger not found! Register passenger first." << endl;
        return;
    }

    cout << "Enter Flight ID: ";
    readChoice(fID);

    int fIndex = findFlightIndex(fID);

    if (fIndex == -1)
    {
        cout << "Flight not found!" << endl;
        return;
    }

    if (availableSeats[fIndex] <= 0)
    {
        cout << "No seats available!" << endl;
        return;
    }

    int seatNumber = -1;

    for (int j = 0; j < totalSeats[fIndex]; j++)
    {
        if (seatmap[fIndex][j] == 0)
        {
            seatNumber = j + 1;
            seatmap[fIndex][j] = 1;
            break;
        }
    }

    if (seatNumber == -1)
    {
        cout << "No seat available!" << endl;
        return;
    }

    ticketID[ticketCount] = 1001 + ticketCount;
    bookedPassengerID[ticketCount] = pID;
    bookedFlightID[ticketCount] = fID;
    bookedSeats[ticketCount] = seatNumber;
    ticketAmount[ticketCount] = ticketFare[fIndex];
    ticketStatus[ticketCount] = 1;

    availableSeats[fIndex]--;

    ticketCount++;
    if (!saveAirlineData())
    {
        ticketCount--;
        seatmap[fIndex][seatNumber - 1] = 0;
        availableSeats[fIndex]++;
        cout << "Unable to save the ticket booking." << endl;
        return;
    }
    if (!recordAirlineTicketPayment(ticketAmount[ticketCount - 1], ticketID[ticketCount - 1], false))
    {
        ticketCount--;
        seatmap[fIndex][seatNumber - 1] = 0;
        availableSeats[fIndex]++;
        if (!saveAirlineData())
            cout << "Warning: unable to restore the ticket data after the bank failure." << endl;
        cout << "Unable to record ticket revenue in the bank. Booking cancelled." << endl;
        return;
    }

    cout << "\nTicket booked successfully!" << endl;
    cout << "Ticket ID: " << ticketID[ticketCount - 1] << endl;
    cout << "Passenger Name: " << passengerName[pIndex] << endl;
    cout << "Flight ID: " << fID << endl;
    cout << "Seat Number: " << seatNumber << endl;
    cout << "Ticket Amount: " << ticketAmount[ticketCount - 1] << endl;
}


// Ticket Cancellation
void ticketCancellation()
{
    int ID;

    cout << "Enter Ticket ID: ";
    readChoice(ID);

    int found = 0;

    for (int i = 0; i < ticketCount; i++)
    {
        if (ticketID[i] == ID && ticketStatus[i] == 1)
        {
            int fIndex = findFlightIndex(bookedFlightID[i]);
            ticketStatus[i] = 0;
            if (fIndex != -1)
            {
                seatmap[fIndex][bookedSeats[i] - 1] = 0;
                availableSeats[fIndex]++;
            }

            if (!saveAirlineData())
            {
                ticketStatus[i] = 1;
                if (fIndex != -1)
                {
                    seatmap[fIndex][bookedSeats[i] - 1] = 1;
                    availableSeats[fIndex]--;
                }
                cout << "Unable to save ticket cancellation. No refund was issued." << endl;
                return;
            }

            if (!recordAirlineTicketPayment(ticketAmount[i], ticketID[i], true))
            {
                ticketStatus[i] = 1;
                if (fIndex != -1)
                {
                    seatmap[fIndex][bookedSeats[i] - 1] = 1;
                    availableSeats[fIndex]--;
                }
                if (!saveAirlineData())
                    cout << "Warning: unable to restore the ticket after the refund failed." << endl;
                cout << "Unable to process the ticket refund. Cancellation failed." << endl;
                return;
            }

            cout << "Ticket cancelled successfully!" << endl;
            found = 1;
            break;
        }
    }

    if (found == 0)
    {
        cout << "Active ticket not found!" << endl;
    }
}


// Recursive Function for Revenue
float calculateRevenue(int index)
{
    if (index == ticketCount)
    {
        return 0;
    }

    if (ticketStatus[index] == 1)
    {
        return ticketAmount[index] + calculateRevenue(index + 1);
    }
    else
    {
        return calculateRevenue(index + 1);
    }
}


// Revenue Reports
void revenueReports()
{
    cout << "\n========== Revenue Report ==========" << endl;

    int activeTickets = 0;

    for (int i = 0; i < ticketCount; i++)
    {
        if (ticketStatus[i] == 1)
        {
            activeTickets++;
        }
    }

    cout << "Total Tickets Booked: " << ticketCount << endl;
    cout << "Active Tickets: " << activeTickets << endl;
    cout << "Cancelled Tickets: " << ticketCount - activeTickets << endl;
    cout << "Total Revenue: " << calculateRevenue(0) << endl;
}
