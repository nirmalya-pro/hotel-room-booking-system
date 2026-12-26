<div align="center">

<img src="https://capsule-render.vercel.app/api?type=waving&amp;color=gradient&amp;customColorList=6,11,24,30&amp;height=220&amp;section=header&amp;text=HOTEL%20MANAGEMENT%20SYSTEM&amp;fontSize=36&amp;fontColor=34d399&amp;animation=fadeIn&amp;fontAlignY=38&desc=Console-Based%20C%20Programming%20College%20Project&amp;descSize=14&amp;descColor=9ca3af" alt="Hotel Management System Header" />

<p align="center">
  <a href="https://github.com/nirmalya-pro/hotel-room-booking-system"><img src="https://img.shields.io/badge/Language-C11-3b82f6?style=for-the-badge&logo=c&logoColor=white" alt="Language"></a>
  <a href="https://github.com/nirmalya-pro/hotel-room-booking-system"><img src="https://img.shields.io/badge/Platform-Console%20%2F%20CLI-34d399?style=for-the-badge&logo=terminal&logoColor=white" alt="Platform"></a>
  <a href="https://github.com/nirmalya-pro/hotel-room-booking-system/blob/main/LICENSE"><img src="https://img.shields.io/badge/License-MIT-68a063?style=for-the-badge&logo=opensourceinitiative&logoColor=white" alt="License"></a>
</p>

</div>

---

## 📑 Table of Contents

- [📖 Project Overview](#-project-overview)
- [✨ Key Features & Menu Options](#-key-features--menu-options)
- [🛠️ Technologies & Concepts Used](#️-technologies--concepts-used)
- [💻 Core C Source Code Snippets](#-core-c-source-code-snippets)
- [🚀 Compilation & Execution Guide](#-compilation--execution-guide)
- [📂 File Handling & Data Persistence](#-file-handling--data-persistence)
- [🛡️ License](#-🛡️-license)

---

## 📖 Project Overview

**Hotel Room Booking and Customer Management System** is a robust, console-based application written in pure **C** as a college project for **Programming for Problem Solving (PPS)**. It manages room reservations, customer profiles, billing history, VIP amenities, and analytics entirely through structured programming, loops, pointers, and file input/output handling.

---

## ✨ Key Features & Menu Options

1. **Display Rooms:** View all available hotel rooms, categories, and nightly rates.
2. **Register Customer:** Add new guest profiles and contact details.
3. **Manage Rooms:** Configure room inventory and availability.
4. **Create New Booking:** Reserve rooms by category, check-in/check-out dates, and guest IDs.
5. **Display All Bookings:** Review active reservations and reservation statuses.
6. **Search Customer / Booking:** Instantly lookup guest records or reservation details.
7. **Cancel Booking:** Handle reservation cancellations securely.
8. **Customer Checkout & Final Bill:** Process guest departures and compute total stays, meals, and charges.
9. **View Bill History:** Inspect past invoices and billing logs.
10. **VIP Loyalty & Amenities:** Unlock complimentary airport pickups, spa discounts, and priority express checkouts.
11. **Hotel Analytics & Revenue Report:** Real-time metrics tracking total registered customers, active room occupancy, and system status.

---

## 🛠️ Technologies & Concepts Used

- **Language:** Pure C (C11 standard)
- **Data Structures:** `struct` (Rooms, Customers, Bookings, Dates)
- **File I/O:** Persistent flat-file storage (`.txt` files for bookings, customers, rooms, and settings)
- **Control Flow:** Nested loops, switch-case console menus, modular functions

---

## 💻 Core C Source Code Snippets

Below are core structures used in the program for data modeling:

```c
struct Room {
    int number;
    char category[20];
    double rate;
    int active;
};

struct Customer {
    int id;
    char name[50];
    char phone[20];
};

struct Booking {
    int id;
    int customerId;
    int roomNumber;
    char category[20];
    double rate;
    char checkIn[11];
    char checkOut[11];
    int nightsBooked;
    int status;
};
```

---

## 🚀 Compilation & Execution Guide

### Prerequisites
Ensure you have a C compiler installed (such as `gcc` or MinGW on Windows) for the VS Code terminal.

### 1. Clone the Repository
```bash
git clone https://github.com/nirmalya-pro/hotel-room-booking-system.git
cd hotel-room-booking-system
```

### 2. Compile the C Source Code in VS Code Terminal
```bash
gcc hotel_management_system.c -o hotel_system
```

### 3. Run the Executable
```bash
./hotel_system
```
*(On Windows PowerShell or CMD: `.\hotel_system.exe`)*

---

## 📂 File Handling & Data Persistence

The program automatically reads and writes to local text data files to ensure all customer bookings and room statuses persist between sessions:
- `hotel_rooms.txt` — Room inventory and rates
- `hotel_customers.txt` — Registered customer profiles
- `hotel_bookings.txt` — Active and historical reservations
- `hotel_bill_history.txt` — Billing and invoice records

---

## 🛡️ License

Distributed under the **MIT License**. See `LICENSE` for more information.
