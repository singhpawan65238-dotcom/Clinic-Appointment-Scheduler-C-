# Clinic Appointment Scheduler (C++)

A simple, beginner-friendly C++ console application for managing clinic appointments using core Object-Oriented Programming (OOP) concepts.

## Features

* **Doctor Slot Management:** Each doctor has 3 fixed daily slots (`10:00 AM`, `11:00 AM`, `12:00 PM`).
* **3 Overloaded Booking Modes (`bookAppointment`):**
  1. Book by **Doctor ID & Slot Number** (`1–3`)
  2. Book by **Doctor Name & Preferred Time**
  3. Book by **Speciality** (automatically assigns the first available slot)
* **Cancellation:** Cancels an active appointment by ID and frees the slot for future bookings.
* **Exception Handling:** Catches double bookings, invalid IDs, and out-of-range slots using `try-catch`.
* **File Logging:** Appends all confirmed bookings and cancellations to `bookings.txt`.

## OOP Concepts Used

* **Classes & Objects:** `Doctor`, `Appointment`, and `Clinic`
* **Constructors:** Default and parameterized constructors for initialization
* **Function Overloading:** Three versions of `Clinic::bookAppointment()`
* **Exception Handling:** `std::out_of_range`, `std::invalid_argument`, and `std::runtime_error`
* **File Handling:** Appending logs with `std::ofstream`
