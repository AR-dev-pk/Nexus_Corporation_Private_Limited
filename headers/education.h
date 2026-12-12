#pragma once

// Member name : Jahanziab Ather
// Roll no : BSSE-26026
// module : Nexus Educational System 
// Functions declarations for education.cpp file
#include <string>
using namespace std;

// Principal / Coordinator functions
void assignClassTeacher();
void viewAllClasses();
void viewTeacherAssignments();

void createTimetable();
void viewClassTimetable();
void updateTimetable();

// Class Teacher functions
void markAttendance(int classNumber);
void viewAttendance(int classNumber);
void addStudentMarks(int classNumber);
void viewStudentGrades(int classNumber);

// Registration Office functions
void registerStudent();
void viewRegisteredStudents();
void searchStudent();

// Accounts Office functions
void calculateTotalRevenue();
void setClassFees();
void viewClassFees();
void recordStudentPayment();
void requestScholarship();
void viewScholarshipRequests();

// Student Portal functions
void viewMyFeeStatus(int studentID);
void viewMyAttendance(int studentID);
void viewMyGrades(int studentID);
void studentPortal();

// Menus
void principalmenu();
void coordinatormenu();
void classTeacherMenu(int classNumber);
void registrationOfficeMenu();
void accountsOfficeMenu();
void educationAdminMenu();

// Main Education module function
void education();
