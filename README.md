# Project 13: Clinic Appointment & Queue Management System (C)

**Student:** Abdul Malik (`26LBCS3280`)  
**Course:** `26CSH-107` — Programming for Problem Solving  
**Section:** `26BCS-AIML-4`

## Overview
A modular C console application for managing small-clinic operations:
- **Doctor Profiles & Time-Slot Allocation:** Maintains doctor details (ID, name, specialization, average consultation duration, and 6 daily time slots) using `Doctor` structures.
- **Dynamic Patient Records:** Stores patient records (`Patient` structures) in a dynamically allocated array (`malloc` / `realloc` / `free`) that grows automatically as patients register.
- **Scheduled Appointments & Walk-In Priority Queue:** Supports booking/canceling time slots, marking missed appointments, and managing walk-ins via an array-and-pointer `PriorityQueue` that moves **Emergency** cases ahead of normal walk-ins while preserving FIFO order.
- **Wait-Time Estimation & Daily Reports:** Estimates wait times from average consultation durations and generates reports on daily appointments per doctor, average waiting time, and missed appointments.

## Syllabus Topics Applied
- **Problem Solving & Decision Statements:** Emergency priority routing, slot availability checks, menu validation.
- **Loops:** Time-slot scanning, queue shifting, report aggregation.
- **Arrays & Structures:** `Doctor` and `Patient` structs, fixed slot arrays, dynamic patient array.
- **Functions & Pointers:** Modular functions passing struct/queue pointers and pointer arithmetic.
- **Dynamic Memory Allocation:** `malloc()`, `realloc()`, and `free()` for the patient list.

## Build & Run
```bash
gcc -Wall -Wextra -std=c11 main.c -o clinic_app
./clinic_app
```
