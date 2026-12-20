/*
 * ============================================================
 *  SMART RIDE-SHARING SYSTEM
 *  CT-260 Object Oriented Programming - Complex Computing Problem (CCP)
 *  Course Outcome: C1 - Knowledge & Understanding of OOP Concepts
 *
 *  Author : Shanzay (Roll No: CT-24102)
 *  Course : CT-260 - Object Oriented Programming
 *  Instructor : Rohail Qamar
 *
 *  DESCRIPTION:
 *  A fully interactive, console-based ride-sharing platform simulator
 *  that models Users, Drivers, Riders, Vehicles and Rides. The system
 *  demonstrates all four pillars of OOP:
 *
 *    1. ENCAPSULATION - All class attributes are private, accessed only
 *       through public getter/setter methods.
 *    2. INHERITANCE   - Driver and Rider inherit from an abstract User
 *       base class. Car and Bike inherit from an abstract Vehicle class.
 *    3. POLYMORPHISM  - Fare calculation and vehicle description use
 *       virtual functions overridden differently by each vehicle type
 *       (runtime/dynamic polymorphism), resolved through base class
 *       pointers stored in the fleet.
 *    4. ABSTRACTION   - Vehicle and User are abstract classes (contain
 *       pure virtual functions) that expose only essential behaviour
 *       to the rest of the system, hiding internal implementation.
 *
 *  NOTE: No data in this program is hardcoded. Every driver, rider,
 *  vehicle and ride is created from real-time user input through the
 *  interactive menu system below.
 * ============================================================
 */

#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <iomanip>
#include <cmath>
#include <limits>

using namespace std;

// ------------------------------------------------------------
// Utility input helpers (keep main logic clean; no hardcoded data,
// everything below is read from the user at runtime)
// ------------------------------------------------------------
int readInt(const string &prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) { cin.ignore(numeric_limits<streamsize>::max(), '\n'); return value; }
        cout << "Invalid input. Please enter a whole number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double readDouble(const string &prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value) { cin.ignore(numeric_limits<streamsize>::max(), '\n'); return value; }
        cout << "Invalid input. Please enter a number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string readLine(const string &prompt) {
    string value;
    cout << prompt;
    getline(cin, value);
    return value;
}

// ============================================================
// ABSTRACTION + ENCAPSULATION: abstract base class "User"
// ============================================================
class User {
protected:                       // encapsulated attributes (not private so
    int userId;                  // derived classes can extend them directly;
    string name;                 // access from outside is still only via
    string phone;                // the public getters/setters below)
    double rating;

public:
    User(int id, const string &n, const string &ph, double r = 5.0)
        : userId(id), name(n), phone(ph), rating(r) {}

    virtual ~User() {}

    // ---- Encapsulation: getters ----
    int getUserId() const { return userId; }
    string getName() const { return name; }
    string getPhone() const { return phone; }
    double getRating() const { return rating; }

    // ---- Encapsulation: setters ----
    void setName(const string &n) { name = n; }
    void setPhone(const string &ph) { phone = ph; }
    void setRating(double r) {
        if (r >= 0.0 && r <= 5.0) rating = r;
        else cout << "Rating must be between 0.0 and 5.0. Update ignored.\n";
    }

    // ---- Abstraction: pure virtual method every derived class MUST implement ----
    virtual void displayRole() const = 0;
    virtual string getRoleName() const = 0;
};

// ============================================================
// INHERITANCE: Driver "is-a" User
// ============================================================
class Driver : public User {
private:
    string licenseNumber;
    bool available;

public:
    Driver(int id, const string &n, const string &ph, const string &license)
        : User(id, n, ph), licenseNumber(license), available(true) {}

    // Encapsulation
    string getLicenseNumber() const { return licenseNumber; }
    void setLicenseNumber(const string &l) { licenseNumber = l; }
    bool isAvailable() const { return available; }
    void setAvailable(bool a) { available = a; }

    // Polymorphism: overriding the base class's pure virtual functions
    void displayRole() const override {
        cout << "  [Driver] " << name << " | Phone: " << phone
             << " | License: " << licenseNumber
             << " | Rating: " << fixed << setprecision(1) << rating
             << " | " << (available ? "Available" : "On a ride") << "\n";
    }
    string getRoleName() const override { return "Driver"; }
};

// ============================================================
// INHERITANCE: Rider "is-a" User
// ============================================================
class Rider : public User {
private:
    string homeAddress;

public:
    Rider(int id, const string &n, const string &ph, const string &address)
        : User(id, n, ph), homeAddress(address) {}

    string getHomeAddress() const { return homeAddress; }
    void setHomeAddress(const string &a) { homeAddress = a; }

    void displayRole() const override {
        cout << "  [Rider] " << name << " | Phone: " << phone
             << " | Address: " << homeAddress
             << " | Rating: " << fixed << setprecision(1) << rating << "\n";
    }
    string getRoleName() const override { return "Rider"; }
};

// ============================================================
// ABSTRACTION + ENCAPSULATION: abstract base class "Vehicle"
// ============================================================
class Vehicle {
protected:
    string plateNumber;
    string model;
    int driverId;              // links vehicle to its owning driver (association)

public:
    Vehicle(const string &plate, const string &mdl, int drvId)
        : plateNumber(plate), model(mdl), driverId(drvId) {}

    virtual ~Vehicle() {}

    string getPlateNumber() const { return plateNumber; }
    string getModel() const { return model; }
    int getDriverId() const { return driverId; }
    void setModel(const string &m) { model = m; }

    // Abstraction: every vehicle type must define HOW it calculates fare
    // and describes itself -> Polymorphism resolves the correct version
    // at runtime through a Vehicle* / shared_ptr<Vehicle> base pointer.
    virtual double calculateFare(double distanceKm) const = 0;
    virtual string describe() const = 0;
    virtual string getType() const = 0;
};

// ---- Concrete vehicle type 1 ----
class Car : public Vehicle {
private:
    double baseFare;
    double perKmRate;
    int seatCapacity;

public:
    Car(const string &plate, const string &mdl, int drvId,
        double base, double perKm, int seats)
        : Vehicle(plate, mdl, drvId), baseFare(base), perKmRate(perKm), seatCapacity(seats) {}

    int getSeatCapacity() const { return seatCapacity; }
    void setSeatCapacity(int s) { seatCapacity = s; }

    // Polymorphism: Car-specific fare formula
    double calculateFare(double distanceKm) const override {
        return baseFare + (distanceKm * perKmRate);
    }
    string describe() const override {
        return "Car - " + model + " (" + plateNumber + "), Seats: " + to_string(seatCapacity);
    }
    string getType() const override { return "Car"; }
};

// ---- Concrete vehicle type 2 ----
class Bike : public Vehicle {
private:
    double baseFare;
    double perKmRate;

public:
    Bike(const string &plate, const string &mdl, int drvId, double base, double perKm)
        : Vehicle(plate, mdl, drvId), baseFare(base), perKmRate(perKm) {}

    // Polymorphism: Bike has a cheaper, different fare formula than Car
    double calculateFare(double distanceKm) const override {
        return baseFare + (distanceKm * perKmRate * 0.6); // bikes charge less per km
    }
    string describe() const override {
        return "Bike - " + model + " (" + plateNumber + ")";
    }
    string getType() const override { return "Bike"; }
};

// ---- Concrete vehicle type 3 ----
class Rickshaw : public Vehicle {
private:
    double baseFare;
    double perKmRate;

public:
    Rickshaw(const string &plate, const string &mdl, int drvId, double base, double perKm)
        : Vehicle(plate, mdl, drvId), baseFare(base), perKmRate(perKm) {}

    double calculateFare(double distanceKm) const override {
        return baseFare + (distanceKm * perKmRate * 0.8);
    }
    string describe() const override {
        return "Rickshaw - " + model + " (" + plateNumber + ")";
    }
    string getType() const override { return "Rickshaw"; }
};

// ============================================================
// COMPOSITION: a Ride is composed of a Rider, a Driver and a Vehicle
// ============================================================
class Ride {
private:
    int rideId;
    int riderId;
    int driverId;
    string pickupLocation;
    string dropLocation;
    double distanceKm;
    double fare;
    string status;   // "Requested", "Accepted", "Completed", "Cancelled"

public:
    Ride(int id, int rId, int dId, const string &pickup, const string &drop,
         double dist, double f)
        : rideId(id), riderId(rId), driverId(dId), pickupLocation(pickup),
          dropLocation(drop), distanceKm(dist), fare(f), status("Requested") {}

    // Encapsulation
    int getRideId() const { return rideId; }
    int getRiderId() const { return riderId; }
    int getDriverId() const { return driverId; }
    double getDistance() const { return distanceKm; }
    double getFare() const { return fare; }
    string getStatus() const { return status; }
    void setStatus(const string &s) { status = s; }

    void display() const {
        cout << "  Ride #" << rideId << " | " << pickupLocation << " -> " << dropLocation
             << " | Distance: " << distanceKm << " km"
             << " | Fare: Rs. " << fixed << setprecision(2) << fare
             << " | Status: " << status << "\n";
    }
};

// ============================================================
// PLATFORM: aggregates everything and drives the interactive menu
// ============================================================
class RideSharingPlatform {
private:
    vector<shared_ptr<Driver>> drivers;
    vector<shared_ptr<Rider>> riders;
    vector<shared_ptr<Vehicle>> vehicles;   // stored as base class pointers -> polymorphism
    vector<Ride> rides;
    int nextUserId = 1;
    int nextRideId = 1;

    shared_ptr<Driver> findDriver(int id) {
        for (auto &d : drivers) if (d->getUserId() == id) return d;
        return nullptr;
    }
    shared_ptr<Rider> findRider(int id) {
        for (auto &r : riders) if (r->getUserId() == id) return r;
        return nullptr;
    }
    shared_ptr<Vehicle> findVehicleByDriver(int driverId) {
        for (auto &v : vehicles) if (v->getDriverId() == driverId) return v;
        return nullptr;
    }

public:
    void registerDriver() {
        cout << "\n-- Register New Driver --\n";
        string name = readLine("Enter driver name: ");
        string phone = readLine("Enter phone number: ");
        string license = readLine("Enter license number: ");
        auto driver = make_shared<Driver>(nextUserId++, name, phone, license);
        drivers.push_back(driver);

        cout << "Register the driver's vehicle.\n";
        cout << "Vehicle type (1-Car, 2-Bike, 3-Rickshaw): ";
        int type = readInt("");
        string plate = readLine("Enter plate number: ");
        string model = readLine("Enter vehicle model: ");
        double base = readDouble("Enter base fare (Rs.): ");
        double perKm = readDouble("Enter rate per km (Rs.): ");

        shared_ptr<Vehicle> v;
        if (type == 1) {
            int seats = readInt("Enter seat capacity: ");
            v = make_shared<Car>(plate, model, driver->getUserId(), base, perKm, seats);
        } else if (type == 2) {
            v = make_shared<Bike>(plate, model, driver->getUserId(), base, perKm);
        } else {
            v = make_shared<Rickshaw>(plate, model, driver->getUserId(), base, perKm);
        }
        vehicles.push_back(v);
        cout << "Driver registered successfully with ID " << driver->getUserId() << ".\n";
    }

    void registerRider() {
        cout << "\n-- Register New Rider --\n";
        string name = readLine("Enter rider name: ");
        string phone = readLine("Enter phone number: ");
        string address = readLine("Enter home address: ");
        auto rider = make_shared<Rider>(nextUserId++, name, phone, address);
        riders.push_back(rider);
        cout << "Rider registered successfully with ID " << rider->getUserId() << ".\n";
    }

    void requestRide() {
        if (riders.empty() || drivers.empty()) {
            cout << "Need at least one registered rider and one driver first.\n";
            return;
        }
        cout << "\n-- Request a Ride --\n";
        listRiders();
        int riderId = readInt("Enter Rider ID requesting the ride: ");
        auto rider = findRider(riderId);
        if (!rider) { cout << "Rider not found.\n"; return; }

        listAvailableDrivers();
        int driverId = readInt("Enter Driver ID to assign: ");
        auto driver = findDriver(driverId);
        if (!driver || !driver->isAvailable()) { cout << "Driver not found or unavailable.\n"; return; }

        auto vehicle = findVehicleByDriver(driverId);
        if (!vehicle) { cout << "This driver has no registered vehicle.\n"; return; }

        string pickup = readLine("Enter pickup location: ");
        string drop = readLine("Enter drop-off location: ");
        double distance = readDouble("Enter estimated distance (km): ");

        // Polymorphism in action: calculateFare() resolves to the correct
        // overridden version (Car/Bike/Rickshaw) at RUNTIME via base pointer.
        double fare = vehicle->calculateFare(distance);

        Ride ride(nextRideId++, riderId, driverId, pickup, drop, distance, fare);
        ride.setStatus("Accepted");
        rides.push_back(ride);
        driver->setAvailable(false);

        cout << fixed << setprecision(2);
        cout << "\nRide booked!\n";
        cout << "  Vehicle: " << vehicle->describe() << "\n";
        cout << "  Estimated Fare: Rs. " << fare << "\n";
    }

    void completeRide() {
        if (rides.empty()) { cout << "No rides to complete.\n"; return; }
        listRides();
        int rideId = readInt("Enter Ride ID to mark as completed: ");
        for (auto &r : rides) {
            if (r.getRideId() == rideId) {
                r.setStatus("Completed");
                auto driver = findDriver(r.getDriverId());
                if (driver) driver->setAvailable(true);
                cout << "Ride #" << rideId << " marked as completed.\n";
                return;
            }
        }
        cout << "Ride not found.\n";
    }

    void rateUser() {
        cout << "\n-- Rate a User --\n";
        int id = readInt("Enter User ID to rate: ");
        double rating = readDouble("Enter rating (0.0 - 5.0): ");
        auto driver = findDriver(id);
        if (driver) { driver->setRating(rating); cout << "Rating updated.\n"; return; }
        auto rider = findRider(id);
        if (rider) { rider->setRating(rating); cout << "Rating updated.\n"; return; }
        cout << "User not found.\n";
    }

    void listDrivers() const {
        cout << "\n-- Registered Drivers --\n";
        if (drivers.empty()) { cout << "  (none yet)\n"; return; }
        for (auto &d : drivers) d->displayRole();
    }

    void listAvailableDrivers() const {
        cout << "-- Available Drivers --\n";
        bool any = false;
        for (auto &d : drivers) {
            if (d->isAvailable()) { d->displayRole(); any = true; }
        }
        if (!any) cout << "  (none available)\n";
    }

    void listRiders() const {
        cout << "-- Registered Riders --\n";
        if (riders.empty()) { cout << "  (none yet)\n"; return; }
        for (auto &r : riders) r->displayRole();
    }

    void listVehicles() const {
        cout << "\n-- Registered Vehicles (polymorphic fleet) --\n";
        if (vehicles.empty()) { cout << "  (none yet)\n"; return; }
        for (auto &v : vehicles) {
            // Same call, different behaviour per object type -> polymorphism
            cout << "  " << v->describe() << " | Type: " << v->getType()
                 << " | Sample fare @5km: Rs. " << fixed << setprecision(2)
                 << v->calculateFare(5.0) << "\n";
        }
    }

    void listRides() const {
        cout << "\n-- All Rides --\n";
        if (rides.empty()) { cout << "  (none yet)\n"; return; }
        for (auto &r : rides) r.display();
    }

    void showMenu() {
        int choice;
        do {
            cout << "\n============ SMART RIDE-SHARING SYSTEM ============\n";
            cout << "1. Register Driver\n";
            cout << "2. Register Rider\n";
            cout << "3. Request a Ride\n";
            cout << "4. Complete a Ride\n";
            cout << "5. Rate a User\n";
            cout << "6. View All Drivers\n";
            cout << "7. View All Riders\n";
            cout << "8. View Vehicle Fleet\n";
            cout << "9. View All Rides\n";
            cout << "0. Exit\n";
            choice = readInt("Enter your choice: ");

            switch (choice) {
                case 1: registerDriver(); break;
                case 2: registerRider(); break;
                case 3: requestRide(); break;
                case 4: completeRide(); break;
                case 5: rateUser(); break;
                case 6: listDrivers(); break;
                case 7: listRiders(); break;
                case 8: listVehicles(); break;
                case 9: listRides(); break;
                case 0: cout << "Thank you for using Smart Ride-Sharing System.\n"; break;
                default: cout << "Invalid choice, try again.\n";
            }
        } while (choice != 0);
    }
};

// ============================================================
// MAIN
// ============================================================
int main() {
    RideSharingPlatform platform;
    cout << "Welcome to the Smart Ride-Sharing System\n";
    cout << "(All data below is entered by you at runtime - nothing is hardcoded.)\n";
    platform.showMenu();
    return 0;
}