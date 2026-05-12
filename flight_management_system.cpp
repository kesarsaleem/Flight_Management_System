#include <iostream>
#include <string>
#include <queue>
#include <stack>
#include <unordered_map>
#include <ctime>
#include <fstream>

using namespace std;

// Admin credentials - In real application, these would be hashed and stored securely
const string ADMIN_USERNAME = "admin";
const string ADMIN_PASSWORD = "secure123";

// Custom formatting function to replace setw from iomanip
string formatWidth(int num, int width)
{
    string result = to_string(num);
    while (result.length() < width)
    {
        result = " " + result;
    }
    return result;
}

// Forward declarations
class Flight;
class Reservation;
class User;

// Dynamic Array class to replace vector
template <typename T>
class DynamicArray
{
private:
    T *data;
    int capacity;
    int size;

    void resize()
    {
        capacity = capacity == 0 ? 1 : capacity * 2;
        T *newData = new T[capacity];
        for (int i = 0; i < size; i++)
        {
            newData[i] = data[i];
        }
        delete[] data;
        data = newData;
    }

public:
    DynamicArray() : data(nullptr), capacity(0), size(0) {}

    ~DynamicArray()
    {
        delete[] data;
    }

    void push_back(const T &item)
    {
        if (size >= capacity)
        {
            resize();
        }
        data[size++] = item;
    }

    T &operator[](int index)
    {
        return data[index];
    }

    const T &operator[](int index) const
    {
        return data[index];
    }

    int getSize() const
    {
        return size;
    }

    bool empty() const
    {
        return size == 0;
    }

    void clear()
    {
        size = 0;
    }
};

// Security Manager for admin authentication
class SecurityManager
{
private:
    bool isAdminLoggedIn;
    string currentAdmin;

public:
    SecurityManager() : isAdminLoggedIn(false) {}

    bool authenticateAdmin()
    {
        string username, password;
        int attempts = 0;
        const int MAX_ATTEMPTS = 3;

        while (attempts < MAX_ATTEMPTS)
        {
            cout << "\n=== ADMIN AUTHENTICATION REQUIRED ===\n";
            cout << "Username: ";
            cin >> username;
            cout << "Password: ";
            cin >> password;

            if (username == ADMIN_USERNAME && password == ADMIN_PASSWORD)
            {
                isAdminLoggedIn = true;
                currentAdmin = username;
                cout << "Admin authentication successful!\n";
                return true;
            }
            else
            {
                attempts++;
                cout << "Invalid credentials! Attempts remaining: " << (MAX_ATTEMPTS - attempts) << "\n";
            }
        }

        cout << "Maximum login attempts exceeded. Access denied!\n";
        return false;
    }

    bool isAuthenticated()
    {
        return isAdminLoggedIn;
    }

    void logout()
    {
        isAdminLoggedIn = false;
        currentAdmin = "";
        cout << "Admin logged out successfully.\n";
    }

    string getCurrentAdmin()
    {
        return currentAdmin;
    }
};

// Seat class to represent individual seats
class Seat
{
public:
    string seatNumber;
    bool isAvailable;
    string seatClass; // Economy, Business, First
    double price;

    Seat() : isAvailable(true), price(0.0) {}

    Seat(string num, string cls, double pr) : seatNumber(num), isAvailable(true), seatClass(cls), price(pr) {}
};

// Flight class using custom dynamic arrays
class Flight
{
public:
    string flightNumber;
    string departure;
    string arrival;
    string departureTime;
    string arrivalTime;
    string date;
    Seat seats[25][6]; // Fixed 2D array for seat layout
    int totalSeats;
    int availableSeats;
    double basePrice;
    string addedBy; // Track who added the flight

    Flight() : totalSeats(150), availableSeats(150), basePrice(0.0) {}

    Flight(string fNum, string dep, string arr, string depTime,
           string arrTime, string dt, double price, string admin) : flightNumber(fNum), departure(dep), arrival(arr),
                                                                    departureTime(depTime), arrivalTime(arrTime), date(dt),
                                                                    basePrice(price), totalSeats(150), availableSeats(150), addedBy(admin)
    {
        initializeSeats();
    }

private:
    void initializeSeats()
    {
        // Initialize seat layout: 25 rows, 6 seats per row
        for (int i = 0; i < 25; i++)
        {
            for (int j = 0; j < 6; j++)
            {
                string seatNum = to_string(i + 1);
                seatNum += (char)('A' + j);

                string seatClass;
                double seatPrice;

                if (i < 5)
                { // First 5 rows - First Class
                    seatClass = "First";
                    seatPrice = basePrice * 3.0;
                }
                else if (i < 10)
                { // Next 5 rows - Business
                    seatClass = "Business";
                    seatPrice = basePrice * 2.0;
                }
                else
                { // Remaining rows - Economy
                    seatClass = "Economy";
                    seatPrice = basePrice;
                }

                seats[i][j] = Seat(seatNum, seatClass, seatPrice);
            }
        }
    }

public:
    bool bookSeat(string seatNumber)
    {
        for (int i = 0; i < 25; i++)
        {
            for (int j = 0; j < 6; j++)
            {
                if (seats[i][j].seatNumber == seatNumber &&
                    seats[i][j].isAvailable)
                {
                    seats[i][j].isAvailable = false;
                    availableSeats--;
                    return true;
                }
            }
        }
        return false;
    }

    bool cancelSeat(string seatNumber)
    {
        for (int i = 0; i < 25; i++)
        {
            for (int j = 0; j < 6; j++)
            {
                if (seats[i][j].seatNumber == seatNumber &&
                    !seats[i][j].isAvailable)
                {
                    seats[i][j].isAvailable = true;
                    availableSeats++;
                    return true;
                }
            }
        }
        return false;
    }

    double getSeatPrice(string seatNumber)
    {
        for (int i = 0; i < 25; i++)
        {
            for (int j = 0; j < 6; j++)
            {
                if (seats[i][j].seatNumber == seatNumber)
                {
                    return seats[i][j].price;
                }
            }
        }
        return 0.0;
    }

    string getSeatClass(string seatNumber)
    {
        for (int i = 0; i < 25; i++)
        {
            for (int j = 0; j < 6; j++)
            {
                if (seats[i][j].seatNumber == seatNumber)
                {
                    return seats[i][j].seatClass;
                }
            }
        }
        return "Unknown";
    }

    void displayAvailableSeats()
    {
        cout << "\nAvailable Seats for Flight " << flightNumber << ":\n";
        cout << "Seat Layout (F=First, B=Business, E=Economy, X=Occupied):\n\n";

        for (int i = 0; i < 25; i++)
        {
            cout << formatWidth(i + 1, 2) << " ";
            for (int j = 0; j < 6; j++)
            {
                if (seats[i][j].isAvailable)
                {
                    if (seats[i][j].seatClass == "First")
                        cout << "F ";
                    else if (seats[i][j].seatClass == "Business")
                        cout << "B ";
                    else
                        cout << "E ";
                }
                else
                {
                    cout << "X ";
                }
                if (j == 2)
                    cout << " "; // Aisle space
            }
            cout << endl;
        }
        cout << "\nColumns: A B C   D E F\n";
        cout << "Price Guide - First: $" << (basePrice * 3.0)
             << ", Business: $" << (basePrice * 2.0)
             << ", Economy: $" << basePrice << "\n";
    }
};

// Node for linked list implementation
template <typename T>
class Node
{
public:
    T data;
    Node *next;

    Node(T val) : data(val), next(nullptr) {}
};

// Linked List for managing reservations
template <typename T>
class LinkedList
{
private:
    Node<T> *head;

public:
    LinkedList() : head(nullptr) {}

    void insert(T data)
    {
        Node<T> *newNode = new Node<T>(data);
        newNode->next = head;
        head = newNode;
    }

    bool remove(string id)
    {
        if (!head)
            return false;

        if (head->data.reservationId == id)
        {
            Node<T> *temp = head;
            head = head->next;
            delete temp;
            return true;
        }

        Node<T> *current = head;
        while (current->next && current->next->data.reservationId != id)
        {
            current = current->next;
        }

        if (current->next)
        {
            Node<T> *temp = current->next;
            current->next = current->next->next;
            delete temp;
            return true;
        }

        return false;
    }

    T *find(string id)
    {
        Node<T> *current = head;
        while (current)
        {
            if (current->data.reservationId == id)
            {
                return &(current->data);
            }
            current = current->next;
        }
        return nullptr;
    }

    void display()
    {
        Node<T> *current = head;
        while (current)
        {
            current->data.display();
            current = current->next;
        }
    }
};

// Reservation class
class Reservation
{
public:
    string reservationId;
    string userId;
    string flightNumber;
    string seatNumber;
    double totalAmount;
    string status; // Confirmed, Cancelled, Pending
    string bookingDate;
    string seatClass;

    Reservation() {}

    Reservation(string resId, string uId, string fNum, string seat,
                double amount, string stat, string sClass) : reservationId(resId), userId(uId), flightNumber(fNum),
                                                             seatNumber(seat), totalAmount(amount), status(stat), seatClass(sClass)
    {

        time_t now = time(0);
        bookingDate = ctime(&now);
    }

    void display()
    {
        cout << "Reservation ID: " << reservationId << endl;
        cout << "User ID: " << userId << endl;
        cout << "Flight: " << flightNumber << endl;
        cout << "Seat: " << seatNumber << " (" << seatClass << ")" << endl;
        cout << "Amount: $" << totalAmount << endl;
        cout << "Status: " << status << endl;
        cout << "Booking Date: " << bookingDate;
        cout << "------------------------\n";
    }
};

// Flight storage using hash map
class FlightStorage
{
private:
    unordered_map<string, Flight> flights; // Using value storage instead of pointers

public:
    FlightStorage() {}

    void addFlight(const Flight &flight)
    {
        flights[flight.flightNumber] = flight;
    }

    Flight *findFlight(string flightNumber)
    {
        auto it = flights.find(flightNumber);
        return (it != flights.end()) ? &(it->second) : nullptr;
    }

    DynamicArray<Flight *> getAllFlights()
    {
        DynamicArray<Flight *> allFlights;
        for (auto &pair : flights)
        {
            allFlights.push_back(&(pair.second));
        }
        return allFlights;
    }

    bool removeFlight(string flightNumber)
    {
        auto it = flights.find(flightNumber);
        if (it != flights.end())
        {
            flights.erase(it);
            return true;
        }
        return false;
    }

    int getFlightCount()
    {
        return flights.size();
    }
};

// Payment processing using stack for transaction history
class PaymentProcessor
{
private:
    stack<string> transactionHistory;

public:
    bool processPayment(string userId, double amount, string method)
    {
        // Simulate payment processing
        cout << "\nProcessing payment of $" << amount << " for user " << userId << endl;
        cout << "Payment method: " << method << endl;
        cout << "Contacting payment gateway...\n";

        // Add some delay simulation
        cout << "Validating payment details...\n";
        cout << "Payment authorized!\n";

        // Add to transaction history
        time_t now = time(0);
        string timestamp = ctime(&now);
        timestamp.pop_back(); // Remove newline

        string transaction = "User: " + userId + ", Amount: $" +
                             to_string(amount) + ", Method: " + method +
                             ", Time: " + timestamp;
        transactionHistory.push(transaction);

        cout << "Payment processed successfully!\n";
        return true;
    }

    void displayTransactionHistory()
    {
        if (transactionHistory.empty())
        {
            cout << "No transactions found.\n";
            return;
        }

        cout << "\nTransaction History (Latest first):\n";
        cout << "================================================\n";
        stack<string> temp = transactionHistory;
        int count = 1;

        while (!temp.empty())
        {
            cout << count++ << ". " << temp.top() << endl;
            cout << "------------------------------------------------\n";
            temp.pop();
        }
    }
};

// Main Flight Booking System
class FlightBookingSystem
{
private:
    FlightStorage flightStorage;
    LinkedList<Reservation> reservations;
    PaymentProcessor paymentProcessor;
    queue<string> pendingRequests;
    unordered_map<string, string> userDatabase;                   // userId -> userName
    unordered_map<string, DynamicArray<string>> userReservations; // userId -> reservation IDs
    int reservationCounter;
    SecurityManager securityManager;

    // Custom function to find matching flights without using vector
    DynamicArray<Flight *> findMatchingFlights(DynamicArray<Flight *> &allFlights,
                                               const string &departure,
                                               const string &arrival,
                                               const string &date)
    {
        DynamicArray<Flight *> matching;
        for (int i = 0; i < allFlights.getSize(); i++)
        {
            if (allFlights[i]->departure == departure &&
                allFlights[i]->arrival == arrival &&
                allFlights[i]->date == date)
            {
                matching.push_back(allFlights[i]);
            }
        }
        return matching;
    }
    void createDemoFiles()
    {
        // Create demo users file
        ofstream usersFile("demo_users.txt");
        if (usersFile.is_open())
        {
            usersFile << "USER001,John Smith\n";
            usersFile << "USER002,Sarah Johnson\n";
            usersFile << "USER003,Mike Davis\n";
            usersFile << "USER004,Emily Brown\n";
            usersFile << "USER005,David Wilson\n";
            usersFile.close();
            cout << "Demo users file created: demo_users.txt\n";
        }

        // Create demo flights file
        ofstream flightsFile("demo_flights.txt");
        if (flightsFile.is_open())
        {
            flightsFile << "FL001,New York,Los Angeles,08:00,11:30,2025-07-15,299.99\n";
            flightsFile << "FL002,Chicago,Miami,14:15,17:45,2025-07-16,249.99\n";
            flightsFile << "FL003,Boston,Seattle,09:30,12:00,2025-07-17,349.99\n";
            flightsFile << "FL004,Houston,Denver,16:20,18:40,2025-07-18,199.99\n";
            flightsFile << "FL005,Atlanta,Phoenix,11:10,13:25,2025-07-19,279.99\n";
            flightsFile.close();
            cout << "Demo flights file created: demo_flights.txt\n";
        }

        cout << "\nDemo files created successfully!\n";
        cout << "File format for users: UserID,UserName\n";
        cout << "File format for flights: FlightNumber,Departure,Arrival,DepartureTime,ArrivalTime,Date,BasePrice\n";
    }
    bool loadUsersFromFile(const string &filename)
    {
        ifstream file(filename);
        if (!file.is_open())
        {
            cout << "Error: Could not open file " << filename << endl;
            return false;
        }

        string line;
        int count = 0;
        while (getline(file, line))
        {
            if (line.empty())
                continue;

            size_t commaPos = line.find(',');
            if (commaPos != string::npos)
            {
                string userId = line.substr(0, commaPos);
                string userName = line.substr(commaPos + 1);

                // Remove any trailing whitespace
                while (!userName.empty() && (userName.back() == ' ' || userName.back() == '\r'))
                {
                    userName.pop_back();
                }

                if (userDatabase.find(userId) == userDatabase.end())
                {
                    userDatabase[userId] = userName;
                    count++;
                }
            }
        }

        file.close();
        cout << "Loaded " << count << " users from " << filename << endl;
        return count > 0;
    }

    // Function to load flights from file
    bool loadFlightsFromFile(const string &filename, const string &adminName)
    {
        ifstream file(filename);
        if (!file.is_open())
        {
            cout << "Error: Could not open file " << filename << endl;
            return false;
        }

        string line;
        int count = 0;
       while (getline(file, line)) {
    if (line.empty())
        continue;

    // Define variables to hold the parsed data
    string flightNumber, departure, arrival, departureTime, arrivalTime, date, priceStr;

    // Find the positions of the commas
    int pos1 = line.find(',');
    int pos2 = line.find(',', pos1 + 1);
    int pos3 = line.find(',', pos2 + 1);
    int pos4 = line.find(',', pos3 + 1);
    int pos5 = line.find(',', pos4 + 1);
    int pos6 = line.find(',', pos5 + 1);

    // Extract the values between the commas
    flightNumber = line.substr(0, pos1);
    departure = line.substr(pos1 + 1, pos2 - pos1 - 1);
    arrival = line.substr(pos2 + 1, pos3 - pos2 - 1);
    departureTime = line.substr(pos3 + 1, pos4 - pos3 - 1);
    arrivalTime = line.substr(pos4 + 1, pos5 - pos4 - 1);
    date = line.substr(pos5 + 1, pos6 - pos5 - 1);
    priceStr = line.substr(pos6 + 1);

    // Remove any trailing whitespace from priceStr
    while (!priceStr.empty() && (priceStr.back() == ' ' || priceStr.back() == '\r')) {
        priceStr.pop_back();
    }

    // Convert price to double
    double basePrice = stod(priceStr);

    // Check if flight already exists
    if (flightStorage.findFlight(flightNumber) == nullptr) {
        Flight newFlight(flightNumber, departure, arrival, departureTime,
                         arrivalTime, date, basePrice, adminName);
        flightStorage.addFlight(newFlight);
        count++;
    }
}


        file.close();
        cout << "Loaded " << count << " flights from " << filename << endl;
        return count > 0;
    }
    bool confirmBooking(const string &userId, const string &flightNumber,
                        const string &seatNumber, double amount)
    {
        cout << "\n=== BOOKING CONFIRMATION ===\n";
        cout << "User ID: " << userId << endl;
        cout << "User Name: " << userDatabase[userId] << endl;
        cout << "Flight Number: " << flightNumber << endl;
        cout << "Seat Number: " << seatNumber << endl;

        Flight *flight = flightStorage.findFlight(flightNumber);
        if (flight)
        {
            cout << "Route: " << flight->departure << " -> " << flight->arrival << endl;
            cout << "Date: " << flight->date << endl;
            cout << "Time: " << flight->departureTime << " - " << flight->arrivalTime << endl;
            cout << "Seat Class: " << flight->getSeatClass(seatNumber) << endl;
        }

        cout << "Total Amount: $" << amount << endl;
        cout << "=============================\n";

        char confirm;
        cout << "Confirm this booking? (Y/N): ";
        cin >> confirm;

        return (confirm == 'Y' || confirm == 'y');
    }

public:
    FlightBookingSystem() : reservationCounter(1000)
    {
        cout << "=== FLIGHT BOOKING SYSTEM INITIALIZED ===\n";
        cout << "Security features enabled.\n";
        cout << "Admin authentication required for sensitive operations.\n\n";
    }

    string generateReservationId()
    {
        return "RES" + to_string(++reservationCounter);
    }

    // Modified addNewUser function
    void addNewUser()
    {
        cout << "\n=== ADMIN SECURITY CHECK ===\n";
        cout << "Adding new user requires admin privileges.\n";

        if (!securityManager.isAuthenticated())
        {
            if (!securityManager.authenticateAdmin())
            {
                cout << "Access denied. Cannot add user.\n";
                return;
            }
        }

        cout << "\n=== Add New User ===\n";
        cout << "1. Add user manually\n";
        cout << "2. Load users from file\n";
        cout << "3. Create demo users file\n";
        cout << "Choose option: ";

        int choice;
        cin >> choice;

        switch (choice)
        {
        case 1:
        {
            // Manual user addition (original code)
            string userId, userName;
            cout << "Enter User ID: ";
            cin >> userId;

            if (userDatabase.find(userId) != userDatabase.end())
            {
                cout << "User ID already exists!\n";
                return;
            }

            cout << "Enter User Name: ";
            cin.ignore();
            getline(cin, userName);

            // Confirmation
            cout << "\nConfirm user details:\n";
            cout << "User ID: " << userId << endl;
            cout << "User Name: " << userName << endl;

            char confirm;
            cout << "Add this user? (Y/N): ";
            cin >> confirm;

            if (confirm == 'Y' || confirm == 'y')
            {
                userDatabase[userId] = userName;
                cout << "User added successfully by admin: " << securityManager.getCurrentAdmin() << "\n";
            }
            else
            {
                cout << "User addition cancelled.\n";
            }
            break;
        }
        case 2:
        {
            // Load from file
            string filename;
            cout << "Enter filename (default: demo_users.txt): ";
            cin.ignore();
            getline(cin, filename);

            if (filename.empty())
            {
                filename = "demo_users.txt";
            }

            cout << "Loading users from " << filename << "...\n";
            if (loadUsersFromFile(filename))
            {
                cout << "Users loaded successfully by admin: " << securityManager.getCurrentAdmin() << "\n";
            }
            else
            {
                cout << "Failed to load users from file.\n";
            }
            break;
        }
        case 3:
        {
            // Create demo file
            createDemoFiles();
            break;
        }
        default:
            cout << "Invalid choice!\n";
        }
    }

    // Modified addNewFlight function
    void addNewFlight()
    {
        cout << "\n=== ADMIN SECURITY CHECK ===\n";
        cout << "Adding new flight requires admin privileges.\n";

        if (!securityManager.isAuthenticated())
        {
            if (!securityManager.authenticateAdmin())
            {
                cout << "Access denied. Cannot add flight.\n";
                return;
            }
        }

        cout << "\n=== Add New Flight ===\n";
        cout << "1. Add flight manually\n";
        cout << "2. Load flights from file\n";
        cout << "3. Create demo flights file\n";
        cout << "Choose option: ";

        int choice;
        cin >> choice;

        switch (choice)
        {
        case 1:
        {
            // Manual flight addition (original code)
            string flightNumber, departure, arrival, departureTime, arrivalTime, date;
            double basePrice;

            cout << "Enter Flight Number: ";
            cin >> flightNumber;

            if (flightStorage.findFlight(flightNumber) != nullptr)
            {
                cout << "Flight number already exists!\n";
                return;
            }

            cout << "Enter Departure City: ";
            cin.ignore();
            getline(cin, departure);
            cout << "Enter Arrival City: ";
            getline(cin, arrival);
            cout << "Enter Departure Time (HH:MM): ";
            getline(cin, departureTime);
            cout << "Enter Arrival Time (HH:MM): ";
            getline(cin, arrivalTime);
            cout << "Enter Date (YYYY-MM-DD): ";
            getline(cin, date);
            cout << "Enter Base Price: $";
            cin >> basePrice;

            // Confirmation
            cout << "\n=== FLIGHT CONFIRMATION ===\n";
            cout << "Flight Number: " << flightNumber << endl;
            cout << "Route: " << departure << " -> " << arrival << endl;
            cout << "Date: " << date << endl;
            cout << "Departure: " << departureTime << endl;
            cout << "Arrival: " << arrivalTime << endl;
            cout << "Base Price: $" << basePrice << endl;
            cout << "Total Seats: 150 (First: 30, Business: 30, Economy: 90)\n";
            cout << "Price Structure:\n";
            cout << "  - First Class: $" << (basePrice * 3.0) << endl;
            cout << "  - Business: $" << (basePrice * 2.0) << endl;
            cout << "  - Economy: $" << basePrice << endl;
            cout << "===========================\n";

            char confirm;
            cout << "Add this flight? (Y/N): ";
            cin >> confirm;

            if (confirm == 'Y' || confirm == 'y')
            {
                Flight newFlight(flightNumber, departure, arrival, departureTime,
                                 arrivalTime, date, basePrice, securityManager.getCurrentAdmin());
                flightStorage.addFlight(newFlight);

                cout << "Flight added successfully by admin: " << securityManager.getCurrentAdmin() << "\n";
                cout << "Flight is now available in the schedule.\n";
            }
            else
            {
                cout << "Flight addition cancelled.\n";
            }
            break;
        }
        case 2:
        {
            // Load from file
            string filename;
            cout << "Enter filename (default: demo_flights.txt): ";
            cin.ignore();
            getline(cin, filename);

            if (filename.empty())
            {
                filename = "demo_flights.txt";
            }

            cout << "Loading flights from " << filename << "...\n";
            if (loadFlightsFromFile(filename, securityManager.getCurrentAdmin()))
            {
                cout << "Flights loaded successfully by admin: " << securityManager.getCurrentAdmin() << "\n";
            }
            else
            {
                cout << "Failed to load flights from file.\n";
            }
            break;
        }
        case 3:
        {
            // Create demo file
            createDemoFiles();
            break;
        }
        default:
            cout << "Invalid choice!\n";
        }
    }
    void searchFlights()
    {
        if (flightStorage.getFlightCount() == 0)
        {
            cout << "No flights available. Please add flights first.\n";
            return;
        }

        string departure, arrival, date;
        cout << "\n=== Flight Search ===\n";
        cout << "Enter departure city: ";
        cin.ignore();
        getline(cin, departure);
        cout << "Enter arrival city: ";
        getline(cin, arrival);
        cout << "Enter date (YYYY-MM-DD): ";
        getline(cin, date);

        DynamicArray<Flight *> allFlights = flightStorage.getAllFlights();
        DynamicArray<Flight *> matchingFlights = findMatchingFlights(allFlights, departure, arrival, date);

        if (matchingFlights.empty())
        {
            cout << "No flights found matching your criteria.\n";
            cout << "Try different cities or dates.\n";
            return;
        }

        cout << "\nMatching Flights Found: " << matchingFlights.getSize() << "\n";
        cout << "================================================================\n";
        for (int i = 0; i < matchingFlights.getSize(); i++)
        {
            Flight *f = matchingFlights[i];
            cout << "Flight: " << f->flightNumber << endl;
            cout << "Route: " << f->departure << " -> " << f->arrival << endl;
            cout << "Time: " << f->departureTime << " - " << f->arrivalTime << endl;
            cout << "Date: " << f->date << endl;
            cout << "Available Seats: " << f->availableSeats << "/" << f->totalSeats << endl;
            cout << "Pricing: Economy $" << f->basePrice
                 << " | Business $" << (f->basePrice * 2.0)
                 << " | First $" << (f->basePrice * 3.0) << endl;
            cout << "================================================================\n";
        }
    }

    void bookFlight()
    {
        if (userDatabase.empty())
        {
            cout << "No users registered. Please add users first.\n";
            return;
        }

        if (flightStorage.getFlightCount() == 0)
        {
            cout << "No flights available. Please add flights first.\n";
            return;
        }

        cout << "\n=== Flight Booking ===\n";
        string userId, flightNumber, seatNumber, paymentMethod;

        cout << "Enter User ID: ";
        cin >> userId;

        if (userDatabase.find(userId) == userDatabase.end())
        {
            cout << "User not found! Please register the user first.\n";
            return;
        }

        cout << "Welcome " << userDatabase[userId] << "!\n";
        cout << "Enter Flight Number: ";
        cin >> flightNumber;

        Flight *flight = flightStorage.findFlight(flightNumber);
        if (!flight)
        {
            cout << "Flight not found!\n";
            return;
        }

        if (flight->availableSeats <= 0)
        {
            cout << "No seats available on this flight!\n";
            return;
        }

        cout << "\nFlight Details:\n";
        cout << "Route: " << flight->departure << " -> " << flight->arrival << endl;
        cout << "Date: " << flight->date << endl;
        cout << "Time: " << flight->departureTime << " - " << flight->arrivalTime << endl;
        cout << "Available Seats: " << flight->availableSeats << "/" << flight->totalSeats << endl;

        flight->displayAvailableSeats();

        cout << "\nEnter seat number (e.g., 1A, 12C): ";
        cin >> seatNumber;

        double seatPrice = flight->getSeatPrice(seatNumber);
        if (seatPrice == 0.0)
        {
            cout << "Invalid seat number!\n";
            return;
        }

        string seatClass = flight->getSeatClass(seatNumber);

        // Check seat availability before booking confirmation
        bool seatAvailable = false;
        for (int i = 0; i < 25; i++)
        {
            for (int j = 0; j < 6; j++)
            {
                if (flight->seats[i][j].seatNumber == seatNumber &&
                    flight->seats[i][j].isAvailable)
                {
                    seatAvailable = true;
                    break;
                }
            }
            if (seatAvailable)
                break;
        }

        if (!seatAvailable)
        {
            cout << "Seat not available or already occupied!\n";
            return;
        }

        // Booking confirmation
        if (!confirmBooking(userId, flightNumber, seatNumber, seatPrice))
        {
            cout << "Booking cancelled by user.\n";
            return;
        }

        cout << "Enter payment method (Credit/Debit/PayPal): ";
        cin >> paymentMethod;

        // Add to pending requests queue
        pendingRequests.push("Booking request for " + userId + " on flight " + flightNumber + " seat " + seatNumber);

        // Now book the seat
        if (!flight->bookSeat(seatNumber))
        {
            cout << "Failed to reserve seat. Please try again.\n";
            return;
        }

        // Process payment
        if (paymentProcessor.processPayment(userId, seatPrice, paymentMethod))
        {
            // Create reservation
            string resId = generateReservationId();
            Reservation newReservation(resId, userId, flightNumber, seatNumber,
                                       seatPrice, "Confirmed", seatClass);
            reservations.insert(newReservation);

            // Add to user's reservation list
            userReservations[userId].push_back(resId);

            cout << "\n========== BOOKING SUCCESSFUL! ==========\n";
            cout << "Reservation ID: " << resId << endl;
            cout << "Passenger: " << userDatabase[userId] << endl;
            cout << "Flight: " << flightNumber << endl;
            cout << "Seat: " << seatNumber << " (" << seatClass << " Class)" << endl;
            cout << "Amount Paid: $" << seatPrice << endl;
            cout << "Status: CONFIRMED" << endl;
            cout << "========================================\n";
            cout << "Thank you for booking with us!\n";
            cout << "Please save your reservation ID for future reference.\n";
        }
        else
        {
            // Rollback seat booking
            flight->cancelSeat(seatNumber);
            cout << "Payment failed. Booking cancelled.\n";
        }
    }

    void viewReservations()
    {
        if (userDatabase.empty())
        {
            cout << "No users registered.\n";
            return;
        }

        cout << "\n=== View Reservations ===\n";
        string userId;
        cout << "Enter User ID: ";
        cin >> userId;

        if (userDatabase.find(userId) == userDatabase.end())
        {
            cout << "User not found!\n";
            return;
        }

        cout << "\nReservations for " << userDatabase[userId] << " (ID: " << userId << "):\n";
        cout << "========================================================\n";

        // Display user's reservations
        if (userReservations.find(userId) != userReservations.end())
        {
            DynamicArray<string> &userResList = userReservations[userId];
            if (userResList.empty())
            {
                cout << "No reservations found for this user.\n";
            }
            else
            {
                cout << "Total reservations: " << userResList.getSize() << "\n\n";
                for (int i = 0; i < userResList.getSize(); i++)
                {
                    Reservation *res = reservations.find(userResList[i]);
                    if (res)
                    {
                        res->display();
                    }
                }
            }
        }
        else
        {
            cout << "No reservations found for this user.\n";
        }
    }

    void cancelReservation()
    {
        cout << "\n=== Cancel Reservation ===\n";
        string reservationId;
        cout << "Enter Reservation ID: ";
        cin >> reservationId;

        Reservation *res = reservations.find(reservationId);
        if (!res)
        {
            cout << "Reservation not found!\n";
            return;
        }

        if (res->status == "Cancelled")
        {
            cout << "Reservation already cancelled!\n";
            return;
        }

        // Show reservation details
        cout << "\nReservation Details:\n";
        res->display();

        char confirm;
        cout << "Are you sure you want to cancel this reservation? (Y/N): ";
        cin >> confirm;

        if (confirm != 'Y' && confirm != 'y')
        {
            cout << "Cancellation aborted.\n";
            return;
        }

        // Cancel seat in flight
        Flight *flight = flightStorage.findFlight(res->flightNumber);
        if (flight)
        {
            flight->cancelSeat(res->seatNumber);
        }

        // Update reservation status
        res->status = "Cancelled";

        cout << "\n=== CANCELLATION SUCCESSFUL ===\n";
        cout << "Reservation " << reservationId << " has been cancelled.\n";
        cout << "Refund of $" << res->totalAmount << " will be processed within 3-5 business days.\n";
        cout << "==============================\n";
    }

    void modifyReservation()
    {
        cout << "\n=== Modify Reservation ===\n";
        string reservationId;
        cout << "Enter Reservation ID: ";
        cin >> reservationId;

        Reservation *res = reservations.find(reservationId);
        if (!res)
        {
            cout << "Reservation not found!\n";
            return;
        }

        if (res->status == "Cancelled")
        {
            cout << "Cannot modify cancelled reservation!\n";
            return;
        }

        Flight *flight = flightStorage.findFlight(res->flightNumber);
        if (!flight)
        {
            cout << "Flight not found!\n";
            return;
        }

        cout << "\nCurrent Reservation Details:\n";
        res->display();

        cout << "Current seat: " << res->seatNumber << " (" << res->seatClass << ")" << endl;
        cout << "Select new seat:\n";

        flight->displayAvailableSeats();

        string newSeat;
        cout << "Enter new seat number (or 'cancel' to abort): ";
        cin >> newSeat;

        if (newSeat == "cancel")
        {
            cout << "Modification cancelled.\n";
            return;
        }

        double newPrice = flight->getSeatPrice(newSeat);
        if (newPrice == 0.0)
        {
            cout << "Invalid seat number!\n";
            return;
        }

        string newSeatClass = flight->getSeatClass(newSeat);
        double priceDiff = newPrice - res->totalAmount;

        // Show modification details
        cout << "\n=== MODIFICATION CONFIRMATION ===\n";
        cout << "Current Seat: " << res->seatNumber << " (" << res->seatClass << ") - $" << res->totalAmount << endl;
        cout << "New Seat: " << newSeat << " (" << newSeatClass << ") - $" << newPrice << endl;

        if (priceDiff > 0)
        {
            cout << "Additional payment required: $" << priceDiff << endl;
        }
        else if (priceDiff < 0)
        {
            cout << "Refund amount: $" << (-priceDiff) << endl;
        }
        else
        {
            cout << "No price difference." << endl;
        }

        char confirm;
        cout << "Confirm modification? (Y/N): ";
        cin >> confirm;

        if (confirm != 'Y' && confirm != 'y')
        {
            cout << "Modification cancelled.\n";
            return;
        }

        if (flight->bookSeat(newSeat))
        {
            // Release old seat
            flight->cancelSeat(res->seatNumber);

            // Handle payment difference
            if (priceDiff > 0)
            {
                string paymentMethod;
                cout << "Enter payment method for additional amount: ";
                cin >> paymentMethod;
                if (!paymentProcessor.processPayment(res->userId, priceDiff, paymentMethod))
                {
                    // Rollback changes
                    flight->cancelSeat(newSeat);
                    flight->bookSeat(res->seatNumber);
                    cout << "Payment failed. Modification cancelled.\n";
                    return;
                }
            }

            // Update reservation
            res->seatNumber = newSeat;
            res->totalAmount = newPrice;
            res->seatClass = newSeatClass;

            cout << "\n=== MODIFICATION SUCCESSFUL ===\n";
            cout << "Reservation updated successfully!\n";
            cout << "New seat: " << newSeat << " (" << newSeatClass << ")" << endl;
            cout << "New amount: $" << newPrice << endl;

            if (priceDiff < 0)
            {
                cout << "Refund of $" << (-priceDiff) << " will be processed.\n";
            }
            cout << "==============================\n";
        }
        else
        {
            cout << "Selected seat not available!\n";
        }
    }

    void displayFlightSchedules()
    {
        cout << "\n=== Flight Schedules ===\n";
        DynamicArray<Flight *> allFlights = flightStorage.getAllFlights();

        if (allFlights.empty())
        {
            cout << "No flights available in the system.\n";
            return;
        }

        cout << "Total flights in system: " << flightStorage.getFlightCount() << endl;
        cout << "================================================================\n";
        for (int i = 0; i < allFlights.getSize(); i++)
        {
            Flight *f = allFlights[i];
            cout << "Flight: " << f->flightNumber << endl;
            cout << "Route: " << f->departure << " -> " << f->arrival << endl;
            cout << "Schedule: " << f->departureTime << " - " << f->arrivalTime << endl;
            cout << "Date: " << f->date << endl;
            cout << "Seats: " << f->availableSeats << "/" << f->totalSeats << " available" << endl;
            cout << "Pricing: Economy $" << f->basePrice
                 << " | Business $" << (f->basePrice * 2.0)
                 << " | First $" << (f->basePrice * 3.0) << endl;
            cout << "Added by: " << f->addedBy << endl;
            cout << "================================================================\n";
        }
    }

    void displayPendingRequests()
    {
        cout << "\n=== Pending Requests ===\n";
        if (pendingRequests.empty())
        {
            cout << "No pending requests.\n";
            return;
        }

        cout << "Total pending requests: " << pendingRequests.size() << endl;
        cout << "================================================\n";
        queue<string> temp = pendingRequests;
        int count = 1;

        while (!temp.empty())
        {
            cout << count++ << ". " << temp.front() << endl;
            temp.pop();
        }
        cout << "================================================\n";
    }

    void displayUserStats()
    {
        cout << "\n=== User Statistics ===\n";
        cout << "Total registered users: " << userDatabase.size() << endl;
        cout << "Users with reservations: " << userReservations.size() << endl;
        cout << "Total flights in system: " << flightStorage.getFlightCount() << endl;
        cout << "========================\n";

        if (userDatabase.empty())
        {
            cout << "No users registered in the system.\n";
            return;
        }

        cout << "User Details:\n";
        for (const auto &pair : userDatabase)
        {
            cout << "User ID: " << pair.first << " - Name: " << pair.second;
            if (userReservations.find(pair.first) != userReservations.end())
            {
                cout << " (Reservations: " << userReservations[pair.first].getSize() << ")";
            }
            else
            {
                cout << " (No reservations)";
            }
            cout << endl;
        }
    }

    void adminPanel()
    {
        if (!securityManager.isAuthenticated())
        {
            if (!securityManager.authenticateAdmin())
            {
                cout << "Access denied to admin panel.\n";
                return;
            }
        }

        int choice;
        while (true)
        {
            cout << "\n======= ADMIN PANEL =======\n";
            cout << "Logged in as: " << securityManager.getCurrentAdmin() << endl;
            cout << "1. View All Reservations\n";
            cout << "2. View System Statistics\n";
            cout << "3. Remove Flight\n";
            cout << "4. View Transaction History\n";
            cout << "5. Clear Pending Requests\n";
            cout << "6. Logout Admin\n";
            cout << "7. Back to Main Menu\n";
            cout << "===========================\n";
            cout << "Choose option: ";
            cin >> choice;

            switch (choice)
            {
            case 1:
            {
                cout << "\n=== ALL RESERVATIONS ===\n";
                reservations.display();
                break;
            }
            case 2:
            {
                cout << "\n=== SYSTEM STATISTICS ===\n";
                cout << "Total Users: " << userDatabase.size() << endl;
                cout << "Total Flights: " << flightStorage.getFlightCount() << endl;
                cout << "Pending Requests: " << pendingRequests.size() << endl;

                // Calculate total revenue
                double totalRevenue = 0.0;
                for (const auto &pair : userReservations)
                {
                    for (int i = 0; i < pair.second.getSize(); i++)
                    {
                        Reservation *res = reservations.find(pair.second[i]);
                        if (res && res->status == "Confirmed")
                        {
                            totalRevenue += res->totalAmount;
                        }
                    }
                }
                cout << "Total Revenue: $" << totalRevenue << endl;
                break;
            }
            case 3:
            {
                string flightNum;
                cout << "Enter flight number to remove: ";
                cin >> flightNum;

                if (flightStorage.removeFlight(flightNum))
                {
                    cout << "Flight removed successfully.\n";
                }
                else
                {
                    cout << "Flight not found.\n";
                }
                break;
            }
            case 4:
                paymentProcessor.displayTransactionHistory();
                break;

            case 5:
            {
                while (!pendingRequests.empty())
                {
                    pendingRequests.pop();
                }
                cout << "All pending requests cleared.\n";
                break;
            }
            case 6:
                securityManager.logout();
                return;

            case 7:
                return;

            default:
                cout << "Invalid choice!\n";
            }

            cout << "\nPress Enter to continue...";
            cin.ignore();
            cin.get();
        }
    }

    void displayMenu()
    {
        cout << "\n=====================================\n";
        cout << "    SECURE FLIGHT BOOKING SYSTEM\n";
        cout << "=====================================\n";
        cout << "1. Add New User (Admin Required)\n";
        cout << "2. Add New Flight (Admin Required)\n";
        cout << "3. Search Flights\n";
        cout << "4. Book Flight\n";
        cout << "5. View Reservations\n";
        cout << "6. Cancel Reservation\n";
        cout << "7. Modify Reservation\n";
        cout << "8. View Flight Schedules\n";
        cout << "9. View Transaction History\n";
        cout << "10. View Pending Requests\n";
        cout << "11. View User Statistics\n";
        cout << "12. Admin Panel\n";
        cout << "13. Exit\n";
        cout << "=====================================\n";
        cout << "Choose an option: ";
    }

    void run()
    {
        int choice;

        cout << "Welcome to the Secure Flight Booking System!\n";
        cout << "Admin credentials: Username='admin', Password='secure123'\n\n";

        while (true)
        {
            displayMenu();
            cin >> choice;

            switch (choice)
            {
            case 1:
                addNewUser();
                break;
            case 2:
                addNewFlight();
                break;
            case 3:
                searchFlights();
                break;
            case 4:
                bookFlight();
                break;
            case 5:
                viewReservations();
                break;
            case 6:
                cancelReservation();
                break;
            case 7:
                modifyReservation();
                break;
            case 8:
                displayFlightSchedules();
                break;
            case 9:
                paymentProcessor.displayTransactionHistory();
                break;
            case 10:
                displayPendingRequests();
                break;
            case 11:
                displayUserStats();
                break;
            case 12:
                adminPanel();
                break;
            case 13:
                cout << "\n=== SYSTEM SHUTDOWN ===\n";
                cout << "Thank you for using the Secure Flight Booking System!\n";
                if (securityManager.isAuthenticated())
                {
                    cout << "Admin session terminated.\n";
                }
                cout << "Goodbye!\n";
                return;
            default:
                cout << "Invalid choice! Please try again.\n";
            }

            cout << "\nPress Enter to continue...";
            cin.ignore();
            cin.get();
        }
    }
};

int main()
{
    cout << "========================================\n";
    cout << "  SECURE FLIGHT BOOKING SYSTEM v2.0\n";
    cout << "========================================\n";
    cout << "Features:\n";
    cout << "- Admin authentication for sensitive operations\n";
    cout << "- Booking confirmation system\n";
    cout << "- Enhanced security measures\n";
    cout << "- Comprehensive flight management\n";
    cout << "========================================\n\n";

    FlightBookingSystem system;
    system.run();
    return 0;
}