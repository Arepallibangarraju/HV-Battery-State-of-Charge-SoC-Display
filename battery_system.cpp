#include<iostream>
#include<string>
#include<random>
#include<mutex>
#include<thread>
#include<chrono>
using namespace std;

int generate_rand(int min,int max)
{
      srand(time(NULL));
    return rand()%(max-min+1)+min;
}
class Battery_per
{
    
   int soc;
   mutex mtx;
    public:
  
    Battery_per(){
        
    }
    
   
    void set_val(int x)
    {
        lock_guard<mutex>lock(mtx);
        soc=x;
       

    }
     int get_val()
    {
       lock_guard<mutex>lock(mtx);
        return soc;
    }
   
};
class Battery_manager:public Battery_per
{
   
 
    public: 
   
    void battery_status()
    {
        int y=get_val();
        cout<<"calling: "<<y<<endl;
        if(y<=20)
        {
            cout<<"state of charge: [vary low]"<<endl;
            return;
        }
        else if(y<=40)
        {
            cout<<"state of charge:  [low]"<<endl;
            return;
        }
        else if(y==50)
        {
            cout<<"state of charge: [modrate]"<<endl;
            return;
        }
        else if(y<=99)
        {
            cout<<"state of charge: [high]"<<endl;
            return;
        }
        else if(y==100)
        {
            cout<<"state of charge: [full]"<<endl;
            return;
        }
    }
    void battery_bar()
    {
        int y=get_val();
        cout<<"calling: "<<y<<endl;
           
          float x=y/10;
             x=ceil(x);
             int z=(int)x;
             string str(z,'#');
            string str1(10-z,'_');
            cout<<"E ["<<str<<str1<<"] F"<<endl;
            cout<<"   0    50    100"<<endl;
           

    }
};
void update_soc(Battery_manager *bt)
{
   
    while(true)
    { 
        int x=generate_rand(0,100);
         bt->set_val(x);
         this_thread::sleep_for(chrono::milliseconds(3000));

    }
}
void display_data(Battery_manager *bt)
{
    
    while(true)
     {
        cout<<"======================================================="<<endl;
        cout<<"      EV INSTRUMENT CLUSTER (SIM)      "<<endl;
        cout<<"======================================================="<<endl;
       
        if(bt->get_val()==0)
        {
            bt->battery_status();
            bt->battery_bar();
            exit(0);
        }
        bt->battery_status();
         bt->battery_bar();
         this_thread::sleep_for(chrono::seconds(5));

    }
}
        



int main()
{
    Battery_manager bt;
    thread th1(update_soc,&bt);
    thread th2(display_data,&bt);

    th1.join();
    th2.join();
    return 0;
    
}