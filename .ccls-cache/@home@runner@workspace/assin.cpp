#include <iostream>
#include <vector>
#include <string>
#include <exception>
#include <memory>
#include <fstream>
using namespace std;

class InvalidAgeException : public exception {
public:
    const char* what() const noexcept override {
        return "Invalid age! Age must be between 1 and 120.";
    }
};

class Patient {
protected:
    string name;
    int age;
    string disease;

public:
    Patient() : age(0) {}
    virtual ~Patient() {}

    virtual string getIdString() const = 0;
    virtual void saveToFile(ofstream& ofs) const = 0;

    void setAge(int a) {
        if (a <= 0 || a > 120) throw InvalidAgeException();
        age = a;
    }
    void setName(const string& n) { name = n; }
    void setDisease(const string& d) { disease = d; }
    void setAgeDirect(int a) { age = a; }

    string getName() const { return name; }

    virtual void input() {
        cout << "Enter Patient Name: ";
        getline(cin, name);

        while (true) {
            try {
                cout << "Enter Patient Age: ";
                string ageInput;
                getline(cin, ageInput);
                int a = stoi(ageInput);
                setAge(a);
                break;
            } catch (InvalidAgeException& e) {
                cout << e.what() << "\nPlease enter age again.\n";
            } catch (...) {
                cout << "Invalid input for age. Please enter a number.\n";
            }
        }

        cout << "Enter Disease: ";
        getline(cin, disease);
    }

    virtual void display() const {
        cout << "ID: " << getIdString() << "\n";
        cout << "Name: " << name << "\n";
        cout << "Age: " << age << "\n";
        cout << "Disease: " << disease << "\n";
    }
};

class InPatient : public Patient {
private:
    static int inPatientCounter;
    int numericId;
    int roomNumber;
    int daysAdmitted;

public:
    InPatient() : numericId(++inPatientCounter), roomNumber(0), daysAdmitted(0) {}

    string getIdString() const override {
        return "INHS" + to_string(numericId);
    }

    void setNumericId(int id) { numericId = id; }
    int getNumericId() const { return numericId; }
    void setRoomNumber(int rn) { roomNumber = rn; }
    void setDaysAdmitted(int da) { daysAdmitted = da; }

    static void setInPatientCounter(int val) { inPatientCounter = val; }
    static int getInPatientCounter() { return inPatientCounter; }

    void input() override {
        cout << "\n--- Enter In-Patient Details ---\n";
        Patient::input();

        while (true) {
            cout << "Enter Room Number: ";
            string roomInput;
            getline(cin, roomInput);
            try {
                int rn = stoi(roomInput);
                if (rn <= 0) throw invalid_argument("Room number must be positive.");
                setRoomNumber(rn);
                break;
            } catch (...) {
                cout << "Invalid room number. Please enter again.\n";
            }
        }

        while (true) {
            cout << "Enter Number of Days Admitted: ";
            string daysInput;
            getline(cin, daysInput);
            try {
                int da = stoi(daysInput);
                if (da < 0) throw invalid_argument("Days admitted cannot be negative.");
                setDaysAdmitted(da);
                break;
            } catch (...) {
                cout << "Invalid number. Please enter again.\n";
            }
        }
    }

    void display() const override {
        cout << "\n--- In-Patient Info ---\n";
        Patient::display();
        cout << "Room Number: " << roomNumber << "\n";
        cout << "Days Admitted: " << daysAdmitted << "\n";
    }

    void saveToFile(ofstream& ofs) const override {
        ofs << "InPatient\n";
        ofs << getIdString() << "\n";
        ofs << name << "\n" << age << "\n" << disease << "\n";
        ofs << roomNumber << "\n" << daysAdmitted << "\n";
    }
};

int InPatient::inPatientCounter = 1000;

class OutPatient : public Patient {
private:
    static int outPatientCounter;
    int numericId;
    string visitDate;

public:
    OutPatient() : numericId(++outPatientCounter) {}

    string getIdString() const override {
        return "OUTHS" + to_string(numericId);
    }

    void setNumericId(int id) { numericId = id; }
    int getNumericId() const { return numericId; }
    void setVisitDate(const string& vd) { visitDate = vd; }

    static void setOutPatientCounter(int val) { outPatientCounter = val; }
    static int getOutPatientCounter() { return outPatientCounter; }

    void input() override {
        cout << "\n--- Enter Out-Patient Details ---\n";
        Patient::input();

        cout << "Enter Visit Date (DD/MM/YYYY): ";
        getline(cin, visitDate);
    }

    void display() const override {
        cout << "\n--- Out-Patient Info ---\n";
        Patient::display();
        cout << "Visit Date: " << visitDate << "\n";
    }

    void saveToFile(ofstream& ofs) const override {
        ofs << "OutPatient\n";
        ofs << getIdString() << "\n";
        ofs << name << "\n" << age << "\n" << disease << "\n";
        ofs << visitDate << "\n";
    }
};

int OutPatient::outPatientCounter = 1000;

using PatientPtr = unique_ptr<Patient>;

Patient* searchById(const vector<PatientPtr>& patients, const string& id, int& indexOut) {
    for (size_t i = 0; i < patients.size(); ++i) {
        if (patients[i]->getIdString() == id) {
            indexOut = i;
            return patients[i].get();
        }
    }
    indexOut = -1;
    return nullptr;
}

Patient* searchByIdSimple(const vector<PatientPtr>& patients, const string& id) {
    for (const auto& p : patients) {
        if (p->getIdString() == id) return p.get();
    }
    return nullptr;
}

PatientPtr createPatient(int type) {
    PatientPtr p;
    if (type == 1) {
        p = make_unique<InPatient>();
    } else if (type == 2) {
        p = make_unique<OutPatient>();
    }
    if (p) {
        p->input();
    }
    return p;
}

void addPatient(vector<PatientPtr>& patients, int type) {
    try {
        PatientPtr newPatient = createPatient(type);
        if (newPatient) {
            patients.push_back(move(newPatient));
            cout << "Patient added successfully.\n";
        } else {
            cout << "Error creating patient.\n";
        }
    } catch (const InvalidAgeException& e) {
        cout << e.what() << "\nFailed to add patient due to invalid age.\n";
    } catch (const exception& e) {
        cout << "Error: " << e.what() << "\n";
    }
}

PatientPtr loadInPatient(ifstream& ifs) {
    string idStr, name, disease;
    int age, roomNumber, daysAdmitted;

    getline(ifs, idStr);
    getline(ifs, name);
    string ageStr; getline(ifs, ageStr);
    age = stoi(ageStr);
    getline(ifs, disease);
    string roomStr; getline(ifs, roomStr);
    roomNumber = stoi(roomStr);
    string daysStr; getline(ifs, daysStr);
    daysAdmitted = stoi(daysStr);

    auto p = make_unique<InPatient>();
    p->setNumericId(stoi(idStr.substr(4)));  // Remove "INHS"
    p->setName(name);
    p->setAgeDirect(age);
    p->setDisease(disease);
    p->setRoomNumber(roomNumber);
    p->setDaysAdmitted(daysAdmitted);

    if (InPatient::getInPatientCounter() < p->getNumericId())
        InPatient::setInPatientCounter(p->getNumericId());

    return p;
}

PatientPtr loadOutPatient(ifstream& ifs) {
    string idStr, name, disease, visitDate;
    int age;

    getline(ifs, idStr);
    getline(ifs, name);
    string ageStr; getline(ifs, ageStr);
    age = stoi(ageStr);
    getline(ifs, disease);
    getline(ifs, visitDate);

    auto p = make_unique<OutPatient>();
    p->setNumericId(stoi(idStr.substr(5)));  // Remove "OUTHS"
    p->setName(name);
    p->setAgeDirect(age);
    p->setDisease(disease);
    p->setVisitDate(visitDate);

    if (OutPatient::getOutPatientCounter() < p->getNumericId())
        OutPatient::setOutPatientCounter(p->getNumericId());

    return p;
}

PatientPtr loadPatient(ifstream& ifs) {
    string type;
    if (!getline(ifs, type)) return nullptr;

    if (type == "InPatient") {
        return loadInPatient(ifs);
    } else if (type == "OutPatient") {
        return loadOutPatient(ifs);
    }
    return nullptr;
}

void loadPatients(vector<PatientPtr>& patients, const string& filename) {
    ifstream ifs(filename);
    while (true) {
        PatientPtr p = loadPatient(ifs);
        if (!p) break;
        patients.push_back(move(p));
    }
}

void savePatients(const vector<PatientPtr>& patients, const string& filename) {
    ofstream ofs(filename);
    for (const auto& p : patients) {
        p->saveToFile(ofs);
    }
}

int main() {
    vector<PatientPtr> patients;

    loadPatients(patients, "patients.txt");

    while (true) {
        cout << "\n===== Hospital Patient Record System =====\n"
             << "1. Add In-Patient\n"
             << "2. Add Out-Patient\n"
             << "3. Search Patient by ID\n"
             << "4. Display Patient List / Manage\n"
             << "5. Exit\n"
             << "Enter your choice: ";

        string choiceStr;
        getline(cin, choiceStr);
        int choice = 0;
        try {
            choice = stoi(choiceStr);
        } catch (...) {
            cout << "Invalid choice. Please enter a number between 1 and 5.\n";
            continue;
        }

        if (choice == 1 || choice == 2) {
            addPatient(patients, choice);
        } else if (choice == 3) {
            cout << "Enter Patient ID to search: ";
            string idStr;
            getline(cin, idStr);
            Patient* found = searchByIdSimple(patients, idStr);
            if (found) {
                found->display();
            } else {
                cout << "Patient with ID " << idStr << " not found.\n";
            }
        } else if (choice == 4) {
            if (patients.empty()) {
                cout << "No patient records available.\n";
            } else {
                cout << "\n--- Patient List: ID and Name ---\n";
                for (const auto& p : patients) {
                    cout << "ID: " << p->getIdString() << ", Name: " << p->getName() << "\n";
                }
                cout << "\nDo you want to view details or edit a patient? (Type 'details', 'edit', or 'exit'): ";
                string action;
                getline(cin, action);
                if (action == "details") {
                    cout << "Enter Patient ID to see full details: ";
                    string id;
                    getline(cin, id);
                    Patient* found = searchByIdSimple(patients, id);
                    if (found) {
                        found->display();
                    } else {
                        cout << "Patient with ID " << id << " not found.\n";
                    }
                } else if (action == "edit") {
                    cout << "Enter Patient ID to edit or delete: ";
                    string id;
                    getline(cin, id);
                    int idx = -1;
                    Patient* found = searchById(patients, id, idx);
                    if (found && idx >= 0) {
                        cout << "Do you want to 'update' or 'delete' this patient? ";
                        string editAction;
                        getline(cin, editAction);
                        if (editAction == "update") {
                            found->input();
                            cout << "Patient details updated.\n";
                        } else if (editAction == "delete") {
                            patients.erase(patients.begin() + idx);
                            cout << "Patient deleted.\n";
                        } else {
                            cout << "Action canceled.\n";
                        }
                    } else {
                        cout << "Patient with ID " << id << " not found.\n";
                    }
                } else {
                    cout << "Returning to main menu.\n";
                }
            }
        } else if (choice == 5) {
            savePatients(patients, "patients.txt");
            cout << "Exiting program.\n";
            break;
        } else {
            cout << "Invalid choice. Please select between 1 and 5.\n";
        }
    }

    return 0;
}
