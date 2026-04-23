# Vehicle Auction Management System

A beginner-level DSA project that simulates an online vehicle auction platform where users can bid on vehicles.

## What It Does

This program manages a vehicle auction system with the following features:
- **Add vehicles** to the auction (with VIN, type, and model year)
- **Place and modify bids** on vehicles
- **End auctions** and assign vehicles to the highest bidder
- **Track ownership** history for each user
- **Filter vehicles** by type (Car, Bike, Truck)
- **View user statistics** (bids placed, vehicles owned)
- **Delete vehicles and users** from the system

## Data Structures Used

1. **Max Heap** - Stores bids for each vehicle, always keeps the highest bid at the top for quick access
2. **Singly Linked List** - Tracks vehicle ownership history for each user
3. **Hash Map (unordered_map)** - Stores vehicles and users for O(1) lookup
4. **Graph (map)** - Groups vehicles by type for filtering

## How It Works

- **Vehicles** are stored with VIN (Vehicle ID), type, and model year
- **Users** can place bids on vehicles; each bid must be higher than the previous one
- **Auctions** end when a user chooses to finalize the sale, transferring the vehicle to the highest bidder
- **Data persists** by saving to `vehicles.txt` and `users.txt` files

## Dependencies

- **C++ Standard Library** (iostream, fstream, string, unordered_map, vector, map, algorithm)
- No external libraries required

## Files

- `Auction Management.cpp` - Main program
- `vehicles.txt` - Stores vehicle data (VIN, type, model year)
- `users.txt` - Stores user ownership records
- `Auction Management.exe` - Compiled executable

## How to Run

Simply run the `.exe` file and follow the menu prompts to manage auctions.
