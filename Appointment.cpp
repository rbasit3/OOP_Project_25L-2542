#include "Appointment.h"

Appointment::Appointment() : appointmentID(0), patientID(0), doctorID(0) {
    date[0] = '\0';
    slot[0] = '\0';
    status[0] = '\0';
}

void Appointment::strCopy(char* dest, const char* src, int maxLen) const {
    int i = 0;
    while (src[i] != '\0' && i < maxLen - 1) {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

bool Appointment::strEqual(const char* a, const char* b) const {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) return false;
        i++;
    }
    return a[i] == '\0' && b[i] == '\0';
}

void Appointment::setData(int aid, int pid, int did,
                          const char* d, const char* s, const char* st) {
    appointmentID = aid;
    patientID = pid;
    doctorID = did;
    strCopy(date, d, 20);
    strCopy(slot, s, 10);
    strCopy(status, st, 20);
}

void Appointment::setStatus(const char* st) {
    strCopy(status, st, 20);
}

int Appointment::getID() const {
    return appointmentID;
}

int Appointment::getPatientID() const {
    return patientID;
}

int Appointment::getDoctorID() const {
    return doctorID;
}

const char* Appointment::getDate() const {
    return date;
}

const char* Appointment::getSlot() const {
    return slot;
}

const char* Appointment::getStatus() const {
    return status;
}

bool Appointment::operator==(const Appointment& other) const {
    return doctorID == other.doctorID &&
           strEqual(date, other.date) &&
           strEqual(slot, other.slot) &&
           !strEqual(status, "cancelled") &&
           !strEqual(other.status, "cancelled");
}

bool Appointment::operator==(int aid) const {
    return appointmentID == aid;
}

ostream& operator<<(ostream& out, const Appointment& a) {
    out << a.appointmentID << " | "
        << a.patientID << " | "
        << a.doctorID << " | "
        << a.date << " | "
        << a.slot << " | "
        << a.status;
    return out;
}