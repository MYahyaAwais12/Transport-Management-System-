#include <iostream>
#include <fstream>
#include <string>

using namespace std;

template <typename T>
class DynamicArray {
private:
    T* data;
    int capacity;
    int count;

    void resize() {
        capacity *= 2;
        T* newData = new T[capacity];
        for (int i = 0; i < count; i++) {
            newData[i] = data[i];
        }
        delete[] data;
        data = newData;
    }

public:
    DynamicArray() {
        capacity = 5;
        count = 0;
        data = new T[capacity];
    }

    // Destructor to clean up memory
    ~DynamicArray() {
        delete[] data;
    }

    void add(T item) {
        if (count == capacity) {
            resize();
        }
        data[count++] = item;
    }

    int size() const { return count; }

    T get(int index) const {
        if (index >= 0 && index < count) {
            return data[index];
        }
        return nullptr; 
    }

    void removeAt(int index) {
        if (index < 0 || index >= count) return;
        for (int i = index; i < count - 1; i++) {
            data[i] = data[i + 1];
        }
        count--;
    }
};

// ==========================================
// 2. DOMAIN CLASSES & RELATIONSHIPS
// ==========================================

class Bill {
private:
    double baseFee;
    double fine;
    bool isPaid;
public:
    Bill() : baseFee(0.0), fine(0.0), isPaid(false) {}
    Bill(double fee) : baseFee(fee), fine(0.0), isPaid(false) {}

    void applyLateFine(double amount) { fine = amount; }
    double getTotal() const { return baseFee + fine; }
    bool getPaidStatus() const { return isPaid; }
    void pay() { isPaid = true; }

    void display() const {
        cout << "   Base Monthly Fee: $" << baseFee << "\n";
        cout << "   Late Payment Fine: $" << fine << "\n";
        cout << "   Total Due:        $" << getTotal() << "\n";
        cout << "   Status:           " << (isPaid ? "PAID" : "UNPAID") << "\n";
    }
};

class Route {
public:
    string routeID;
    string startPoint;
    string endPoint;
    double distance;
    double monthlyFee;

    Route() : routeID(""), startPoint(""), endPoint(""), distance(0.0), monthlyFee(0.0) {}
    Route(string id, string start, string end, double dist, double fee) 
        : routeID(id), startPoint(start), endPoint(end), distance(dist), monthlyFee(fee) {}

    void display() const {
        cout << "Route ID: " << routeID << " | " << startPoint << " to " << endPoint 
             << " (" << distance << " km) | Monthly Fee: $" << monthlyFee << "\n";
    }
};

// Abstract Base Class for Vehicles
class Vehicle {
protected:
    string vehicleID;
    int capacity;
    int reservedSeats;
    string assignedRouteID;
public:
    Vehicle(string id, int cap) : vehicleID(id), capacity(cap), reservedSeats(0), assignedRouteID("None") {}
    virtual ~Vehicle() {} // Virtual destructor for dynamic memory management safety

    string getID() const { return vehicleID; }
    int getCapacity() const { return capacity; }
    int getAvailableSeats() const { return capacity - reservedSeats; }
    string getRouteID() const { return assignedRouteID; }
    
    void assignRoute(string rID) { assignedRouteID = rID; }
    bool allocateSeat() {
        if (reservedSeats < capacity) {
            reservedSeats++;
            return true;
        }
        return false;
    }
    void releaseSeat() {
        if (reservedSeats > 0) reservedSeats--;
    }

    // Pure Virtual Functions making this an Abstract Class
    virtual string getType() const = 0;
    virtual void display() const = 0;
};

// Derived Vehicle Class: Bus
class Bus : public Vehicle {
public:
    Bus(string id) : Vehicle(id, 50) {} // Fixed capacity for Bus is 50
    string getType() const override { return "Bus"; }
    void display() const override {
        cout << "[Bus] ID: " << vehicleID << " | Capacity: " << capacity 
             << " | Available Seats: " << getAvailableSeats() << " | Route: " << assignedRouteID << "\n";
    }
};

// Derived Vehicle Class: Van
class Van : public Vehicle {
public:
    Van(string id) : Vehicle(id, 15) {} // Fixed capacity for Van is 15
    string getType() const override { return "Van"; }
    void display() const override {
        cout << "[Van] ID: " << vehicleID << " | Capacity: " << capacity 
             << " | Available Seats: " << getAvailableSeats() << " | Route: " << assignedRouteID << "\n";
    }
};

class TransportPass {
private:
    string routeID;
    string status; // "Pending", "Approved", "Rejected"
    Bill invoice;  // Composition: TransportPass completely owns its Bill
public:
    TransportPass() : routeID(""), status("Pending"), invoice(0.0) {}
    TransportPass(string rID, double fee) : routeID(rID), status("Pending"), invoice(fee) {}

    string getRouteID() const { return routeID; }
    string getStatus() const { return status; }
    void setStatus(string s) { status = s; }
    Bill& getBill() { return invoice; }

    void display() const {
        cout << "-> Registered Route: " << routeID << "\n";
        cout << "-> Approval Status:  " << status << "\n";
        cout << "-> Billing Breakdown:\n";
        invoice.display();
    }
};

// ==========================================
// 3. USER HIERARCHY (Inheritance & Polymorphism)
// ==========================================

// Abstract Base Class for Users
class User {
protected:
    string username;
    string password;
    string role;
public:
    User(string u, string p, string r) : username(u), password(p), role(r) {}
    virtual ~User() {}

    string getUsername() const { return username; }
    bool checkPassword(string p) const { return password == p; }
    string getRole() const { return role; }

    // Pure Virtual Function
    virtual void displayMenu() = 0;
};

// Derived Class: Student
class Student : public User {
private:
    TransportPass* pass; // Association: Student maps to a TransportPass
public:
    Student(string u, string p) : User(u, p, "Student"), pass(nullptr) {}
    
    ~Student() {
        if (pass != nullptr) {
            delete pass; // Clean up association memory safely
        }
    }

    TransportPass* getPass() { return pass; }
    
    void createApplication(string routeID, double fee) {
        if (pass != nullptr) {
            delete pass;
        }
        pass = new TransportPass(routeID, fee);
    }

    void dropPass() {
        if (pass != nullptr) {
            delete pass;
            pass = nullptr;
        }
    }

    void displayMenu() override {
        cout << "\n--- Student Menu ---\n";
        cout << "1. View Routes\n";
        cout << "2. Apply for Transport\n";
        cout << "3. View My Registration & Bill\n";
        cout << "4. Pay Transport Fee\n";
        cout << "5. Cancel Registration\n";
        cout << "6. Logout\n";
        cout << "Enter Choice: ";
    }
};

// Derived Class: Admin
class Admin : public User {
public:
    Admin(string u, string p) : User(u, p, "Admin") {}

    void displayMenu() override {
        cout << "\n--- Admin Menu ---\n";
        cout << "1. Add Vehicle\n";
        cout << "2. View Vehicles\n";
        cout << "3. Add Route\n";
        cout << "4. Assign Vehicle to Route\n";
        cout << "5. View Pending Registration Applications\n";
        cout << "6. Process Applications (Approve/Reject)\n";
        cout << "7. Apply Late Fee Fines\n";
        cout << "8. Generate Financial Revenue Report\n";
        cout << "9. Save Data Instantly\n";
        cout << "10. Logout\n";
        cout << "Enter Choice: ";
    }
};

// ==========================================
// 4. CORE ENGINE (Aggregation & File Handling)
// ==========================================
class TransportManager {
private:
    // Aggregations managed through our Custom Dynamic Template Array
    DynamicArray<User*> users;
    DynamicArray<Vehicle*> vehicles;
    DynamicArray<Route*> routes;

public:
    ~TransportManager() {
        // Clean up all allocated dynamic memory upon program closing
        for (int i = 0; i < users.size(); i++) delete users.get(i);
        for (int i = 0; i < vehicles.size(); i++) delete vehicles.get(i);
        for (int i = 0; i < routes.size(); i++) delete routes.get(i);
    }

    // --- User Operations ---
    void registerUser(string u, string p, string role) {
        if (role == "Admin" || role == "admin") {
            users.add(new Admin(u, p));
        } else {
            users.add(new Student(u, p));
        }
        cout << "User registered successfully!\n";
    }

    User* login(string u, string p) {
        for (int i = 0; i < users.size(); i++) {
            if (users.get(i)->getUsername() == u && users.get(i)->checkPassword(p)) {
                return users.get(i);
            }
        }
        return nullptr;
    }

    // --- Vehicle Operations ---
    void addVehicle(string id, int typeChoice) {
        if (typeChoice == 1) {
            vehicles.add(new Bus(id));
            cout << "Bus added successfully.\n";
        } else {
            vehicles.add(new Van(id));
            cout << "Van added successfully.\n";
        }
    }

    void viewVehicles() {
        cout << "\n--- Company Fleet Status ---\n";
        if (vehicles.size() == 0) cout << "No vehicles found.\n";
        for (int i = 0; i < vehicles.size(); i++) {
            vehicles.get(i)->display();
        }
    }

    // --- Route Operations ---
    void addRoute(string id, string start, string end, double dist, double fee) {
        routes.add(new Route(id, start, end, dist, fee));
        cout << "Route created successfully.\n";
    }

    void viewRoutes() {
        cout << "\n--- Available Routes ---\n";
        if (routes.size() == 0) cout << "No routes available.\n";
        for (int i = 0; i < routes.size(); i++) {
            routes.get(i)->display();
        }
    }

    Route* findRoute(string id) {
        for (int i = 0; i < routes.size(); i++) {
            if (routes.get(i)->routeID == id) return routes.get(i);
        }
        return nullptr;
    }

    void assignVehicleToRoute(string vID, string rID) {
        Vehicle* v = nullptr;
        for (int i = 0; i < vehicles.size(); i++) {
            if (vehicles.get(i)->getID() == vID) v = vehicles.get(i);
        }
        if (!v) {
            cout << "Vehicle not found!\n";
            return;
        }
        if (!findRoute(rID)) {
            cout << "Route not found!\n";
            return;
        }
        v->assignRoute(rID);
        cout << "Vehicle " << vID << " successfully bound to Route " << rID << ".\n";
    }

    // --- Transport Application Processing ---
    void applyForTransport(Student* stud, string rID) {
        Route* r = findRoute(rID);
        if (!r) {
            cout << "Error: Route does not exist.\n";
            return;
        }
        stud->createApplication(rID, r->monthlyFee);
        cout << "Application submitted successfully! Awaiting Admin verification.\n";
    }

    void viewApplications() {
        cout << "\n--- Pending Transport Applications ---\n";
        int pendingCount = 0;
        for (int i = 0; i < users.size(); i++) {
            if (users.get(i)->getRole() == "Student") {
                Student* s = dynamic_cast<Student*>(users.get(i));
                if (s && s->getPass() && s->getPass()->getStatus() == "Pending") {
                    cout << "Student: " << s->getUsername() << " applied for Route: " << s->getPass()->getRouteID() << "\n";
                    pendingCount++;
                }
            }
        }
        if (pendingCount == 0) cout << "No pending actions found.\n";
    }

    void processApplications() {
        for (int i = 0; i < users.size(); i++) {
            if (users.get(i)->getRole() == "Student") {
                Student* s = dynamic_cast<Student*>(users.get(i));
                if (s && s->getPass() && s->getPass()->getStatus() == "Pending") {
                    cout << "\nProcess application for Student: " << s->getUsername() << " on Route: " << s->getPass()->getRouteID() << "\n";
                    cout << "1. Approve\n2. Reject\n3. Skip\nChoice: ";
                    int action;
                    cin >> action;
                    if (action == 1) {
                        // Check if an available vehicle bound to this route has an open seat
                        bool seatAllocated = false;
                        for (int v = 0; v < vehicles.size(); v++) {
                            if (vehicles.get(v)->getRouteID() == s->getPass()->getRouteID() && vehicles.get(v)->getAvailableSeats() > 0) {
                                vehicles.get(v)->allocateSeat();
                                seatAllocated = true;
                                break;
                            }
                        }
                        if (seatAllocated) {
                            s->getPass()->setStatus("Approved");
                            cout << "Application Approved & seat reserved.\n";
                        } else {
                            cout << "Failed Approval: Selected Route vehicles are completely full.\n";
                        }
                    } else if (action == 2) {
                        s->getPass()->setStatus("Rejected");
                        cout << "Application Rejected.\n";
                    }
                }
            }
        }
    }

    void applyLateFines(double fineAmount) {
        for (int i = 0; i < users.size(); i++) {
            if (users.get(i)->getRole() == "Student") {
                Student* s = dynamic_cast<Student*>(users.get(i));
                if (s && s->getPass() && s->getPass()->getStatus() == "Approved" && !s->getPass()->getBill().getPaidStatus()) {
                    s->getPass()->getBill().applyLateFine(fineAmount);
                }
            }
        }
        cout << "Late fee fine applied to all outstanding unpaid student accounts.\n";
    }

    void generateRevenueReport() {
        double collected = 0;
        double pending = 0;
        cout << "\n=== SYSTEM FINANCIAL REVENUE REPORT ===\n";
        for (int i = 0; i < users.size(); i++) {
            if (users.get(i)->getRole() == "Student") {
                Student* s = dynamic_cast<Student*>(users.get(i));
                if (s && s->getPass() && s->getPass()->getStatus() == "Approved") {
                    double total = s->getPass()->getBill().getTotal();
                    if (s->getPass()->getBill().getPaidStatus()) {
                        collected += total;
                    } else {
                        pending += total;
                    }
                }
            }
        }
        cout << "Total Revenue Realized (Paid): $" << collected << "\n";
        cout << "Total Outstandings Receivable:  $" << pending << "\n";
        cout << "Projected Gross Income:         $" << (collected + pending) << "\n";
        cout << "======================================\n";
    }

    // --- File Storage Infrastructure ---
    void saveData() {
        ofstream userFile("users.txt");
        for (int i = 0; i < users.size(); i++) {
            userFile << users.get(i)->getUsername() << " " 
                     << "pwd" << " "  // Base simplification placeholder for code simplicity
                     << users.get(i)->getRole() << "\n";
        }
        userFile.close();

        ofstream routeFile("routes.txt");
        for (int i = 0; i < routes.size(); i++) {
            routeFile << routes.get(i)->routeID << " " << routes.get(i)->startPoint << " " 
                      << routes.get(i)->endPoint << " " << routes.get(i)->distance << " " 
                      << routes.get(i)->monthlyFee << "\n";
        }
        routeFile.close();
        cout << "System state snapshot written to system files database successfully.\n";
    }

    void loadData() {
        ifstream rFile("routes.txt");
        if (rFile.is_open()) {
            string id, start, end;
            double dist, fee;
            while (rFile >> id >> start >> end >> dist >> fee) {
                routes.add(new Route(id, start, end, dist, fee));
            }
            rFile.close();
        }

        ifstream uFile("users.txt");
        if (uFile.is_open()) {
            string u, p, role;
            while (uFile >> u >> p >> role) {
                if (role == "Admin") users.add(new Admin(u, p));
                else users.add(new Student(u, p));
            }
            uFile.close();
        }
    }
};

// ==========================================
// 5. MAIN ROUTINE & SYSTEM MANAGEMENT
// ==========================================
int main() {
    TransportManager manager;
    manager.loadData(); // Pull initialization data from storage system configurations

    // Seed data baseline if files don't already exist
    manager.registerUser("admin", "123", "Admin");
    manager.registerUser("alice", "123", "Student");
    
    User* loggedInUser = nullptr;

    while (true) {
        if (!loggedInUser) {
            cout << "\n============================================\n";
            cout << " UNIVERSITY TRANSPORT MANAGEMENT & BILLING \n";
            cout << "============================================\n";
            cout << "1. Register System User\n";
            cout << "2. System Login\n";
            cout << "3. Exit System Program\n";
            cout << "Selection: ";
            int choice;
            cin >> choice;

            if (choice == 1) {
                string u, p, r;
                cout << "Set Username: "; cin >> u;
                cout << "Set Password: "; cin >> p;
                cout << "Identify Role (Student/Admin): "; cin >> r;
                manager.registerUser(u, p, r);
            } 
            else if (choice == 2) {
                string u, p;
                cout << "Username: "; cin >> u;
                cout << "Password: "; cin >> p;
                loggedInUser = manager.login(u, p);
                if (!loggedInUser) cout << "Invalid username or security credentials.\n";
                else cout << "Access Granted. Welcome, " << u << "!\n";
            } 
            else if (choice == 3) {
                manager.saveData();
                cout << "System data securely backed up. Exiting runtime framework. Goodbye.\n";
                break;
            }
        } 
        else {
            loggedInUser->displayMenu();
            int action;
            cin >> action;

            if (loggedInUser->getRole() == "Admin") {
                Admin* admin = dynamic_cast<Admin*>(loggedInUser);
                if (action == 1) {
                    string id; int type;
                    cout << "Enter unique Vehicle ID: "; cin >> id;
                    cout << "Vehicle Class Profile (1 for Bus [50 seats] / 2 for Van [15 seats]): "; cin >> type;
                    manager.addVehicle(id, type);
                } 
                else if (action == 2) { manager.viewVehicles(); } 
                else if (action == 3) {
                    string id, start, end; double dist, fee;
                    cout << "Route ID Tag: "; cin >> id;
                    cout << "Departure Hub: "; cin >> start;
                    cout << "Destination Target: "; cin >> end;
                    cout << "Displacement Path Scale (km): "; cin >> dist;
                    cout << "Assessed Monthly Cost Rate ($): "; cin >> fee;
                    manager.addRoute(id, start, end, dist, fee);
                } 
                else if (action == 4) {
                    string vID, rID;
                    cout << "Vehicle Target Tag: "; cin >> vID;
                    cout << "Route Assignment Link: "; cin >> rID;
                    manager.assignVehicleToRoute(vID, rID);
                } 
                else if (action == 5) { manager.viewApplications(); } 
                else if (action == 6) { manager.processApplications(); } 
                else if (action == 7) {
                    double fine; cout << "Assess Penalty Fine Amount ($): "; cin >> fine;
                    manager.applyLateFines(fine);
                } 
                else if (action == 8) { manager.generateRevenueReport(); } 
                else if (action == 9) { manager.saveData(); } 
                else if (action == 10) { loggedInUser = nullptr; cout << "Logged out.\n"; }
            } 
            else if (loggedInUser->getRole() == "Student") {
                Student* student = dynamic_cast<Student*>(loggedInUser);
                if (action == 1) { manager.viewRoutes(); } 
                else if (action == 2) {
                    string rID;
                    manager.viewRoutes();
                    cout << "Input Route ID to apply for: "; cin >> rID;
                    manager.applyForTransport(student, rID);
                } 
                else if (action == 3) {
                    if (student->getPass()) {
                        student->getPass()->display();
                    } else {
                        cout << "No active transit records or allocations found for your account.\n";
                    }
                } 
                else if (action == 4) {
                    if (student->getPass() && student->getPass()->getStatus() == "Approved") {
                        student->getPass()->getBill().pay();
                        cout << "Payment transaction successfully captured.\n";
                    } else {
                        cout << "No pending or approved active billing statements available.\n";
                    }
                } 
                else if (action == 5) {
                    student->dropPass();
                    cout << "Your transport application / registration pass was cancelled.\n";
                } 
                else if (action == 6) { loggedInUser = nullptr; cout << "Logged out.\n"; }
            }
        }
    }
    return 0;
}