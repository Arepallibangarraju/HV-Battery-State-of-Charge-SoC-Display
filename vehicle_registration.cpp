#include<iostream>
#include<vector>
#include<map>
#include<set>
#include<unordered_map>
#include<algorithm>
using namespace std;
typedef struct vehicle
{
    string reg_number;
    string owner_name;
    string vehicle_type;
    string company;
    int model_year;
}vehicle;
void register_vehicle(vector<vehicle>&v1,map<string,vehicle>&mp,set<string>&s,unordered_map<string,int>&ump)
{
    vehicle temp;
    cout<<"enter the reg_number : ";
    cin>>temp.reg_number;
    cout<<"enter the owner_name : ";
    cin>>temp.owner_name;
    cout<<"enter the vehicle_type : ";
    cin>>temp.vehicle_type;
    cout<<"enter the company : ";
    cin>>temp.company;
    cout<<"enter the model_year : ";
    cin>>temp.model_year;
    // v1.push_back(temp);
    // mp.insert({temp.reg_number,temp});
    // s.insert(temp.vehicle_type);
    
    if(mp.find(temp.reg_number)==mp.end())
    {

        v1.push_back(temp);
        mp.insert({temp.reg_number,temp});
        s.insert(temp.vehicle_type);
        ump[temp.company]++;
    }
    else{
        cout<<"the vehicle is already registered" <<endl;
        return;
       
    }

}
void search_by_regnum(map<string,vehicle>&mp,string s)
{
    auto it=mp.find(s);
    if(it!=mp.end())
    {
        cout<<"regnumber is :"<<it->second.reg_number<<endl<<"owner name is : "<<it->second.owner_name<<endl<<"vehicle type is : "<<it->second.vehicle_type<<endl<<"model year is : "<<it->second.model_year<<endl;

    }
    else
    {
        cout<<"vehicle not found"<<endl;

    }

}
void search_by_ownername(map<string,vehicle>&mp,string s)
{
    auto it=find_if(mp.begin(),mp.end(),[&](const pair<const string,vehicle>&p){return p.second.owner_name==s;});
    if(it!=mp.end())
    {
         cout<<"regnumber is :"<<it->second.reg_number<<endl<<"owner name is : "<<it->second.owner_name<<endl<<"vehicle type is : "<<it->second.vehicle_type<<endl<<"model year is : "<<it->second.model_year<<endl;
    }
    else
    {
        cout<<"owner not found"<<endl;

    }

    
}
void update_owner(map<string,vehicle>&mp,vector<vehicle>&v1,string s)
{
    string name;
    cout<<"enter the new owner name to update: ";
    cin>>name;
    auto it=mp.find(s);
    if(it!=mp.end())
    {
        it->second.owner_name=name;
       // cout<<it->second.owner_name;

    }
    else
    {
        cout<<"vehicle not found"<<endl;
        return;

    }
    // for(auto &it:v1)
    // {
    //     if(it.reg_number==s)
    //     {
    //         it.owner_name=name;
    //         return;

    //     }
    // }

    auto i=find_if(v1.begin(),v1.end(),[&](const vehicle &v){return v.reg_number==s;});
    if(i!=v1.end())
    {
        i->owner_name=name;
        cout<<i->owner_name;

    }

        cout<<"vehicle not found"<<endl;

}



void delete_vehicle(map<string,vehicle>&mp,vector<vehicle>&v1,string s,unordered_map<string,int>&ump,set<string>&st)
{
    auto it=mp.find(s);
    if(it==mp.end())
    {
        cout<<"Registration number not found. Cannot delete.";
        return;
    }
    string comp=it->second.company;
    string type=it->second.vehicle_type;
    //ump[it->first]--;
    --ump[comp];
    mp.erase(it);
    v1.erase(remove_if(v1.begin(),v1.end(),[&](const vehicle &v){return v.reg_number==s;}),v1.end());
//    auto iti=find(v1.begin(),v1.end(),s);
//    v1.erase(iti);

   
    bool state=false;
    for(auto &it:v1)
    {
        if(it.vehicle_type==type)
        {
           state=true;
           break;
        }
    }
    if(state!=true)
    {
         //auto iti=st.find(type);

         st.erase(type);
    }
    cout<<"vehicle deleted succussfully"<<endl;

}
void display_vehicles(vector<vehicle>&v1)
{
    sort(v1.begin(),v1.end(),[&](const vehicle &a,const vehicle &b){return a.model_year<b.model_year;});
    int c=1;
    for(auto it=v1.begin();it!=v1.end();it++)
    {
        cout<<"------------   vehicle "<<c++<<"details are  ------------"<<endl;
        cout<<"vehicle regnumber : "<<it->reg_number<<endl;
        cout<<"vehicle owner name : "<<it->owner_name<<endl;
        cout<<"vehicle type : "<<it->vehicle_type<<endl;
        cout<<"vehicle company : "<<it->company<<endl;
        cout<<"vehicle model year : "<<it->model_year<<endl;
        
    }
}
void vehicle_statistics(vector<vehicle>&v1,unordered_map<string,int>&ump,set<string>&s)
{
    cout<<"total vehicle are : "<<v1.size()<<endl;
    for( auto &it:ump)
    {
        cout<<it.first<<"->"<<it.second<<"  ";
    }
    cout<<"Vehicle Types Available: ";
    for(auto &it:s)
    {
        cout<<it<<" ";
    }
    auto it=min_element(v1.begin(),v1.end(),[&](const vehicle&a,const vehicle&b){return a.model_year<b.model_year;});
    cout<<"Oldest Model Year : "<<it->model_year<<" ";
    auto itr=max_element(v1.begin(),v1.end(),[&](const vehicle&a,const vehicle&b){return a.model_year<b.model_year;});
    cout<<"Newest Model Year : "<<itr->model_year<<" ";
    cout<<"Enter a year to check count of vehicle after that year: ";
    int x,c=0;
    cin>>x;
    auto itp=v1.begin();
    cout<<"Vehicles after "<<x<<": ";
    while(itp!=v1.end())
    {
        if(itp->model_year>=x)
        {
            c++;
            
        }
        itp++;
    }
    cout<<c<<endl;

}
int main()
{
    int ch;
    vector<vehicle>v1;
    map<string,vehicle>mp;
    set<string>s;
    unordered_map<string,int>ump;
    while(1)
    {
       cout<<"-----------------------------------------     VEHICLE REGISTRATION SYSTEM -----------------------------------------"<<endl;
       cout<<"1. Register Vehicle 2. Search by Registration Number 3. Search by Owner Name 4. Update Owner 5. Delete Vehicle 6. List All Vehicles 7. Statistics 8. Exit"<<endl;
       cout<<"Enter your choice: ";
       cin>>ch;
       switch(ch)
       {
            case 1:
            {
            
                register_vehicle(v1,mp,s,ump);
                 break;
            
            }
            case 2:
            {
         
                string s;   
                cout<<"enter the regnum to search : ";
                cin>>s;
                search_by_regnum(mp,s);
                break;
            }
            case 3:
            {
                string s;
                cout<<"enter the owner name to search : ";
                cin>>s;
                search_by_ownername(mp,s);
                break;
            }
            case 4:
            {
                string s;
                cout<<"enter the regnumber to update : ";
                cin>>s;
                update_owner(mp,v1,s);
               
                break;

            }
            case 5:
            {
                string renum;
                cout<<"enter the regnumber to delete : ";
                cin>>renum;
                delete_vehicle(mp,v1,renum,ump,s);
                break;
            }
            case 6:
            {
                display_vehicles(v1);
                break;
            }
            case 7:
            {
                vehicle_statistics(v1,ump,s);
                break;
            }
            case 8:
            {
                cout<<"Exiting the system... Thank you!";
                exit(0);
            }
       } 
    }
}