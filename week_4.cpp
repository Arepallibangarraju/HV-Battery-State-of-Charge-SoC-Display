// #include <iostream>
// #include <thread>
// #include <mutex>
// #include <condition_variable>
// #include <queue>
// #include <memory>
// #include <tuple>
// #include <atomic>
// #include <chrono>
// #include <fstream>
// #include <vector>
// using namespace std;

// /********************** TELLTALE **********************/
// class Telltale
// {
//     string name;
//     string duration;
//     bool status;

// public:
//     Telltale(string naam, string dur, bool state)
//         : name(naam), duration(dur), status(state) {}

//     void active()
//     {
//         cout << "Active Telltale: " << name << " " << duration << " " << status << endl;
//     }
// };

// /********************** FUEL SENSOR **********************/
// class FuelSensor
// {
//     int fuelLevel;
//     int threshold;
//     mutex mtx;

// public:
//     FuelSensor(int fu, int th) : fuelLevel(fu), threshold(th) {}

//     bool monitorLevel()
//     {
//         lock_guard<mutex> lock(mtx);
//         return fuelLevel >= threshold;
//     }

//     void set_fuel(int x)
//     {
//         lock_guard<mutex> lock(mtx);
//         fuelLevel = x;
//     }

//     int get_fuel()
//     {
//         lock_guard<mutex> lock(mtx);
//         return fuelLevel;
//     }
// };

// /********************** ENGINE SENSOR **********************/
// class EngineSensor
// {
//     int temperature;
//     mutex mtx;

// public:
//     EngineSensor(int n) : temperature(n) {}

//     bool monitorTemp()
//     {
//         lock_guard<mutex> lock(mtx);
//         return temperature <= 95;
//     }

//     void set_temp(int x)
//     {
//         lock_guard<mutex> lock(mtx);
//         temperature = x;
//     }

//     int get_temp()
//     {
//         lock_guard<mutex> lock(mtx);
//         return temperature;
//     }
// };

// /********************** DOOR SENSOR **********************/
// class DoorSensor
// {
//     bool doorOpen;
//     mutex mtx;

// public:
//     DoorSensor(bool state) : doorOpen(state) {}

//     string getStatus()
//     {
//         lock_guard<mutex> lock(mtx);
//         return doorOpen ? "opened" : "closed";
//     }
// };

// /********************** NOTIFICATION MANAGER **********************/
// class NotificationManager
// {
//     vector<unique_ptr<Telltale>> tell;
//     shared_ptr<FuelSensor> fuel;
//     shared_ptr<EngineSensor> engine;
//     shared_ptr<DoorSensor> door;
//     string filename;

// public:
//     NotificationManager(string file)
//     {
//         filename = file;
//         fuel = make_shared<FuelSensor>(12, 20);
//         engine = make_shared<EngineSensor>(67);
//         door = make_shared<DoorSensor>(true);
//     }

//     void runAlerts()
//     {
//         fuel->set_fuel(10);
//         engine->set_temp(100);

//         if (!fuel->monitorLevel())
//             cout << "Low Fuel Warning!\n";

//         if (!engine->monitorTemp())
//             cout << "Engine Temperature Too High!\n";

//         cout << "Door is " << door->getStatus() << endl;
//     }

//     void writeLog()
//     {
//         ofstream f(filename, ios::app);
//         f << "Fuel: " << fuel->get_fuel()
//           << " Temp: " << engine->get_temp()
//           << " Door: " << door->getStatus() << endl;
//     }
// };

// /********************** BCM APPLICATION **********************/
// class BCMApplication
// {
//     string filename;
//     NotificationManager manager;

// public:
//     BCMApplication(string file)
//         : filename(file), manager(file) {}

//     void start()
//     {
//         cout << "=== Vehicle Notification Alert System ===\n";
//         manager.runAlerts();
//         manager.writeLog();
//     }
// };

// /********************** MAIN **********************/
// int main()
// {
//     BCMApplication app("log.txt");
//     app.start();
//     return 0;
// }
#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <memory>
#include <tuple>
#include <atomic>
#include <chrono>
#include <fstream>
#include<ctime>
#include<cstdlib>
using namespace std;

class Telltale
{
    string name;
    string duration;
    bool status;
    public:
    Telltale(string naam,string dur,bool state):name(naam),duration(dur),status(state){}
    void active()
    {
        status=true;
        
    
    }
    void deactive()
    {
       status=false;

    }
    string getInfo() const
    {
        return "Telltale: " + name + " | Duration: " + duration + " | Status: " + (status ? "ON" : "OFF");
    }

};

class FuelSensor
{
    
    int fuelLevel;
    int threshold;
    mutex mtx;
    public:
    FuelSensor(int fu,int th):fuelLevel(fu),threshold(th){}
    bool monitorLevel()
    {

        if(fuelLevel<threshold)
        {
            //lock_guard<mutex> lock(mtx);
            return 0;
        }
        else{
            return 1;
        }

    }
    void set_fuel(int x)
    {
         lock_guard<mutex> lock(mtx);
      
        fuelLevel=x;
      

    }
    int get_fuel()
    {
          lock_guard<mutex> lock(mtx);
            return fuelLevel;
    }

};

class EngineSensor
{
    int temperature;
    mutex mtx;
    public:
    EngineSensor(int n):temperature(n){}
    bool monitorTemp()
    {
        if(temperature>95)
        {
            return 0;
        }
        else{
            return 1;
        }

    }
   
       void set_temp(int x)
    {
         lock_guard<mutex> lock(mtx);
      
        temperature=x;
      

    }
  
      int get_temp()
    {
          lock_guard<mutex> lock(mtx);
            return temperature;
    }
};

class DoorSensor
{
    bool doorOpen;
    mutex mtx;
   
    public:
     //string status;
    DoorSensor(bool state):doorOpen(state){}
    bool monitorDoor()
    {
       // lock_guard<mutex> lock(mtx);
        if(doorOpen==true)
        {
            return 1;
            
        }
        else{
            return 0;
        }

    }
    void set_doorstatus(bool x)
    {
         lock_guard<mutex> lock(mtx);
         doorOpen=x;

    }
    
    bool get_doorstatus()
    {
       
        lock_guard<mutex> lock(mtx);
        return doorOpen;
    }
};

class NotificationManager
{
    vector<unique_ptr<Telltale>>tell;
    shared_ptr<FuelSensor>fuel;
    shared_ptr<EngineSensor>engine;
    shared_ptr<DoorSensor>door;
    mutex m;
    string filename;
    public:
   
    
    NotificationManager(string s)
    {
       // fuel=make_shared<FuelSensor>(20);
       filename=s;

       tell.push_back(make_unique<Telltale>("seatbelt","250ms",true));
         tell.push_back(make_unique<Telltale>("abs","350ms",true));

        fuel=make_shared<FuelSensor>(12,20);
        engine=make_shared<EngineSensor>(67);
       // engine=make_shared<EngineSensor>(100);
       door=make_shared<DoorSensor>(true);

    }
 
    void startSimulation()
    {
        thread th1(&FuelSensor::monitorLevel,fuel);
        thread th2(&EngineSensor::monitorTemp,engine);
        thread th3(&DoorSensor::monitorDoor,door);
        th1.join();
         th2.join();
          th3.join();


    }

    void generateRandomValues()
    {
        
        fuel->set_fuel(rand() % 101);
        engine->set_temp(60 + rand() % 61);
        door->set_doorstatus(rand() % 2);
    }
    //this_thread::sleep_for(seconds(2));
    //this_thread::sleep_for(chrono::seconds(2));

    void runAlerts()
    {
      generateRandomValues();
       if(fuel->monitorLevel()==0)
       {
         cout<<"low fuel level"<<endl;

       }
       else{
        cout<<"fuel is sufficient"<<endl;
       }
      
        
        if(engine->monitorTemp()==0)
       {
         cout<<"temperature of the engine is too high"<<endl;

       }
       else{
        cout<<"temperature of the engine is in limit"<<endl;
       }
       if(door->get_doorstatus()==1)
       {
        cout<<"door is opened"<<endl;
       }
       else{
        cout<<"door is closed"<<endl;
       }
        



    }
    void writingToLog()
    {
       ofstream file1(filename,ios::app);
         auto now = chrono::system_clock::now();
        time_t timeNow = chrono::system_clock::to_time_t(now);
        
       file1<<tell[0]->getInfo()<<"  Time: " << ctime(&timeNow)<<"\n"<<tell[1]->getInfo()<<"  Time: " << ctime(&timeNow)<<"\n";
       file1<<"fuel val "<<fuel->get_fuel()<<"  Time: " << ctime(&timeNow)<<"\n"<<"temp val "<<engine->get_temp()<<"  Time: " << ctime(&timeNow)<<"\n"<<"door status "<<door->get_doorstatus()<<"  Time: " << ctime(&timeNow);
    }

};

class BCMApplication
{
    string name;
    public:
     
    BCMApplication(string x):name(x){}
      NotificationManager mm{name};

    void displayMenu()
    {
        
        cout<<"======================VEHICLE NOTIFICATION ALERT SYSTEM======================="<<endl;

        mm.runAlerts();
        mm.writingToLog();
      

    }
};
int main()
{
    BCMApplication obj("text.txt");
      srand(time(NULL));
    while(1)
    {
    //obj.run("text.txt");
  
    obj.displayMenu();
     this_thread::sleep_for(chrono::seconds(1)); 
    }
}
