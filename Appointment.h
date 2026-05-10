#ifndef APPOINTMENT_H
#define APPOINTMENT_H

#include <iostream>
using namespace std;

// Represents a single scheduled appointment
class Appointment {
private:
    int appointmentID;
    int patientID;
    int doctorID;
    char date[20];      // DD-MM-YYYY
    char slot[10];      // HH:MM
    char status[20];    // pending | completed | cancelled | no-show

    void strCopy(char* dest, const char* src, int maxLen) const;
    bool strEqual(const char* a, const char* b) const;

public:
    Appointment();

    void setData(int aid, int pid, int did,
                 const char* d, const char* s, const char* st);

    void setStatus(const char* st);

    int getID() const;
    int getPatientID() const;
    int getDoctorID() const;
    const char* getDate() const;
    const char* getSlot() const;
    const char* getStatus() const;

    // Operator Overloads
    bool operator==(const Appointment& other) const;
    bool operator==(int aid) const;

    friend ostream& operator<<(ostream& out, const Appointment& a);
};

#endif