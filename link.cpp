#include <iostream>
#include <string>
#include <climits>
using namespace std;

// ===================================================================
//                     NODE STRUCT (Vehicle)
// ===================================================================
struct Vehicle {
    string reg_number;
    string owner_name;
    string vehicle_type;
    string company;
    int model_year;
    Vehicle* next;
};

// ===================================================================
//                     LINKED LIST STRUCT
// ===================================================================
struct VehicleList {
    Vehicle* head;

    VehicleList() {
        head = nullptr;
    }

    // -------------------------------------------------------------
    // Create a new node
    // -------------------------------------------------------------
    Vehicle* createNode(string r, string o, string t, string c, int y) {
        Vehicle* v = new Vehicle;
        v->reg_number = r;
        v->owner_name = o;
        v->vehicle_type = t;
        v->company = c;
        v->model_year = y;
        v->next = nullptr;
        return v;
    }

    // -------------------------------------------------------------
    // Register Vehicle (Insert at end)
    // -------------------------------------------------------------
    void registerVehicle() {
        string r, o, t, c;
        int y;

        cout << "Enter Reg Number: ";
        cin >> r;

        if (searchByRegInternal(r) != nullptr) {
            cout << "Vehicle already registered.\n";
            return;
        }

        cout << "Enter Owner Name: ";
        cin >> o;
        cout << "Enter Vehicle Type: ";
        cin >> t;
        cout << "Enter Company: ";
        cin >> c;
        cout << "Enter Model Year: ";
        cin >> y;

        Vehicle* newNode = createNode(r, o, t, c, y);

        if (head == nullptr) {
            head = newNode;
        }
        else {
            Vehicle* temp = head;
            while (temp->next != nullptr)
                temp = temp->next;

            temp->next = newNode;
        }

        cout << "Vehicle registered successfully.\n";
    }

    // -------------------------------------------------------------
    // INTERNAL Search (Helper)
    // -------------------------------------------------------------
    Vehicle* searchByRegInternal(string r) {
        Vehicle* temp = head;
        while (temp != nullptr) {
            if (temp->reg_number == r)
                return temp;
            temp = temp->next;
        }
        return nullptr;
    }

    // -------------------------------------------------------------
    // Search by Registration Number
    // -------------------------------------------------------------
    void searchByReg() {
        string r;
        cout << "Enter Registration Number: ";
        cin >> r;

        Vehicle* v = searchByRegInternal(r);

        if (v)
            printVehicle(v);
        else
            cout << "Vehicle not found.\n";
    }

    // -------------------------------------------------------------
    // Search by Owner Name
    // -------------------------------------------------------------
    void searchByOwner() {
        string owner;
        cout << "Enter Owner Name: ";
        cin >> owner;

        Vehicle* temp = head;
        bool found = false;

        while (temp != nullptr) {
            if (temp->owner_name == owner) {
                printVehicle(temp);
                found = true;
            }
            temp = temp->next;
        }

        if (!found)
            cout << "Owner not found.\n";
    }

    // -------------------------------------------------------------
    // Update Owner Name
    // -------------------------------------------------------------
    void updateOwner() {
        string r;
        cout << "Enter Reg Number to Update: ";
        cin >> r;

        Vehicle* v = searchByRegInternal(r);

        if (!v) {
            cout << "Vehicle not found.\n";
            return;
        }

        string new_name;
        cout << "Enter New Owner Name: ";
        cin >> new_name;

        v->owner_name = new_name;

        cout << "Owner updated successfully.\n";
    }

    // -------------------------------------------------------------
    // Delete Vehicle
    // -------------------------------------------------------------
    void deleteVehicle() {
        string r;
        cout << "Enter Registration Number to Delete: ";
        cin >> r;

        if (!head) {
            cout << "No vehicles registered.\n";
            return;
        }

        // deleting first node
        if (head->reg_number == r) {
            Vehicle* del = head;
            head = head->next;
            delete del;
            cout << "Vehicle deleted.\n";
            return;
        }

        Vehicle* temp = head;

        while (temp->next != nullptr && temp->next->reg_number != r) {
            temp = temp->next;
        }

        if (temp->next == nullptr) {
            cout << "Vehicle not found.\n";
            return;
        }

        Vehicle* del = temp->next;
        temp->next = temp->next->next;
        delete del;

        cout << "Vehicle deleted successfully.\n";
    }

    // -------------------------------------------------------------
    // Display all vehicles
    // -------------------------------------------------------------
    void displayAll() {
        if (!head) {
            cout << "No vehicles registered.\n";
            return;
        }

        Vehicle* temp = head;
        int count = 1;

        while (temp != nullptr) {
            cout << "\n--- Vehicle " << count++ << " ---\n";
            printVehicle(temp);
            temp = temp->next;
        }
    }

    // -------------------------------------------------------------
    // Statistics
    // -------------------------------------------------------------
    void statistics() {
        if (!head) {
            cout << "No vehicles registered.\n";
            return;
        }

        int count = 0;
        int oldest = INT_MAX;
        int newest = INT_MIN;

        Vehicle* temp = head;
        while (temp != nullptr) {
            count++;
            oldest = min(oldest, temp->model_year);
            newest = max(newest, temp->model_year);
            temp = temp->next;
        }

        cout << "Total Vehicles: " << count << endl;
        cout << "Oldest Model Year: " << oldest << endl;
        cout << "Newest Model Year: " << newest << endl;
    }

    // -------------------------------------------------------------
    // Print a single vehicle
    // -------------------------------------------------------------
    void printVehicle(Vehicle* v) {
        cout << "Reg Number: " << v->reg_number << endl;
        cout << "Owner Name: " << v->owner_name << endl;
        cout << "Vehicle Type: " << v->vehicle_type << endl;
        cout << "Company: " << v->company << endl;
        cout << "Model Year: " << v->model_year << endl;
    }
};

// ===================================================================
//                            MAIN
// ===================================================================
int main() {
    VehicleList list;

    while (true) {
        cout << "\n------ VEHICLE REGISTRATION SYSTEM (Linked List + Struct) ------\n";
        cout << "1. Register Vehicle\n";
        cout << "2. Search by Registration Number\n";
        cout << "3. Search by Owner Name\n";
        cout << "4. Update Owner Name\n";
        cout << "5. Delete Vehicle\n";
        cout << "6. Display All Vehicles\n";
        cout << "7. Statistics\n";
        cout << "8. Exit\n";
        cout << "Enter your choice: ";

        int ch;
        cin >> ch;

        switch (ch) {
            case 1: list.registerVehicle(); break;
            case 2: list.searchByReg(); break;
            case 3: list.searchByOwner(); break;
            case 4: list.updateOwner(); break;
            case 5: list.deleteVehicle(); break;
            case 6: list.displayAll(); break;
            case 7: list.statistics(); break;
            case 8: exit(0);
            default: cout << "Invalid choice.\n";
        }
    }

    return 0;
}
