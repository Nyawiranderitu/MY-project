
#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Abstract User class
class User {
protected:
    string name;
    string email;
    string phone;
    string userID;

public:
    User(string n, string e, string p, string id)
        : name(n), email(e), phone(p), userID(id) {}
    virtual void registerUser() = 0;
    virtual void login() = 0;
    virtual ~User() {}
};

// Room class
class Room {
private:
    int roomNumber;
    string type;
    double price;
    bool available;

public:
    Room(int num, string t, double p)
        : roomNumber(num), type(t), price(p), available(true) {}

    bool checkAvailability() {
        return available;
    }

    void bookRoom() {
        if (available) {
            available = false;
            cout << "Room " << roomNumber << " has been successfully booked.\n";
        } else {
            cout << "Room " << roomNumber << " is not available.\n";
        }
    }

    void displayRoom() {
        cout << "Room " << roomNumber << " | Type: " << type
             << " | Price: $" << price
             << " | Status: " << (available ? "Available" : "Booked") << endl;
    }

    int getRoomNumber() const { return roomNumber; }
};

// Hotel class
class Hotel {
private:
    string name;
    string location;
    string hotelID;
    vector<Room> rooms;

public:
    Hotel(string n, string loc, string id) : name(n), location(loc), hotelID(id) {}

    void addRoom(Room room) {
        rooms.push_back(room);
    }

    void searchRoom() {
        cout << "\nAvailable Rooms in " << name << " (" << location << "):\n";
        for (auto &room : rooms) {
            room.displayRoom();
        }
    }

    Room* getRoomByNumber(int num) {
        for (auto &room : rooms) {
            if (room.getRoomNumber() == num)
                return &room;
        }
        return nullptr;
    }
};

// Abstract Payment class
class Payment {
protected:
    double amount;
    string paymentMethod;
    string status;

public:
    Payment(double amt, string method)
        : amount(amt), paymentMethod(method), status("Pending") {}
    virtual void processPayment() = 0;
    virtual ~Payment() {}
};

// Derived class for card payments
class CardPayment : public Payment {
public:
    CardPayment(double amt, string method) : Payment(amt, method) {}
    void processPayment() override {
        status = "Paid";
        cout << "Payment of $" << amount << " via " << paymentMethod
             << " processed successfully.\n";
    }
};

// Customer class inherits from User
class Customer : public User {
public:
    Customer(string n, string e, string p, string id)
        : User(n, e, p, id) {}

    void registerUser() override {
        cout << "Customer " << name << " registered successfully.\n";
    }

    void login() override {
        cout << name << " logged in successfully.\n";
    }

    void searchHotel(Hotel &hotel) {
        hotel.searchRoom();
    }

    void makeBooking(Hotel &hotel, int roomNumber) {
        Room* room = hotel.getRoomByNumber(roomNumber);
        if (room && room->checkAvailability()) {
            room->bookRoom();
            CardPayment payment(roomNumber * 10.5, "Credit Card"); // Demo payment logic
            payment.processPayment();
        } else {
            cout << "Sorry, room not available.\n";
        }
    }

    void cancelBooking(Room &room) {
        cout << "Booking for room " << room.getRoomNumber() << " has been cancelled.\n";
    }
};

// Main function
int main() {
    // Create a hotel and add rooms
    Hotel hilton("Hilton Garden", "Nairobi", "H001");
    hilton.addRoom(Room(101, "Single", 2500));
    hilton.addRoom(Room(102, "Double", 6000));
    hilton.addRoom(Room(103, "Suite", 12000));

    // Create a customer
    Customer cust("Jecinta Nderitu", "jecinta@example.com", "0712-345678", "CUST001");
    cust.registerUser();
    cust.login();

    // Customer searches and books a room
    cust.searchHotel(hilton);
    cust.makeBooking(hilton, 102);

    cout << "\nUpdated room list:\n";
    hilton.searchRoom();

    return 0;
}

