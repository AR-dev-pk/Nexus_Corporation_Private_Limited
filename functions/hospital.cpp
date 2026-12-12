// Member name : Muhammad Aadil Asghar
// Roll no     : BSSE-26034
// Module      : Nexus Hospitals

#include "../headers/hospital.h"
#include "../headers/login.h"
#include "../headers/helperfunctions.h"
#include "../headers/welfarefund.h"
#include <fstream>
#include <sstream>
#include <limits>

bool hospitalHasPipe(string value) {
    for (size_t i = 0; i < value.length(); i++)
        if (value[i] == '|') return true;
    return false;
}

bool findHospitalPatient(string patientId, string &patientName) {
    ifstream file("data/hospital/hospital_patients.txt");
    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string first, name;
        getline(ss, first, '|');
        getline(ss, name, '|');
        if (first == patientId || name == patientId) {
            if (first.size() > 1 && first[0] == 'P' && first[1] >= '0' && first[1] <= '9') patientName = name;
            else patientName = first;
            return true;
        }
    }
    return false;
}

void hospital() {
    int choice;
    while (true) {
        cout << "===================================" << endl;
        cout << "          Nexus Hospitals" << endl;
        cout << "===================================" << endl;
        cout << "1. Login as Chief Medical Officer (CMO)" << endl;
        cout << "2. Login as Doctor" << endl;
        cout << "3. Login as Nurse" << endl;
        cout << "4. Login as Receptionist" << endl;
        cout << "5. Login as Pharmacist" << endl;
        cout << "6. Back to Main Menu" << endl;
        readChoice(choice);

        string role;
        switch (choice) {
            case 1: role = "Chief Medical Officer (CMO)"; break;
            case 2: role = "Doctor"; break;
            case 3: role = "Nurse"; break;
            case 4: role = "Receptionist"; break;
            case 5: role = "Pharmacist"; break;
            case 6: return;
            default:
                cout << "Invalid choice." << endl;
                continue;
        }

        if (stafflogin("Nexus Medical System", role)) {
            clearScreen();
            if (choice == 1) hospitaladmin();
            else hospitalEmployee(role);
        } else {
            clearScreen();
        }
    }
}

void hospitaladmin() {
    int choice;
    while (true) {
        cout << "===================================" << endl;
        cout << "       Chief Medical Officer" << endl;
        cout << "===================================" << endl;
        cout << "1. Add hospital employee account" << endl;
        cout << "2. View hospital employee accounts" << endl;
        cout << "3. Patient services" << endl;
        cout << "4. Back to hospital login" << endl;
        readChoice(choice);

        switch (choice) {
            case 1: {
                cout << "1. Doctor  2. Nurse  3. Receptionist  4. Pharmacist" << endl;
                int roleChoice;
                readChoice(roleChoice);
                string role;
                switch (roleChoice) {
                    case 1: role = "Doctor"; break;
                    case 2: role = "Nurse"; break;
                    case 3: role = "Receptionist"; break;
                    case 4: role = "Pharmacist"; break;
                    default:
                        cout << "Invalid choice." << endl;
                        continue;
                }
                staffnewlogin("Nexus Medical System", role);
                break;
            }
            case 2:
                displaystaffaccounts("Nexus Medical System");
                break;
            case 3:
                hospitalEmployee("Chief Medical Officer (CMO)");
                break;
            case 4:
                clearScreen();
                return;
            default:
                cout << "Invalid choice." << endl;
        }

        if (choice >= 1 && choice <= 3) {
            if (choice == 1 || choice == 2) pauseScreen();
            clearScreen();
        } else {
            pauseScreen();
            clearScreen();
        }
    }
}

void hospitalEmployee(string role) {
    int choice;
    while (true) {
        cout << "===================================" << endl;
        cout << "       Hospital " << role << " Menu" << endl;
        cout << "===================================" << endl;
        cout << "1. Look up patient" << endl;
        cout << "2. View or schedule appointments" << endl;
        cout << "3. View or add medical records (Doctor, Receptionist, CMO)" << endl;
        cout << "4. Track patient welfare requests" << endl;
        cout << "5. Register a patient" << endl;
        cout << "6. Request welfare help for a patient" << endl;
        cout << "7. Back" << endl;
        readChoice(choice);

        switch (choice) {
            case 1: lookupHospitalPatient(); break;
            case 2: manageAppointments(role); break;
            case 3: manageMedicalRecords(role); break;
            case 4: trackPatientWelfareRequests(); break;
            case 5:
                if (role == "Doctor" || role == "Nurse" || role == "Receptionist" || role == "Chief Medical Officer (CMO)")
                    registerHospitalPatient();
                else cout << "This role cannot register patients." << endl;
                break;
            case 6:
                if (role == "Doctor" || role == "Nurse" || role == "Chief Medical Officer (CMO)")
                    requestPatientWelfare();
                else cout << "This role cannot request welfare help." << endl;
                break;
            case 7:
                clearScreen();
                return;
            default:
                cout << "Invalid choice." << endl;
        }

        pauseScreen();
        clearScreen();
    }
}

void lookupHospitalPatient() {
    string search, line;
    cout << "Enter patient ID or name: ";
    getline(cin, search);
    ifstream file("data/hospital/hospital_patients.txt");
    bool found = false;
    while (getline(file, line)) {
        stringstream ss(line);
        string id, name;
        getline(ss, id, '|');
        getline(ss, name, '|');
        if (id == search || name == search) {
            cout << line << endl;
            found = true;
        }
    }
    if (!found) cout << "Patient not found." << endl;
}

void registerHospitalPatient() {
    string name, age, department, line;
    int patientNumber = 1;
    ifstream oldFile("data/hospital/hospital_patients.txt");
    while (getline(oldFile, line)) {
        stringstream row(line); string savedId; getline(row, savedId, '|');
        if (savedId.size() > 1 && savedId[0] == 'P') {
            try { int n = stoi(savedId.substr(1)); if (n >= patientNumber) patientNumber = n + 1; }
            catch (...) {}
        }
    }
    oldFile.close();

    cout << "Patient name: ";
    getline(cin, name);
    cout << "Patient age: ";
    getline(cin, age);
    cout << "Hospital department: ";
    getline(cin, department);
    if (hospitalHasPipe(currentStaffUsername)) {
        cout << "Staff username contains |; patient record cannot be saved." << endl;
        return;
    }
    if (name.empty() || age.empty() || department.empty() || hospitalHasPipe(name) ||
        hospitalHasPipe(age) || hospitalHasPipe(department)) {
        cout << "Enter all patient details without the | character." << endl;
        return;
    }

    ofstream file("data/hospital/hospital_patients.txt", ios::app);
    if (file.is_open()) {
        file << "P" << patientNumber << "|" << name << "|" << age << "|"
             << department << "|" << currentStaffUsername << "|Active" << endl;
        file.close();
        if (file) cout << "Patient registered with ID P" << patientNumber << "." << endl;
        else cout << "Unable to save patient record." << endl;
    } else cout << "Unable to save patient record." << endl;
}

void manageAppointments(string role) {
    cout << "1. View appointments" << endl;
    if (role == "Doctor" || role == "Nurse" || role == "Receptionist" || role == "Chief Medical Officer (CMO)")
        cout << "2. Schedule appointment" << endl;
    int choice;
    readChoice(choice);
    switch (choice) {
        case 1: {
            ifstream file("data/hospital/hospital_appointments.txt");
            string line;
            if (!file.is_open()) cout << "No appointments file found." << endl;
            else {
                bool found = false;
                while (getline(file, line)) { cout << line << endl; found = true; }
                if (!found) cout << "No appointments scheduled." << endl;
            }
            break;
        }
        case 2: {
            if (role != "Doctor" && role != "Nurse" && role != "Receptionist" && role != "Chief Medical Officer (CMO)") {
                cout << "This role cannot schedule appointments." << endl;
                break;
            }
            string patientId, patientName, date, time, purpose;
            cout << "Patient ID: "; getline(cin, patientId);
            if (!findHospitalPatient(patientId, patientName)) {
                cout << "Patient ID not found." << endl;
                break;
            }
            cout << "Appointment date: "; getline(cin, date);
            cout << "Appointment time: "; getline(cin, time);
            cout << "Purpose: "; getline(cin, purpose);
            if (hospitalHasPipe(currentStaffUsername)) {
                cout << "Staff username contains |; appointment cannot be saved." << endl;
                break;
            }
            if (date.empty() || time.empty() || purpose.empty() || hospitalHasPipe(date) ||
                hospitalHasPipe(time) || hospitalHasPipe(purpose)) {
                cout << "Enter all appointment details without the | character." << endl;
                break;
            }
            ofstream file("data/hospital/hospital_appointments.txt", ios::app);
            if (file.is_open()) {
                file << patientId << "|" << patientName << "|" << date << "|" << time
                     << "|" << currentStaffUsername << "|" << purpose << "|Scheduled" << endl;
                file.close();
                if (file) cout << "Appointment scheduled." << endl;
                else cout << "Unable to save appointment." << endl;
            } else cout << "Unable to save appointment." << endl;
            break;
        }
        default:
            cout << "Invalid choice." << endl;
    }
}

void manageMedicalRecords(string role) {
    if (role != "Doctor" && role != "Receptionist" && role != "Chief Medical Officer (CMO)") {
        cout << "This role cannot view medical records." << endl;
        return;
    }

    cout << "1. View medical records" << endl;
    if (role == "Doctor" || role == "Chief Medical Officer (CMO)")
        cout << "2. Add medical record" << endl;
    int choice;
    readChoice(choice);
    switch (choice) {
        case 1: {
            ifstream file("data/hospital/hospital_medical_records.txt");
            string line;
            if (!file.is_open()) cout << "No medical records file found." << endl;
            else {
                bool found = false;
                while (getline(file, line)) { cout << line << endl; found = true; }
                if (!found) cout << "No medical records available." << endl;
            }
            break;
        }
        case 2: {
            if (role != "Doctor" && role != "Chief Medical Officer (CMO)") {
                cout << "This role cannot add medical records." << endl;
                break;
            }
            string patientId, patientName, date, diagnosis, treatment;
            cout << "Patient ID: "; getline(cin, patientId);
            if (!findHospitalPatient(patientId, patientName)) {
                cout << "Patient ID not found." << endl;
                break;
            }
            cout << "Visit date: "; getline(cin, date);
            cout << "Diagnosis: "; getline(cin, diagnosis);
            cout << "Treatment or prescription: "; getline(cin, treatment);
            if (hospitalHasPipe(currentStaffUsername)) {
                cout << "Staff username contains |; medical record cannot be saved." << endl;
                break;
            }
            if (date.empty() || diagnosis.empty() || treatment.empty() || hospitalHasPipe(date) ||
                hospitalHasPipe(diagnosis) || hospitalHasPipe(treatment)) {
                cout << "Enter all medical record details without the | character." << endl;
                break;
            }
            ofstream file("data/hospital/hospital_medical_records.txt", ios::app);
            if (file.is_open()) {
                file << patientId << "|" << patientName << "|" << date << "|" << diagnosis
                     << "|" << treatment << "|" << currentStaffUsername << endl;
                file.close();
                if (file) cout << "Medical record saved." << endl;
                else cout << "Unable to save medical record." << endl;
            } else cout << "Unable to save medical record." << endl;
            break;
        }
        default:
            cout << "Invalid choice." << endl;
    }
}

void requestPatientWelfare() {
    string patientId, patientName, reason;
    double amount;
    cout << "Patient ID: ";
    getline(cin, patientId);
    if (!findHospitalPatient(patientId, patientName)) {
        cout << "Patient ID not found." << endl;
        return;
    }
    cout << "Reason for welfare help: ";
    getline(cin, reason);
    if (reason.empty() || hospitalHasPipe(reason)) {
        cout << "Enter a reason without the | character." << endl;
        return;
    }
    cout << "Requested amount: ";
    while (!(cin >> amount) || amount <= 0) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter a positive amount: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    ofstream file("data/welfare/welfarefund_requests.txt", ios::app);
    if (file.is_open()) {
        file << "Hospital patient " << patientId << ": " << patientName << " - " << reason
             << "|" << amount << "|Pending||" << generateWelfareRequestId() << endl;
        file.close();
        if (file) cout << "Welfare request sent to the Account Office for review." << endl;
        else cout << "Unable to save welfare request." << endl;
    } else cout << "Unable to save welfare request." << endl;
}

void trackPatientWelfareRequests() {
    ifstream file("data/welfare/welfarefund_requests.txt");
    string line;
    bool found = false;
    while (getline(file, line)) {
        stringstream ss(line);
        string source, requested, status, approved;
        getline(ss, source, '|');
        getline(ss, requested, '|');
        getline(ss, status, '|');
        getline(ss, approved, '|');
        stringstream sourceStream(source);
        string first, second;
        getline(sourceStream, first, ' ');
        getline(sourceStream, second, ' ');
        if (first == "Hospital" && (second == "patient" || second == "patient:")) {
            cout << source << " | Requested: " << requested << " | Status: " << status;
            if (status == "Approved") cout << " | Approved: " << approved;
            cout << endl;
            found = true;
        }
    }
    if (!found) cout << "No hospital welfare requests found." << endl;
}
