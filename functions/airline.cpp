// Member name : Zunaira Anwar 
// Roll no     : BSSE-26005
// Module      : Nexus Airline
// Functions for Nexus Airline will written here

#include "../headers/airline.h"
#include "../headers/login.h"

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


void airline()
{
    int choice;

    do {
        cout << "\n===================================" << endl;
        cout << "         Nexus Airline" << endl;
        cout << "===================================" << endl;
        cout << "1. Login as Chief Aviation Officer (CAO)" << endl;
        cout << "2. Login as Airline Staff" << endl;
        cout << "3. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
            {
                string department = "Nexus Airline";
                string role = "Chief_Aviation_Officer (CAO)";

                if (stafflogin(department, role))
                {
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
                    airlineOperationsMenu(0);
                }
                break;
            }

            case 3:
                cout << "Exiting Nexus Airline." << endl;
                break;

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
        cout << "Enter your choice: ";
        cin >> choice;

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
                cout << "Going back to the main menu." << endl;
                break;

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
    cin>>choice; 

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
        cin>>choice;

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
                cin>>ID;
                searchFlight(ID);
                break;
            }
            case 4:
            {
                string destination;
                cout<<"Enter your Flight Destination"<<endl;
                cin>>destination;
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
    cin >> ID;

    if (findFlightIndex(ID) != -1)
    {
        cout << "Flight ID already exists!" << endl;
        return;
    }

    cout << "Enter Source: ";
    cin >> source;

    cout << "Enter Destination: ";
    cin >> destination;

    cout << "Enter Total Seats (Maximum 20): ";
    cin >> seats;

    if (seats < 1 || seats > Max_Seats)
    {
        cout << "Invalid number of seats!" << endl;
        return;
    }

    cout << "Enter Ticket Fare: ";
    cin >> fare;

    if (fare <= 0)
    {
        cout << "Invalid ticket fare!" << endl;
        return;
    }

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
    cin >> ID;

    int index = findFlightIndex(ID);

    if (index == -1)
    {
        cout << "Flight not found!" << endl;
        return;
    }

    string newSource, newDestination;
    float newFare;

    cout << "Enter New Source: ";
    cin >> newSource;

    cout << "Enter New Destination: ";
    cin >> newDestination;

    cout << "Enter New Ticket Fare: ";
    cin >> newFare;

    if (newFare <= 0)
    {
        cout << "Invalid fare! Flight not updated." << endl;
        return;
    }

    flightSource[index] = newSource;
    flightDestination[index] = newDestination;
    ticketFare[index] = newFare;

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
        cin>>choice;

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
                cin >> ID;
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
    cin >> ID;

    if (findPassengerIndex(ID) != -1)
    {
        cout << "Passenger ID already exists!" << endl;
        return;
    }

    passengerID[passengerCount] = ID;

    cout << "Enter Passenger Name (one word): ";
    cin >> passengerName[passengerCount];

    cout << "Enter Phone Number: ";
    cin >> passengerPhone[passengerCount];

    passengerCount++;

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
    cin >> pID;

    int pIndex = findPassengerIndex(pID);

    if (pIndex == -1)
    {
        cout << "Passenger not found! Register passenger first." << endl;
        return;
    }

    cout << "Enter Flight ID: ";
    cin >> fID;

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

    cout << "\nTicket booked successfully!" << endl;
    cout << "Ticket ID: " << ticketID[ticketCount] << endl;
    cout << "Passenger Name: " << passengerName[pIndex] << endl;
    cout << "Flight ID: " << fID << endl;
    cout << "Seat Number: " << seatNumber << endl;
    cout << "Ticket Amount: " << ticketAmount[ticketCount] << endl;

    ticketCount++;
}


// Ticket Cancellation
void ticketCancellation()
{
    int ID;

    cout << "Enter Ticket ID: ";
    cin >> ID;

    int found = 0;

    for (int i = 0; i < ticketCount; i++)
    {
        if (ticketID[i] == ID && ticketStatus[i] == 1)
        {
            int fIndex = findFlightIndex(bookedFlightID[i]);

            if (fIndex != -1)
            {
                seatmap[fIndex][bookedSeats[i] - 1] = 0;
                availableSeats[fIndex]++;
            }

            ticketStatus[i] = 0;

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