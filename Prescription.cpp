#include "Prescription.h"

Prescription::Prescription() : prescriptionID(0), appointmentID(0),
                               patientID(0), doctorID(0) {
    date[0] = '\0';
    medicines[0] = '\0';
    notes[0] = '\0';
}

void Prescription::strCopy(char* dest, const char* src, int maxLen) const {
    int i = 0;
    while (src[i] != '\0' && i < maxLen - 1) {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

void Prescription::setData(int pid, int apid, int patid, int did,
                           const char* d, const char* med, const char* n) {
    prescriptionID = pid;
    appointmentID = apid;
    patientID = patid;
    doctorID = did;
    strCopy(date, d, 20);
    strCopy(medicines, med, 500);
    strCopy(notes, n, 300);
}

int Prescription::getID() const {
    return prescriptionID;
}

int Prescription::getAppointmentID() const {
    return appointmentID;
}

int Prescription::getPatientID() const {
    return patientID;
}

int Prescription::getDoctorID() const {
    return doctorID;
}

const char* Prescription::getDate() const {
    return date;
}

const char* Prescription::getMedicines() const {
    return medicines;
}

const char* Prescription::getNotes() const {
    return notes;
}

bool Prescription::operator==(int pid) const {
    return prescriptionID == pid;
}