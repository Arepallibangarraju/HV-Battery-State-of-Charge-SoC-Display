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
        cout<<"active domain is"<<name<<duration<<status;
        
    
    }
    void deactive()
    {
        cout<<"remaining domains are in in active"<<endl;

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
            lock_guard<mutex> lock(mtx);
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
     string status;
    DoorSensor(bool state):doorOpen(state){}
    void monitorDoor()
    {
        lock_guard<mutex> lock(mtx);
        if(doorOpen==true)
        {
            status="opened";
            
        }
        else{
            status = "closed";
        }

    }
    
    string get_doorstatus()
    {
       
        lock_guard<mutex> lock(mtx);
        return status;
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
   
    //tell.push_back(it->Telltale("fuel",1.30,true));
    NotificationManager()
    {}
   
    NotificationManager(string s)
    {
       // fuel=make_shared<FuelSensor>(20);
       filename=s;
        fuel=make_shared<FuelSensor>(12);
        engine=make_shared<EngineSensor>(67);
       // engine=make_shared<EngineSensor>(100);
       door=make_shared<DoorSensor>(1);

    }
 
    void startSimulation()
    {
        thread th1(FuelSensor::monitorLevel);
        thread th2(EngineSensor::monitorTemp);
        thread th3(DoorSensor::monitorDoor);
        th1.join();
         th2.join();
          th2.join();


    }
    //this_thread::sleep_for(seconds(2));
    //this_thread::sleep_for(chrono::seconds(2));

    void runAlerts()
    {
        fuel->set_fuel(10);
       if(fuel->monitorLevel()==0)
       {
         cout<<"low fuel level"<<endl;

       }
        engine->set_temp(100);
        
        if(fuel->monitorLevel()==0)
       {
         cout<<"low fuel level"<<endl;

       }
       if(door->get_doorstatus()=="opened")
       {
        cout<<"door is opened"<<endl;
       }
       else{
        cout<<"door is closed"<<endl;
       }
        



    }
    void writingToLog()
    {
       ofstream file1(filename,ios::out);
       file1<<"fuel val "<<fuel->get_fuel()<<" "<<"temp val "<<engine->get_temp()<<" "<<"door status "<<door->get_doorstatus();
    }

};

class BCMApplication
{
    string name;
    public:
     
    BCMApplication(string x):name(x){}
      NotificationManager mm;
  
    void displayMenu()
    {
        int choice;
        cout<<"======================VEHICLE NOTIFICATION ALERT SYSTEM======================="<<endl;

        mm.runAlerts();
        mm.writingToLog();
   

            

        

    }
};
int main()
{
    BCMApplication obj("text.txt");
    //obj.run("text.txt");
    obj.displayMenu();
}
