#ifndef BILL_H
#define BILL_H

#include <iostream>
using namespace std;

// Represents a charge generated from an appointment
class Bill {
private:
    int billID;
    int patientID;
    int appointmentID;
    float amount;
    char status[20];   // unpaid | paid | cancelled
    char date[20];     // DD-MM-YYYY

    void strCopy(char* dest, const char* src, int maxLen) const;
    bool strEqual(const char* a, const char* b) const;

public:
    Bill();

    void setData(int bid, int pid, int apid, float amt,
                 const char* st, const char* d);

    void setStatus(const char* st);

    int getID() const;
    int getPatientID() const;
    int getAppointmentID() const;
    float getAmount() const;
    const char* getStatus() const;
    const char* getDate() const;

    bool isUnpaid() const;
    bool isCancelled() const;
    bool isPaid() const;

    bool operator==(int bid) const;
};

#endif