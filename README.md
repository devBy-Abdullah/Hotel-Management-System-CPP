# Hotel Management System
### A Complete C++ OOP Project — With Full Documentation

A console-based Hotel Management System written in C++, built to demonstrate core Object-Oriented Programming concepts in a real-world context. This is not just code — it comes with a complete Function Guide and Viva Preparation Guide to help you understand every line and defend it confidently.

---

## What This Project Covers

This project demonstrates the following OOP concepts, all in one working application:

- **Classes & Objects** — 6 classes: Person, User, Customer, Room, Booking, Bill, Hotel
- **Inheritance** — User and Customer both inherit from Person (base class)
- **Polymorphism** — Pure virtual `display()` function in Person, overridden in child classes
- **Abstract Class** — Person cannot be instantiated directly due to pure virtual function
- **Encapsulation** — All data variables are private with public getters/setters
- **Constructors & Destructors** — Hotel constructor loads all saved data on startup
- **Static Functions** — `deleteRoom()`, `searchRoom()`, `deleteCustomer()`, `searchCustomer()`
- **Pass by Reference** — Used in `checkIn(Room &r)` and `checkOut(Room &r)`
- **File Handling** — Data saved as `.csv` files (open directly in Excel / Google Sheets)
- **Arrays of Objects** — `Room rooms[100]`, `Customer customers[100]`, etc.
- **Input Validation** — Name, phone, CNIC all validated character by character

---

## System Features

**Two user roles with different access levels:**

| Feature | Admin | Receptionist |
|---|---|---|
| Manage Rooms | ✅ | ❌ |
| Manage Customers | ✅ | ✅ |
| Manage Bookings | ✅ | ✅ |
| Restaurant / Food Orders | ✅ | ✅ |
| Generate Bill | ✅ | ✅ |
| Generate Reports | ✅ | ❌ |

**Room Management** — Add, update, delete, search, check availability (Available / Booked / Occupied / Maintenance)

**Customer Management** — Add customers with validated name, phone, and CNIC; update and delete records

**Booking System** — Create bookings, check-in, check-out, cancel; room status updates automatically throughout

**Restaurant** — Built-in food menu (5 items); food charges linked to a booking ID and carried into the final bill

**Billing** — Calculates room charges (price × nights), food charges, and tax (10% on room, 5% on food); duplicate bill protection built in

**Reports** — Full hotel summary showing room counts by status, all customer details (via polymorphism), and all active bookings

**CSV Data Persistence** — All data saved to `.csv` files that survive program restarts and open cleanly in Excel

---

## File Structure

```
HotelManagementSystem.cpp   → Complete source code (single file)
README.md                   → This file
HMS_Function_Guide.docx     → Plain-English explanation of every function
HMS_Viva_Guide.docx         → OOP viva Q&A prep guide

(Generated at runtime — created automatically when you first use the system)
Hotel Rooms.csv             → Room records
Hotel Customers.csv         → Customer records
Hotel Bookings.csv          → Booking records
Hotel Bills.csv             → Bill records
```

---

## How to Compile and Run

**Requirements:** Any C++ compiler — g++ recommended (comes with MinGW on Windows, or gcc on Linux/Mac)

**Compile:**
```bash
g++ HotelManagementSystem.cpp -o HotelManagementSystem
```

**Run:**
```bash
HotelManagementSystem.exe        (Windows)
./HotelManagementSystem          (Linux / Mac)
```

> **Note:** The program uses `system("cls")` and `system("pause")` which are Windows-specific. On Linux/Mac, replace `cls` with `clear` and `pause` with `read -p "Press enter..."` if needed.

---

## Default Login Credentials

| Username | Password | Role |
|---|---|---|
| admin | admin123 | Admin |
| receptionist1 | recep123 | Receptionist |

---

## Class Diagram (Overview)

```
Person (Abstract)
├── User          → staff login, role-based access
└── Customer      → hotel guest records

Room              → room data and status tracking
Booking           → links Customer ↔ Room, tracks dates and food charges
Bill              → calculates room + food + tax = final invoice

Hotel             → main controller; contains all arrays and all menus
```

---

## How the Data Files Work

All data is saved as `.csv` (Comma-Separated Values). This means:
- Every file has a **header row** so columns are labelled (e.g. `RoomID, RoomType, RoomPrice, RoomStatus, RoomCapacity`)
- You can open any file in **Microsoft Excel or Google Sheets** to view records in a clean table
- The program loads all files automatically on startup — nothing is lost between runs

---

## What's Included in This Package

| File | What it's for |
|---|---|
| `HotelManagementSystem.cpp` | Complete, compiling C++ source code |
| `README.md` | Setup guide and project overview (this file) |
| `HMS_Function_Guide.docx` | Every function explained in plain English — great for understanding the code before a viva or submission |
| `HMS_Viva_Guide.docx` | 30+ OOP viva questions and answers covering every concept used in this project |

---

## OOP Concepts Quick Reference

| Concept | Where in Code |
|---|---|
| Abstract Class | `Person` — has pure virtual `display() = 0` |
| Inheritance | `User : public Person`, `Customer : public Person` |
| Polymorphism | `Person* p = &customers[i]; p->display();` in `generateReports()` |
| Encapsulation | Private variables + public getters/setters in all classes |
| Constructor | `Hotel()` — initializes data and loads files on startup |
| Destructor | `~Hotel()` — prints "System Closing!" when program ends |
| Static Functions | `deleteRoom()`, `searchRoom()`, `deleteCustomer()`, `searchCustomer()` |
| Pass by Reference | `checkIn(Room &r)`, `checkOut(Room &r)`, `deleteRoom(Room[], int &total)` |
| Arrays of Objects | `Room rooms[100]`, `Customer customers[100]`, `Booking bookings[100]` |
| File Handling | CSV save/load for Rooms, Customers, Bookings, Bills |

---

*Built with standard C++ — no external libraries required.*
