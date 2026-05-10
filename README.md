# MediCore Hospital Management System
MediCore is a C++ hospital management system developed as an Object-Oriented Programming project. It supports three user roles — **Patient**, **Doctor**, and **Admin** — and includes functionalities such as appointment management, billing, prescriptions, medical records, and admin controls.

The project uses **SFML** for the splash, role selection, and login screens, while the main functionalities are handled through **console-based menus**. All records are stored in `.txt` files so that data can be loaded again when the program runs.
---

## Features

### Patient
- Book appointments by doctor specialization
- Cancel pending appointments
- View appointment history
- View medical records and prescriptions
- View all bills
- Pay unpaid bills
- Top up account balance

### Doctor
- View today's appointments
- Mark appointments as completed
- Mark appointments as no-show
- Write prescriptions for completed appointments
- View patient medical history

### Admin
- Add and remove doctors
- View all patients
- View all doctors
- View all appointments
- View unpaid bills
- Discharge eligible patients
- View security log
- Generate daily reports

---

## Project Structure

### Core Classes
- `Person` – abstract base class for all users
- `Patient` – stores patient details and balance
- `Doctor` – stores doctor details, specialization, and fee
- `Admin` – stores administrator credentials
- `Appointment` – manages scheduled appointments
- `Bill` – stores billing records
- `Prescription` – stores medicines and doctor notes

### Utility Classes
- `Storage<T>` – template-based in-memory storage
- `FileHandler` – handles file reading and writing
- `Validator` – validates user input
- `HospitalException` – base class for custom exceptions

---

## OOP Concepts Used
- Classes and objects
- Inheritance
- Abstract classes
- Operator overloading
- Templates
- Exception handling
- File handling

---

## Operator Overloading
The project includes operator overloading for:
- `Patient += amount`
- `Patient -= amount`
- `Patient == Patient`
- `Doctor == Doctor`
- `Appointment == Appointment`
- `<<` for formatted output of selected classes

---

## Data Files
The system uses text files for persistent storage:

- `patients.txt`
- `doctors.txt`
- `admin.txt`
- `appointments.txt`
- `bills.txt`
- `prescriptions.txt`
- `security_log.txt`
- `discharged.txt`

---

## Validation and Security
- Login credential verification
- Contact number validation
- Date and time slot validation
- Positive input checks
- 3-attempt login lock system
- Failed login logging in `security_log.txt`

---

## Exception Handling
Custom exceptions used in the project:
- `FileNotFoundException`
- `InsufficientFundsException`
- `InvalidInputException`
- `SlotUnavailableException`

---

## Technologies Used
- C++
- SFML
- File Handling
- Object-Oriented Programming

---

## Build Requirements
To compile the project, build all required `.cpp` files together and link SFML libraries.

Example files include:
- `main.cpp`
- `Patient.cpp`
- `Doctor.cpp`
- `Admin.cpp`
- `Appointment.cpp`
- `Bill.cpp`
- `Prescription.cpp`
- `HospitalException.cpp`

Required SFML libraries:
- `sfml-graphics`
- `sfml-window`
- `sfml-system`

---


## Notes
- The GUI is used for splash, role selection, and login.
- The main functional workflow is handled through console menus.
- Data persists between runs through text files.

---

## Author
Rania Basit
25L-2542
BDS-2A
Repository Link: [OOP_Project_25L-2542](https://github.com/rbasit3/OOP_Project_25L-2542)
