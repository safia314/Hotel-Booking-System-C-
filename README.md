# Hotel Reservation System (C++)

A comprehensive Hotel Management System implemented in C++ that utilizes advanced data structures for efficient guest and room management.

## Project Overview
This system provides a complete workflow for hotel operations, from managing room inventory to handling complex reservation states and financial tracking. It is designed to be memory-efficient and follows Object-Oriented Programming (OOP) principles.

## Key Features
- **Reservation Management:** Capabilities to add, search, and cancel bookings.
- **Dynamic Room Inventory:** Real-time tracking of room availability (Rooms 100-104).
- **Financial Module:** Automatic billing calculation (350 SAR/night + 150 SAR base fee), payment processing, and daily income reporting.
- **Reservation Replacement:** A specialized function to reassign cancelled slots to new customers, optimizing occupancy rates.
- **Data Persistence (Runtime):** Efficient record-keeping during the session.

## Technical Implementation
- **Doubly Linked List:** Used for storing reservation nodes to allow bidirectional traversal and efficient deletion/updates.
- **Vector Container:** Utilized for managing the fixed room inventory and assigned metadata.
- **Structs & Enums:** Implemented to define complex data types for Reservations and Rooms, and to manage state transitions (Confirmed, Cancelled, Completed).
- **Memory Management:** Features a dedicated Destructor to traverse the linked list and deallocate memory, preventing memory leaks.
- **Time Library:** Integration of `<ctime>` for handling precise check-in dates and system timestamps.
