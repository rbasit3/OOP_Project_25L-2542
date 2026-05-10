#include "HospitalException.h"

void HospitalException::copyMsg(const char* src) {
    int i = 0;
    while (src[i] != '\0' && i < 199) {
        message[i] = src[i];
        i++;
    }
    message[i] = '\0';
}

HospitalException::HospitalException() {
    message[0] = '\0';
}

HospitalException::HospitalException(const char* msg) {
    copyMsg(msg);
}

const char* HospitalException::what() const {
    return message;
}

HospitalException::~HospitalException() {
}

// FileNotFoundException
FileNotFoundException::FileNotFoundException(const char* filename) {
    int i = 0;
    const char* prefix = "File not found: ";

    while (prefix[i] != '\0' && i < 199) {
        message[i] = prefix[i];
        i++;
    }

    int j = 0;
    while (filename[j] != '\0' && i < 199) {
        message[i++] = filename[j++];
    }

    message[i] = '\0';
}

// InsufficientFundsException
InsufficientFundsException::InsufficientFundsException() {
    copyMsg("Insufficient funds. Please top up your balance.");
}

InsufficientFundsException::InsufficientFundsException(const char* msg) {
    copyMsg(msg);
}

// InvalidInputException
InvalidInputException::InvalidInputException() {
    copyMsg("Invalid input. Please try again.");
}

InvalidInputException::InvalidInputException(const char* msg) {
    copyMsg(msg);
}

// SlotUnavailableException
SlotUnavailableException::SlotUnavailableException() {
    copyMsg("That time slot is already booked. Please choose another.");
}

SlotUnavailableException::SlotUnavailableException(const char* msg) {
    copyMsg(msg);
}