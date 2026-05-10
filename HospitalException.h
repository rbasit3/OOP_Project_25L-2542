#ifndef HOSPITALEXCEPTION_H
#define HOSPITALEXCEPTION_H

#include <iostream>
using namespace std;

// Base exception class for all MediCore exceptions
class HospitalException {
protected:
    char message[200];

    void copyMsg(const char* src);

public:
    HospitalException();
    HospitalException(const char* msg);
    virtual const char* what() const;
    virtual ~HospitalException();
};

// Thrown when a required file cannot be opened on startup
class FileNotFoundException : public HospitalException {
public:
    FileNotFoundException(const char* filename);
};

// Thrown when patient balance is less than required amount
class InsufficientFundsException : public HospitalException {
public:
    InsufficientFundsException();
    InsufficientFundsException(const char* msg);
};

// Thrown when user input fails validation
class InvalidInputException : public HospitalException {
public:
    InvalidInputException();
    InvalidInputException(const char* msg);
};

// Thrown when a patient attempts to book an already-occupied slot
class SlotUnavailableException : public HospitalException {
public:
    SlotUnavailableException();
    SlotUnavailableException(const char* msg);
};

#endif