# Restaurant Reservation Management System

A console-based restaurant reservation management system developed in **C++20** with SQLite database integration.

The project focuses on object-oriented design, reservation scheduling, efficient table allocation, business logic, and persistent data storage.

## Features

### Implemented

- Customer management with unique IDs and VIP status
- Regular and VIP tables with capacity and access restrictions
- Reservation creation, cancellation, modification, and deletion
- Date/time validation and prevention of overlapping reservations
- Reservation reassignment to another customer or table
- Guest count modification
- **Best Fit** table selection and automatic reservation creation
- Customer and table reservation histories
- Automatic cleanup of associated reservations when deleting customers or tables
- Date-based reservation indexing for efficient availability checks
- Free time interval calculation for individual tables
- Alternative reservation time suggestions based on requested duration and table availability
- SQLite database integration for persistent storage
- Automatic data loading and synchronization between application entities and the database
- Console application with customer, table, and reservation management workflows

## Technology Stack

- **Language:** C++20
- **Build:** CMake
- **Database:** SQLite
- **Storage:** STL (`unordered_map`, `map`, `vector`, `unique_ptr`)
- **Development:** Visual Studio 2026, Git, GitHub, clang-format

## Build and Run

### Requirements

- C++20-compatible compiler
- CMake
- Git and internet access for fetching dependencies

### Release Build

```bash
cmake -S . -B build
cmake --build build --config Release
```

The application executable is generated as `restaurant.exe` on Windows.

## Project Structure

```text
restaurant-reservation-system/
├── .github/workflows/
├── include/
│   ├── Application/
│   ├── Models/
│   ├── Services/
│   ├── Table/
│   └── pch.hpp
├── src/
│   ├── Application/
│   ├── Models/
│   ├── Services/
│   ├── Table/
│   └── main.cpp
├── database/
├── CMakeLists.txt
├── .gitignore
└── README.md
```

## Architecture

`ReservationService` coordinates the main domain models and manages relationships between customers, tables, and reservations.

- `Customer` — customer details and VIP status.
- `Table` — polymorphic base for regular and VIP table types.
- `Reservation` — table, customer, date, time, guest count, and status.
- `Date` / `Time` — validated scheduling value types.

Reservations are centrally owned using `std::unique_ptr` and looked up by ID through `std::unordered_map`. History indexes store reservation IDs rather than duplicate objects.

### Table Selection Algorithm

**Best Fit** selects the smallest available table that accommodates the requested guest count and satisfies VIP restrictions.

```cpp
std::map<unsigned int, std::vector<unsigned int>> _tablesByCapacity;
```

`lower_bound()` locates the first sufficient capacity in **O(log C)**, where `C` is the number of distinct capacities. Candidate tables are then checked for availability.

### Reservation Schedule Index

Confirmed reservations are indexed by table and date:

```cpp
std::unordered_map<unsigned int,
    std::map<Date, std::vector<unsigned int>>> _tableSchedule;
```

Availability checks examine only reservations for the requested table and date rather than iterating through the entire reservation history.

Cancelled reservations are removed from the active schedule but remain in reservation history.

### Free Time Intervals and Reservation Suggestions

`FindFreeIntervals()` calculates available time intervals for a table on a selected date using its reservation schedule.

`FindBestReservation()` searches for a suitable table and available time interval that can accommodate the requested reservation duration. If the requested time is unavailable, it returns an alternative suggestion without creating a reservation.

### Data Persistence

SQLite provides persistent storage for customers, tables, and reservations.

The application loads stored data on startup and saves changes to the database, preserving application state between executions.

## Author

**Andrii Nesterenko**