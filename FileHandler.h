#ifndef FILEHANDLER_H
#define FILEHANDLER_H
#include <fstream>
#include <ctime>
#include <iostream>
using namespace std;

#include "Patient.h"
#include "Doctor.h"
#include "Admin.h"
#include "Appointment.h"
#include "Bill.h"
#include "Prescription.h"
#include "Storage.h"
#include "Validator.h"
#include "HospitalException.h"
// The ONLY class permitted to perform file I/O
class FileHandler {
private:
    //Manual char helpers
    static void strCopy(char* dest, const char* src, int maxLen) {
        int i = 0;
        while (src[i] != '\0' && i < maxLen - 1) { dest[i] = src[i]; i++; }
        dest[i] = '\0';
    }

    static bool strEqual(const char* a, const char* b) {
        int i = 0;
        while (a[i] != '\0' && b[i] != '\0') {
            if (a[i] != b[i]) return false;
            i++;
        }
        return a[i] == '\0' && b[i] == '\0';
    }

    static int strLen(const char* s) {
        int i = 0; while (s[i] != '\0') i++; return i;
    }

    //Split a CSV line into tokens (max 10 fields)
    static int splitCSV(const char* line, char fields[][600], int maxFields) {
        int count = 0;
        int fi    = 0; // field index
        int ci    = 0; // char index in field

        for (int i = 0; line[i] != '\0' && line[i] != '\n' && line[i] != '\r'; i++) {
            if (line[i] == ',') {
                if (count < maxFields) {
                    fields[count][fi] = '\0';
                    count++;
                    fi = 0;
                }
            } else {
                if (count < maxFields && fi < 599)
                    fields[count][fi++] = line[i];
            }
        }
        // last field
        if (count < maxFields) {
            fields[count][fi] = '\0';
            count++;
        }
        (void)ci;
        return count;
    }

    //Convert int to char array
    static void intToStr(int val, char* buf) {
        if (val == 0) { buf[0] = '0'; buf[1] = '\0'; return; }
        char tmp[20];
        int i = 0;
        bool neg = val < 0;
        if (neg) val = -val;
        while (val > 0) { tmp[i++] = '0' + (val % 10); val /= 10; }
        if (neg) tmp[i++] = '-';
        // reverse
        int j = 0;
        for (int k = i-1; k >= 0; k--) buf[j++] = tmp[k];
        buf[j] = '\0';
    }

public:
    // LOAD functions
    static void loadPatients(Storage<Patient>& store) {
        ifstream f("patients.txt");
        if (!f.is_open()) throw FileNotFoundException("patients.txt");
        char line[800];
        while (f.getline(line, 800)) {
            if (line[0] == '\0' || line[0] == '\r') continue;
            char fields[10][600];
            int n = splitCSV(line, fields, 10);
            if (n < 7) continue;
            Patient p;
            p.setData(Validator::parseInt(fields[0]),
                      fields[1],
                      Validator::parseInt(fields[2]),
                      fields[3],
                      fields[4],
                      fields[5],
                      Validator::parseFloat(fields[6]));
            store.add(p);
        }
        f.close();
    }

    static void loadDoctors(Storage<Doctor>& store) {
        ifstream f("doctors.txt");
        if (!f.is_open()) throw FileNotFoundException("doctors.txt");
        char line[800];
        while (f.getline(line, 800)) {
            if (line[0] == '\0' || line[0] == '\r') continue;
            char fields[10][600];
            int n = splitCSV(line, fields, 10);
            if (n < 6) continue;
            Doctor d;
            d.setData(Validator::parseInt(fields[0]),
                      fields[1], fields[2], fields[3], fields[4],
                      Validator::parseFloat(fields[5]));
            store.add(d);
        }
        f.close();
    }

    static void loadAdmin(Admin& admin) {
        ifstream f("admin.txt");
        if (!f.is_open()) throw FileNotFoundException("admin.txt");
        char line[300];
        if (f.getline(line, 300)) {
            char fields[5][600];
            int n = splitCSV(line, fields, 5);
            if (n >= 3) {
                admin.setData(Validator::parseInt(fields[0]),
                              fields[1], fields[2]);
            }
        }
        f.close();
    }

    static void loadAppointments(Storage<Appointment>& store) {
        ifstream f("appointments.txt");
        if (!f.is_open()) {
            // Create empty file if not found
            ofstream oc("appointments.txt"); oc.close();
            return;
        }
        char line[300];
        while (f.getline(line, 300)) {
            if (line[0] == '\0' || line[0] == '\r') continue;
            char fields[10][600];
            int n = splitCSV(line, fields, 10);
            if (n < 6) continue;
            Appointment a;
            a.setData(Validator::parseInt(fields[0]),
                      Validator::parseInt(fields[1]),
                      Validator::parseInt(fields[2]),
                      fields[3], fields[4], fields[5]);
            store.add(a);
        }
        f.close();
    }

    static void loadBills(Storage<Bill>& store) {
        ifstream f("bills.txt");
        if (!f.is_open()) {
            ofstream oc("bills.txt"); oc.close();
            return;
        }
        char line[300];
        while (f.getline(line, 300)) {
            if (line[0] == '\0' || line[0] == '\r') continue;
            char fields[10][600];
            int n = splitCSV(line, fields, 10);
            if (n < 6) continue;
            Bill b;
            b.setData(Validator::parseInt(fields[0]),
                      Validator::parseInt(fields[1]),
                      Validator::parseInt(fields[2]),
                      Validator::parseFloat(fields[3]),
                      fields[4], fields[5]);
            store.add(b);
        }
        f.close();
    }

    static void loadPrescriptions(Storage<Prescription>& store) {
        ifstream f("prescriptions.txt");
        if (!f.is_open()) {
            ofstream oc("prescriptions.txt"); oc.close();
            return;
        }
        char line[1200];
        while (f.getline(line, 1200)) {
            if (line[0] == '\0' || line[0] == '\r') continue;
            char fields[10][600];
            int n = splitCSV(line, fields, 10);
            if (n < 7) continue;
            Prescription p;
            p.setData(Validator::parseInt(fields[0]),
                      Validator::parseInt(fields[1]),
                      Validator::parseInt(fields[2]),
                      Validator::parseInt(fields[3]),
                      fields[4], fields[5], fields[6]);
            store.add(p);
        }
        f.close();
    }
    // REWRITE entire file from in-memory Storage
    static void saveAllPatients(Storage<Patient>& store) {
        ofstream f("patients.txt");
        Patient* arr = store.getAll();
        char buf[30];
        for (int i = 0; i < store.size(); i++) {
            intToStr(arr[i].getID(), buf);           f << buf << ",";
            f << arr[i].getName()                    << ",";
            intToStr(arr[i].getAge(), buf);          f << buf << ",";
            f << arr[i].getGender()                  << ",";
            f << arr[i].getContact()                 << ",";
            f << arr[i].getPassword()                << ",";
            Validator::floatToStr(arr[i].getBalance(), buf); f << buf << "\n";
        }
        f.close();
    }
    static void saveAllDoctors(Storage<Doctor>& store) {
        ofstream f("doctors.txt");
        Doctor* arr = store.getAll();
        char buf[30];
        for (int i = 0; i < store.size(); i++) {
            intToStr(arr[i].getID(), buf);   f << buf << ",";
            f << arr[i].getName()            << ",";
            f << arr[i].getSpecialization()  << ",";
            f << arr[i].getContact()         << ",";
            f << arr[i].getPassword()        << ",";
            Validator::floatToStr(arr[i].getFee(), buf); f << buf << "\n";
        }
        f.close();
    }
    static void saveAllAppointments(Storage<Appointment>& store) {
        ofstream f("appointments.txt");
        Appointment* arr = store.getAll();
        char buf[30];
        for (int i = 0; i < store.size(); i++) {
            intToStr(arr[i].getID(), buf);        f << buf << ",";
            intToStr(arr[i].getPatientID(), buf); f << buf << ",";
            intToStr(arr[i].getDoctorID(), buf);  f << buf << ",";
            f << arr[i].getDate()   << ",";
            f << arr[i].getSlot()   << ",";
            f << arr[i].getStatus() << "\n";
        }
        f.close();
    }
    static void saveAllBills(Storage<Bill>& store) {
        ofstream f("bills.txt");
        Bill* arr = store.getAll();
        char buf[30];
        for (int i = 0; i < store.size(); i++) {
            intToStr(arr[i].getID(), buf);            f << buf << ",";
            intToStr(arr[i].getPatientID(), buf);     f << buf << ",";
            intToStr(arr[i].getAppointmentID(), buf); f << buf << ",";
            Validator::floatToStr(arr[i].getAmount(), buf); f << buf << ",";
            f << arr[i].getStatus() << ",";
            f << arr[i].getDate()   << "\n";
        }
        f.close();
    }
    static void saveAllPrescriptions(Storage<Prescription>& store) {
        ofstream f("prescriptions.txt");
        Prescription* arr = store.getAll();
        char buf[30];
        for (int i = 0; i < store.size(); i++) {
            intToStr(arr[i].getID(), buf);            f << buf << ",";
            intToStr(arr[i].getAppointmentID(), buf); f << buf << ",";
            intToStr(arr[i].getPatientID(), buf);     f << buf << ",";
            intToStr(arr[i].getDoctorID(), buf);      f << buf << ",";
            f << arr[i].getDate()      << ",";
            f << arr[i].getMedicines() << ",";
            f << arr[i].getNotes()     << "\n";
        }
        f.close();
    }
    // APPEND functions (add single new record)
    static void appendAppointment(const Appointment& a) {
        ofstream f("appointments.txt", ios::app);
        char buf[30];
        intToStr(a.getID(), buf);        f << buf << ",";
        intToStr(a.getPatientID(), buf); f << buf << ",";
        intToStr(a.getDoctorID(), buf);  f << buf << ",";
        f << a.getDate()   << ",";
        f << a.getSlot()   << ",";
        f << a.getStatus() << "\n";
        f.close();
    }
    static void appendBill(const Bill& b) {
        ofstream f("bills.txt", ios::app);
        char buf[30];
        intToStr(b.getID(), buf);            f << buf << ",";
        intToStr(b.getPatientID(), buf);     f << buf << ",";
        intToStr(b.getAppointmentID(), buf); f << buf << ",";
        Validator::floatToStr(b.getAmount(), buf); f << buf << ",";
        f << b.getStatus() << ",";
        f << b.getDate()   << "\n";
        f.close();
    }
    static void appendPrescription(const Prescription& p) {
        ofstream f("prescriptions.txt", ios::app);
        char buf[30];
        intToStr(p.getID(), buf);            f << buf << ",";
        intToStr(p.getAppointmentID(), buf); f << buf << ",";
        intToStr(p.getPatientID(), buf);     f << buf << ",";
        intToStr(p.getDoctorID(), buf);      f << buf << ",";
        f << p.getDate()      << ",";
        f << p.getMedicines() << ",";
        f << p.getNotes()     << "\n";
        f.close();
    }
    static void appendDoctor(const Doctor& d) {
        ofstream f("doctors.txt", ios::app);
        char buf[30];
        intToStr(d.getID(), buf); f << buf << ",";
        f << d.getName()         << ",";
        f << d.getSpecialization()<< ",";
        f << d.getContact()      << ",";
        f << d.getPassword()     << ",";
        Validator::floatToStr(d.getFee(), buf); f << buf << "\n";
        f.close();
    }
    // SECURITY LOG
    static void logSecurityEvent(const char* role, const char* enteredID,
                                  const char* result) {
        ofstream f("security_log.txt", ios::app);
        // Get timestamp
        time_t now = time(nullptr);
        char ts[30];
        strftime(ts, 30, "%d-%m-%Y %H:%M:%S", localtime(&now));
        f << ts << "," << role << "," << enteredID << "," << result << "\n";
        f.close();
    }

    static void readSecurityLog() {
        ifstream f("security_log.txt");
        if (!f.is_open()) {
            cout << "No security events logged." << endl;
            return;
        }
        char line[300];
        bool empty = true;
        while (f.getline(line, 300)) {
            if (line[0] == '\0' || line[0] == '\r') continue;
            cout << line << endl;
            empty = false;
        }
        if (empty) cout << "No security events logged." << endl;
        f.close();
    }
    // DISCHARGE: archive patient data to discharged.txt
    static void archiveAndDischargePatient(int patientID,
                                            Storage<Patient>&      patients,
                                            Storage<Appointment>&  appointments,
                                            Storage<Bill>&         bills,
                                            Storage<Prescription>& prescriptions) {
        ofstream df("discharged.txt", ios::app);
        char buf[30];
        // Archive patient row
        Patient* p = patients.findByID(patientID);
        if (p) {
            intToStr(p->getID(), buf);           df << buf << ",";
            df << p->getName()                   << ",";
            intToStr(p->getAge(), buf);          df << buf << ",";
            df << p->getGender()                 << ",";
            df << p->getContact()                << ",";
            df << p->getPassword()               << ",";
            Validator::floatToStr(p->getBalance(), buf); df << buf << "\n";
        }
        df.close();

        // Append appointments/bills/prescriptions to discharged.txt
        ofstream df2("discharged.txt", ios::app);
        Appointment* apArr = appointments.getAll();
        for (int i = 0; i < appointments.size(); i++) {
            if (apArr[i].getPatientID() == patientID) {
                intToStr(apArr[i].getID(), buf);         df2 << buf << ",";
                intToStr(apArr[i].getPatientID(), buf);  df2 << buf << ",";
                intToStr(apArr[i].getDoctorID(), buf);   df2 << buf << ",";
                df2 << apArr[i].getDate()   << ",";
                df2 << apArr[i].getSlot()   << ",";
                df2 << apArr[i].getStatus() << "\n";
            }
        }
        Bill* bArr = bills.getAll();
        for (int i = 0; i < bills.size(); i++) {
            if (bArr[i].getPatientID() == patientID) {
                intToStr(bArr[i].getID(), buf);            df2 << buf << ",";
                intToStr(bArr[i].getPatientID(), buf);     df2 << buf << ",";
                intToStr(bArr[i].getAppointmentID(), buf); df2 << buf << ",";
                Validator::floatToStr(bArr[i].getAmount(), buf); df2 << buf << ",";
                df2 << bArr[i].getStatus() << ",";
                df2 << bArr[i].getDate()   << "\n";
            }
        }
        Prescription* prArr = prescriptions.getAll();
        for (int i = 0; i < prescriptions.size(); i++) {
            if (prArr[i].getPatientID() == patientID) {
                intToStr(prArr[i].getID(), buf);            df2 << buf << ",";
                intToStr(prArr[i].getAppointmentID(), buf); df2 << buf << ",";
                intToStr(prArr[i].getPatientID(), buf);     df2 << buf << ",";
                intToStr(prArr[i].getDoctorID(), buf);      df2 << buf << ",";
                df2 << prArr[i].getDate()      << ",";
                df2 << prArr[i].getMedicines() << ",";
                df2 << prArr[i].getNotes()     << "\n";
            }
        }
        df2.close();

        // Now remove from in-memory stores
        patients.removeByID(patientID);

        // Remove appointments
        int toRemove[100]; int rc = 0;
        for (int i = 0; i < appointments.size(); i++)
            if (apArr[i].getPatientID() == patientID)
                toRemove[rc++] = apArr[i].getID();
        for (int i = 0; i < rc; i++) appointments.removeByID(toRemove[i]);

        // Remove bills
        rc = 0;
        for (int i = 0; i < bills.size(); i++)
            if (bArr[i].getPatientID() == patientID)
                toRemove[rc++] = bArr[i].getID();
        for (int i = 0; i < rc; i++) bills.removeByID(toRemove[i]);

        // Remove prescriptions
        rc = 0;
        for (int i = 0; i < prescriptions.size(); i++)
            if (prArr[i].getPatientID() == patientID)
                toRemove[rc++] = prArr[i].getID();
        for (int i = 0; i < rc; i++) prescriptions.removeByID(toRemove[i]);

        // Persist all files
        saveAllPatients(patients);
        saveAllAppointments(appointments);
        saveAllBills(bills);
        saveAllPrescriptions(prescriptions);
    }
};

#endif