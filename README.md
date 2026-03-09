# 🚇 Metro Rail Operations Management System

> **Case Study – 48 | C++ Terminal Application**

A feature-rich, console-based **Metro Rail Operations Management System** implemented in **C++**, simulating real-world metro rail administration. It covers train scheduling, passenger ticketing, cancellations, and operational report generation — all from a clean CLI interface.

---

## 📋 Table of Contents

- [Overview](#overview)
- [Features](#features)
- [System Modules](#system-modules)
- [Core Functions](#core-functions)
- [Data Structures Used](#data-structures-used)
- [How to Compile & Run](#how-to-compile--run)
- [Menu Navigation](#menu-navigation)
- [Sample Output](#sample-output)
- [Project Structure](#project-structure)
- [Technologies Used](#technologies-used)
- [Limitations & Future Scope](#limitations--future-scope)
- [Copyright & License](#copyright--license)

---

## 📖 Overview

The **Metro Rail Operations Management System** is a C++ case study project designed to simulate the core administrative and passenger-facing functions of a metro rail network. The system allows administrators to manage trains and operators to handle passenger bookings — all through an interactive command-line interface.

This project was developed as **Case Study No. 48** to demonstrate applied use of:
- Object-Oriented thinking with structured C++ code
- Parallel array-based data management
- Menu-driven CLI application design
- Real-world problem modelling (transit operations)

---

## ✨ Features

| # | Feature | Description |
|---|---------|-------------|
| 1 | **View Trains** | Displays all available trains with route, timing, and live status |
| 2 | **Add Train** | Admin can add new trains with complete schedule details |
| 3 | **Update Train Status** | Modify the operational status of any train (On Time / Delayed / Cancelled) |
| 4 | **Book Ticket** | Passengers can book Standard or Premium class seats with automatic seat allocation |
| 5 | **Cancel Ticket** | Cancel any booked ticket and auto-process refunds |
| 6 | **View Ticket** | Look up any booking by Ticket ID for full details |
| 7 | **Operational Reports** | Generate revenue reports, occupancy percentages, and booking summaries |

---

## 🧩 System Modules

### 🚆 1. Train Schedule Module
- Stores train name, route (from → to), departure time, and operational status
- Supports real-time status updates (e.g., marking a train as *Delayed*)
- Displays a formatted schedule board for all registered trains

### 🎫 2. Passenger Ticketing Module
- Handles passenger name, train selection, and class preference (Standard / Premium)
- Auto-assigns unique Ticket IDs and seat numbers
- Checks seat availability before confirming a booking
- Supports ticket cancellation with refund simulation

### 📊 3. Reports & Analytics Module
- Calculates **total revenue** generated from all active bookings
- Computes **seat occupancy percentage** per train
- Summarises **active vs. cancelled** ticket counts
- Provides a complete operational snapshot for administrators

---

## 🔧 Core Functions

| Function | Line Range | Description |
|----------|-----------|-------------|
| `showTrains()` | L23–34 | Lists all trains with schedule and status |
| `addTrain()` | L35–46 | Registers a new train into the system |
| `updateStatus()` | L47–57 | Updates the status of an existing train |
| `bookTicket()` | L58–79 | Books a ticket for a passenger with validation |
| `cancelTicket()` | L80–92 | Cancels an existing ticket and processes refund |
| `viewTicket()` | L93–103 | Displays booking details for a given Ticket ID |
| `showReports()` | L104–121 | Generates operational and financial reports |
| `main()` | L122+ | Drives the interactive menu loop |

---

## 🗂️ Data Structures Used

- **Parallel Arrays** — trains, routes, timings, statuses, seat counts stored in aligned global arrays
- **String Arrays** — for storing passenger names, ticket IDs, and class preferences
- **Integer Arrays** — for seat numbers and booking indices
- **Boolean/Flag Arrays** — for tracking active vs. cancelled ticket status

> **Note:** No dynamic memory or STL containers are used, keeping the implementation beginner-friendly and standards-compliant.

---

## 🛠️ How to Compile & Run

### Prerequisites
- A C++ compiler: `g++` (GCC), `clang++`, or MSVC
- Terminal / Command Prompt

### On macOS / Linux

```bash
# Navigate to the project directory
cd "Case Study - C++"

# Compile
g++ -o metro_rail metro_rail.cpp -std=c++11

# Run
./metro_rail
```

### On Windows

```cmd
g++ -o metro_rail.exe metro_rail.cpp -std=c++11
metro_rail.exe
```

---

## 🗺️ Menu Navigation

When the program starts, you will see the following main menu:

```
====== METRO RAIL OPERATIONS MANAGEMENT SYSTEM ======

 1. View All Trains
 2. Add New Train
 3. Update Train Status
 4. Book Ticket
 5. Cancel Ticket
 6. View Ticket Details
 7. Generate Reports
 0. Exit

Enter your choice:
```

- Enter a number to select an option
- Follow on-screen prompts for each operation
- Enter `0` to safely exit the application

---

## 🖥️ Sample Output

### Train Schedule Board
```
-----------------------------------------------------
ID  | Train Name       | Route           | Time  | Status
-----------------------------------------------------
1   | Metro Express    | Central → North | 08:00 | On Time
2   | City Link        | East → West     | 09:15 | Delayed
-----------------------------------------------------
```

### Ticket Booking Confirmation
```
✔ Ticket Booked Successfully!
Ticket ID    : TKT-0042
Passenger    : Aditya Sharma
Train        : Metro Express
Class        : Premium
Seat No.     : 12
Fare         : ₹150
```

### Operational Report
```
===== OPERATIONAL REPORT =====
Total Tickets Booked  : 42
Active Tickets        : 38
Cancelled Tickets     : 4
Total Revenue         : ₹5,700
Avg. Occupancy        : 76%
==============================
```

---

## 📁 Project Structure

```
Case Study - C++/
│
├── metro_rail.cpp       # Main source file with all logic
└── README.md            # Project documentation (this file)
```

---

## 💻 Technologies Used

| Technology | Details |
|------------|---------|
| **Language** | C++ (ISO C++11 standard) |
| **I/O** | `<iostream>` — Standard input/output |
| **Strings** | `<string>` — String handling |
| **Paradigm** | Procedural / Function-based |
| **Interface** | Command-Line Interface (CLI) |
| **Compiler** | GCC / g++ recommended |

---

## 🔮 Limitations & Future Scope

### Current Limitations
- Data is **not persistent** — all records are lost on exit (no file/database storage)
- Maximum train and ticket counts are **fixed** by array size constants
- No **user authentication** or role-based access for Admin vs. Passenger

### Future Enhancements
- 🗄️ **File I/O** — Save and load train/ticket data using `.txt` or `.csv` files
- 🔐 **Login System** — Role-based access (Admin / Passenger portal)
- 🗃️ **Database Integration** — Use SQLite for persistent storage
- 🖥️ **GUI Frontend** — Build a graphical interface using Qt or a web frontend
- 📱 **Online Booking** — REST API integration for mobile/web client support
- 💳 **Payment Gateway** — Simulate real payment processing with fare receipts

---

## 📜 Copyright & License

```
MIT License

Copyright (c) 2026 Om Maurya

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

---

## 👤 Author

**Om Maurya**
- 📁 Project: Metro Rail Operations Management System
- 🗓️ Year: 2026
- 🎓 Case Study No.: 48
- 💻 Language: C++

---

> *"Efficient transit management starts with smart software."*
>
> This project is a part of a C++ programming case study series. All rights reserved by the author.
