#pragma once

// Member name : Zunaira Anwar 
// Roll no     : BSSE-26005
// module      : Nexus Airline
// Functions declarations for airline.cpp file

#include <iostream>
#include <string>
using namespace std;

//Main Functions 
void airline();
void airlineadmin();

//Main airline operations 
void airlineOperationsMenu(int isCAO);

//Flight Management
void flightManagement();
void addFlight();
void displayFlights();
void searchFlight(int id);
void searchFlight(string destination);
void updateFlight();

//Passenger Management 
void passengerManagement();
void registerPassenger();
void displayPassengers();
void searchPassenger(int id);

//Ticket Management 
void ticketBooking();
void ticketCancellation();

//Revenue Reports 
void revenueReports();
float calculateRevenue(int index);
