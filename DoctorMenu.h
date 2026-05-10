#ifndef DOCTORMENU_H
#define DOCTORMENU_H

#include "Doctor.h"
#include "Patient.h"
#include "Appointment.h"
#include "Bill.h"
#include "Prescription.h"
#include "Storage.h"
#include "FileHandler.h"
#include "Validator.h"
#include <iostream>
#include <ctime>
using namespace std;
// All Doctor menu functions
// Sort appointments by slot ascending
static void sortApptBySlot(Appointment* arr, int n) {
    for (int i = 1; i < n; i++) {
        Appointment key = arr[i];
        int j = i - 1;
        while (j >= 0 && Validator::compareSlots(arr[j].getSlot(), key.getSlot()) > 0) {
            arr[j+1] = arr[j]; j--;
        }
        arr[j+1] = key;
    }
}
// Sort prescriptions by date descending
static void sortPrescByDate(Prescription* arr, int n) {
    for (int i = 1; i < n; i++) {
        Prescription key = arr[i];
        int j = i - 1;
        while (j >= 0 && Validator::compareDates(arr[j].getDate(), key.getDate()) < 0) {
            arr[j+1] = arr[j]; j--;
        }
        arr[j+1] = key;
    }
}
//View Today's Appointments
static void viewTodayAppointments(const Doctor& doctor,
                                   Storage<Patient>&     patients,
                                   Storage<Appointment>& appointments) {
    char today[20];
    Validator::getTodayDate(today);

    Appointment temp[100]; int tc = 0;
    Appointment* apArr = appointments.getAll();
    for (int i = 0; i < appointments.size(); i++) {
        if (apArr[i].getDoctorID() == doctor.getID() &&
            Validator::strEqual(apArr[i].getDate(), today))
            temp[tc++] = apArr[i];
    }

    if (tc == 0) { cout << "No appointments scheduled for today." << endl; return; }
    sortApptBySlot(temp, tc);

    cout << "Appointment ID | Patient Name | Time Slot | Status" << endl;
    cout << "----------------------------------------------------" << endl;
    for (int i = 0; i < tc; i++) {
        Patient* p = patients.findByID(temp[i].getPatientID());
        cout << temp[i].getID() << " | "
             << (p ? p->getName() : "Unknown") << " | "
             << temp[i].getSlot()   << " | "
             << temp[i].getStatus() << endl;
    }
}

//Mark Appointment Complete
static void markComplete(const Doctor& doctor,
                          Storage<Patient>&     patients,
                          Storage<Appointment>& appointments) {
    char today[20]; Validator::getTodayDate(today);

    // Show today's pending
    Appointment* apArr = appointments.getAll();
    bool has = false;
    cout << "Today's pending appointments:" << endl;
    for (int i = 0; i < appointments.size(); i++) {
        if (apArr[i].getDoctorID() == doctor.getID() &&
            Validator::strEqual(apArr[i].getDate(), today) &&
            Validator::strEqual(apArr[i].getStatus(), "pending")) {
            Patient* p = patients.findByID(apArr[i].getPatientID());
            cout << apArr[i].getID() << " | "
                 << (p ? p->getName() : "Unknown") << " | "
                 << apArr[i].getSlot() << endl;
            has = true;
        }
    }
    if (!has) { cout << "No pending appointments today." << endl; return; }

    char input[20];
    cout << "Enter Appointment ID: ";
    Validator::readLine(input, 20);
    int aid = Validator::parseInt(input);

    Appointment* ap = appointments.findByID(aid);
    if (!ap || ap->getDoctorID() != doctor.getID() ||
        !Validator::strEqual(ap->getDate(), today) ||
        !Validator::strEqual(ap->getStatus(), "pending")) {
        cout << "Invalid appointment ID." << endl; return;
    }

    ap->setStatus("completed");
    FileHandler::saveAllAppointments(appointments);
    cout << "Appointment marked as completed." << endl;
}

//Mark Appointment No-Show
static void markNoShow(const Doctor& doctor,
                        Storage<Patient>&     patients,
                        Storage<Appointment>& appointments,
                        Storage<Bill>&        bills) {
    char today[20]; Validator::getTodayDate(today);

    Appointment* apArr = appointments.getAll();
    bool has = false;
    cout << "Today's pending appointments:" << endl;
    for (int i = 0; i < appointments.size(); i++) {
        if (apArr[i].getDoctorID() == doctor.getID() &&
            Validator::strEqual(apArr[i].getDate(), today) &&
            Validator::strEqual(apArr[i].getStatus(), "pending")) {
            Patient* p = patients.findByID(apArr[i].getPatientID());
            cout << apArr[i].getID() << " | "
                 << (p ? p->getName() : "Unknown") << " | "
                 << apArr[i].getSlot() << endl;
            has = true;
        }
    }
    if (!has) { cout << "No pending appointments today." << endl; return; }

    char input[20];
    cout << "Enter Appointment ID: ";
    Validator::readLine(input, 20);
    int aid = Validator::parseInt(input);

    Appointment* ap = appointments.findByID(aid);
    if (!ap || ap->getDoctorID() != doctor.getID() ||
        !Validator::strEqual(ap->getDate(), today) ||
        !Validator::strEqual(ap->getStatus(), "pending")) {
        cout << "Invalid appointment ID." << endl; return;
    }

    ap->setStatus("no-show");
    FileHandler::saveAllAppointments(appointments);

    // Cancel corresponding bill (no refund)
    Bill* bArr = bills.getAll();
    for (int i = 0; i < bills.size(); i++) {
        if (bArr[i].getAppointmentID() == aid) {
            bArr[i].setStatus("cancelled");
            break;
        }
    }
    FileHandler::saveAllBills(bills);
    cout << "Appointment marked as no-show." << endl;
}

//Write Prescription
static void writePrescription(const Doctor& doctor,
                               Storage<Appointment>&  appointments,
                               Storage<Prescription>& prescriptions) {
    char input[20];
    cout << "Enter Appointment ID: ";
    Validator::readLine(input, 20);
    int aid = Validator::parseInt(input);

    Appointment* ap = appointments.findByID(aid);
    if (!ap || ap->getDoctorID() != doctor.getID() ||
        !Validator::strEqual(ap->getStatus(), "completed")) {
        cout << "Invalid appointment ID (must be completed and yours)." << endl;
        return;
    }

    // Check if prescription already exists
    Prescription* prArr = prescriptions.getAll();
    for (int i = 0; i < prescriptions.size(); i++) {
        if (prArr[i].getAppointmentID() == aid) {
            cout << "Prescription already written for this appointment." << endl;
            return;
        }
    }

    char medicines[500];
    cout << "Enter medicines (format: MedicineName Dosage; e.g. Paracetamol 500mg;Amoxicillin 250mg): ";
    Validator::readLine(medicines, 500);

    char notes[300];
    cout << "Enter notes (max 300 chars): ";
    Validator::readLine(notes, 300);

    // Generate prescription ID
    int maxPID = 0;
    for (int i = 0; i < prescriptions.size(); i++)
        if (prArr[i].getID() > maxPID) maxPID = prArr[i].getID();
    int newPID = maxPID + 1;

    Prescription p;
    p.setData(newPID, aid, ap->getPatientID(), doctor.getID(),
              ap->getDate(), medicines, notes);
    prescriptions.add(p);
    FileHandler::appendPrescription(p);
    cout << "Prescription saved." << endl;
}

//View Patient Medical History
static void viewPatientHistory(const Doctor& doctor,
                                Storage<Patient>&      patients,
                                Storage<Appointment>&  appointments,
                                Storage<Prescription>& prescriptions) {
    char input[20];
    cout << "Enter Patient ID: ";
    Validator::readLine(input, 20);
    int pid = Validator::parseInt(input);

    Patient* p = patients.findByID(pid);
    if (!p) { cout << "Access denied. You can only view records of your own patients." << endl; return; }

    // Check at least one completed appointment with this doctor
    Appointment* apArr = appointments.getAll();
    bool valid = false;
    for (int i = 0; i < appointments.size(); i++) {
        if (apArr[i].getPatientID() == pid &&
            apArr[i].getDoctorID() == doctor.getID() &&
            Validator::strEqual(apArr[i].getStatus(), "completed")) {
            valid = true; break;
        }
    }
    if (!valid) {
        cout << "Access denied. You can only view records of your own patients." << endl;
        return;
    }

    // Collect prescriptions written by this doctor for this patient
    Prescription temp[100]; int tc = 0;
    Prescription* prArr = prescriptions.getAll();
    for (int i = 0; i < prescriptions.size(); i++)
        if (prArr[i].getPatientID() == pid && prArr[i].getDoctorID() == doctor.getID())
            temp[tc++] = prArr[i];

    if (tc == 0) { cout << "No records found." << endl; return; }
    sortPrescByDate(temp, tc);

    cout << "Date | Medicines | Notes" << endl;
    cout << "-------------------------" << endl;
    for (int i = 0; i < tc; i++)
        cout << temp[i].getDate() << " | " << temp[i].getMedicines()
             << " | " << temp[i].getNotes() << endl;
}

//Menu Main Loop
static void runDoctorMenu(Doctor& doctor,
                           Storage<Patient>&      patients,
                           Storage<Doctor>&       /*doctors*/,
                           Storage<Appointment>&  appointments,
                           Storage<Bill>&         bills,
                           Storage<Prescription>& prescriptions) {
    char input[10]; int choice;
    do {
        cout << "\nWelcome, Dr. " << doctor.getName()
             << " | Specialization: " << doctor.getSpecialization() << endl;
        cout << "===============================================" << endl;
        cout << "1. View Today's Appointments"     << endl;
        cout << "2. Mark Appointment Complete"     << endl;
        cout << "3. Mark Appointment No-Show"      << endl;
        cout << "4. Write Prescription"            << endl;
        cout << "5. View Patient Medical History"  << endl;
        cout << "6. Logout"                        << endl;
        cout << "Choice: ";
        Validator::readLine(input, 10);
        choice = Validator::parseInt(input);

        switch (choice) {
            case 1: viewTodayAppointments(doctor, patients, appointments); break;
            case 2: markComplete(doctor, patients, appointments); break;
            case 3: markNoShow(doctor, patients, appointments, bills); break;
            case 4: writePrescription(doctor, appointments, prescriptions); break;
            case 5: viewPatientHistory(doctor, patients, appointments, prescriptions); break;
            case 6: cout << "Logging out..." << endl; break;
            default: cout << "Invalid choice." << endl; break;
        }
    } while (choice != 6);
}

#endif