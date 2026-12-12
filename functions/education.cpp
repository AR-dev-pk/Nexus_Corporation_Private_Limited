// Member name : Jahanziab Ather
// Roll no     : BSSE-26026
// Module      : Nexus Eduational System
// Functions for Nexus Educational System will written here

#include "../headers/education.h"
#include "../headers/login.h"
using namespace std;
void assignClassTeacher()//cordinator function to assign class teacher
{
    int classNumber;
    string teacherName;

    cout << "\n===== ASSIGN CLASS TEACHER =====" << endl;

    cout << "Enter Class Number (1-10): ";
    cin >> classNumber;
    cin.ignore();

    if (classNumber < 1 || classNumber > 10)
    {
        cout << "Invalid Class Number!" << endl;
        return;
    }

    cout << "Enter Teacher Name: ";
    getline(cin, teacherName);

    ofstream file("teachers.txt", ios::app);// Open file in append mode

    if (!file)
    {
        cout << "File could not be opened!" << endl;
        return;
    }

    file << classNumber << endl;// Write class number to the file
    file << teacherName << endl;// Write class number and teacher name to the file

    file.close();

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

    ifstream file("teachers.txt");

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
    cin >> classNumber;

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
    cin >> dayChoice;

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

        cin >> subjectChoice;// Get subject choice from user

        if (subjectChoice < 1 || subjectChoice > 7)
        {
            cout << "Invalid choice! Please enter again." << endl;
            i--;
            continue;
        }

        selectedSubjects[i] = subjectChoice;
    }

    // Save Timetable in File
    
    ofstream file("timetable.txt", ios::app);// Open file in append mode

    if (!file)
    {
        cout << "File could not be opened!" << endl;
        return;
    }

    file << classNumber << endl;// Write class number to the file
    file << day << endl;

    for (int i = 0; i < 7; i++)
    {
        file << subjects[selectedSubjects[i] - 1] << endl;
    }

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
    cin >> classNumber;

    if (classNumber < 1 || classNumber > 10)
    {
        cout << "Invalid Class Number!" << endl;
        return;
    }

    ifstream file("timetable.txt");// Open file in read mode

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
    cin >> classNumber;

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
    cin >> dayChoice;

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

        cin >> subjectChoice;

        if (subjectChoice < 1 || subjectChoice > 7)
        {
            cout << "Invalid choice! Please enter again." << endl;
            i--;
            continue;
        }

        selectedSubjects[i] = subjectChoice;
    }

    // Read Existing Timetable
    ifstream inFile("timetable.txt");

    if (!inFile)
    {
        cout << "Timetable file not found!" << endl;
        return;
    }

    ofstream tempFile("temp.txt");

    if (!tempFile)
    {
        cout << "Temporary file could not be opened!" << endl;
        inFile.close();
        return;
    }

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

            tempFile << storedClass << endl;
            tempFile << storedDay << endl;

            for (int i = 0; i < 7; i++)
            {
                tempFile << subjects[selectedSubjects[i] - 1] << endl;
            }
        }
        else
        {
            tempFile << storedClass << endl;
            tempFile << storedDay << endl;

            for (int i = 0; i < 7; i++)
            {
                tempFile << oldSubjects[i] << endl;
            }
        }
    }

    inFile.close();
    tempFile.close();

    if (!found)
    {
        cout << "Timetable not found for this class and day!" << endl;
        remove("temp.txt");
        return;
    }

    // Replace Old File with Updated File
    remove("timetable.txt");
    rename("temp.txt", "timetable.txt");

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

    ifstream studentFile("students.txt");

    if (!studentFile)
    {
        cout << "Student file not found!" << endl;
        return;
    }

    ofstream attendanceFile("attendance.txt", ios::app);

    if (!attendanceFile)
    {
        cout << "Attendance file could not be opened!" << endl;
        studentFile.close();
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

            attendanceFile << classNumber << endl;
            attendanceFile << date << endl;
            attendanceFile << studentID << endl;
            attendanceFile << studentName << endl;
            attendanceFile << attendance << endl;
        }
    }

    studentFile.close();
    attendanceFile.close();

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

    ifstream file("attendance.txt");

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

    ifstream inFile("students.txt");
    ofstream outFile("marks.txt", ios::app);

    if (!inFile || !outFile)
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

                cin >> marks;

                while (marks < 0 || marks > 100)
                {
                    cout << "Invalid Marks! Enter again: ";
                    cin >> marks;
                }

                outFile << classNumber << endl;
                outFile << studentID << endl;
                outFile << studentName << endl;
                outFile << subjects[i] << endl;
                outFile << marks << endl;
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
    outFile.close();
}
void viewStudentGrades(int classNumber)
{
    int storedClass;
    int studentID;
    int marks;

    string studentName;
    string subject;

    bool found = false;

    ifstream file("marks.txt");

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

void registerStudent()
{
    int studentID, classNumber;
    string studentName;

    cout << "\n===================================" << endl;
    cout << "        REGISTER NEW STUDENT" << endl;
    cout << "===================================" << endl;

    // Get Student Information
    cout << "Enter Student ID: ";
    cin >> studentID;

    cin.ignore();

    cout << "Enter Student Name: ";
    getline(cin, studentName);

    cout << "Enter Class Number (1-10): ";
    cin >> classNumber;

    // Validate Class Number
    if (classNumber < 1 || classNumber > 10)
    {
        cout << "\nInvalid Class Number!" << endl;
        return;
    }

    // Open Student File
    ofstream file("students.txt", ios::app);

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
    ifstream file("students.txt");

    if (!file)
    {
        cout << "Student file not found!" << endl;
        return;
    }

    cout << "\nID\tName\t\tClass" << endl;
    cout << "-----------------------------------" << endl;

    // Read Student Records
    while (file >> studentID)
    {
        file.ignore();

        getline(file, studentName);

        file >> classNumber;

        cout << studentID << "\t"
             << studentName << "\t\t"
             << classNumber << endl;
    }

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
    cin >> searchID;

    // Open Student File
    ifstream file("students.txt");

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
    ifstream feeFile("fees.txt");

    if (!feeFile)
    {
        cout << "Fee file not found!" << endl;
        return;
    }

    while (feeFile >> classNumber)
    {
        feeFile >> classFees[classNumber];
        feeFile >> increasePercentage;
    }

    feeFile.close();

    // Read Registered Students
    ifstream studentFile("students.txt");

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
    ifstream studentFile("students.txt");

    while (studentFile >> storedID)
    {
        studentFile.ignore();
        getline(studentFile, storedName);
        studentFile >> classNumber;

        if (storedID == studentID)
        {
            studentFile.close();

            // Find Class Fee
            ifstream feeFile("fees.txt");

            int storedClass;
            double increase;

            while (feeFile >> storedClass >> fee >> increase)
            {
                if (storedClass == classNumber)
                    break;
            }

            feeFile.close();

            // Find Total Paid Fee
            ifstream paymentFile("payments.txt");

            while (paymentFile >> storedID >> paidAmount)
            {
                if (storedID == studentID)
                    totalPaid += paidAmount;
            }

            paymentFile.close();

            cout << "\n------ MY FEE STATUS ------\n";
            cout << "Total Fee: " << fee << endl;
            cout << "Paid Fee: " << totalPaid << endl;
            cout << "Remaining Fee: " << fee - totalPaid << endl;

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
    ifstream file("attendance.txt");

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
    ifstream file("marks.txt");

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
    cin >> classNumber;

    if (classNumber < 1 || classNumber > 10)
    {
        cout << "Invalid Class Number!" << endl;
        return;
    }

    cout << "Enter Class Fee: ";
    cin >> fee;

    if (fee <= 0)
    {
        cout << "Invalid Fee Amount!" << endl;
        return;
    }

    cout << "Enter Fee Increase Percentage: ";
    cin >> increasePercentage;

    if (increasePercentage < 0)
    {
        cout << "Invalid Percentage!" << endl;
        return;
    }

    // Open Fee File
    ofstream file("fees.txt", ios::app);

    if (!file)
    {
        cout << "File could not be opened!" << endl;
        return;
    }

    // Save Fee Details
    file << classNumber << endl;
    file << fee << endl;
    file << increasePercentage << endl;

    file.close();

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
    ifstream file("fees.txt");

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

void requestScholarship()
{
    int studentID, classNumber;
    double scholarshipPercentage;

    string studentName, reason;

    cout << "\n===================================" << endl;
    cout << "       SCHOLARSHIP REQUEST" << endl;
    cout << "===================================" << endl;

    cout << "Enter Student ID: ";
    cin >> studentID;

    cin.ignore();

    cout << "Enter Student Name: ";
    getline(cin, studentName);

    cout << "Enter Class Number (1-10): ";
    cin >> classNumber;

    if (classNumber < 1 || classNumber > 10)
    {
        cout << "Invalid Class Number!" << endl;
        return;
    }

    cout << "Enter Scholarship Percentage: ";
    cin >> scholarshipPercentage;

    if (scholarshipPercentage <= 0 ||
        scholarshipPercentage > 100)
    {
        cout << "Invalid Scholarship Percentage!" << endl;
        return;
    }

    cin.ignore();

    cout << "Enter Reason for Scholarship: ";
    getline(cin, reason);

    // Open Scholarship File
    ofstream file("scholarship.txt", ios::app);

    if (!file)
    {
        cout << "File could not be opened!" << endl;
        return;
    }

    // Save Scholarship Request
    file << studentID << endl;
    file << studentName << endl;
    file << classNumber << endl;
    file << scholarshipPercentage << endl;
    file << reason << endl;
    file << "PENDING" << endl;

    file.close();

    cout << "\nScholarship Request Sent to HQ!" << endl;
    cout << "Student Name: " << studentName << endl;
    cout << "Scholarship: "
         << scholarshipPercentage << "%" << endl;
    cout << "Status: PENDING" << endl;
}

void viewScholarshipRequests()
{
    int studentID, classNumber;
    double scholarshipPercentage;

    string studentName, reason, status;

    ifstream file("scholarship.txt");

    if (!file)
    {
        cout << "\nNo Scholarship Requests Found!" << endl;
        return;
    }

    cout << "\n===================================" << endl;
    cout << "       SCHOLARSHIP REQUESTS" << endl;
    cout << "===================================" << endl;

    while (file >> studentID)
    {
        file.ignore();

        getline(file, studentName);

        file >> classNumber;
        file >> scholarshipPercentage;

        file.ignore();

        getline(file, reason);
        getline(file, status);

        cout << "\nStudent ID: " << studentID << endl;
        cout << "Student Name: " << studentName << endl;
        cout << "Class: " << classNumber << endl;
        cout << "Scholarship: "
             << scholarshipPercentage << "%" << endl;
        cout << "Reason: " << reason << endl;
        cout << "HQ Decision: " << status << endl;

        cout << "-----------------------------------" << endl;
    }

    file.close();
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
        cin >> option;
        cin.ignore();

        switch (option)
        {
            case 1:
                // TODO: Connect class-teacher assignment function.
                assignClassTeacher();
                break;

            case 2:
                // TODO: Connect teacher assignment display function.
                 viewTeacherAssignments();
                break;

            case 3:
                // TODO: Display the 10 fixed classes.
                viewAllClasses();
                break;

            case 4:
                // TODO: Connect timetable viewing function.
                viewClassTimetable();
                break;

            case 5:
                // TODO: Connect scholarship requests function.
                viewScholarshipRequests();
                break;

            case 6:
               {
               
                int classNumber;
                cout<<"Enter classNumber: ";
                cin>>classNumber;
                viewAttendance(classNumber);
                break;
               } 
                

            case 7:
                {
                
                int classNumber;
                cout<<"Enter classNumber: ";
                cin>>classNumber;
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
        cin >> option;
        cin.ignore();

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
        cin >> choice;
        cout<<"Enter classNumber: ";
        cin>>classNumber;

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
        cout << " 4. Logout" << endl;

        cout << "-----------------------------------" << endl;

        cout << " Enter Your Choice: ";
        cin >> choice;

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
                cout << "\nLogging Out..." << endl;
                break;

            default:
                cout << "\nInvalid Choice! Try Again." << endl;
        }

    } while (choice != 4);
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
        cout << " 5. View Total Revenue" << endl;
        cout << " 6. Logout" << endl;

        cout << "-----------------------------------" << endl;

        cout << " Enter Your Choice: ";
        cin >> choice;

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
                calculateTotalRevenue();
                break;
            case 6:
                cout << "\nLogging Out..." << endl;
                break;

            default:
                cout << "\nInvalid Choice! Try Again." << endl;
        }

    } while (choice != 6);
}

void studentPortal()
{
    int studentID, choice;

    cout << "\n===================================" << endl;
    cout << "           STUDENT PORTAL" << endl;
    cout << "===================================" << endl;

    cout << "Enter Your Student ID: ";
    cin >> studentID;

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
        cin >> choice;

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
                break;

            default:
                cout << "\nInvalid Choice! Try Again." << endl;
        }

    } while (choice != 4);
}
void education()//main function of education
{
    int choice;

    do
    {
        cout << "\n===================================" << endl;
        cout << "      NEXUS EDUCATIONAL SYSTEM" << endl;// Display Nexus Educational System header
        cout << "===================================" << endl;

        cout << "\nWho is logging in?" << endl;
        cout << "1. Educational Admin" << endl;
        cout << "2. Principal" << endl;
        cout << "3. Coordinator" << endl;
        cout << "4. Class Teacher" << endl;
        cout << "5. Registration Office" << endl;
        cout << "6. Accounts Office" << endl;
        cout << "7. Student" << endl;
        cout << "8. Exit" << endl;

        cout << "\nEnter your choice: ";
        cin >> choice;
        cin.ignore();
        string department = "Nexus_Educational_System";
        string role;

        switch (choice)
        {
            case 1:
                role = "Educational_Admin";
               // if (stafflogin(department, role))
                    
                break;

            case 2:
                role = "Principal";
               // if (stafflogin(department, role))
                    principalmenu();
                break;

            case 3:
                role = "Coordinator";
            //    if (stafflogin(department, role))
                  coordinatormenu();  
                break;

            case 4:
            {
                role = "Teacher";
                //if (stafflogin(department, role))
               int classNumber;
             classTeacherMenu(classNumber);
                break;
            }
            case 5:
                role = "Registration_Office";
              //  if (stafflogin(department, role))
                   registrationOfficeMenu();
                break;

            case 6:
                role = "Accounts_Office";
            //    if (stafflogin(department, role))
                    accountsOfficeMenu();
                break;

            case 7:
               // if (userlogin(department))
                    studentPortal();
                break;

            case 8:
                cout << "Exiting Nexus Educational System..." << endl;
                break;

            default:
                cout << "Invalid choice. Try again." << endl;
        }

    } while (choice != 8);
}
