#include <iostream>
#include <fstream>
#include <map>
#include <thread>
#include <mutex>
#include <atomic>
#include <chrono>
#include <iomanip>
#include <string>

using namespace std;
using namespace std::chrono;

class FuelSystemData {
public:
    float fuel_level;
    float tripA;
    float tripB;
    float reserve_status;

    FuelSystemData() : fuel_level(50.0f), tripA(0.0f), tripB(0.0f), reserve_status(0.0f) {}
};

class RefillModule {
public:
    float refill_amount;
    RefillModule(float amt) : refill_amount(amt) {}
};

class FuelSystemManager {
private:
    map<string, float> data;
    ofstream logFile;
    mutex mtx;

public:
    FuelSystemManager() {
        data["fuel_level"] = 50.0f;
        data["tripA"] = 0.0f;
        data["tripB"] = 0.0f;
        data["reserve_status"] = 0.0f;
        logFile.open("fuel_log.txt");
        if (!logFile.is_open()) {
            cerr << "Error opening log file!" << endl;
            exit(1);
        }
    }

    void consumeFuel() {
        while (true) {
            this_thread::sleep_for(milliseconds(300));
            lock_guard<mutex> lock(mtx);
            if (data["fuel_level"] > 0.1f) {
                data["fuel_level"] -= 0.1f;
                data["tripA"] += 1.1f;
                data["tripB"] += 1.0f;
            }
            data["reserve_status"] = (data["fuel_level"] < 2.0f ? 1.0f : 0.0f);
        }
    }

    void refillFuel(RefillModule refill) {
        lock_guard<mutex> lock(mtx);
        data["fuel_level"] += refill.refill_amount;
        if (data["fuel_level"] > 50.0f) data["fuel_level"] = 50.0f;
        data["tripA"] = 0.0f;
    }

    void logData() {
        while (true) {
            this_thread::sleep_for(milliseconds(300));
            lock_guard<mutex> lock(mtx);
            auto now = system_clock::to_time_t(system_clock::now());
            logFile << "[" << put_time(localtime(&now), "%H:%M:%S") << "] "
                    << "Fuel: " << fixed << setprecision(1) << data["fuel_level"] << "L, "
                    << "TripA: " << data["tripA"] << "km, "
                    << "TripB: " << data["tripB"] << "km, "
                    << "Reserve: " << (data["reserve_status"] > 0.0f ? "ON" : "OFF") << endl;
        }
    }

    void displayStatus() {
        lock_guard<mutex> lock(mtx);
        cout << fixed << setprecision(1)
             << "Fuel: " << setw(5) << data["fuel_level"] << "L | "
             << "TripA: " << setw(5) << data["tripA"] << "km | "
             << "TripB: " << setw(5) << data["tripB"] << "km | "
             << "Reserve: " << (data["reserve_status"] > 0.0f ? "ON" : "OFF") << endl;1
        if (data["reserve_status"] > 0.0f)
            cout << "!!! RESERVE WARNING !!!" << endl;
    }

    void resetTripB() {
        lock_guard<mutex> lock(mtx);
        data["tripB"] = 0.0f;
    }
};

class FuelApp {
public:
    atomic<bool> active;
    FuelApp() : active(true) {}
};

int main() {
    FuelSystemManager manager;
    FuelApp app;

    thread t1(&FuelSystemManager::consumeFuel, &manager);
    thread t2(&FuelSystemManager::logData, &manager);

    while (true) {
        this_thread::sleep_for(seconds(1));
        manager.displayStatus();
        cout << "\nOptions:\n1- Refill Fuel\n2- Reset TripB\n3- Exit\nChoose: ";
        int choice;
        cin >> choice;
        if (choice == 1) {
            cout << "Enter refill amount: ";
            float amt;
            cin >> amt;
            RefillModule refill(amt);
            manager.refillFuel(refill);
        } else if (choice == 2) {
            manager.resetTripB();
        } else if (choice == 3) {
            app.active = false;
            break;
        } else {
            cout << "Invalid choice." << endl;
        }
    }

    t1.detach();
    t2.detach();

    cout << "Simulation ended. Check fuel_log.txt" << endl;
    return 0;
}
