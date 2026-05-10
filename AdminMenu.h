#ifndef ADMINMENU_H
#define ADMINMENU_H
#include "Admin.h"
#include "Patient.h"
#include "Doctor.h"
#include "Appointment.h"
#include "Bill.h"
#include "Prescription.h"
#include "Storage.h"
#include "FileHandler.h"
#include "Validator.h"
#include <iostream>
using namespace std;
// All Admin menu functions
// Sort appointments by date descending
static void sortApptDesc(Appointment* arr, int n) {
    for (int i = 1; i < n; i++) {
        Appointment key = arr[i];
        int j = i - 1;
        while (j >= 0 && Validator::compareDates(arr[j].getDate(), key.getDate()) < 0) {
            arr[j+1] = arr[j]; j--;
        }
        arr[j+1] = key;
    }
}

//Add Doctor
static void adminAddDoctor(Storage<Doctor>& doctors) {
    char name[60], spec[60], contact[15], pass[30], feeStr[20];

    cout << "Enter name (max 50 chars): ";
    Validator::readLine(name, 51);

    cout << "Enter specialization (max 50 chars): ";
    Validator::readLine(spec, 51);

    // Contact: exactly 11 digits
    while (true) {
        cout << "Enter contact (11 digits): ";
        Validator::readLine(contact, 15);
        if (Validator::isValidContact(contact)) break;
        cout << "Invalid contact. Must be exactly 11 numeric digits." << endl;
    }

    // Password: min 6 chars
    while (true) {
        cout << "Enter password (min 6 chars): ";
        Validator::readLine(pass, 30);
        if (Validator::isValidPassword(pass)) break;
        cout << "Password must be at least 6 characters." << endl;
    }

    // Fee: positive float
    while (true) {
        cout << "Enter consultation fee (PKR): ";
        Validator::readLine(feeStr, 20);
        if (Validator::isPositiveFloat(feeStr)) break;
        cout << "Fee must be a positive number." << endl;
    }
    float fee = Validator::parseFloat(feeStr);

    // Generate new doctor ID
    int maxID = 0;
    Doctor* dArr = doctors.getAll();
    for (int i = 0; i < doctors.size(); i++)
        if (dArr[i].getID() > maxID) maxID = dArr[i].getID();
    int newID = maxID + 1;

    Doctor d;
    d.setData(newID, name, spec, contact, pass, fee);
    doctors.add(d);
    FileHandler::appendDoctor(d);
    cout << "Doctor added successfully. ID: " << newID << endl;
}

//Remove Doctor
static void adminRemoveDoctor(Storage<Doctor>&      doctors,
                               Storage<Appointment>& appointments) {
    Doctor* dArr = doctors.getAll();
    cout << "ID | Name | Specialization | Fee" << endl;
    cout << "------------------------------------" << endl;
    for (int i = 0; i < doctors.size(); i++) {
        char buf[30]; Validator::floatToStr(dArr[i].getFee(), buf);
        cout << dArr[i].getID()            << " | "
             << dArr[i].getName()          << " | "
             << dArr[i].getSpecialization()<< " | PKR "
             << buf << endl;
    }
    char input[20];
    cout << "Enter Doctor ID to remove: ";
    Validator::readLine(input, 20);
    int did = Validator::parseInt(input);

    Doctor* d = doctors.findByID(did);
    if (!d) { cout << "Doctor not found." << endl; return; }
    // Check pending appointments
    Appointment* apArr = appointments.getAll();
    for (int i = 0; i < appointments.size(); i++) {
        if (apArr[i].getDoctorID() == did &&
            Validator::strEqual(apArr[i].getStatus(), "pending")) {
            cout << "Cannot remove doctor with pending appointments. "
                    "Cancel or reassign them first." << endl;
            return;
        }
    }

    doctors.removeByID(did);
    FileHandler::saveAllDoctors(doctors);
    cout << "Doctor removed." << endl;
}

//View All Patients
static void adminViewPatients(Storage<Patient>& patients,
                               Storage<Bill>&    bills) {
    Patient* pArr = patients.getAll();
    cout << "ID | Name | Age | Gender | Contact | Balance | Unpaid Bills" << endl;
    cout << "--------------------------------------------------------------" << endl;
    for (int i = 0; i < patients.size(); i++) {
        // Count unpaid bills
        int unpaid = 0;
        Bill* bArr = bills.getAll();
        for (int j = 0; j < bills.size(); j++)
            if (bArr[j].getPatientID() == pArr[i].getID() && bArr[j].isUnpaid())
                unpaid++;
        char buf[30]; Validator::floatToStr(pArr[i].getBalance(), buf);
        cout << pArr[i].getID()      << " | "
             << pArr[i].getName()    << " | "
             << pArr[i].getAge()     << " | "
             << pArr[i].getGender()  << " | "
             << pArr[i].getContact() << " | PKR "
             << buf                  << " | "
             << unpaid               << endl;
    }
}

//View All Doctors
static void adminViewDoctors(Storage<Doctor>& doctors) {
    Doctor* dArr = doctors.getAll();
    cout << "ID | Name | Specialization | Contact | Fee" << endl;
    cout << "--------------------------------------------" << endl;
    for (int i = 0; i < doctors.size(); i++) {
        char buf[30]; Validator::floatToStr(dArr[i].getFee(), buf);
        cout << dArr[i].getID()             << " | "
             << dArr[i].getName()           << " | "
             << dArr[i].getSpecialization() << " | "
             << dArr[i].getContact()        << " | PKR "
             << buf << endl;
    }
}

//View All Appointments
static void adminViewAppointments(Storage<Patient>&     patients,
                                   Storage<Doctor>&      doctors,
                                   Storage<Appointment>& appointments) {
    int n = appointments.size();
    if (n == 0) { cout << "No appointments found." << endl; return; }

    // Copy and sort descending
    Appointment temp[100];
    Appointment* apArr = appointments.getAll();
    for (int i = 0; i < n; i++) temp[i] = apArr[i];
    sortApptDesc(temp, n);

    cout << "ID | Patient Name | Doctor Name | Date | Time Slot | Status" << endl;
    cout << "--------------------------------------------------------------" << endl;
    for (int i = 0; i < n; i++) {
        Patient* p = patients.findByID(temp[i].getPatientID());
        Doctor*  d = doctors.findByID(temp[i].getDoctorID());
        cout << temp[i].getID() << " | "
             << (p ? p->getName() : "Unknown") << " | "
             << (d ? d->getName() : "Unknown") << " | "
             << temp[i].getDate()   << " | "
             << temp[i].getSlot()   << " | "
             << temp[i].getStatus() << endl;
    }
}

//View Unpaid Bills
static void adminViewUnpaidBills(Storage<Patient>& patients,
                                  Storage<Bill>&    bills) {
    char today[20]; Validator::getTodayDate(today);
    Bill* bArr = bills.getAll();
    bool found = false;

    cout << "Bill ID | Patient Name | Amount (PKR) | Date" << endl;
    cout << "----------------------------------------------" << endl;
    for (int i = 0; i < bills.size(); i++) {
        if (!bArr[i].isUnpaid()) continue;
        Patient* p = patients.findByID(bArr[i].getPatientID());
        char buf[30]; Validator::floatToStr(bArr[i].getAmount(), buf);

        // Check overdue (> 7 days before today)
        double diff = Validator::dateDiffDays(today, bArr[i].getDate());
        bool overdue = diff > 7.0;

        cout << bArr[i].getID() << " | "
             << (p ? p->getName() : "Unknown") << " | PKR "
             << buf << " | "
             << bArr[i].getDate();
        if (overdue) cout << " [OVERDUE]";
        cout << endl;
        found = true;
    }
    if (!found) cout << "No unpaid bills." << endl;
}

// Discharge Patient
static void adminDischargePatient(Storage<Patient>&      patients,
                                   Storage<Appointment>&  appointments,
                                   Storage<Bill>&         bills,
                                   Storage<Prescription>& prescriptions) {
    char input[20];
    cout << "Enter Patient ID: ";
    Validator::readLine(input, 20);
    int pid = Validator::parseInt(input);

    Patient* p = patients.findByID(pid);
    if (!p) { cout << "Patient not found." << endl; return; }

    // Check unpaid bills
    Bill* bArr = bills.getAll();
    for (int i = 0; i < bills.size(); i++) {
        if (bArr[i].getPatientID() == pid && bArr[i].isUnpaid()) {
            cout << "Cannot discharge patient with unpaid bills." << endl;
            return;
        }
    }

    // Check pending appointments
    Appointment* apArr = appointments.getAll();
    for (int i = 0; i < appointments.size(); i++) {
        if (apArr[i].getPatientID() == pid &&
            Validator::strEqual(apArr[i].getStatus(), "pending")) {
            cout << "Cannot discharge patient with pending appointments." << endl;
            return;
        }
    }

    FileHandler::archiveAndDischargePatient(pid, patients, appointments,
                                             bills, prescriptions);
    cout << "Patient discharged and archived successfully." << endl;
}

//View Security Log
static void adminViewSecurityLog() {
    FileHandler::readSecurityLog();
}

//Generate Daily Report
static void adminGenerateDailyReport(Storage<Patient>&     patients,
                                      Storage<Doctor>&      doctors,
                                      Storage<Appointment>& appointments,
                                      Storage<Bill>&        bills) {
    char today[20]; Validator::getTodayDate(today);
    cout << "\n=== Daily Report for " << today << " ===" << endl;

    // Appointment counts
    int total=0, pending=0, completed=0, noshow=0, cancelled=0;
    Appointment* apArr = appointments.getAll();
    for (int i = 0; i < appointments.size(); i++) {
        if (Validator::strEqual(apArr[i].getDate(), today)) {
            total++;
            if (Validator::strEqual(apArr[i].getStatus(), "pending"))   pending++;
            else if (Validator::strEqual(apArr[i].getStatus(), "completed")) completed++;
            else if (Validator::strEqual(apArr[i].getStatus(), "no-show"))   noshow++;
            else if (Validator::strEqual(apArr[i].getStatus(), "cancelled")) cancelled++;
        }
    }
    cout << "Total appointments today: " << total
         << " (Pending: " << pending
         << " Completed: " << completed
         << " No-show: " << noshow
         << " Cancelled: " << cancelled << ")" << endl;

    // Revenue: paid bills dated today
    float revenue = 0.0f;
    Bill* bArr = bills.getAll();
    for (int i = 0; i < bills.size(); i++)
        if (Validator::strEqual(bArr[i].getDate(), today) && bArr[i].isPaid())
            revenue += bArr[i].getAmount();
    char buf[30]; Validator::floatToStr(revenue, buf);
    cout << "Revenue collected today (paid bills): PKR " << buf << endl;

    // Patients with outstanding unpaid bills
    cout << "\nPatients with outstanding unpaid bills:" << endl;
    cout << "Patient Name | Total Owed" << endl;
    Patient* pArr = patients.getAll();
    for (int i = 0; i < patients.size(); i++) {
        float owed = 0.0f;
        for (int j = 0; j < bills.size(); j++)
            if (bArr[j].getPatientID() == pArr[i].getID() && bArr[j].isUnpaid())
                owed += bArr[j].getAmount();
        if (owed > 0.0f) {
            Validator::floatToStr(owed, buf);
            cout << pArr[i].getName() << " | PKR " << buf << endl;
        }
    }

    // Doctor-wise summary for today
    cout << "\nDoctor-wise summary for today:" << endl;
    cout << "Doctor Name | Completed | Pending | No-show" << endl;
    Doctor* dArr = doctors.getAll();
    for (int i = 0; i < doctors.size(); i++) {
        int dc=0, dp=0, dn=0;
        for (int j = 0; j < appointments.size(); j++) {
            if (apArr[j].getDoctorID() == dArr[i].getID() &&
                Validator::strEqual(apArr[j].getDate(), today)) {
                if (Validator::strEqual(apArr[j].getStatus(), "completed")) dc++;
                else if (Validator::strEqual(apArr[j].getStatus(), "pending")) dp++;
                else if (Validator::strEqual(apArr[j].getStatus(), "no-show"))  dn++;
            }
        }
        if (dc + dp + dn > 0)
            cout << dArr[i].getName() << " | "
                 << dc << " | " << dp << " | " << dn << endl;
    }
}

//Menu Main Loop
static void runAdminMenu(Storage<Patient>&      patients,
                          Storage<Doctor>&       doctors,
                          Storage<Appointment>&  appointments,
                          Storage<Bill>&         bills,
                          Storage<Prescription>& prescriptions) {
    char input[10]; int choice;
    do {
        cout << "\nAdmin Panel - MediCore" << endl;
        cout << "======================" << endl;
        cout << "1.  Add Doctor"          << endl;
        cout << "2.  Remove Doctor"       << endl;
        cout << "3.  View All Patients"   << endl;
        cout << "4.  View All Doctors"    << endl;
        cout << "5.  View All Appointments"<< endl;
        cout << "6.  View Unpaid Bills"   << endl;
        cout << "7.  Discharge Patient"   << endl;
        cout << "8.  View Security Log"   << endl;
        cout << "9.  Generate Daily Report"<< endl;
        cout << "10. Logout"              << endl;
        cout << "Choice: ";
        Validator::readLine(input, 10);
        choice = Validator::parseInt(input);

        switch (choice) {
            case 1:  adminAddDoctor(doctors); break;
            case 2:  adminRemoveDoctor(doctors, appointments); break;
            case 3:  adminViewPatients(patients, bills); break;
            case 4:  adminViewDoctors(doctors); break;
            case 5:  adminViewAppointments(patients, doctors, appointments); break;
            case 6:  adminViewUnpaidBills(patients, bills); break;
            case 7:  adminDischargePatient(patients, appointments, bills, prescriptions); break;
            case 8:  adminViewSecurityLog(); break;
            case 9:  adminGenerateDailyReport(patients, doctors, appointments, bills); break;
            case 10: cout << "Logging out..." << endl; break;
            default: cout << "Invalid choice." << endl; break;
        }
    } while (choice != 10);
}

#endif