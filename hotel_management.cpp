#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <memory>
#include <ctime>
#include <map>

class Room {
private:
    int roomNumber;
    std::string roomType;
    double pricePerNight;
    bool isAvailable;
    int maxOccupancy;
    std::vector<std::string> amenities;

public:
    Room(int number, std::string type, double price, int occupancy)
        : roomNumber(number), roomType(type), pricePerNight(price), 
          isAvailable(true), maxOccupancy(occupancy) {}

    void addAmenity(const std::string& amenity) {
        amenities.push_back(amenity);
    }

    bool bookRoom() {
        if (isAvailable) {
            isAvailable = false;
            return true;
        }
        return false;
    }

    void checkOut() {
        isAvailable = true;
    }

    void displayInfo() const {
        std::cout << "\n=== Room " << roomNumber << " ===" << std::endl;
        std::cout << "Type: " << roomType << std::endl;
        std::cout << "Price per night: $" << pricePerNight << std::endl;
        std::cout << "Status: " << (isAvailable ? "Available" : "Occupied") << std::endl;
        std::cout << "Max Occupancy: " << maxOccupancy << std::endl;
        std::cout << "Amenities: ";
        for (const auto& amenity : amenities) {
            std::cout << amenity << " ";
        }
        std::cout << std::endl;
    }

    int getRoomNumber() const { return roomNumber; }
    std::string getRoomType() const { return roomType; }
    double getPrice() const { return pricePerNight; }
    bool getAvailability() const { return isAvailable; }
    int getMaxOccupancy() const { return maxOccupancy; }
};

class Guest {
private:
    std::string guestId;
    std::string firstName;
    std::string lastName;
    std::string email;
    std::string phone;
    std::string address;
    std::string idType;
    std::string idNumber;

public:
    Guest(std::string id, std::string fname, std::string lname, 
          std::string email, std::string phone, std::string addr = "", 
          std::string idType = "", std::string idNum = "")
        : guestId(id), firstName(fname), lastName(lname), email(email),
          phone(phone), address(addr), idType(idType), idNumber(idNum) {}

    void displayInfo() const {
        std::cout << "\n=== Guest Information ===" << std::endl;
        std::cout << "ID: " << guestId << std::endl;
        std::cout << "Name: " << firstName << " " << lastName << std::endl;
        std::cout << "Email: " << email << std::endl;
        std::cout << "Phone: " << phone << std::endl;
        if (!address.empty()) std::cout << "Address: " << address << std::endl;
        if (!idType.empty()) std::cout << "ID Type: " << idType << std::endl;
        if (!idNumber.empty()) std::cout << "ID Number: " << idNumber << std::endl;
    }

    std::string getGuestId() const { return guestId; }
    std::string getFullName() const { return firstName + " " + lastName; }
    std::string getEmail() const { return email; }
    std::string getPhone() const { return phone; }
};

class Booking {
private:
    std::string bookingId;
    std::string guestId;
    int roomNumber;
    std::string checkInDate;
    std::string checkOutDate;
    int numberOfGuests;
    double totalAmount;
    std::string status;
    std::vector<std::string> specialRequests;

public:
    Booking(std::string bid, std::string gid, int room, std::string checkIn, 
            std::string checkOut, int guests, double amount)
        : bookingId(bid), guestId(gid), roomNumber(room), checkInDate(checkIn),
          checkOutDate(checkOut), numberOfGuests(guests), totalAmount(amount), 
          status("Confirmed") {}

    void addSpecialRequest(const std::string& request) {
        specialRequests.push_back(request);
    }

    void updateStatus(const std::string& newStatus) {
        status = newStatus;
    }

    void displayInfo() const {
        std::cout << "\n=== Booking Information ===" << std::endl;
        std::cout << "Booking ID: " << bookingId << std::endl;
        std::cout << "Guest ID: " << guestId << std::endl;
        std::cout << "Room: " << roomNumber << std::endl;
        std::cout << "Check-in: " << checkInDate << std::endl;
        std::cout << "Check-out: " << checkOutDate << std::endl;
        std::cout << "Guests: " << numberOfGuests << std::endl;
        std::cout << "Total: $" << totalAmount << std::endl;
        std::cout << "Status: " << status << std::endl;
        if (!specialRequests.empty()) {
            std::cout << "Special Requests: ";
            for (const auto& request : specialRequests) {
                std::cout << request << " ";
            }
            std::cout << std::endl;
        }
    }

    std::string getBookingId() const { return bookingId; }
    std::string getGuestId() const { return guestId; }
    int getRoomNumber() const { return roomNumber; }
    std::string getStatus() const { return status; }
    double getTotalAmount() const { return totalAmount; }
};

class Hotel {
private:
    std::vector<std::shared_ptr<Room>> rooms;
    std::vector<std::shared_ptr<Guest>> guests;
    std::vector<std::shared_ptr<Booking>> bookings;
    std::string hotelName;
    int nextBookingId;

    std::string generateBookingId() {
        return "B" + std::to_string(nextBookingId++);
    }

    std::string generateGuestId() {
        return "G" + std::to_string(guests.size() + 1);
    }

public:
    Hotel(std::string name) : hotelName(name), nextBookingId(1001) {
        initializeRooms();
    }

    void initializeRooms() {
        rooms.push_back(std::make_shared<Room>(101, "Single", 100.0, 2));
        rooms.push_back(std::make_shared<Room>(102, "Single", 100.0, 2));
        rooms.push_back(std::make_shared<Room>(201, "Double", 150.0, 4));
        rooms.push_back(std::make_shared<Room>(202, "Double", 150.0, 4));
        rooms.push_back(std::make_shared<Room>(301, "Suite", 300.0, 6));
        rooms.push_back(std::make_shared<Room>(302, "Suite", 300.0, 6));

        rooms[4]->addAmenity("Jacuzzi");
        rooms[4]->addAmenity("Mini Bar");
        rooms[5]->addAmenity("Jacuzzi");
        rooms[5]->addAmenity("Mini Bar");
    }

    void displayAllRooms() {
        std::cout << "\n=== All Rooms ===" << std::endl;
        for (const auto& room : rooms) {
            room->displayInfo();
        }
    }

    void displayAvailableRooms() {
        std::cout << "\n=== Available Rooms ===" << std::endl;
        bool found = false;
        for (const auto& room : rooms) {
            if (room->getAvailability()) {
                room->displayInfo();
                found = true;
            }
        }
        if (!found) {
            std::cout << "No available rooms found." << std::endl;
        }
    }

    void addGuest() {
        std::string fname, lname, email, phone, address, idType, idNum;
        
        std::cout << "\n=== Add New Guest ===" << std::endl;
        std::cout << "First Name: ";
        std::cin >> fname;
        std::cout << "Last Name: ";
        std::cin >> lname;
        std::cout << "Email: ";
        std::cin >> email;
        std::cout << "Phone: ";
        std::cin >> phone;
        
        std::cin.ignore();
        std::cout << "Address (optional): ";
        std::getline(std::cin, address);
        std::cout << "ID Type (optional): ";
        std::getline(std::cin, idType);
        std::cout << "ID Number (optional): ";
        std::getline(std::cin, idNum);

        std::string guestId = generateGuestId();
        guests.push_back(std::make_shared<Guest>(guestId, fname, lname, email, phone, address, idType, idNum));
        std::cout << "Guest added successfully! Guest ID: " << guestId << std::endl;
    }

    void displayAllGuests() {
        std::cout << "\n=== All Guests ===" << std::endl;
        for (const auto& guest : guests) {
            guest->displayInfo();
        }
    }

    bool bookRoom() {
        if (guests.empty()) {
            std::cout << "No guests available. Please add a guest first." << std::endl;
            return false;
        }

        displayAvailableRooms();
        
        int roomNumber;
        std::cout << "Enter room number to book: ";
        std::cin >> roomNumber;

        auto roomIt = std::find_if(rooms.begin(), rooms.end(), 
            [roomNumber](const std::shared_ptr<Room>& r) { 
                return r->getRoomNumber() == roomNumber && r->getAvailability(); 
            });

        if (roomIt == rooms.end()) {
            std::cout << "Room not available or doesn't exist." << std::endl;
            return false;
        }

        std::cout << "Available Guests:" << std::endl;
        for (size_t i = 0; i < guests.size(); ++i) {
            std::cout << i + 1 << ". " << guests[i]->getFullName() << " (ID: " << guests[i]->getGuestId() << ")" << std::endl;
        }

        int guestIndex;
        std::cout << "Select guest (number): ";
        std::cin >> guestIndex;

        if (guestIndex < 1 || guestIndex > guests.size()) {
            std::cout << "Invalid guest selection." << std::endl;
            return false;
        }

        std::string checkIn, checkOut;
        int numGuests;
        
        std::cout << "Check-in date (YYYY-MM-DD): ";
        std::cin >> checkIn;
        std::cout << "Check-out date (YYYY-MM-DD): ";
        std::cin >> checkOut;
        std::cout << "Number of guests: ";
        std::cin >> numGuests;

        if (numGuests > (*roomIt)->getMaxOccupancy()) {
            std::cout << "Number of guests exceeds room capacity." << std::endl;
            return false;
        }

        double totalAmount = (*roomIt)->getPrice() * 1; // Simple calculation

        std::string bookingId = generateBookingId();
        auto booking = std::make_shared<Booking>(bookingId, guests[guestIndex-1]->getGuestId(), 
                                                roomNumber, checkIn, checkOut, numGuests, totalAmount);

        std::cin.ignore();
        std::string request;
        std::cout << "Special requests (enter 'done' to finish):" << std::endl;
        while (true) {
            std::getline(std::cin, request);
            if (request == "done") break;
            booking->addSpecialRequest(request);
        }

        if ((*roomIt)->bookRoom()) {
            bookings.push_back(booking);
            std::cout << "Room booked successfully! Booking ID: " << bookingId << std::endl;
            return true;
        }

        return false;
    }

    void displayAllBookings() {
        std::cout << "\n=== All Bookings ===" << std::endl;
        for (const auto& booking : bookings) {
            booking->displayInfo();
        }
    }

    void checkOut() {
        int roomNumber;
        std::cout << "Enter room number to check out: ";
        std::cin >> roomNumber;

        auto bookingIt = std::find_if(bookings.begin(), bookings.end(),
            [roomNumber](const std::shared_ptr<Booking>& b) {
                return b->getRoomNumber() == roomNumber && b->getStatus() == "Confirmed";
            });

        if (bookingIt != bookings.end()) {
            auto roomIt = std::find_if(rooms.begin(), rooms.end(),
                [roomNumber](const std::shared_ptr<Room>& r) {
                    return r->getRoomNumber() == roomNumber;
                });

            if (roomIt != rooms.end()) {
                (*roomIt)->checkOut();
                (*bookingIt)->updateStatus("Checked Out");
                std::cout << "Check-out successful for room " << roomNumber << std::endl;
                std::cout << "Total amount: $" << (*bookingIt)->getTotalAmount() << std::endl;
            }
        } else {
            std::cout << "No active booking found for room " << roomNumber << std::endl;
        }
    }

    void generateRevenueReport() {
        double totalRevenue = 0.0;
        std::map<std::string, double> revenueByRoomType;

        for (const auto& booking : bookings) {
            if (booking->getStatus() == "Checked Out") {
                totalRevenue += booking->getTotalAmount();
                
                auto roomIt = std::find_if(rooms.begin(), rooms.end(),
                    [booking](const std::shared_ptr<Room>& r) {
                        return r->getRoomNumber() == booking->getRoomNumber();
                    });

                if (roomIt != rooms.end()) {
                    revenueByRoomType[(*roomIt)->getRoomType()] += booking->getTotalAmount();
                }
            }
        }

        std::cout << "\n=== Revenue Report ===" << std::endl;
        std::cout << "Total Revenue: $" << totalRevenue << std::endl;
        std::cout << "Revenue by Room Type:" << std::endl;
        for (const auto& [type, revenue] : revenueByRoomType) {
            std::cout << type << ": $" << revenue << std::endl;
        }
    }

    void displayMenu() {
        std::cout << "\n=== " << hotelName << " Management System ===" << std::endl;
        std::cout << "1. Display All Rooms" << std::endl;
        std::cout << "2. Display Available Rooms" << std::endl;
        std::cout << "3. Add Guest" << std::endl;
        std::cout << "4. Display All Guests" << std::endl;
        std::cout << "5. Book Room" << std::endl;
        std::cout << "6. Display All Bookings" << std::endl;
        std::cout << "7. Check Out" << std::endl;
        std::cout << "8. Revenue Report" << std::endl;
        std::cout << "9. Exit" << std::endl;
        std::cout << "Enter your choice: ";
    }
};

int main() {
    Hotel hotel("Grand Hotel");
    
    int choice;
    do {
        hotel.displayMenu();
        std::cin >> choice;

        switch (choice) {
            case 1:
                hotel.displayAllRooms();
                break;
            case 2:
                hotel.displayAvailableRooms();
                break;
            case 3:
                hotel.addGuest();
                break;
            case 4:
                hotel.displayAllGuests();
                break;
            case 5:
                hotel.bookRoom();
                break;
            case 6:
                hotel.displayAllBookings();
                break;
            case 7:
                hotel.checkOut();
                break;
            case 8:
                hotel.generateRevenueReport();
                break;
            case 9:
                std::cout << "Thank you for using Hotel Management System!" << std::endl;
                break;
            default:
                std::cout << "Invalid choice. Please try again." << std::endl;
        }
    } while (choice != 9);

    return 0;
}
