#include <iostream>
#include <string>
using namespace std;

class Patient {
private:
    string name;
    int age;
    string doctor;

public:
    Patient() : name(""), age(0), doctor("None") {}

    Patient(const string& patientName, int patientAge)
        : name(patientName), age(patientAge), doctor("None") {}

    string getName() const {
        return name;
    }

    void assignDoctor(const string& doctorName) {
        doctor = doctorName;
    }

    void display() const {
        cout << "Patient: " << name
            << " | Age: " << age
            << " | Doctor: " << doctor << "\n";
    }
};

class HospitalSystem {
private:
    static const int MAX_PATIENTS = 100;
    Patient patients[MAX_PATIENTS];
    int patientCount;

    string readLine() const {
        string line;
        getline(cin >> ws, line);
        return line;
    }

    int findPatientIndexByName(const string& name) const {
        for (int i = 0; i < patientCount; i++) {
            if (patients[i].getName() == name) {
                return i;
            }
        }
        return -1;
    }

    void showMenu() const {
        cout << "\n=== Hospital System (draft) ===\n";
        cout << "1. Add Patient\n";
        cout << "2. Assign Doctor\n";
        cout << "3. Search Patient\n";
        cout << "4. Display All Patients\n";
        cout << "5. Exit\n";
        cout << "Choose an option: ";
    }

    void addPatient() {
        if (patientCount >= MAX_PATIENTS) {
            return;
        }

        cout << "Enter patient name: ";
        string name = readLine();

        cout << "Enter age: ";
        int age;
        cin >> age;

        patients[patientCount] = Patient(name, age);
        patientCount++;
        cout << "Patient \"" << name << "\" added.\n";
    }

    void assignDoctor() {
        cout << "Enter patient name: ";
        string name = readLine();

        int idx = findPatientIndexByName(name);
        if (idx == -1) {
            return;
        }

        cout << "Enter doctor name: ";
        string doctor = readLine();

        patients[idx].assignDoctor(doctor);
        cout << name << " assigned to " << doctor << ".\n";
    }

    void searchPatient() const {
        cout << "Enter patient name: ";
        string name = readLine();

        int idx = findPatientIndexByName(name);
        if (idx != -1) {
            patients[idx].display();
        }
    }

    void displayAllPatients() const {
        for (int i = 0; i < patientCount; i++) {
            patients[i].display();
        }
    }

public:
    HospitalSystem() : patientCount(0) {}

    void run() {
        int choice;
        while (true) {
            showMenu();
            cin >> choice;

            if (choice == 1) {
                addPatient();
            } else if (choice == 2) {
                assignDoctor();
            } else if (choice == 3) {
                searchPatient();
            } else if (choice == 4) {
                displayAllPatients();
            } else if (choice == 5) {
                cout << "Goodbye!\n";
                break;
            }
        }
    }
};

int main() {
    HospitalSystem hospital;
    hospital.run();
    return 0;
}