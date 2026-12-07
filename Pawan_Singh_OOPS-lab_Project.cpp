#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>

using namespace std;

class Appointment {
public:
    int appId, docId;
    string docName, patientName, timeSlot;
    bool cancelled;

    Appointment() : appId(0), docId(0), cancelled(false) {}
    Appointment(int aId, int dId, string dName, string pName, string slot)
        : appId(aId), docId(dId), docName(dName), patientName(pName), timeSlot(slot), cancelled(false) {}
};

class Doctor {
public:
    int id;
    string name, speciality;
    string times[3] = {"10:00 AM", "11:00 AM", "12:00 PM"};
    string patient[3] = {"", "", ""};
    bool booked[3] = {false, false, false};

    Doctor() : id(0) {}
    Doctor(int dId, string dName, string spec) : id(dId), name(dName), speciality(spec) {}

    void bookSlot(int idx, string pName) {
        if (idx < 0 || idx >= 3) throw out_of_range("Invalid slot! Choose 1 to 3.");
        if (booked[idx]) throw runtime_error("Slot already booked!");
        booked[idx] = true;
        patient[idx] = pName;
    }

    void freeSlot(string time) {
        for (int i = 0; i < 3; i++) {
            if (times[i] == time) {
                booked[i] = false;
                patient[i] = "";
            }
        }
    }

    void showSchedule() {
        cout << "\nDr. " << name << " (ID: " << id << " | " << speciality << ")\n";
        for (int i = 0; i < 3; i++) {
            cout << "  Slot " << i + 1 << " (" << times[i] << "): "
                 << (booked[i] ? "Booked by " + patient[i] : "Available") << "\n";
        }
    }
};

class Clinic {
private:
    Doctor doctors[5];
    Appointment apps[20];
    int docCount = 0, appCount = 0, nextId = 101;

    void saveToFile(Appointment a) {
        ofstream file("bookings.txt", ios::app);
        if (!file) throw runtime_error("File error!");
        file << "ID: " << a.appId << " | Dr. " << a.docName
             << " | Patient: " << a.patientName << " | Time: " << a.timeSlot << "\n";
        file.close();
    }

    Appointment confirmBooking(int dIdx, int sIdx, string pName) {
        doctors[dIdx].bookSlot(sIdx, pName);
        Appointment a(nextId++, doctors[dIdx].id, doctors[dIdx].name, pName, doctors[dIdx].times[sIdx]);
        apps[appCount++] = a;
        saveToFile(a);
        return a;
    }

public:
    Clinic() {
        doctors[docCount++] = Doctor(1, "Sharma", "Cardiology");
        doctors[docCount++] = Doctor(2, "Verma", "Dermatology");
        doctors[docCount++] = Doctor(3, "Nair", "Cardiology");
    }

    Appointment bookAppointment(int docId, int slotNum, string pName) {
        for (int i = 0; i < docCount; i++) {
            if (doctors[i].id == docId) return confirmBooking(i, slotNum - 1, pName);
        }
        throw invalid_argument("Doctor ID not found!");
    }

    Appointment bookAppointment(string docName, string time, string pName) {
        for (int i = 0; i < docCount; i++) {
            if (doctors[i].name == docName) {
                for (int j = 0; j < 3; j++) {
                    if (doctors[i].times[j] == time) return confirmBooking(i, j, pName);
                }
                throw invalid_argument("Invalid time! Use 10:00 AM, 11:00 AM, or 12:00 PM.");
            }
        }
        throw invalid_argument("Doctor name not found!");
    }

    Appointment bookAppointment(string speciality, string pName) {
        for (int i = 0; i < docCount; i++) {
            if (doctors[i].speciality == speciality) {
                for (int j = 0; j < 3; j++) {
                    if (!doctors[i].booked[j]) return confirmBooking(i, j, pName);
                }
            }
        }
        throw runtime_error("No free slots for this speciality!");
    }

    void cancelAppointment(int aId) {
        for (int i = 0; i < appCount; i++) {
            if (apps[i].appId == aId && !apps[i].cancelled) {
                apps[i].cancelled = true;
                for (int j = 0; j < docCount; j++) {
                    if (doctors[j].id == apps[i].docId) doctors[j].freeSlot(apps[i].timeSlot);
                }
                ofstream file("bookings.txt", ios::app);
                file << "CANCELLED ID: " << aId << "\n";
                return;
            }
        }
        throw invalid_argument("Active Appointment ID not found!");
    }

    void displaySchedule() {
        for (int i = 0; i < docCount; i++) doctors[i].showSchedule();
    }
};

int main() {
    Clinic clinic;
    int choice;

    while (true) {
        cout << "\n1. Book by ID & Slot\n2. Book by Name & Time\n3. Book by Speciality\n"
             << "4. Cancel Appointment\n5. Show Schedule\n6. Exit\nChoice: ";
        cin >> choice;
        if (choice == 6) break;

        try {
            if (choice == 1) {
                int id, slot;
                string name;
                cout << "Doctor ID (1-3): "; cin >> id;
                cout << "Slot (1-3): "; cin >> slot;
                cout << "Patient Name: "; cin >> name;
                Appointment a = clinic.bookAppointment(id, slot, name);
                cout << "Booked! Appointment ID: " << a.appId << "\n";
            } else if (choice == 2) {
                string dName, time, pName;
                cout << "Doctor Name (Sharma/Verma/Nair): "; cin >> dName;
                cin.ignore();
                cout << "Time (10:00 AM / 11:00 AM / 12:00 PM): "; getline(cin, time);
                cout << "Patient Name: "; cin >> pName;
                Appointment a = clinic.bookAppointment(dName, time, pName);
                cout << "Booked! Appointment ID: " << a.appId << "\n";
            } else if (choice == 3) {
                string spec, pName;
                cout << "Speciality (Cardiology/Dermatology): "; cin >> spec;
                cout << "Patient Name: "; cin >> pName;
                Appointment a = clinic.bookAppointment(spec, pName);
                cout << "Booked with Dr. " << a.docName << " at " << a.timeSlot << " | ID: " << a.appId << "\n";
            } else if (choice == 4) {
                int id;
                cout << "Appointment ID to cancel: "; cin >> id;
                clinic.cancelAppointment(id);
                cout << "Appointment cancelled and slot freed!\n";
            } else if (choice == 5) {
                clinic.displaySchedule();
            } else {
                cout << "Invalid choice!\n";
            }
        } catch (const exception& e) {
            cout << "Error: " << e.what() << "\n";
        }
    }
    return 0;
}
