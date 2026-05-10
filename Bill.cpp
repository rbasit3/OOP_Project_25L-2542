#include "Bill.h"

Bill::Bill() : billID(0), patientID(0), appointmentID(0), amount(0.0f) {
    status[0] = '\0';
    date[0] = '\0';
}

void Bill::strCopy(char* dest, const char* src, int maxLen) const {
    int i = 0;
    while (src[i] != '\0' && i < maxLen - 1) {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

bool Bill::strEqual(const char* a, const char* b) const {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) return false;
        i++;
    }
    return a[i] == '\0' && b[i] == '\0';
}

void Bill::setData(int bid, int pid, int apid, float amt,
                   const char* st, const char* d) {
    billID = bid;
    patientID = pid;
    appointmentID = apid;
    amount = amt;
    strCopy(status, st, 20);
    strCopy(date, d, 20);
}

void Bill::setStatus(const char* st) {
    strCopy(status, st, 20);
}

int Bill::getID() const {
    return billID;
}

int Bill::getPatientID() const {
    return patientID;
}

int Bill::getAppointmentID() const {
    return appointmentID;
}

float Bill::getAmount() const {
    return amount;
}

const char* Bill::getStatus() const {
    return status;
}

const char* Bill::getDate() const {
    return date;
}

bool Bill::isUnpaid() const {
    return strEqual(status, "unpaid");
}

bool Bill::isCancelled() const {
    return strEqual(status, "cancelled");
}

bool Bill::isPaid() const {
    return strEqual(status, "paid");
}

bool Bill::operator==(int bid) const {
    return billID == bid;
}