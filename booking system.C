#include <iostream>
#include <string> 
#include <ctime>
#include <iomanip>
#include <vector>
using namespace std;

// Reservation status (Confirmed, Cancelled, or Completed)
enum ReservationStatus {
    CONFIRMED, CANCELLED, COMPLETED
};

struct Room {
    int roomNumber;
    bool isOccupied;
};

// Customer information (Name, Date and time of reservation, Number of nights, Contact number)    
struct Reservation {
    string name;
    time_t dateTime;      
    int numNights;        
    string contactNumber;
    ReservationStatus status;
    double fee;          
    double totalBill;    
    bool isPaid;
    int roomNumber; 
};

struct Node {
    Reservation data;
    Node* next;
    Node* prev;
};

class HotelBooking {
private:
    Node* head;
    Node* tail;
    Node* currentDay;
    vector<Room> rooms; // hotel rooms inventory
   
public:
    // Constructor
    HotelBooking() {
        head = nullptr;
        tail = nullptr;
        currentDay = nullptr;
        
        // Initialize rooms (100-104)
        for (int i = 0; i < 5; i++) {
            Room room;
            room.roomNumber = 100 + i;
            room.isOccupied = false;
            rooms.push_back(room);
        }
    }
    
    // Check if room is available and assign room
    int assignRoom() {
        for (Room& room : rooms) {
            if (!room.isOccupied) {
                room.isOccupied = true;
                return room.roomNumber;
            }
        }
        return -1; // No room available
    }
    
    // Release room
    void releaseRoom(int roomNumber) {
        for (Room& room : rooms) {
            if (room.roomNumber == roomNumber) {
                room.isOccupied = false;  // Free the room
                cout << "Room " << roomNumber << " is now available.\n";
                return;
            }
        }
        cout << "Room " << roomNumber << " not found.\n";
    }
    
    // Add reservation
    void addReservation() {
        if (!isAvailable()) {
            cout << "Sorry, no rooms available for reservation.\n";
            return;
        }
        
        Reservation newReservation;
        
        cout << "Enter name: ";
        cin >> newReservation.name;
        
        cout << "Enter date (YYYY MM DD): ";
        int year, month, day;
        cin >> year >> month >> day;
        
        // Create time_t from date
        tm reservationTime = {};
        reservationTime.tm_year = year - 1900;  // Years since 1900
        reservationTime.tm_mon = month - 1;     // Months 0-11
        reservationTime.tm_mday = day;          // Days 1-31
        newReservation.dateTime = mktime(&reservationTime);
        
        cout << "Enter number of nights: ";
        cin >> newReservation.numNights;
        
        cout << "Enter contact number: ";
        cin >> newReservation.contactNumber;
        
        // Assign room
        int roomNumber = assignRoom();
        if (roomNumber == -1) {
            cout << "Error: No rooms available despite availability check.\n";
            return;
        }
        newReservation.roomNumber = roomNumber;
        
        // Set reservation details
        newReservation.status = CONFIRMED;
        newReservation.fee = 150.0;  // Reservation fee
        newReservation.totalBill = newReservation.fee + (newReservation.numNights * 350.0); // 350 SAR per night
        newReservation.isPaid = false;
        
        // Create new node
        Node* newNode = new Node;
        newNode->data = newReservation;
        newNode->next = nullptr;
        newNode->prev = tail;
        
        // Update linked list
        if (tail != nullptr) {
            tail->next = newNode;
        } else {
            head = newNode;
        }
        tail = newNode;
        
        cout << "Reservation added for room " << roomNumber << " with a " 
             << newReservation.fee << " SAR fee.\n";
    }
    
    // Search for reservation
    void searchReservation() {
        string name;
        cout << "Enter name to search: ";
        cin >> name;
        
        Node* temp = head;
        bool found = false;
        
        while (temp != nullptr) {
            if (temp->data.name == name) {
                found = true;
                cout << "Reservation found:\n";
                cout << "Name: " << temp->data.name << "\n";
                cout << "Date: " << ctime(&temp->data.dateTime);
                cout << "Nights: " << temp->data.numNights << "\n";
                cout << "Contact: " << temp->data.contactNumber << "\n";
                cout << "Room: " << temp->data.roomNumber << "\n";
                cout << "Status: ";
                
                switch (temp->data.status) {
                    case CONFIRMED: cout << "Confirmed"; break;
                    case CANCELLED: cout << "Cancelled"; break;
                    case COMPLETED: cout << "Completed"; break;
                }
                
                cout << "\nPaid: " << (temp->data.isPaid ? "Yes" : "No") << "\n";
                cout << "Fee: " << temp->data.fee << " SAR | Total Bill: " << temp->data.totalBill << " SAR\n";
            }
            temp = temp->next;
        }
        
        if (!found) {
            cout << "Reservation not found.\n";
        }
    }
    
    // Make payment
    void payment() {
        string name;
        cout << "Enter name for payment: ";
        cin >> name;
        
        Node* temp = head;
        bool found = false;
        
        while (temp != nullptr) {
            if (temp->data.name == name && temp->data.status == CONFIRMED) {
                found = true;
                double remaining = temp->data.totalBill - temp->data.fee;
                
                cout << "Reservation found for " << name << endl;
                cout << "Reservation fee: " << temp->data.fee << " SAR\n";
                cout << "Total bill: " << temp->data.totalBill << " SAR\n";
                cout << "Remaining balance to pay: " << remaining << " SAR\n";
                
                cout << "Enter amount paid: ";
                double paid;
                cin >> paid;
                
                if (paid >= remaining) {
                    temp->data.isPaid = true;
                    temp->data.status = COMPLETED;
                    cout << "Payment completed. Reservation marked as COMPLETED.\n";
                } else {
                    cout << "Insufficient payment. Please pay full remaining amount.\n";
                }
                break;
            }
            temp = temp->next;
        }
        
        if (!found) {
            cout << "Reservation not found or not in CONFIRMED state.\n";
        }
    }
    
    // Cancel reservation
    void cancel() {
        string name;
        cout << "Enter name to cancel reservation: ";
        cin >> name;
        
        Node* temp = head;
        bool found = false;
        
        while (temp != nullptr) {
            if (temp->data.name == name && temp->data.status == CONFIRMED) {
                found = true;
                temp->data.status = CANCELLED;
                
                // Free up the room
                releaseRoom(temp->data.roomNumber);
                
                cout << "Reservation cancelled for " << name << ".\n";
                break;
            }
            temp = temp->next;
        }
        
        if (!found) {
            cout << "Reservation not found or not in CONFIRMED state.\n";
        }
    }
    
    // Display all reservations
    void display() {
        if (head == nullptr) {
            cout << "No reservations to display.\n";
            return;
        }
        
        Node* temp = head;
        int count = 0;
        
        cout << "\n===== CURRENT RESERVATIONS =====\n";
        
        while (temp != nullptr) {
            count++;
            cout << "\n------ Reservation #" << count << " ------\n";
            cout << "Name: " << temp->data.name << "\n";
            cout << "Date/Time: " << ctime(&temp->data.dateTime);
            cout << "Nights: " << temp->data.numNights << "\n";
            cout << "Contact: " << temp->data.contactNumber << "\n";
            cout << "Room: " << temp->data.roomNumber << "\n";
            cout << "Status: ";
            
            switch (temp->data.status) {
                case CONFIRMED: cout << "Confirmed"; break;
                case CANCELLED: cout << "Cancelled"; break;
                case COMPLETED: cout << "Completed"; break;
            }
            
            cout << "\nPaid: " << (temp->data.isPaid ? "Yes" : "No") << "\n";
            cout << "Fee: " << temp->data.fee << " SAR | Total Bill: " << temp->data.totalBill << " SAR\n";
            
            temp = temp->next;
        }
        
        cout << "\nTotal reservations: " << count << "\n";
    }
    
    // Check if rooms are available
    bool isAvailable() {
        for (const Room& room : rooms) {
            if (!room.isOccupied) {
                return true;
            }
        }
        return false;
    }
    
    // Get available rooms
    vector<int> getAvailableRooms() {
        vector<int> availableRooms;
        for (const Room& room : rooms) {
            if (!room.isOccupied) {
                availableRooms.push_back(room.roomNumber);
            }
        }
        return availableRooms;
    }
    
    // Replace function to replace cancelled reservations
    void replace() {
        string name;
        cout << "Enter name of cancelled reservation to replace: ";
        cin >> name;
        
        Node* temp = head;
        bool found = false;
        
        while (temp != nullptr) {
            if (temp->data.name == name && temp->data.status == CANCELLED) {
                found = true;
                
                // Get new customer information
                cout << "Enter new customer name: ";
                cin >> temp->data.name;
                
                cout << "Enter contact number: ";
                cin >> temp->data.contactNumber;
                
                cout << "Enter number of nights: ";
                cin >> temp->data.numNights;
                
                // Calculate new bill (keeping the same fee)
                temp->data.totalBill = temp->data.fee + (temp->data.numNights * 350); // Example rate of 350 SAR per night
                
                // Change status back to confirmed
                temp->data.status = CONFIRMED;
                temp->data.isPaid = false;
                
                // Reoccupy the room
                for (Room& room : rooms) {
                    if (room.roomNumber == temp->data.roomNumber) {
                        room.isOccupied = true;
                        break;
                    }
                }
                
                cout << "Reservation successfully replaced for room " << temp->data.roomNumber << ".\n";
                break;
            }
            temp = temp->next;
        }
        
        if (!found) {
            cout << "Cancelled reservation not found.\n";
        }
    }
    double dailyIncome() {
        if (head == nullptr) {
            cout << "No reservations in the system.\n";
            return 0.0;
        }

        double total = 0.0;
        Node* temp = head;
        
        while (temp != nullptr) {   
            if (temp->data.status == COMPLETED) {
                total += temp->data.totalBill;
            }
            temp = temp->next;
        }
        
        cout << "Total income for: " << total << " SAR\n";
        return total;
    }
    
    
void displayRoomInventory(){
    cout << "--- Room Inventory ---\n";
    for (auto& room : rooms) {

        bool isOccupied = false;
        Node* current = head;
    while (current != nullptr) {
        if (current->data.roomNumber == room.roomNumber &&
            current->data.status == CONFIRMED) {
            isOccupied = true;
            break;
            }
        current = current->next;
        }
    cout << "Room " << room.roomNumber << ": " << (isOccupied ? "Occupied" : "Available") << endl;
    }
    }
    // Destructor to clean up memory
    ~HotelBooking() {
        Node* current = head;
        while (current != nullptr) {
            Node* next = current->next;
            delete current;
            current = next;
        }
    }
};

int main() {
    HotelBooking reservationSystem;
    int choice = 0;
    
    while (choice != 8) {
        cout << "\n                  _______\n";
        cout << " ________________|  HRS  |________________   ";
        cout << "\n| Welcome to the Hotel Reservation System |";
        cout << "\n|1  | Add reservation                     |";
        cout << "\n|2  | Search reservation                  |";
        cout << "\n|3  | Make a payment                      |";
        cout << "\n|4  | Cancel reservation                  |";
        cout << "\n|5  | Display all reservations            |";
        cout << "\n|6  | Display room inventory              |";
        cout << "\n|7  | Replace cancelled reservation       |";
        cout << "\n|8  | Check daily income                  |";
        cout << "\n|9  | Exit                                |\n"
             << "| Enter a choice: ";
        cin >> choice;
        
        switch (choice) {
            case 1: reservationSystem.addReservation(); break;
            case 2: reservationSystem.searchReservation(); break;
            case 3: reservationSystem.payment(); break;
            case 4: reservationSystem.cancel(); break;
            case 5: reservationSystem.display(); break;
            case 6: reservationSystem.displayRoomInventory(); break;
            case 7: reservationSystem.replace(); break;
            case 8: reservationSystem.dailyIncome(); break;
            case 9: cout << "Thank you for using the Hotel Reservation System!\n"; break;
              default:cout << "Invalid choice. Please try again.\n";break;
        }
    }
    return 0;
}