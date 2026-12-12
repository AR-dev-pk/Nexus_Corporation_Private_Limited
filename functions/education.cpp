// Member name : Jahanziab Ather
// Roll no     : BSSE-26026
// Module      : Nexus Eduational System
// Functions for Nexus Educational System will written here

#include "../headers/education.h"
#include "../headers/login.h"
#include "../headers/helperfunctions.h"
#include "../headers/bank.h"
#include "../headers/welfarefund.h"
#include <fstream>
#include <sstream>
#include <limits>
using namespace std;
void assignClassTeacher()//cordinator function to assign class teacher
{
    int classNumber;
    string teacherName;

    cout << "\n===== ASSIGN CLASS TEACHER =====" << endl;

    cout << "Enter Class Number (1-10): ";
    readChoice(classNumber);

    if (classNumber < 1 || classNumber > 10)
    {
        cout << "Invalid Class Number!" << endl;
        return;
    }

    cout << "Enter Teacher Username: ";
    getline(cin, teacherName);

    ifstream staffFile("data/login/staff.txt");
    string line, username, password, role, department;
    bool teacherFound = false;
    while (getline(staffFile, line))
    {
        stringstream ss(line);
        getline(ss, username, '|');
        getline(ss, password, '|');
        getline(ss, role, '|');
        getline(ss, department, '|');
        if (username == teacherName && role == "Teacher" && department == "Nexus Educational System")
            teacherFound = true;
    }
    staffFile.close();
    if (!teacherFound)
    {
        cout << "Teacher account not found." << endl;
        return;
    }

    ifstream oldFile("data/education/teachers.txt");
    stringstream updatedData;

    int oldClass;
    string oldTeacher;
    while (oldFile >> oldClass)
    {
        oldFile.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(oldFile, oldTeacher);
        if (oldClass != classNumber)
            updatedData << oldClass << endl << oldTeacher << endl;
    }
    updatedData << classNumber << endl << teacherName << endl;
    oldFile.close();
    ofstream outputFile("data/education/teachers.txt");
    if (!outputFile)
    {
        cout << "File could not be opened!" << endl;
        return;
    }
    outputFile << updatedData.str();
    outputFile.close();

    cout << "\nClass Teacher Assigned Successfully!" << endl;
}
void viewAllClasses()
{
    cout << "\n===== ALL 10 CLASSES =====" << endl;

    for (int i = 1; i <= 10; i++)
    {
        cout << "Class " << i << endl;// Display class number
    }
}
void viewTeacherAssignments()//cordinator and principal function to view teacher assignments
{
    int classNumber;
    string teacherName;

    ifstream file("data/education/teachers.txt");

    if (!file)
    {
        cout << "No teacher records found!" << endl;
        return;
    }

    cout << "\n===== TEACHER ASSIGNMENTS =====" << endl;

    while (file >> classNumber)// Read class number from the file
    {
        file.ignore();
        getline(file, teacherName);// Read teacher name from the file

        cout << "Class: " << classNumber << endl;
        cout << "Teacher: " << teacherName << endl;
        cout << "------------------------" << endl;
    }

    file.close();
}

void educationAdminMenu()
{
    int choice;
    while (true) {
        cout << "\n===== EDUCATION ADMIN MENU =====" << endl;
        cout << "1. Create education staff account" << endl;
        cout << "2. View education staff accounts" << endl;
        cout << "3. Logout" << endl;
        readChoice(choice);

        switch (choice) {
            case 1: {
                cout << "1. Principal" << endl;
                cout << "2. Coordinator" << endl;
                cout << "3. Teacher" << endl;
                cout << "4. Registration Office" << endl;
                cout << "5. Accounts Office" << endl;
                int roleChoice;
                readChoice(roleChoice);
                switch (roleChoice) {
                    case 1: staffnewlogin("Nexus Educational System", "Principal"); break;
                    case 2: staffnewlogin("Nexus Educational System", "Coordinator"); break;
                    case 3: staffnewlogin("Nexus Educational System", "Teacher"); break;
                    case 4: staffnewlogin("Nexus Educational System", "Registration Office"); break;
                    case 5: staffnewlogin("Nexus Educational System", "Accounts Office"); break;
                    default: cout << "Invalid choice." << endl;
                }
                break;
            }
            case 2:
                displaystaffaccounts("Nexus Educational System");
                break;
            case 3:
                return;
            default:
                cout << "Invalid choice." << endl;
        }
        pauseScreen();
        clearScreen();
    }
}
//cordinator function to save timetable in file
void createTimetable()
{
    int classNumber, dayChoice;
    int subjectChoice;
    int selectedSubjects[7];

    string day;
    string subjects[7];

    cout << "\n===== CREATE CLASS TIMETABLE =====" << endl;

    // Select Class
    cout << "Enter Class Number (1-10): ";
    readChoice(classNumber);

    if (classNumber < 1 || classNumber > 10)
    {
        cout << "Invalid Class Number!" << endl;
        return;
    }

    // Select Day
    cout << "\n===== SELECT DAY =====" << endl;// Display day options
    cout << "1. Monday" << endl;
    cout << "2. Tuesday" << endl;
    cout << "3. Wednesday" << endl;
    cout << "4. Thursday" << endl;
    cout << "5. Friday" << endl;

    cout << "Enter Day Choice: ";
    readChoice(dayChoice);

    switch (dayChoice)
    {
        case 1: day = "Monday"; break;
        case 2: day = "Tuesday"; break;
        case 3: day = "Wednesday"; break;
        case 4: day = "Thursday"; break;
        case 5: day = "Friday"; break;

        default:
            cout << "Invalid Day Choice!" << endl;
            return;
    }

    // Subjects for Classes 1-8
    if (classNumber <= 8)
    {
        subjects[0] = "English";
        subjects[1] = "Mathematics";
        subjects[2] = "Computer Science";
        subjects[3] = "Islamic Studies";
        subjects[4] = "Urdu";
        subjects[5] = "Science";
        subjects[6] = "Social Studies";
    }
    else
    {
        // Subjects for Classes 9-10
        subjects[0] = "English";
        subjects[1] = "Mathematics";
        subjects[2] = "Computer Science";
        subjects[3] = "Islamic Studies";
        subjects[4] = "Urdu";
        subjects[5] = "Physics";
        subjects[6] = "Pakistan Studies";
    }

    // Display Available Subjects
    cout << "\n===== AVAILABLE SUBJECTS =====" << endl;

    for (int i = 0; i < 7; i++)
    {
        cout << i + 1 << ". " << subjects[i] << endl;
    }

    // Select Subjects for 7 Lectures
    for (int i = 0; i < 7; i++)
    {
        cout << "\nSelect Subject for Lecture "
             << i + 1 << " (1-7): ";

        readChoice(subjectChoice);// Get subject choice from user

        if (subjectChoice < 1 || subjectChoice > 7)
        {
            cout << "Invalid choice! Please enter again." << endl;
            i--;
            continue;
        }

        selectedSubjects[i] = subjectChoice;
    }

    // Save Timetable in File
    
    // Replace an existing timetable for the same class and day instead of duplicating it.
    string existingBlock;
    ifstream oldTimetable("data/education/timetable.txt");
    stringstream retained;
    while (getline(oldTimetable, existingBlock)) {
        int oldClass = 0; try { oldClass = stoi(existingBlock); } catch (...) { retained << existingBlock << endl; continue; }
        string oldDay; if (!getline(oldTimetable, oldDay)) break;
        string oldSubjects[7]; bool complete = true;
        for (int j = 0; j < 7; ++j) if (!getline(oldTimetable, oldSubjects[j])) { complete = false; break; }
        if (!complete) break;
        if (oldClass != classNumber || oldDay != day) {
            retained << oldClass << endl << oldDay << endl;
            for (int j = 0; j < 7; ++j) retained << oldSubjects[j] << endl;
        }
    }
    oldTimetable.close();
    retained << classNumber << endl << day << endl;
    for (int i = 0; i < 7; i++) retained << subjects[selectedSubjects[i] - 1] << endl;
    ofstream file("data/education/timetable.txt");
    if (!file) { cout << "File could not be opened!" << endl; return; }
    file << retained.str();
    file.close();

    // Fixed Lecture Timings
    string times[7] = {
        "08:00 - 08:40",
        "08:40 - 09:20",
        "09:20 - 10:00",
        "10:30 - 11:10",
        "11:10 - 11:50",
        "11:50 - 12:30",
        "12:30 - 01:10"
    };

    // Display Timetable
    cout << "\n===== TIMETABLE CREATED =====" << endl;
    cout << "Class: " << classNumber << endl;// Display class number
    cout << "Day: " << day << endl;

    for (int i = 0; i < 7; i++)
    {
        cout << "Lecture " << i + 1 << ": "
             << times[i] << " | "
             << subjects[selectedSubjects[i] - 1]// Display lecture timing and subject
             << endl;

        if (i == 2)
        {
            cout << "\n*** BREAK (10:00 - 10:30) ***\n" << endl;// Display break time after 3rd lecture
        }
    }

    cout << "\nTimetable Saved Successfully!" << endl;
}
void viewClassTimetable()//cordinator function to view timetable
{
    int classNumber, savedClass;
    string savedDay, subjects[7];// Array to store subjects for 7 lectures

    cout << "Enter Class Number (1-10): ";
    readChoice(classNumber);

    if (classNumber < 1 || classNumber > 10)
    {
        cout << "Invalid Class Number!" << endl;
        return;
    }

    ifstream file("data/education/timetable.txt");// Open file in read mode

    if (!file)
    {
        cout << "File not found!" << endl;
        return;
    }

    bool found = false;

    while (file >> savedClass)
    {
        file.ignore();
        getline(file, savedDay);// Read day from the file

        for (int i = 0; i < 7; i++)
        {
            getline(file, subjects[i]);
        }

        if (savedClass == classNumber)// Check if the class number matches the input
        {
            found = true;

            cout << "\nDay: " << savedDay << endl;// Display day of the timetable

            for (int i = 0; i < 7; i++)
            {
                if (i == 3)
                {
                    cout << "10:00 - 10:30 BREAK" << endl;
                }

                cout << "Lecture " << i + 1
                     << ": " << subjects[i] << endl;// Display lecture number and subject
            }

            cout << "----------------------" << endl;
        }
    }

    file.close();

    if (!found)
    {
        cout << "No Timetable Found!" << endl;
    }
}

void updateTimetable()
{
    int classNumber, dayChoice;
    int subjectChoice;
    int selectedSubjects[7];

    string day;
    string subjects[7];

    cout << "\n===== UPDATE CLASS TIMETABLE =====" << endl;

    // Select Class
    cout << "Enter Class Number (1-10): ";
    readChoice(classNumber);

    if (classNumber < 1 || classNumber > 10)
    {
        cout << "Invalid Class Number!" << endl;
        return;
    }

    // Select Day
    cout << "\n===== SELECT DAY =====" << endl;
    cout << "1. Monday" << endl;
    cout << "2. Tuesday" << endl;
    cout << "3. Wednesday" << endl;
    cout << "4. Thursday" << endl;
    cout << "5. Friday" << endl;

    cout << "Enter Day Choice: ";
    readChoice(dayChoice);

    switch (dayChoice)
    {
        case 1: day = "Monday"; break;
        case 2: day = "Tuesday"; break;
        case 3: day = "Wednesday"; break;
        case 4: day = "Thursday"; break;
        case 5: day = "Friday"; break;

        default:
            cout << "Invalid Day Choice!" << endl;
            return;
    }

    // Subjects for Classes 1-8
    if (classNumber <= 8)
    {
        subjects[0] = "English";
        subjects[1] = "Mathematics";
        subjects[2] = "Computer Science";
        subjects[3] = "Islamic Studies";
        subjects[4] = "Urdu";
        subjects[5] = "Science";
        subjects[6] = "Social Studies";
    }
    else
    {
        // Subjects for Classes 9-10
        subjects[0] = "English";
        subjects[1] = "Mathematics";
        subjects[2] = "Computer Science";
        subjects[3] = "Islamic Studies";
        subjects[4] = "Urdu";
        subjects[5] = "Physics";
        subjects[6] = "Pakistan Studies";
    }

    // Select New Subjects
    cout << "\n===== AVAILABLE SUBJECTS =====" << endl;

    for (int i = 0; i < 7; i++)
    {
        cout << i + 1 << ". " << subjects[i] << endl;
    }

    for (int i = 0; i < 7; i++)
    {
        cout << "\nSelect Subject for Lecture "
             << i + 1 << " (1-7): ";

        readChoice(subjectChoice);

        if (subjectChoice < 1 || subjectChoice > 7)
        {
            cout << "Invalid choice! Please enter again." << endl;
            i--;
            continue;
        }

        selectedSubjects[i] = subjectChoice;
    }

    // Read Existing Timetable
    ifstream inFile("data/education/timetable.txt");

    if (!inFile)
    {
        cout << "Timetable file not found!" << endl;
        return;
    }

    stringstream updatedData;

    int storedClass;
    string storedDay;
    string storedSubject;
    bool found = false;

    while (inFile >> storedClass)
    {
        inFile.ignore();

        getline(inFile, storedDay);

        string oldSubjects[7];

        for (int i = 0; i < 7; i++)
        {
            getline(inFile, oldSubjects[i]);
        }

        if (storedClass == classNumber && storedDay == day)
        {
            found = true;

            updatedData << storedClass << endl;
            updatedData << storedDay << endl;

            for (int i = 0; i < 7; i++)
            {
                updatedData << subjects[selectedSubjects[i] - 1] << endl;
            }
        }
        else
        {
            updatedData << storedClass << endl;
            updatedData << storedDay << endl;

            for (int i = 0; i < 7; i++)
            {
                updatedData << oldSubjects[i] << endl;
            }
        }
    }

    inFile.close();

    if (!found)
    {
        cout << "Timetable not found for this class and day!" << endl;
        return;
    }

    ofstream outputFile("data/education/timetable.txt");
    if (!outputFile)
    {
        cout << "Unable to save the updated timetable." << endl;
        return;
    }
    outputFile << updatedData.str();
    outputFile.close();

    // Fixed Lecture Timings
    string times[7] = {
        "08:00 - 08:40",
        "08:40 - 09:20",
        "09:20 - 10:00",
        "10:30 - 11:10",
        "11:10 - 11:50",
        "11:50 - 12:30",
        "12:30 - 01:10"
    };

    // Display Updated Timetable
    cout << "\n===== TIMETABLE UPDATED =====" << endl;
    cout << "Class: " << classNumber << endl;
    cout << "Day: " << day << endl;

    for (int i = 0; i < 7; i++)
    {
        cout << "Lecture " << i + 1 << ": "
             << times[i] << " | "
             << subjects[selectedSubjects[i] - 1]
             << endl;

        if (i == 2)
        {
            cout << "\n*** BREAK (10:00 - 10:30) ***\n" << endl;
        }
    }

    cout << "\nTimetable Updated Successfully!" << endl;
}




// Update an existing attendance record for the same class/date/student; otherwise append.
void saveOrUpdateAttendance(int classNumber, const string &date, int studentID, const string &studentName, char status) {
    ifstream in("data/education/attendance.txt"); stringstream out;
    int c, id; string d, name, st; bool replaced = false;
    while (in >> c) {
        if (!(in >> d >> id)) break;
        in.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(in, name); getline(in, st);
        if (c == classNumber && d == date && id == studentID) { st = string(1, status); replaced = true; }
        out << c << endl << d << endl << id << endl << name << endl << st << endl;
    }
    if (!replaced) out << classNumber << endl << date << endl << studentID << endl << studentName << endl << status << endl;
    in.close(); ofstream file("data/education/attendance.txt"); if (file) file << out.str();
}

// Update a student's existing subject mark instead of creating duplicate grade rows.
void saveOrUpdateStudentMark(int classNumber, int studentID, const string &studentName, const string &subject, int marks) {
    ifstream in("data/education/marks.txt"); stringstream out;
    int c, id, score; string name, savedSubject; bool replaced = false;
    while (in >> c) {
        if (!(in >> id)) break;
        in.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(in, name); getline(in, savedSubject); if (!(in >> score)) break;
        in.ignore(numeric_limits<streamsize>::max(), '\n');
        if (c == classNumber && id == studentID && savedSubject == subject) { score = marks; replaced = true; }
        out << c << endl << id << endl << name << endl << savedSubject << endl << score << endl;
    }
    if (!replaced) out << classNumber << endl << studentID << endl << studentName << endl << subject << endl << marks << endl;
    in.close(); ofstream file("data/education/marks.txt"); if (file) file << out.str();
}

void markAttendance(int classNumber)
{
    int studentID, studentClass;
    string studentName, date;
    char attendance;
    bool found = false;

    cout << "\n===== MARK ATTENDANCE =====" << endl;
    cout << "Class: " << classNumber << endl;

    cout << "Enter Date (DD-MM-YYYY): ";
    cin >> date;

    ifstream studentFile("data/education/education_students.txt");

    if (!studentFile)
    {
        cout << "Student file not found!" << endl;
        return;
    }


    while (studentFile >> studentID)
    {
        studentFile.ignore();
        getline(studentFile, studentName);
        studentFile >> studentClass;

        if (studentClass == classNumber)
        {
            found = true;

            cout << "\nStudent ID: " << studentID << endl;
            cout << "Student Name: " << studentName << endl;

            cout << "Enter P for Present or A for Absent: ";
            cin >> attendance;

            while (attendance != 'P' && attendance != 'p' &&
                   attendance != 'A' && attendance != 'a')
            {
                cout << "Invalid choice! Enter P or A: ";
                cin >> attendance;
            }

            if (attendance == 'p')
                attendance = 'P';

            if (attendance == 'a')
                attendance = 'A';

            saveOrUpdateAttendance(classNumber, date, studentID, studentName, attendance);
        }
    }

    studentFile.close();

    if (!found)
    {
        cout << "No students found in this class!" << endl;
        return;
    }

    cout << "\nAttendance Marked Successfully!" << endl;
}


void viewAttendance(int classNumber)
{
    int storedClass, studentID;
    string date, studentName;
    char status;

    bool found = false;

    cout << "\n===== VIEW ATTENDANCE =====" << endl;
    cout << "Class: " << classNumber << endl;

    ifstream file("data/education/attendance.txt");

    if (!file)
    {
        cout << "Attendance file not found!" << endl;
        return;
    }

    cout << "\nStudent ID\tName\t\tStatus\tDate" << endl;
    cout << "---------------------------------------------" << endl;

    while (file >> storedClass)
    {
        file >> date;
        file >> studentID;

        file.ignore();
        getline(file, studentName);

        file >> status;

        if (storedClass == classNumber)
        {
            cout << studentID << "\t\t"
                 << studentName << "\t\t"
                 << status << "\t"
                 << date << endl;

            found = true;
        }
    }

    if (!found)
    {
        cout << "No attendance record found!" << endl;
    }

    file.close();
}


void addStudentMarks(int classNumber)//class teacher function to add student marks
{
    int studentID;
    int storedClass;
    int marks;
    string studentName;
    string subject;

    string subjects[7] = {
        "English",
        "Mathematics",
        "Computer Science",
        "Islamic Studies",
        "Urdu",
        "Science",
        "Social Studies"
    };

    ifstream inFile("data/education/education_students.txt");
    if (!inFile)
    {
        cout << "File could not be opened!" << endl;
        return;
    }

    bool found = false;

    while (inFile >> studentID)
    {
        inFile.ignore();
        getline(inFile, studentName);
        inFile >> storedClass;

        if (storedClass == classNumber)
        {
            found = true;

            cout << "\nStudent ID: " << studentID << endl;
            cout << "Student Name: " << studentName << endl;

            for (int i = 0; i < 7; i++)
            {
                cout << "Enter marks in "
                     << subjects[i] << " (0-100): ";

                while (!(cin >> marks) || marks < 0 || marks > 100)
                {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid marks! Enter a number from 0 to 100: ";
                }

                saveOrUpdateStudentMark(classNumber, studentID, studentName, subjects[i], marks);
            }
        }
    }

    if (!found)
    {
        cout << "No students found in this class!" << endl;
    }
    else
    {
        cout << "\nMarks Saved Successfully!" << endl;
    }

    inFile.close();
}
void viewStudentGrades(int classNumber)
{
    int storedClass;
    int studentID;
    int marks;

    string studentName;
    string subject;

    bool found = false;

    ifstream file("data/education/marks.txt");

    if (!file)
    {
        cout << "Marks file not found!" << endl;
        return;
    }

    cout << "\n===== STUDENT GRADES =====" << endl;

    while (file >> storedClass)
    {
        file >> studentID;
        file.ignore();

        getline(file, studentName);
        getline(file, subject);

        file >> marks;

        if (storedClass == classNumber)
        {
            found = true;

            double percentage = marks;

            string grade;

            if (percentage >= 90)
                grade = "A+";
            else if (percentage >= 80)
                grade = "A";
            else if (percentage >= 70)
                grade = "B";
            else if (percentage >= 60)
                grade = "C";
            else if (percentage >= 50)
                grade = "D";
            else
                grade = "F";

            cout << "\nStudent ID: " << studentID << endl;
            cout << "Name: " << studentName << endl;
            cout << "Subject: " << subject << endl;
            cout << "Marks: " << marks << "/100" << endl;
            cout << "Percentage: " << percentage << "%" << endl;
            cout << "Grade: " << grade << endl;
            cout << "------------------------" << endl;
        }
    }

    if (!found)
    {
        cout << "No marks record found!" << endl;
    }

    file.close();
}

bool educationHasPipe(string value)
{
    for (size_t i = 0; i < value.length(); i++)
        if (value[i] == '|') return true;
    return false;
}

void registerStudent()
{
    int studentID, classNumber;
    string studentName;

    cout << "\n===================================" << endl;
    cout << "        REGISTER NEW STUDENT" << endl;
    cout << "===================================" << endl;

    // Get Student Information
    cout << "Enter Student ID: ";
    readChoice(studentID);
    if (studentID <= 0)
    {
        cout << "Student ID must be a positive number." << endl;
        return;
    }

    ifstream oldFile("data/education/education_students.txt");
    int oldID, oldClass;
    string oldName;
    while (oldFile >> oldID)
    {
        oldFile.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(oldFile, oldName);
        oldFile >> oldClass;
        if (oldID == studentID)
        {
            cout << "That student ID is already registered." << endl;
            return;
        }
    }
    oldFile.close();

    cout << "Enter Student Name: ";
    getline(cin, studentName);
    if (studentName.empty() || educationHasPipe(studentName))
    {
        cout << "Enter a student name without the | character." << endl;
        return;
    }

    cout << "Enter Class Number (1-10): ";
    readChoice(classNumber);

    // Validate Class Number
    if (classNumber < 1 || classNumber > 10)
    {
        cout << "\nInvalid Class Number!" << endl;
        return;
    }

    // Open Student File
    ofstream file("data/education/education_students.txt", ios::app);

    if (!file)
    {
        cout << "File could not be opened!" << endl;
        return;
    }

    // Save Student Record
    file << studentID << endl;
    file << studentName << endl;
    file << classNumber << endl;

    file.close();

    cout << "\nStudent Registered Successfully!" << endl;
    cout << "Student ID: " << studentID << endl;
    cout << "Student Name: " << studentName << endl;
    cout << "Class: " << classNumber << endl;
}

void viewRegisteredStudents()
{
    int studentID, classNumber;
    string studentName;

    cout << "\n===================================" << endl;
    cout << "       REGISTERED STUDENTS" << endl;
    cout << "===================================" << endl;

    // Open Student File
    ifstream file("data/education/education_students.txt");

    if (!file)
    {
        cout << "Student file not found!" << endl;
        return;
    }

    cout << "\nID\tName\t\tClass" << endl;
    cout << "-----------------------------------" << endl;

    // Read Student Records
    bool found = false;
    while (file >> studentID)
    {
        file.ignore();

        getline(file, studentName);

        file >> classNumber;

        cout << studentID << "\t"
             << studentName << "\t\t"
             << classNumber << endl;
        found = true;
    }
    if (!found) cout << "No students registered." << endl;

    file.close();
}

void searchStudent()
{
    int searchID;
    int studentID, classNumber;

    string studentName;

    bool found = false;

    cout << "\n===================================" << endl;
    cout << "         SEARCH STUDENT" << endl;
    cout << "===================================" << endl;

    cout << "Enter Student ID: ";
    readChoice(searchID);

    // Open Student File
    ifstream file("data/education/education_students.txt");

    if (!file)
    {
        cout << "Student file not found!" << endl;
        return;
    }

    // Search Student Record
    while (file >> studentID)
    {
        file.ignore();

        getline(file, studentName);

        file >> classNumber;

        if (studentID == searchID)
        {
            found = true;

            cout << "\n===== STUDENT RECORD =====" << endl;
            cout << "Student ID: " << studentID << endl;
            cout << "Student Name: " << studentName << endl;
            cout << "Class Number: " << classNumber << endl;

            break;
        }
    }

    if (!found)
    {
        cout << "\nStudent Record Not Found!" << endl;
    }

    file.close();
}

void calculateTotalRevenue()
{
    int studentID, classNumber;
    double classFees[11] = {0};
    double increasePercentage;
    double totalRevenue = 0;

    string studentName;

    // Read Class Fees
    ifstream feeFile("data/education/fees.txt");

    if (!feeFile)
    {
        cout << "Fee file not found!" << endl;
        return;
    }

    while (feeFile >> classNumber)
    {
        double feeAmount;
        feeFile >> feeAmount >> increasePercentage;
        if (classNumber >= 1 && classNumber <= 10)
            classFees[classNumber] = feeAmount;
    }

    feeFile.close();

    // Read Registered Students
    ifstream studentFile("data/education/education_students.txt");

    if (!studentFile)
    {
        cout << "Student file not found!" << endl;
        return;
    }

    while (studentFile >> studentID)
    {
        studentFile.ignore();

        getline(studentFile, studentName);

        studentFile >> classNumber;
        if (classNumber >= 1 && classNumber <= 10)
            totalRevenue += classFees[classNumber];
    }

    studentFile.close();

    // Display Total Revenue
    cout << "\n===================================" << endl;
    cout << "          TOTAL REVENUE" << endl;
    cout << "===================================" << endl;

    cout << "Total Expected Revenue: Rs. "
         << totalRevenue << endl;

    cout << "===================================" << endl;
}
void viewMyFeeStatus(int studentID)
{
    int classNumber;
    int storedID;
    double fee = 0, paidAmount = 0, totalPaid = 0;

    string name, storedName;

    // Find Student Class
    ifstream studentFile("data/education/education_students.txt");

    while (studentFile >> storedID)
    {
        studentFile.ignore();
        getline(studentFile, storedName);
        studentFile >> classNumber;

        if (storedID == studentID)
        {
            studentFile.close();

            // Find Class Fee
            ifstream feeFile("data/education/fees.txt");

            int storedClass;
            double storedFee, increase;

            while (feeFile >> storedClass >> storedFee >> increase)
            {
                if (storedClass == classNumber) fee = storedFee;
            }

            feeFile.close();
            if (fee <= 0)
            {
                cout << "No fee has been set for this class." << endl;
                return;
            }

            // Find Total Paid Fee
            ifstream paymentFile("data/education/payments.txt");

            while (paymentFile >> storedID >> paidAmount)
            {
                if (storedID == studentID)
                    totalPaid += paidAmount;
            }

            paymentFile.close();

            double remaining = fee - totalPaid;
            if (remaining < 0) remaining = 0;

            cout << "\n------ MY FEE STATUS ------\n";
            cout << "Total Fee: " << fee << endl;
            cout << "Paid Fee: " << totalPaid << endl;
            cout << "Remaining Fee: " << remaining << endl;

            if (totalPaid >= fee)
                cout << "Status: PAID\n";
            else
                cout << "Status: UNPAID\n";

            return;
        }
    }

    studentFile.close();

    cout << "Student Record Not Found!\n";
}
void viewMyAttendance(int studentID)
{
    ifstream file("data/education/attendance.txt");

    int classNumber, storedID;
    string date, name, status;

    int totalDays = 0;
    int presentDays = 0;

    while (file >> classNumber)
    {
        file.ignore();
        getline(file, date);

        file >> storedID;
        file.ignore();

        getline(file, name);
        file >> status;

        if (storedID == studentID)
        {
            totalDays++;

            if (status == "P")
                presentDays++;
        }
    }

    file.close();

    cout << "\n------ MY ATTENDANCE ------\n";

    if (totalDays == 0)
    {
        cout << "No Attendance Record Found!\n";
        return;
    }

    cout << "Total Days: " << totalDays << endl;
    cout << "Present Days: " << presentDays << endl;
    cout << "Absent Days: " << totalDays - presentDays << endl;

    double percentage = (presentDays * 100.0) / totalDays;

    cout << "Attendance Percentage: " << percentage << "%\n";
}
void viewMyGrades(int studentID)
{
    ifstream file("data/education/marks.txt");

    int classNumber, storedID, marks;
    string name, subject;

    bool found = false;

    cout << "\n------ MY GRADES ------\n";

    while (file >> classNumber)
    {
        file >> storedID;
        file.ignore();

        getline(file, name);
        getline(file, subject);

        file >> marks;

        if (storedID == studentID)
        {
            found = true;

            cout << "\nSubject: " << subject << endl;
            cout << "Marks: " << marks << "/100" << endl;

            cout << "Grade: ";

            if (marks >= 90)
                cout << "A+";
            else if (marks >= 80)
                cout << "A";
            else if (marks >= 70)
                cout << "B";
            else if (marks >= 60)
                cout << "C";
            else if (marks >= 50)
                cout << "D";
            else
                cout << "F";

            cout << endl;
        }
    }

    file.close();

    if (!found)
        cout << "No Grades Found!\n";
}

void setClassFees()
{
    int classNumber;
    double fee, increasePercentage;

    cout << "\n===================================" << endl;
    cout << "           SET CLASS FEES" << endl;
    cout << "===================================" << endl;

    cout << "Enter Class Number (1-10): ";
    readChoice(classNumber);

    if (classNumber < 1 || classNumber > 10)
    {
        cout << "Invalid Class Number!" << endl;
        return;
    }

    cout << "Enter Class Fee: ";
    while (!(cin >> fee) || fee <= 0)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter a positive fee: ";
    }

    cout << "Enter Fee Increase Percentage: ";
    while (!(cin >> increasePercentage) || increasePercentage < 0)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter a non-negative percentage: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    ifstream oldFile("data/education/fees.txt");
    stringstream updatedData;

    int storedClass;
    double oldFee, oldIncrease;
    bool replaced = false;
    while (oldFile >> storedClass >> oldFee >> oldIncrease)
    {
        if (storedClass == classNumber)
        {
            if (!replaced)
                updatedData << classNumber << endl << fee << endl << increasePercentage << endl;
            replaced = true;
        }
        else updatedData << storedClass << endl << oldFee << endl << oldIncrease << endl;
    }
    oldFile.close();
    if (!replaced) updatedData << classNumber << endl << fee << endl << increasePercentage << endl;
    ofstream outputFile("data/education/fees.txt");
    if (!outputFile)
    {
        cout << "Unable to save the fee file." << endl;
        return;
    }
    outputFile << updatedData.str();
    outputFile.close();

    cout << "\nClass Fees Saved Successfully!" << endl;
    cout << "Class Number: " << classNumber << endl;
    cout << "Class Fee: " << fee << endl;
    cout << "Fee Increase: " << increasePercentage << "%" << endl;
}

void viewClassFees()
{
    int classNumber;
    double fee, increasePercentage;

    bool found = false;

    cout << "\n===================================" << endl;
    cout << "           CLASS FEE DETAILS" << endl;
    cout << "===================================" << endl;

    // Open Fee File
    ifstream file("data/education/fees.txt");

    if (!file)
    {
        cout << "Fee file not found!" << endl;
        return;
    }

    cout << "\nClass\tFee\t\tIncrease" << endl;
    cout << "-----------------------------------" << endl;

    // Read Fee Records
    while (file >> classNumber)
    {
        file >> fee;
        file >> increasePercentage;

        cout << classNumber << "\t"
             << fee << "\t\t"
             << increasePercentage << "%" << endl;

        found = true;
    }

    if (!found)
    {
        cout << "No Fee Records Found!" << endl;
    }

    file.close();
}

void recordStudentPayment()
{
    int studentID, storedID, classNumber = 0, storedClass;
    double fee = 0, oldPayment, totalPaid = 0, paymentAmount;
    string studentName;

    cout << "Student ID: ";
    readChoice(studentID);
    ifstream studentFile("data/education/education_students.txt");
    while (studentFile >> storedID)
    {
        studentFile.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(studentFile, studentName);
        studentFile >> storedClass;
        if (storedID == studentID) classNumber = storedClass;
    }
    studentFile.close();
    if (classNumber == 0)
    {
        cout << "Student ID is not registered." << endl;
        return;
    }

    ifstream feeFile("data/education/fees.txt");
    int feeClass;
    double storedFee, increase;
    while (feeFile >> feeClass >> storedFee >> increase)
        if (feeClass == classNumber) fee = storedFee;
    feeFile.close();
    if (fee <= 0)
    {
        cout << "No fee has been set for this class." << endl;
        return;
    }

    int paymentNumber = 1;
    ifstream paymentFile("data/education/payments.txt");
    while (paymentFile >> storedID >> oldPayment)
        if (storedID == studentID)
        {
            totalPaid += oldPayment;
            paymentNumber++;
        }
    paymentFile.close();
    double remaining = fee - totalPaid;
    if (remaining <= 0)
    {
        cout << "This student's fee is already paid." << endl;
        return;
    }

    cout << "Remaining fee: Rs. " << remaining << endl;
    cout << "Payment amount: ";
    while (!(cin >> paymentAmount) || paymentAmount <= 0 || paymentAmount > remaining)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter an amount greater than zero and no more than the remaining fee: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (!recordEducationFeePayment(paymentAmount, studentID, paymentNumber))
    {
        cout << "Unable to record the payment in the Bank. Student payment was not recorded." << endl;
        return;
    }

    ofstream file("data/education/payments.txt", ios::app);
    if (!file.is_open())
    {
        cout << "Bank payment recorded, but the student payment file could not be opened. Retry the same payment amount." << endl;
        return;
    }
    file << studentID << " " << paymentAmount << endl;
    file.close();
    if (!file)
    {
        cout << "Bank payment recorded, but the student payment record could not be saved. Retry the same payment amount." << endl;
        return;
    }
    cout << "Payment recorded in the Bank and student records." << endl;
}

void requestScholarship()
{
    int studentID, classNumber, storedID, storedClass;
    double scholarshipPercentage, classFee = 0, feeAmount, increase;
    string studentName, storedName, reason;

    cout << "\n===================================" << endl;
    cout << "       SCHOLARSHIP REQUEST" << endl;
    cout << "===================================" << endl;

    cout << "Enter Student ID: ";
    readChoice(studentID);
    ifstream studentFile("data/education/education_students.txt");
    bool studentFound = false;
    while (studentFile >> storedID)
    {
        studentFile.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(studentFile, storedName);
        studentFile >> storedClass;
        if (storedID == studentID)
        {
            studentName = storedName;
            classNumber = storedClass;
            studentFound = true;
            break;
        }
    }
    studentFile.close();
    if (!studentFound)
    {
        cout << "Student ID is not registered." << endl;
        return;
    }

    cout << "Enter Scholarship Percentage: ";
    while (!(cin >> scholarshipPercentage) || scholarshipPercentage <= 0 || scholarshipPercentage > 100)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter a percentage from 1 to 100: ";
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    ifstream feeFile("data/education/fees.txt");
    while (feeFile >> storedClass >> feeAmount >> increase)
    {
        if (storedClass == classNumber) classFee = feeAmount;
    }
    feeFile.close();
    if (classFee <= 0)
    {
        cout << "Set the class fee before requesting a scholarship." << endl;
        return;
    }

    cout << "Enter Reason for Scholarship: ";
    getline(cin, reason);
    if (reason.empty() || educationHasPipe(reason) || educationHasPipe(studentName))
    {
        cout << "The student name and reason must not contain the | character, and the reason cannot be empty." << endl;
        return;
    }

    double requestedAmount = classFee * scholarshipPercentage / 100;
    ofstream file("data/welfare/welfarefund_requests.txt", ios::app);

    if (!file)
    {
        cout << "File could not be opened!" << endl;
        return;
    }

    file << "Education scholarship ID " << studentID << ": " << studentName
         << " - " << reason << " (" << scholarshipPercentage << "%)|"
         << requestedAmount << "|Pending||" << generateWelfareRequestId() << endl;

    file.close();

    cout << "\nScholarship Request Sent to HQ!" << endl;
    cout << "Student Name: " << studentName << endl;
    cout << "Requested amount: Rs. " << requestedAmount << endl;
    cout << "Status: PENDING" << endl;
}

void viewScholarshipRequests()
{
    string line;
    bool found = false;
    ifstream file("data/welfare/welfarefund_requests.txt");

    if (!file)
    {
        cout << "\nNo Scholarship Requests Found!" << endl;
        return;
    }

    cout << "\n===================================" << endl;
    cout << "       SCHOLARSHIP REQUESTS" << endl;
    cout << "===================================" << endl;

    while (getline(file, line))
    {
        stringstream ss(line);
        string request, amount, status, approved;
        getline(ss, request, '|');
        getline(ss, amount, '|');
        getline(ss, status, '|');
        getline(ss, approved, '|');
        stringstream requestStream(request);
        string source, type;
        requestStream >> source >> type;
        if (source == "Education" && type == "scholarship")
        {
            cout << request << " | Requested: Rs. " << amount << " | HQ Decision: " << status;
            if (status == "Approved") cout << " | Approved amount: Rs. " << approved;
            cout << endl;
            found = true;
        }
    }
    file.close();
    if (!found) cout << "No scholarship requests found." << endl;
}



void principalmenu()
{
    int option;

    do
    {
        cout << "\n===================================" << endl;
        cout << "          PRINCIPAL MENU" << endl;// Display Principal Menu header
        cout << "===================================" << endl;

        cout << "1. Assign Class Teacher" << endl;
        cout << "2. View Assigned Teachers" << endl;
        cout << "3. View All 10 Classes" << endl;
        cout << "4. View Class Timetables" << endl;
        cout << "5. View Scholarship Requests" << endl;
        cout << "6. View class Atendance"<<endl;
        cout << "7. View Class Performance" << endl;
        cout << "8. Logout" << endl;
       

        cout << "\nEnter your choice: ";
        readChoice(option);

        switch (option)
        {
            case 1:
                assignClassTeacher();
                break;

            case 2:
                viewTeacherAssignments();
                break;

            case 3:
                viewAllClasses();
                break;

            case 4:
                viewClassTimetable();
                break;

            case 5:
                viewScholarshipRequests();
                break;

            case 6:
               {
               
                int classNumber;
                cout<<"Enter classNumber: ";
                readChoice(classNumber);
                viewAttendance(classNumber);
                break;
               } 
                

            case 7:
                {
                
                int classNumber;
                cout<<"Enter classNumber: ";
                readChoice(classNumber);
                viewStudentGrades(classNumber);
                break;
                }
                

            case 8:
                cout << "Logging out from Principal Menu." << endl;
                break;

            default:
                cout << "Invalid choice. Try again." << endl;
        }

    } while (option != 8);
}

void coordinatormenu()//cordinator menu function
{
    int option;

    do
    {
        cout << "\n===================================" << endl;
        cout << "          COORDINATOR MENU" << endl;// Display Coordinator Menu header
        cout << "===================================" << endl;

        cout << "1. Create Class Timetable" << endl;
        cout << "2. View Class Timetable" << endl;
        cout << "3. Update Class Timetable" << endl;
        cout << "4. Logout" << endl;

        cout << "\nEnter your choice: ";
        readChoice(option);

        switch (option)
        {
            case 1:
                createTimetable();
                break;

            case 2:
               viewClassTimetable();
                break;

            case 3:
              updateTimetable();
                break;
            case 4:
                cout << "Logging out from Coordinator Menu." << endl;
                break;

            default:
                cout << "Invalid choice!" << endl;
        }

    } while (option != 4);
}





void classTeacherMenu(int classNumber)
{
    int choice;

    do
    {
        cout << "\n===================================" << endl;
        cout << "       CLASS TEACHER MENU" << endl;
        cout << "===================================" << endl;
        cout << " Assigned Class: " << classNumber << endl;
        cout << " 1. Mark Attendance" << endl;
        cout << " 2. View Attendance" << endl;
        cout << " 3. View Timetable" << endl;
        cout << " 4. Add Student Marks" << endl;
        cout << " 5. View Student Grades" << endl;
        cout << " 6. Logout" << endl;
        cout << " Enter Your Choice: ";
        readChoice(choice);

        switch (choice)
        {
            case 1:
                markAttendance(classNumber);
                break;

            case 2:
                viewAttendance(classNumber);
                break;

            case 3:
                viewClassTimetable();
                break;

            case 4:
                addStudentMarks(classNumber);
                break;

            case 5:
                viewStudentGrades(classNumber);
                break;

            case 6:
                cout << "\nLogging Out..." << endl;
                break;

            default:
                cout << "\nInvalid Choice! Try Again." << endl;
        }

    } while (choice != 6);
}

void createStudentLogin()
{
    int studentID, storedID, classNumber;
    string studentName;
    cout << "Student ID: ";
    readChoice(studentID);

    ifstream studentFile("data/education/education_students.txt");
    bool found = false;
    while (studentFile >> storedID)
    {
        studentFile.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(studentFile, studentName);
        studentFile >> classNumber;
        if (storedID == studentID) found = true;
    }
    studentFile.close();
    if (!found)
    {
        cout << "Student ID is not registered." << endl;
        return;
    }

    stringstream usernameStream;
    usernameStream << studentID;
    string username = usernameStream.str();
    ifstream accountFile("data/login/user.txt");
    string line, savedUsername, savedPassword, savedDepartment;
    while (getline(accountFile, line))
    {
        stringstream ss(line);
        getline(ss, savedUsername, '|');
        getline(ss, savedPassword, '|');
        getline(ss, savedDepartment, '|');
        if (savedUsername == username && savedDepartment == "Nexus Educational System")
        {
            cout << "A login already exists for this student." << endl;
            return;
        }
    }
    accountFile.close();

    string password;
    cout << "Create password: ";
    cin >> password;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    ofstream file("data/login/user.txt", ios::app);
    if (file.is_open())
    {
        file << username << "|" << password << "|Nexus Educational System" << endl;
        cout << "Student login created. Use the student ID as the username." << endl;
    }
    else cout << "Unable to save student login." << endl;
}

void registrationOfficeMenu()
{
    int choice;

    do
    {
        cout << "\n===================================" << endl;
        cout << "        REGISTRATION OFFICE" << endl;
        cout << "===================================" << endl;

        cout << "\n 1. Register New Student" << endl;
        cout << " 2. View Registered Students" << endl;
        cout << " 3. Search Student Record" << endl;
        cout << " 4. Create Student Login" << endl;
        cout << " 5. Logout" << endl;

        cout << "-----------------------------------" << endl;

        cout << " Enter Your Choice: ";
        readChoice(choice);

        switch (choice)
        {
            case 1:
                registerStudent();
                break;

            case 2:
                viewRegisteredStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
            {
                createStudentLogin();
                break;
            }

            case 5:
                cout << "\nLogging Out..." << endl;
                break;

            default:
                cout << "\nInvalid Choice! Try Again." << endl;
        }

    } while (choice != 5);
}

void accountsOfficeMenu()
{
    int choice;

    do
    {
        cout << "\n===================================" << endl;
        cout << "          ACCOUNTS OFFICE" << endl;
        cout << "===================================" << endl;

        cout << "\n 1. Set Class Fees" << endl;
        cout << " 2. View Class Fees" << endl; 
        cout << " 3. Request Scholarship from HQ" << endl;
        cout << " 4. View Scholarship Requests" << endl;
        cout << " 5. Record Student Fee Payment" << endl;
        cout << " 6. View Total Revenue" << endl;
        cout << " 7. Logout" << endl;

        cout << "-----------------------------------" << endl;

        cout << " Enter Your Choice: ";
        readChoice(choice);

        switch (choice)
        {
            case 1:
                setClassFees();
                break;

            case 2:
                viewClassFees();
                break;
            case 3:
                requestScholarship();
                break;
            case 4:
                viewScholarshipRequests();
                break;
            case 5:
                recordStudentPayment();
                break;
            case 6:
                calculateTotalRevenue();
                break;
            case 7:
                cout << "\nLogging Out..." << endl;
                break;

            default:
                cout << "\nInvalid Choice! Try Again." << endl;
        }

    } while (choice != 7);
}

void studentPortal()
{
    int studentID, choice;
    stringstream usernameStream(currentUserUsername);
    if (!(usernameStream >> studentID))
    {
        cout << "Student login must use the registered student ID as username." << endl;
        userlogout();
        return;
    }
    stringstream numericUsername;
    numericUsername << studentID;
    if (numericUsername.str() != currentUserUsername)
    {
        cout << "Student login must use the registered student ID as username." << endl;
        userlogout();
        return;
    }

    int storedID, classNumber;
    string studentName;
    bool registered = false;
    ifstream studentFile("data/education/education_students.txt");
    while (studentFile >> storedID)
    {
        studentFile.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(studentFile, studentName);
        studentFile >> classNumber;
        if (storedID == studentID) registered = true;
    }
    studentFile.close();
    if (!registered)
    {
        cout << "Student ID is not registered." << endl;
        userlogout();
        return;
    }

    cout << "\n===================================" << endl;
    cout << "           STUDENT PORTAL" << endl;
    cout << "===================================" << endl;

    do
    {
        cout << "\n===================================" << endl;
        cout << "           STUDENT PORTAL" << endl;
        cout << "===================================" << endl;

        cout << "\n 1. View Fee Status" << endl;
        cout << " 2. View Attendance" << endl;
        cout << " 3. View Grades" << endl;
        cout << " 4. Logout" << endl;

        cout << "-----------------------------------" << endl;
        cout << " Enter Your Choice: ";
        readChoice(choice);

        switch (choice)
        {
            case 1:
                viewMyFeeStatus(studentID);
                break;

            case 2:
                viewMyAttendance(studentID);
                break;

            case 3:
                viewMyGrades(studentID);
                break;

            case 4:
                cout << "\nLogging Out..." << endl;
                userlogout();
                break;

            default:
                cout << "\nInvalid Choice! Try Again." << endl;
        }

    } while (choice != 4);
}
void education() {
    int choice;
    while (true) {
        cout << "\n===================================" << endl;
        cout << "      NEXUS EDUCATIONAL SYSTEM" << endl;
        cout << "===================================" << endl;
        cout << "1. Chief Educational Officer" << endl;
        cout << "2. Principal" << endl;
        cout << "3. Coordinator" << endl;
        cout << "4. Class Teacher" << endl;
        cout << "5. Registration Office" << endl;
        cout << "6. Accounts Office" << endl;
        cout << "7. Student Login" << endl;
        cout << "8. Back to Main Menu" << endl;
        readChoice(choice);

        string department = "Nexus Educational System";
        clearScreen();
        string role;
        switch (choice) {
            case 1:
                role = "Chief Educational Officer (CEdO)";
                if (stafflogin(department, role)) educationAdminMenu();
                break;
            case 2:
                role = "Principal";
                if (stafflogin(department, role)) principalmenu();
                break;
            case 3:
                role = "Coordinator";
                if (stafflogin(department, role)) coordinatormenu();
                break;
            case 4: {
                role = "Teacher";
                if (!stafflogin(department, role)) break;
                ifstream file("data/education/teachers.txt");
                int classNumber, assignedClass = 0;
                string teacherUsername;
                while (file >> classNumber) {
                    file.ignore(numeric_limits<streamsize>::max(), '\n');
                    getline(file, teacherUsername);
                    if (teacherUsername == currentStaffUsername) assignedClass = classNumber;
                }
                if (assignedClass == 0) cout << "No class has been assigned to this teacher." << endl;
                else classTeacherMenu(assignedClass);
                break;
            }
            case 5:
                role = "Registration Office";
                if (stafflogin(department, role)) registrationOfficeMenu();
                break;
            case 6:
                role = "Accounts Office";
                if (stafflogin(department, role)) accountsOfficeMenu();
                break;
            case 7:
                if (userlogin(department)) studentPortal();
                break;
            case 8:
                return;
            default:
                cout << "Invalid choice." << endl;
                pauseScreen();
                clearScreen();
        }
    }
}
