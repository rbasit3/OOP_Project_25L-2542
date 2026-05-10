#ifndef PRESCRIPTION_H
#define PRESCRIPTION_H

#include <iostream>
using namespace std;

// Represents medicines and notes written by a doctor
// for a completed appointment
class Prescription {
private:
    int prescriptionID;
    int appointmentID;
    int patientID;
    int doctorID;
    char date[20];          // DD-MM-YYYY
    char medicines[500];
    char notes[300];

    void strCopy(char* dest, const char* src, int maxLen) const;

public:
    Prescription();

    void setData(int pid, int apid, int patid, int did,
                 const char* d, const char* med, const char* n);

    int getID() const;
    int getAppointmentID() const;
    int getPatientID() const;
    int getDoctorID() const;
    const char* getDate() const;
    const char* getMedicines() const;
    const char* getNotes() const;

    bool operator==(int pid) const;
};

#endif