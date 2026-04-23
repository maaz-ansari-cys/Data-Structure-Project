#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <vector>
#include <map>
#include <algorithm>
#include <limits>
#include <cctype>
using namespace std;

// Helper function to convert string to lowercase
string toLower(const string& s) {
    string lower = s;
    transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    return lower;
}

// Helper function to validate vehicle type
bool isValidType(const string& type) {
    string lowerType = toLower(type);
    return lowerType == "car" || lowerType == "bike" || lowerType == "truck";
}

// Helper validation functions
bool isAllDigits(const string& s) {
    return !s.empty() && all_of(s.begin(), s.end(), ::isdigit);
}

bool isAllAlpha(const string& s) {
    return !s.empty() && all_of(s.begin(), s.end(), ::isalpha);
}

string getValidatedString(const string& prompt, const string& fieldName) {
    string input;
    while (true) {
        if (!prompt.empty()) cout << prompt;
        cin >> input;
        if (!cin.fail() && isAllAlpha(input)) break;
        cout << "Invalid input! " << fieldName << " must be alphabetic only.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return input;
}

string getValidatedVIN(const string& prompt) {
    string input;
    while (true) {
        if (!prompt.empty()) cout << prompt;
        cin >> input;
        if (!cin.fail() && !input.empty() && input.find(' ') == string::npos) break;
        cout << "Invalid VIN! VIN cannot be empty or contain spaces.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return toLower(input);
}

string getValidatedModel(const string& prompt) {
    string input;
    while (true) {
        if (!prompt.empty()) cout << prompt;
        cin >> input;
        if (isAllDigits(input) && input.length() == 4) {
            int modelYear = stoi(input);
            if (modelYear >= 1985 && modelYear <= 2025) break;
            else cout << "Invalid model year! Must be between 1985 and 2025.\n";
        } else {
            cout << "Invalid model! Enter exact 4-digit model year (e.g., 2018).\n";
        }
    }
    return input;
}

int getValidatedInt(const string& prompt, const string& fieldName, int minVal = 0, int maxVal = INT_MAX) {
    int value;
    while (true) {
        if (!prompt.empty()) cout << prompt;
        if (cin >> value) {
            if (value >= minVal && value <= maxVal) break;
            cout << "Invalid input! Enter a valid integer for " << fieldName;
            if (maxVal != INT_MAX) cout << " (" << minVal << "-" << maxVal << ")";
            cout << ".\n";
        } else {
            cout << "Invalid input! Enter a valid integer for " << fieldName;
            if (maxVal != INT_MAX) cout << " (" << minVal << "-" << maxVal << ")";
            cout << ".\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
    return value;
}

// Custom Max Heap for bids
class MaxHeap {
    struct Bid {
        string username;
        int amount;
        Bid(string u, int a) : username(u), amount(a) {}
    };
    vector<Bid> heap;
    void heapifyUp(int idx) {
        while (idx > 0 && heap[(idx - 1) / 2].amount < heap[idx].amount) {
            swap(heap[idx], heap[(idx - 1) / 2]);
            idx = (idx - 1) / 2;
        }
    }
    void heapifyDown(int idx) {
        int size = heap.size();
        while (2 * idx + 1 < size) {
            int largest = idx, left = 2 * idx + 1, right = 2 * idx + 2;
            if (left < size && heap[left].amount > heap[largest].amount) largest = left;
            if (right < size && heap[right].amount > heap[largest].amount) largest = right;
            if (largest == idx) break;
            swap(heap[idx], heap[largest]);
            idx = largest;
        }
    }

public:
    void push(string username, int amount) {
        heap.emplace_back(username, amount);
        heapifyUp(heap.size() - 1);
    }
    bool empty() const { return heap.empty(); }
    pair<string, int> top() const {
        if (heap.empty()) return {"", -1};
        return {heap[0].username, heap[0].amount};
    }
    void pop() {
        if (heap.empty()) return;
        heap[0] = heap.back();
        heap.pop_back();
        heapifyDown(0);
    }
    vector<pair<string, int>> getAllBids() const {
        vector<pair<string, int>> bids;
        for (const auto& bid : heap) {
            bids.emplace_back(bid.username, bid.amount);
        }
        sort(bids.begin(), bids.end(), [](const pair<string, int>& a, const pair<string, int>& b) {
            return a.second > b.second;
        });
        return bids;
    }
};

// Singly Linked List for ownership
struct Node {
    string vin;
    Node* next;
    Node(string v) : vin(v), next(nullptr) {}
};

class OwnershipList {
public:
    Node* head;
    OwnershipList() : head(nullptr) {}
    ~OwnershipList() {
        while (head) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }
    void add(string vin) {
        Node* newNode = new Node(vin);
        newNode->next = head;
        head = newNode; 
    }
    void display() const {
        if (!head) {
            cout << "No vehicles owned.\n";
            return;
        }
        Node* curr = head;
        while (curr) {
            cout << "- " << curr->vin << endl;
            curr = curr->next;
        }
    }
};

// Vehicle and User structs
struct Vehicle {
    string vin, type, model;
    bool sold = false;
    MaxHeap bids;
    Vehicle() {}
    Vehicle(string v, string t, string m) : vin(v), type(t), model(m) {}
};

struct User {
    string username;
    OwnershipList ownership;
    size_t totalBids = 0;
};

// Global data structures
unordered_map<string, Vehicle> vehicles;
unordered_map<string, User> users;
map<string, vector<string>> typeGraph;

void loadVehicles() {
    ifstream fin("vehicles.txt");
    if (fin.is_open()) {
        string vin, type, model;
        while (fin >> vin >> type >> model) {
            if (!vin.empty() && isValidType(type) && isAllDigits(model) && model.length() == 4 &&
                stoi(model) >= 1985 && stoi(model) <= 2025) {
                vehicles[toLower(vin)] = Vehicle(toLower(vin), type, model);
                typeGraph[toLower(type)].push_back(toLower(vin));
            }
        }
        fin.close();
    }
}

void loadUsers() {
    ifstream fin("users.txt");
    if (fin.is_open()) {
        string username, vin;
        while (fin >> username >> vin) {
            string lowerUsername = toLower(username);
            if (users.find(lowerUsername) == users.end()) users[lowerUsername].username = username;
            users[lowerUsername].ownership.add(toLower(vin));
        }
        fin.close();
    }
}

void saveVehicles() {
    ofstream fout("vehicles.txt");
    if (fout.is_open()) {
        for (auto& [vin, v] : vehicles) {
            fout << vin << " " << v.type << " " << v.model << endl;
        }
        fout.close();
    }
}

void saveUsers() {
    ofstream fout("users.txt");
    if (fout.is_open()) {
        for (auto& [username, u] : users) {
            Node* curr = u.ownership.head;
            while (curr) {
                fout << u.username << " " << curr->vin << endl;
                curr = curr->next;
            }
        }
        fout.close();
    }
}

void addVehicle() {
    cout << "Enter VIN: ";
    string vin = getValidatedVIN("");
    if (vehicles.find(vin) != vehicles.end()) {
        cout << "A vehicle with this VIN already exists!\n";
        return;
    }
    cout << "Enter Type (Car/Bike/Truck): ";
    string type;
    while (true) {
        type = getValidatedString("", "Type");
        if (isValidType(type)) break;
        cout << "Invalid type! Please enter 'Car', 'Bike', or 'Truck' (case-insensitive).\n";
    }
    cout << "Enter exact 4-digit Model Year (1985-2025): ";
    string model = getValidatedModel("");
    vehicles[vin] = Vehicle(vin, type, model);
    typeGraph[toLower(type)].push_back(vin);
    saveVehicles();
    cout << "Vehicle added successfully!\n";
}

void registerUser(const string& username) {
    string lowerUsername = toLower(username);
    if (users.find(lowerUsername) == users.end()) {
        users[lowerUsername].username = username;
    }
}

void placeBid() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter your username: ";
    string username = getValidatedString("", "Username");
    cout << "Enter VIN of vehicle to bid on: ";
    string vin = getValidatedVIN("");
    
    if (vehicles.find(vin) == vehicles.end()) {
        cout << "Vehicle not found.\n";
        return;
    }
    if (vehicles[vin].sold) {
        cout << "This vehicle has already been sold.\n";
        return;
    }

    cout << "Enter your bid amount: $";
    int amount = getValidatedInt("", "Bid Amount", 1);

    // Check if the new bid is less than or equal to the current top bid
    if (!vehicles[vin].bids.empty()) {
        auto topBid = vehicles[vin].bids.top(); // Assuming top() returns a pair<string, int>
        if (amount <= topBid.second) {
            cout << "Please place a bid higher than the existing highest bid amount of $" << topBid.second << ".\n";
            return;
        }
    }

    vehicles[vin].bids.push(username, amount);  // ? Corrected syntax
    registerUser(username);
    users[toLower(username)].totalBids++;
    saveVehicles();
    cout << "Bid placed successfully!\n";
}



void modifyBid() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter your username: ";
    string username = getValidatedString("", "Username");
    cout << "Enter VIN of vehicle: ";
    string vin = getValidatedVIN("");
    if (vehicles.find(vin) == vehicles.end()) {
        cout << "Vehicle not found.\n";
        return;
    }
    if (vehicles[vin].sold) {
        cout << "This vehicle has already been sold.\n";
        return;
    }
    auto bids = vehicles[vin].bids.getAllBids();
    vehicles[vin].bids = MaxHeap();
    bool bidFound = false;
    for (auto& [bidder, amount] : bids) {
        if (toLower(bidder) != toLower(username)) {
            vehicles[vin].bids.push(bidder, amount);
        } else {
            bidFound = true;
        }
    }
    cout << "Enter your new bid amount: $";
    int amount = getValidatedInt("", "Bid Amount", 1);
    vehicles[vin].bids.push(username, amount);
    registerUser(username);
    if (!bidFound) users[toLower(username)].totalBids++;
    saveVehicles();
    cout << "Bid modified successfully!\n";
}

void displayVehicles() {
    if (vehicles.empty()) {
        cout << "No vehicles available.\n";
        return;
    }
    for (auto& [vin, v] : vehicles) {
        cout << "VIN: " << vin << ", Type: " << v.type << ", Model: " << v.model;
        cout << ", Status: " << (v.sold ? "Sold" : "In Stock") << endl;
    }
}

void displayBidders() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter VIN to view bidders: ";
    string vin = getValidatedVIN("");
    if (vehicles.find(vin) != vehicles.end()) {
        if (vehicles[vin].bids.empty()) {
            cout << "No bids placed yet.\n";
            return;
        }
        auto bids = vehicles[vin].bids.getAllBids();
        for (auto& b : bids) {
            cout << "User: " << b.first << " | Bid: $" << b.second << endl;
        }
    } else {
        cout << "Vehicle not found.\n";
    }
}

void endAuction() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter VIN to end auction: ";
    string vin = getValidatedVIN("");
    if (vehicles.find(vin) == vehicles.end()) {
        cout << "Vehicle not found.\n";
        return;
    }
    Vehicle& v = vehicles[vin];
    if (v.sold) {
        cout << "Auction already ended.\n";
        return;
    }
    if (v.bids.empty()) {
        cout << "No bids placed yet.\n";
        return;
    }
    auto winner = v.bids.top();
    v.bids.pop();
    v.sold = true; // Set status to sold when a bidder wins
    registerUser(winner.first);
    users[toLower(winner.first)].ownership.add(vin);
    saveUsers();
    saveVehicles(); // Save vehicle sold status
    cout << "Auction ended. Winner: " << winner.first << " with bid: $" << winner.second << endl;
}

void ownershipHistory() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter username: ";
    string username = getValidatedString("", "Username");
    string lowerUsername = toLower(username);
    if (users.find(lowerUsername) != users.end()) {
        cout << "Ownership history of " << users[lowerUsername].username << ":\n";
        users[lowerUsername].ownership.display();
    } else {
        cout << "User not found.\n";
    }
}

void filterByType() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter vehicle type (Car/Bike/Truck): ";
    string type;
    while (true) {
        type = getValidatedString("", "Type");
        if (isValidType(type)) break;
        cout << "Invalid type! Please enter 'Car', 'Bike', or 'Truck' (case-insensitive).\n";
    }
    string lowerType = toLower(type);
    if (typeGraph.find(lowerType) != typeGraph.end()) {
        for (const string& vin : typeGraph[lowerType]) {
            cout << "- VIN: " << vin << " | Model: " << vehicles[vin].model;
            cout << " | Status: " << (vehicles[vin].sold ? "Sold" : "In Stock") << endl;
        }
    } else {
        cout << "No vehicles found of this type.\n";
    }
}

void deleteVehicle() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter VIN to delete: ";
    string vin = getValidatedVIN("");
    if (vehicles.find(vin) == vehicles.end()) {
        cout << "Vehicle not found.\n";
        return;
    }
    for (auto& [type, vins] : typeGraph) {
        vins.erase(remove(vins.begin(), vins.end(), vin), vins.end());
    }
    for (auto& [username, user] : users) {
        Node* curr = user.ownership.head;
        Node* prev = nullptr;
        while (curr) {
            if (curr->vin == vin) {
                if (prev) prev->next = curr->next;
                else user.ownership.head = curr->next;
                delete curr;
                break;
            }
            prev = curr;
            curr = curr->next;
        }
    }
    vehicles.erase(vin);
    saveVehicles();
    saveUsers();
    cout << "Vehicle deleted successfully.\n";
}

void deleteUser() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter username to delete: ";
    string username = getValidatedString("", "Username");
    string lowerUsername = toLower(username);
    if (users.find(lowerUsername) == users.end()) {
        cout << "User not found.\n";
        return;
    }
    for (auto& [vin, vehicle] : vehicles) {
        auto bids = vehicle.bids.getAllBids();
        vehicle.bids = MaxHeap();
        for (auto& [bidder, amount] : bids) {
            if (toLower(bidder) != lowerUsername) {
                vehicle.bids.push(bidder, amount);
            }
        }
    }
    users.erase(lowerUsername);
    saveUsers();
    cout << "User deleted successfully.\n";
}

void userStats() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter username: ";
    string username = getValidatedString("", "Username");
    string lowerUsername = toLower(username);
    if (users.find(lowerUsername) != users.end()) {
        int count = 0;
        Node* curr = users[lowerUsername].ownership.head;
        while (curr) {
            count++;
            curr = curr->next;
        }
        cout << "User: " << users[lowerUsername].username << endl;
        cout << "Total Bids Placed: " << users[lowerUsername].totalBids << endl;
        cout << "Vehicles Owned: " << count << endl;
    } else {
        cout << "User not found.\n";
    }
}

void vehicleDetails() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter VIN: ";
    string vin = getValidatedVIN("");
    if (vehicles.find(vin) != vehicles.end()) {
        Vehicle& v = vehicles[vin];
        cout << "VIN: " << v.vin << "\nType: " << v.type << "\nModel: " << v.model;
        cout << "\nStatus: " << (v.sold ? "Sold" : "In Stock") << endl;
        
    } else {
        cout << "Vehicle not found.\n";
    }
}

void showMenu() {
    cout << "\n===== Vehicle Auction Management System =====\n";
    cout << "1. Add Vehicle\n";
    cout << "2. Place Bid\n";
    cout << "3. Display All Vehicles\n";
    cout << "4. Display Bidders\n";
    cout << "5. End Auction\n";
    cout << "6. Ownership History\n";
    cout << "7. Filter Vehicles by Type\n";
    cout << "8. Delete Vehicle\n";
    cout << "9. Delete User\n";
    cout << "10. User Stats\n";
    cout << "11. Vehicle Details\n";
    cout << "12. Modify Bid\n";
    cout << "0. Exit\n";
    cout << "Choose an option: ";
}

int main() {
    loadVehicles();
    loadUsers();
    int choice;
    do {
        showMenu();
        choice = getValidatedInt("", "Menu Choice", 0, 12);
        switch (choice) {
            case 1: addVehicle(); break;
            case 2: placeBid(); break;
            case 3: displayVehicles(); break;
            case 4: displayBidders(); break;
            case 5: endAuction(); break;
            case 6: ownershipHistory(); break;
            case 7: filterByType(); break;
            case 8: deleteVehicle(); break;
            case 9: deleteUser(); break;
            case 10: userStats(); break;
            case 11: vehicleDetails(); break;
            case 12: modifyBid(); break;
            case 0: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice. Try again.\n";
        }
        if (choice != 0) {
            cout << "\nPress Enter to continue...";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cin.get();
        }
    } while (choice != 0);
    return 0;
}