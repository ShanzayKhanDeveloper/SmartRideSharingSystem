# 🚕 Smart Ride-Sharing System - CT-260 OOP (CCP)

A fully interactive, console-based ride-sharing platform simulator built in C++ for **CT-260 Object Oriented Programming - Complex Computing Problem (CCP)**.

No data is hardcoded. Every driver, rider, vehicle and ride is created from real-time user input through the interactive menu.

## ✨ Features

- 👤 Register Driver with Vehicle
- 🧍 Register Rider
- 🚖 Request a Ride
- ✅ Complete a Ride
- ⭐ Rate a User (Driver / Rider)
- 📋 View All Drivers
- 📋 View All Riders
- 🚗 View Vehicle Fleet (with sample fare @ 5km)
- 🧾 View All Rides

## 🎯 OOP Concepts Demonstrated

This project demonstrates all 4 pillars of OOP:

### 1. Encapsulation
All class attributes are `private` / `protected`, accessed only through public getters / setters. e.g. `getName()`, `setRating()`, `isAvailable()`.

### 2. Inheritance
- `Driver` and `Rider` inherit from abstract `User` base class
- `Car`, `Bike` and `Rickshaw` inherit from abstract `Vehicle` base class

### 3. Polymorphism (Runtime / Dynamic)
- `calculateFare()` and `describe()` are `virtual` functions, overridden differently by `Car`, `Bike` and `Rickshaw`.
- Vehicles are stored as `shared_ptr<Vehicle>` base-class pointers in the fleet, so the correct fare formula is resolved at runtime.
- `Car`: `base + distance * perKm`
- `Bike`: `base + distance * perKm * 0.6` (cheapest)
- `Rickshaw`: `base + distance * perKm * 0.8`

### 4. Abstraction
- `User` and `Vehicle` are abstract classes with pure virtual functions (`displayRole()`, `calculateFare()`, `describe()`).
- Only essential behaviour is exposed, internal implementation is hidden.

**Composition:** A `Ride` is composed of a Rider, a Driver and a Vehicle.

## 🛠️ Technologies Used

- Language: C++
- Concepts: OOP, Abstract Classes, Virtual Functions, Smart Pointers (`shared_ptr`), Vectors, STL
- IDE: Visual Studio Code

## 📁 Project Structure
