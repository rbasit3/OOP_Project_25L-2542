#ifndef PATIENTMENU_H
#define PATIENTMENU_H
#include "Patient.h"
#include "Doctor.h"
#include "Appointment.h"
#include "Bill.h"
#include "Prescription.h"
#include "Storage.h"
#include "FileHandler.h"
#include "Validator.h"
#include "HospitalException.h"
#include <iostream>
using namespace std;
// Insertion sort appointments by date ascending
static void sortAppointmentsAsc(Appointment* arr, int n) {
    for (int i = 1; i < n; i++) {
        Appointment key = arr[i];
        int j = i - 1;
        while (j >= 0 && Validator::compareDates(arr[j].getDate(), key.getDate()) > 0) {
            arr[j+1] = arr[j];
            j--;
        }
        arr[j+1] = key;
    }
}
// Insertion sort prescriptions by date descending
static void sortPrescriptionsDesc(Prescription* arr, int n) {
    for (int i = 1; i < n; i++) {
        Prescription key = arr[i];
        int j = i - 1;
        while (j >= 0 && Validator::compareDates(arr[j].getDate(), key.getDate()) < 0) {
            arr[j+1] = arr[j];
            j--;
        }
        arr[j+1] = key;
    }
}
static void bookAppointment(Patient& patient, Storage<Doctor>& doctors, Storage<Appointment>& appointments, Storage<Bill>& bills) {
    char spec[60];
    cout << "Enter specialization to search (e.g. Cardiology): ";
    Validator::readLine(spec, 60);
    // Collect matching doctors
    Doctor* docArr = doctors.getAll();
    int matchCount = 0;
    for (int i = 0; i < doctors.size(); i++) {
        if (Validator::strEqualCI(docArr[i].getSpecialization(), spec)) {
            cout << "Doctor ID: " << docArr[i].getID()
                 << " | Name: "   << docArr[i].getName()
                 << " | Fee: PKR "<< docArr[i].getFee() << endl;
            matchCount++;
        }
    }
    if (matchCount == 0) {
        cout << "No doctors available for that specialization." << endl;
        return;
    }
    // Select doctor
    char input[20];
    cout << "Enter Doctor ID: ";
    Validator::readLine(input, 20);
    int docID = Validator::parseInt(input);
    Doctor* doc = doctors.findByID(docID);
    if (!doc) { cout << "Doctor not found." << endl; return; }
    // Validate date (3 attempts)
    char date[20];
    int attempts = 0;
    while (attempts < 3) {
        cout << "Enter date (DD-MM-YYYY): ";
        Validator::readLine(date, 20);
        if (Validator::isValidDate(date)) break;
        cout << "Invalid date. Use format DD-MM-YYYY." << endl;
        attempts++;
    }
    if (attempts == 3 && !Validator::isValidDate(date)) return;
    // Show available slots
    const char* allSlots[] = {"09:00","10:00","11:00","12:00",
                               "13:00","14:00","15:00","16:00"};
    auto showSlots = [&]() {
        cout << "Available time slots:" << endl;
        Appointment* apArr = appointments.getAll();
        for (int s = 0; s < 8; s++) {
            bool taken = false;
            for (int i = 0; i < appointments.size(); i++) {
                if (apArr[i].getDoctorID() == docID &&
                    Validator::strEqual(apArr[i].getDate(), date) &&
                    Validator::strEqual(apArr[i].getSlot(), allSlots[s]) &&
                    !Validator::strEqual(apArr[i].getStatus(), "cancelled")) {
                    taken = true; break;
                }
            }
            if (!taken) cout << "  " << allSlots[s] << endl;
        }
    };
    showSlots();
    // Select slot
    char slot[10];
    bool slotBooked = false;
    do {
        slotBooked = false;
        cout << "Enter time slot (e.g. 09:00): ";
        Validator::readLine(slot, 10);
        if (!Validator::isValidSlot(slot)) {
            cout << "Invalid slot. Please choose from the list above." << endl;
            showSlots(); slotBooked = true; continue;
        }
        // Check conflict
        Appointment* apArr = appointments.getAll();
        for (int i = 0; i < appointments.size(); i++) {
            if (apArr[i].getDoctorID() == docID &&
                Validator::strEqual(apArr[i].getDate(), date) &&
                Validator::strEqual(apArr[i].getSlot(), slot) &&
                !Validator::strEqual(apArr[i].getStatus(), "cancelled")) {
                try {
                    throw SlotUnavailableException();
                } catch (SlotUnavailableException& e) {
                    cout << e.what() << endl;
                    showSlots();
                    slotBooked = true;
                }
                break;
            }
        }
    } while (slotBooked);

    // Check balance
    if (patient.getBalance() < doc->getFee()) {
        try {
            throw InsufficientFundsException("Insufficient funds. Please top up your balance.");
        } catch (InsufficientFundsException& e) {
            cout << e.what() << endl;
        }
        return;
    }
    // Deduct fee
    patient -= doc->getFee();
    // Generate new appointment ID
    int maxAID = 0;
    Appointment* apArr2 = appointments.getAll();
    for (int i = 0; i < appointments.size(); i++)
        if (apArr2[i].getID() > maxAID) maxAID = apArr2[i].getID();
    int newAID = maxAID + 1;
    // Create appointment
    Appointment newAp;
    newAp.setData(newAID, patient.getID(), docID, date, slot, "pending");
    appointments.add(newAp);
    FileHandler::appendAppointment(newAp);
    // Generate bill ID
    int maxBID = 0;
    Bill* bArr = bills.getAll();
    for (int i = 0; i < bills.size(); i++)
        if (bArr[i].getID() > maxBID) maxBID = bArr[i].getID();
    int newBID = maxBID + 1;
    Bill newBill;
    newBill.setData(newBID, patient.getID(), newAID, doc->getFee(), "unpaid", date);
    bills.add(newBill);
    FileHandler::appendBill(newBill);
    cout << "Appointment booked successfully. Appointment ID: " << newAID << endl;
}

//Cancel Appointment
static void cancelAppointment(Patient& patient,
                               Storage<Doctor>&      doctors,
                               Storage<Appointment>& appointments,
                               Storage<Bill>&        bills,
                               Storage<Patient>&     patients) {
    Appointment* apArr = appointments.getAll();
    bool hasPending = false;
    cout << "Appointment ID | Doctor Name | Date | Time Slot" << endl;
    cout << "---------------------------------------------------" << endl;
    for (int i = 0; i < appointments.size(); i++) {
        if (apArr[i].getPatientID() == patient.getID() &&
            Validator::strEqual(apArr[i].getStatus(), "pending")) {
            Doctor* d = doctors.findByID(apArr[i].getDoctorID());
            cout << apArr[i].getID() << " | "
                 << (d ? d->getName() : "Unknown") << " | "
                 << apArr[i].getDate() << " | "
                 << apArr[i].getSlot() << endl;
            hasPending = true;
        }
    }
    if (!hasPending) { cout << "You have no pending appointments." << endl; return; }

    char input[20];
    cout << "Enter Appointment ID to cancel: ";
    Validator::readLine(input, 20);
    int aid = Validator::parseInt(input);

    Appointment* ap = appointments.findByID(aid);
    if (!ap || ap->getPatientID() != patient.getID() ||
        !Validator::strEqual(ap->getStatus(), "pending")) {
        cout << "Invalid appointment ID." << endl; return;
    }
    // Get doctor fee for refund
    Doctor* d = doctors.findByID(ap->getDoctorID());
    float fee = d ? d->getFee() : 0.0f;
    // Update appointment status
    ap->setStatus("cancelled");
    FileHandler::saveAllAppointments(appointments);
    // Refund balance
    patient += fee;
    FileHandler::saveAllPatients(patients);
    // Update bill
    Bill* bArr = bills.getAll();
    for (int i = 0; i < bills.size(); i++) {
        if (bArr[i].getAppointmentID() == aid) {
            bArr[i].setStatus("cancelled");
            break;
        }
    }
    FileHandler::saveAllBills(bills);
    char buf[30];
    Validator::floatToStr(fee, buf);
    cout << "Appointment cancelled. PKR " << buf
         << " refunded to your balance." << endl;
}
//View My Appointments
static void viewMyAppointments(const Patient& patient,
                                Storage<Doctor>&      doctors,
                                Storage<Appointment>& appointments) {
    // Collect patient's appointments
    Appointment temp[100]; int tc = 0;
    Appointment* apArr = appointments.getAll();
    for (int i = 0; i < appointments.size(); i++)
        if (apArr[i].getPatientID() == patient.getID())
            temp[tc++] = apArr[i];

    if (tc == 0) { cout << "No appointments found." << endl; return; }
    // Sort ascending by date
    sortAppointmentsAsc(temp, tc);

    cout << "ID | Doctor Name | Specialization | Date | Time Slot | Status" << endl;
    cout << "----------------------------------------------------------------" << endl;
    for (int i = 0; i < tc; i++) {
        Doctor* d = doctors.findByID(temp[i].getDoctorID());
        cout << temp[i].getID() << " | "
             << (d ? d->getName() : "Unknown") << " | "
             << (d ? d->getSpecialization() : "N/A") << " | "
             << temp[i].getDate() << " | "
             << temp[i].getSlot() << " | "
             << temp[i].getStatus() << endl;
    }
}

//View My Medical Records
static void viewMyMedicalRecords(const Patient& patient,
                                  Storage<Doctor>&       doctors,
                                  Storage<Appointment>&  appointments,
                                  Storage<Prescription>& prescriptions) {
    Prescription temp[100]; int tc = 0;
    Prescription* prArr = prescriptions.getAll();
    for (int i = 0; i < prescriptions.size(); i++)
        if (prArr[i].getPatientID() == patient.getID())
            temp[tc++] = prArr[i];

    if (tc == 0) { cout << "No medical records found." << endl; return; }

    sortPrescriptionsDesc(temp, tc);

    cout << "Date | Doctor Name | Medicines | Notes" << endl;
    cout << "----------------------------------------" << endl;
    for (int i = 0; i < tc; i++) {
        Appointment* ap = appointments.findByID(temp[i].getAppointmentID());
        Doctor* d = doctors.findByID(temp[i].getDoctorID());
        cout << temp[i].getDate() << " | "
             << (d ? d->getName() : "Unknown") << " | "
             << temp[i].getMedicines() << " | "
             << temp[i].getNotes() << endl;
        (void)ap;
    }
}

//View My Bills
static void viewMyBills(const Patient& patient, Storage<Bill>& bills) {
    Bill* bArr = bills.getAll();
    bool found = false;
    float totalUnpaid = 0.0f;
    cout << "Bill ID | Appointment ID | Amount (PKR) | Status | Date" << endl;
    cout << "----------------------------------------------------------" << endl;
    for (int i = 0; i < bills.size(); i++) {
        if (bArr[i].getPatientID() == patient.getID()) {
            char buf[30];
            Validator::floatToStr(bArr[i].getAmount(), buf);
            cout << bArr[i].getID()            << " | "
                 << bArr[i].getAppointmentID() << " | "
                 << "PKR " << buf              << " | "
                 << bArr[i].getStatus()        << " | "
                 << bArr[i].getDate()          << endl;
            if (bArr[i].isUnpaid()) totalUnpaid += bArr[i].getAmount();
            found = true;
        }
    }
    if (!found) { cout << "No bills found." << endl; return; }
    char buf[30];
    Validator::floatToStr(totalUnpaid, buf);
    cout << "\nTotal Outstanding Unpaid: PKR " << buf << endl;
}

//Pay Bill
static void payBill(Patient& patient, Storage<Bill>& bills,
                    Storage<Patient>& patients) {
    Bill* bArr = bills.getAll();
    bool hasUnpaid = false;
    cout << "Unpaid Bills:" << endl;
    cout << "Bill ID | Appointment ID | Amount (PKR) | Date" << endl;
    for (int i = 0; i < bills.size(); i++) {
        if (bArr[i].getPatientID() == patient.getID() && bArr[i].isUnpaid()) {
            char buf[30]; Validator::floatToStr(bArr[i].getAmount(), buf);
            cout << bArr[i].getID()            << " | "
                 << bArr[i].getAppointmentID() << " | PKR "
                 << buf << " | " << bArr[i].getDate() << endl;
            hasUnpaid = true;
        }
    }
    if (!hasUnpaid) { cout << "No unpaid bills." << endl; return; }

    char input[20];
    cout << "Enter Bill ID to pay: ";
    Validator::readLine(input, 20);
    int bid = Validator::parseInt(input);

    Bill* bill = bills.findByID(bid);
    if (!bill || bill->getPatientID() != patient.getID() || !bill->isUnpaid()) {
        cout << "Invalid bill ID." << endl; return;
    }

    if (patient.getBalance() < bill->getAmount()) {
        try { throw InsufficientFundsException(); }
        catch (InsufficientFundsException& e) { cout << e.what() << endl; }
        return;
    }

    patient -= bill->getAmount();
    bill->setStatus("paid");
    FileHandler::saveAllBills(bills);
    FileHandler::saveAllPatients(patients);

    char buf[30]; Validator::floatToStr(patient.getBalance(), buf);
    cout << "Bill paid successfully. Remaining balance: PKR " << buf << endl;
}

//Top Up Balance
static void topUpBalance(Patient& patient, Storage<Patient>& patients) {
    int attempts = 0;
    while (attempts < 3) {
        char input[20];
        cout << "Enter amount to add (PKR): ";
        Validator::readLine(input, 20);
        if (!Validator::isPositiveFloat(input)) {
            try { throw InvalidInputException("Invalid amount. Must be a positive number greater than 0."); }
            catch (InvalidInputException& e) { cout << e.what() << endl; }
            attempts++; continue;
        }
        float amount = Validator::parseFloat(input);
        patient += amount;
        FileHandler::saveAllPatients(patients);
        char buf[30]; Validator::floatToStr(patient.getBalance(), buf);
        cout << "Balance updated. New balance: PKR " << buf << endl;
        return;
    }
}

//Patient Menu Main Loop
static void runPatientMenu(Patient& patient,
                            Storage<Patient>&      patients,
                            Storage<Doctor>&       doctors,
                            Storage<Appointment>&  appointments,
                            Storage<Bill>&         bills,
                            Storage<Prescription>& prescriptions) {
    char input[10];
    int choice;
    do {
        char buf[30]; Validator::floatToStr(patient.getBalance(), buf);
        cout << "\nWelcome, " << patient.getName() << endl;
        cout << "Balance: PKR " << buf << endl;
        cout << "========================" << endl;
        cout << "1. Book Appointment"       << endl;
        cout << "2. Cancel Appointment"     << endl;
        cout << "3. View My Appointments"   << endl;
        cout << "4. View My Medical Records"<< endl;
        cout << "5. View My Bills"          << endl;
        cout << "6. Pay Bill"               << endl;
        cout << "7. Top Up Balance"         << endl;
        cout << "8. Logout"                 << endl;
        cout << "Choice: ";
        Validator::readLine(input, 10);
        choice = Validator::parseInt(input);

        switch (choice) {
            case 1: 
                bookAppointment(patient, doctors, appointments, bills);
                    // Update patient balance in file (done inside helper but patient ref is shared)
                FileHandler::saveAllPatients(patients);
                break;
            case 2: cancelAppointment(patient, doctors, appointments, bills, patients); break;
            case 3: viewMyAppointments(patient, doctors, appointments); break;
            case 4: viewMyMedicalRecords(patient, doctors, appointments, prescriptions); break;
            case 5: viewMyBills(patient, bills); break;
            case 6: payBill(patient, bills, patients); break;
            case 7: topUpBalance(patient, patients); break;
            case 8: cout << "Logging out..." << endl; break;
            default: cout << "Invalid choice." << endl; break;
        }
    } while (choice != 8);
}

#endif