#include <iostream>
#include <vector>
#include <map>
#include <set>
#include <unordered_map>
#include <algorithm>
#include <stack>
#include <queue>
#include <list>
#include <functional>

using namespace std;

// ============================================================================
//                               VEHICLE CLASS
// ============================================================================
class Vehicle {
private:
    string reg_number;
    string owner_name;
    string vehicle_type;
    string company;
    int model_year;

public:
    Vehicle() {}
    Vehicle(string r, string o, string t, string c, int y)
        : reg_number(r), owner_name(o), vehicle_type(t), company(c), model_year(y) {}

    // Getters
    string getReg() const { return reg_number; }
    string getOwner() const { return owner_name; }
    string getType() const { return vehicle_type; }
    string getCompany() const { return company; }
    int getYear() const { return model_year; }

    // Setters
    void setOwner(string ow) { owner_name = ow; }
};

// ============================================================================
//                     GLOBAL DS FOR EXTRA FEATURES
// ============================================================================
stack<Vehicle> deletedVehiclesStack;
queue<string> serviceQueue;
priority_queue<int> modelYearPQ;
list<string> vehicleTypeList;     // singly linked list
list<string> historyList;         // doubly linked list

void push_history(string msg) {
    historyList.push_back(msg);
}

// ============================================================================
//                    MAIN OPERATIONS CONVERTED TO CLASSES
// ============================================================================

class VehicleSystem {
public:

    void registerVehicle(vector<Vehicle>& vlist,
                         map<string, Vehicle>& mp,
                         set<string>& types,
                         unordered_map<string, int>& compCount)
    {
        string r, o, t, c;
        int y;

        cout << "Enter reg_number: ";
        cin >> r;
        cout << "Enter owner_name: ";
        cin >> o;
        cout << "Enter vehicle_type: ";
        cin >> t;
        cout << "Enter company: ";
        cin >> c;
        cout << "Enter model_year: ";
        cin >> y;

        if (mp.find(r) == mp.end()) {
            Vehicle obj(r, o, t, c, y);

            vlist.push_back(obj);
            mp[r] = obj;
            types.insert(t);
            compCount[c]++;

            // new features
            vehicleTypeList.push_back(t);
            modelYearPQ.push(y);

            push_history("Registered vehicle: " + r);
        }
        else {
            cout << "Vehicle already registered!\n";
        }
    }

    void searchByReg(map<string, Vehicle>& mp, string reg) {
        auto it = mp.find(reg);
        if (it != mp.end()) {
            printVehicle(it->second);
            push_history("Searched by reg: " + reg);
        }
        else {
            cout << "Vehicle not found\n";
        }
    }

    void searchByOwner(map<string, Vehicle>& mp, string name) {
        auto it = find_if(mp.begin(), mp.end(), [&](auto& p) {
            return p.second.getOwner() == name;
        });

        if (it != mp.end()) {
            printVehicle(it->second);
            push_history("Searched by owner: " + name);
        }
        else cout << "Owner not found\n";
    }

    void updateOwner(map<string, Vehicle>& mp,
                     vector<Vehicle>& vlist,
                     string reg)
    {
        string name;
        cout << "Enter new owner: ";
        cin >> name;

        auto it = mp.find(reg);
        if (it != mp.end()) {
            it->second.setOwner(name);
        }
        else {
            cout << "Vehicle not found\n";
            return;
        }

        auto iv = find_if(vlist.begin(), vlist.end(),
                          [&](auto& v) { return v.getReg() == reg; });

        if (iv != vlist.end()) {
            iv->setOwner(name);
            cout << iv->getOwner();
        }

        cout << "vehicle not found\n"; // you asked to keep buggy logic

        push_history("Updated owner for: " + reg);
    }

    void deleteVehicle(map<string, Vehicle>& mp,
                       vector<Vehicle>& vlist,
                       string reg,
                       unordered_map<string, int>& compCount,
                       set<string>& types)
    {
        auto it = mp.find(reg);
        if (it == mp.end()) {
            cout << "Registration not found. Cannot delete.";
            return;
        }

        // push to stack
        deletedVehiclesStack.push(it->second);

        string comp = it->second.getCompany();
        string type = it->second.getType();

        compCount[comp]--;
        mp.erase(it);

        vlist.erase(remove_if(vlist.begin(), vlist.end(),
                              [&](Vehicle v){ return v.getReg() == reg; }),
                    vlist.end());

        bool exists = false;
        for (auto &v : vlist)
            if (v.getType() == type) { exists = true; break; }

        if (!exists) types.erase(type);

        cout << "Vehicle deleted successfully\n";
        push_history("Deleted: " + reg);
    }

    void undoDelete(vector<Vehicle>& vlist,
                    map<string, Vehicle>& mp,
                    set<string>& types,
                    unordered_map<string,int>& compCount)
    {
        if (deletedVehiclesStack.empty()) {
            cout << "No deleted vehicles to restore.\n";
            return;
        }

        Vehicle v = deletedVehiclesStack.top();
        deletedVehiclesStack.pop();

        vlist.push_back(v);
        mp[v.getReg()] = v;
        types.insert(v.getType());
        compCount[v.getCompany()]++;

        cout << "Restored: " << v.getReg() << endl;
        push_history("Undo delete: " + v.getReg());
    }

    void displayAll(vector<Vehicle>& vlist) {
        sort(vlist.begin(), vlist.end(),
            [&](Vehicle a, Vehicle b){
                return a.getYear() < b.getYear();
            });

        int c = 1;
        for (auto &v : vlist) {
            cout << "\n---- Vehicle " << c++ << " ----\n";
            printVehicle(v);
        }

        push_history("Displayed all vehicles");
    }

    void statistics(vector<Vehicle>& vlist,
                    unordered_map<string,int>& compCount,
                    set<string>& types)
    {
        cout << "Total vehicles: " << vlist.size() << endl;

        cout << "\nCompany Counts:\n";
        for (auto &p : compCount)
            cout << p.first << " -> " << p.second << endl;

        cout << "\nVehicle types: ";
        for (auto &t : types) cout << t << " ";
        cout << endl;

        auto oldest = min_element(vlist.begin(), vlist.end(),
            [&](Vehicle a, Vehicle b){
                return a.getYear() < b.getYear();
            });
        auto newest = max_element(vlist.begin(), vlist.end(),
            [&](Vehicle a, Vehicle b){
                return a.getYear() < b.getYear();
            });

        cout << "Oldest: " << oldest->getYear() << endl;
        cout << "Newest: " << newest->getYear() << endl;

        cout << "Enter year: ";
        int x, c = 0;
        cin >> x;

        for (auto &v : vlist)
            if (v.getYear() >= x)
                c++;

        cout << "Vehicles >= " << x << ": " << c << endl;

        push_history("Viewed statistics");
    }

    // ---------- QUEUE FEATURES ----------
    void addToServiceQueue() {
        string reg;
        cout << "Enter reg: ";
        cin >> reg;
        serviceQueue.push(reg);
        cout << "Added to service queue.\n";
        push_history("Added to service queue: " + reg);
    }

    void processServiceQueue() {
        if (serviceQueue.empty()) {
            cout << "Queue empty.\n";
            return;
        }
        cout << "Servicing: " << serviceQueue.front() << endl;
        serviceQueue.pop();
        push_history("Processed service queue");
    }

    // ------- PRIORITY QUEUE ----------
    void showModelPriority() {
        priority_queue<int> temp = modelYearPQ;
        cout << "Priority (newest first): ";
        while (!temp.empty()) {
            cout << temp.top() << " ";
            temp.pop();
        }
        cout << endl;
        push_history("Viewed priority queue");
    }

    // -------- HISTORY --------
    void showHistoryForward() {
        cout << "\nHistory (forward):\n";
        for (auto &h : historyList)
            cout << h << endl;
    }

    void showHistoryBackward() {
        cout << "\nHistory (backward):\n";
        for (auto it = historyList.rbegin(); it != historyList.rend(); ++it)
            cout << *it << endl;
    }

private:
    void printVehicle(const Vehicle& v) {
        cout << "Reg Number: " << v.getReg() << endl;
        cout << "Owner: " << v.getOwner() << endl;
        cout << "Type: " << v.getType() << endl;
        cout << "Company: " << v.getCompany() << endl;
        cout << "Model Year: " << v.getYear() << endl;
    }
};

// ============================================================================
//                                MAIN MENU
// ============================================================================
int main() {
    VehicleSystem vs;

    vector<Vehicle> vlist;
    map<string,Vehicle> mp;
    set<string> typeSet;
    unordered_map<string,int> compCount;

    while (true) {
        cout << "\n----- VEHICLE REGISTRATION SYSTEM (OOP VERSION) -----\n";
        cout << "1. Register\n2. Search by Reg\n3. Search by Owner\n4. Update Owner\n5. Delete\n";
        cout << "6. Display All\n7. Statistics\n";
        cout << "8. Undo Delete (Stack)\n9. Add to Service Queue\n10. Process Queue\n";
        cout << "11. Show Priority Queue\n12. History Forward\n13. History Backward\n14. Exit\n";

        int ch; cin >> ch;

        switch(ch) {
            case 1: vs.registerVehicle(vlist, mp, typeSet, compCount); break;
            case 2: { string r; cout<<"Enter reg: "; cin>>r; vs.searchByReg(mp,r); break; }
            case 3: { string o; cout<<"Enter owner: "; cin>>o; vs.searchByOwner(mp,o); break; }
            case 4: { string r; cout<<"Enter reg: "; cin>>r; vs.updateOwner(mp,vlist,r); break; }
            case 5: { string r; cout<<"Enter reg: "; cin>>r; vs.deleteVehicle(mp,vlist,r,compCount,typeSet); break; }
            case 6: vs.displayAll(vlist); break;
            case 7: vs.statistics(vlist, compCount, typeSet); break;
            case 8: vs.undoDelete(vlist, mp, typeSet, compCount); break;
            case 9: vs.addToServiceQueue(); break;
            case 10: vs.processServiceQueue(); break;
            case 11: vs.showModelPriority(); break;
            case 12: vs.showHistoryForward(); break;
            case 13: vs.showHistoryBackward(); break;
            case 14: exit(0);
        }
    }
}
