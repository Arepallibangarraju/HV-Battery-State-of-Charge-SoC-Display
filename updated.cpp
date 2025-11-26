#include<iostream>
#include<vector>
#include<map>
#include<set>
#include<unordered_map>
#include<algorithm>
#include<stack>
#include<queue>
#include<list>
#include<functional>
using namespace std;

typedef struct vehicle
{
    string reg_number;
    string owner_name;
    string vehicle_type;
    string company;
    int model_year;
}vehicle;

// ---------------------- NEW DATA STRUCTURES -----------------------
stack<vehicle> deletedVehiclesStack;                 // STACK FEATURE
queue<string> serviceQueue;                         // QUEUE FEATURE
priority_queue<int> modelYearPQ;                    // PRIORITY QUEUE FEATURE
list<string> vehicleTypeList;                       // SINGLY LINKED LIST
list<string> historyList;                           // DOUBLY LINKED LIST (operations)
// ------------------------------------------------------------------

void push_history(string msg) {
    historyList.push_back(msg);
}

void print_history_forward() {
    cout << "\n--- Operation History (Forward) ---\n";
    for (auto &h : historyList) cout << h << endl;
}

void print_history_backward() {
    cout << "\n--- Operation History (Backward) ---\n";
    for (auto it = historyList.rbegin(); it != historyList.rend(); ++it)
        cout << *it << endl;
}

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

    if(mp.find(temp.reg_number)==mp.end())
    {
        v1.push_back(temp);
        mp.insert({temp.reg_number,temp});
        s.insert(temp.vehicle_type);
        ump[temp.company]++;

        // NEW: add vehicle type to singly list
        vehicleTypeList.push_back(temp.vehicle_type);

        // NEW: add model year to priority queue
        modelYearPQ.push(temp.model_year);

        push_history("Registered vehicle: " + temp.reg_number);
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
        
        push_history("Searched vehicle by reg: " + s);
    }
    else
        cout<<"vehicle not found"<<endl;
}

void search_by_ownername(map<string,vehicle>&mp,string s)
{
    auto it=find_if(mp.begin(),mp.end(),[&](const pair<const string,vehicle>&p){return p.second.owner_name==s;});
    if(it!=mp.end())
    {
         cout<<"regnumber is :"<<it->second.reg_number<<endl<<"owner name is : "<<it->second.owner_name<<endl<<"vehicle type is : "<<it->second.vehicle_type<<endl<<"model year is : "<<it->second.model_year<<endl;
         push_history("Searched vehicle by owner: " + s);
    }
    else
        cout<<"owner not found"<<endl;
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
    }
    else
    {
        cout<<"vehicle not found"<<endl;
        return;
    }

    auto i=find_if(v1.begin(),v1.end(),[&](const vehicle &v){return v.reg_number==s;});
    if(i!=v1.end())
    {
        i->owner_name=name;
        cout<<i->owner_name;
    }
    cout<<"vehicle not found"<<endl;

    push_history("Updated owner of: " + s);
}

void delete_vehicle(map<string,vehicle>&mp,vector<vehicle>&v1,string s,unordered_map<string,int>&ump,set<string>&st)
{
    auto it=mp.find(s);
    if(it==mp.end())
    {
        cout<<"Registration number not found. Cannot delete.";
        return;
    }

    deletedVehiclesStack.push(it->second);   // NEW STACK FEATURE

    string comp=it->second.company;
    string type=it->second.vehicle_type;

    --ump[comp];
    mp.erase(it);

    v1.erase(remove_if(v1.begin(),v1.end(),[&](const vehicle &v){return v.reg_number==s;}),v1.end());

    bool state=false;
    for(auto &it:v1)
        if(it.vehicle_type==type) { state=true; break; }

    if(!state) st.erase(type);

    cout<<"vehicle deleted successfully"<<endl;

    push_history("Deleted vehicle: " + s);
}

// -------------------- UNDO DELETE FEATURE USING STACK -----------------------
void undo_last_delete(vector<vehicle>&v1, map<string, vehicle>&mp, set<string>&s, unordered_map<string,int>&ump)
{
    if(deletedVehiclesStack.empty()) {
        cout << "No deleted vehicles to restore.\n";
        return;
    }

    vehicle restored = deletedVehiclesStack.top();
    deletedVehiclesStack.pop();

    v1.push_back(restored);
    mp[restored.reg_number] = restored;
    s.insert(restored.vehicle_type);
    ump[restored.company]++;

    cout << "Last deleted vehicle restored: " << restored.reg_number << endl;

    push_history("Undo delete: " + restored.reg_number);
}
// ---------------------------------------------------------------------------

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

    push_history("Displayed all vehicles");
}

void vehicle_statistics(vector<vehicle>&v1,unordered_map<string,int>&ump,set<string>&s)
{
    cout<<"total vehicle are : "<<v1.size()<<endl;
    for( auto &it:ump)
        cout<<it.first<<"->"<<it.second<<"  ";

    cout<<"Vehicle Types Available: ";
    for(auto &it:s)
        cout<<it<<" ";

    auto it=min_element(v1.begin(),v1.end(),[&](const vehicle&a,const vehicle&b){return a.model_year<b.model_year;});
    cout<<"Oldest Model Year : "<<it->model_year<<" ";

    auto itr=max_element(v1.begin(),v1.end(),[&](const vehicle&a,const vehicle&b){return a.model_year<b.model_year;});
    cout<<"Newest Model Year : "<<itr->model_year<<" ";

    cout<<"Enter a year to check count of vehicle after that year: ";
    int x,c=0;
    cin>>x;

    for(auto &it:v1) if(it.model_year>=x) c++;
    cout<<c<<endl;

    push_history("Viewed statistics");
}

// ------------------- QUEUE FEATURE: SERVICE QUEUE -----------------------
void add_to_service_queue() {
    string reg;
    cout << "Enter reg number to add to service queue: ";
    cin >> reg;
    serviceQueue.push(reg);
    cout << "Added to service queue.\n";

    push_history("Added to service queue: " + reg);
}

void process_service_queue() {
    if(serviceQueue.empty()) {
        cout << "No vehicles in service queue.\n";
        return;
    }
    cout << "Servicing: " << serviceQueue.front() << endl;
    serviceQueue.pop();

    push_history("Processed service queue");
}
// ------------------------------------------------------------------------

// ---------------- PRIORITY QUEUE FEATURE (Newest model first)------------
void show_priority_models() {
    priority_queue<int> temp = modelYearPQ;

    cout << "Vehicles by model priority (newest first): ";
    while(!temp.empty()) {
        cout << temp.top() << " ";
        temp.pop();
    }
    cout << endl;

    push_history("Viewed priority model queue");
}
// ------------------------------------------------------------------------


int main()
{
    int ch;
    vector<vehicle>v1;
    map<string,vehicle>mp;
    set<string>s;
    unordered_map<string,int>ump;

    while(1)
    {
       cout<<"\n-----------------------------------------     VEHICLE REGISTRATION SYSTEM -----------------------------------------"<<endl;
       cout<<"1. Register Vehicle\n2. Search by Registration Number\n3. Search by Owner Name\n4. Update Owner\n5. Delete Vehicle\n6. List All Vehicles\n7. Statistics\n";
       cout<<"8. Undo Last Delete (STACK)\n9. Add to Service Queue\n10. Process Service Queue\n11. Show Priority Queue\n12. Show History Forward\n13. Show History Backward\n14. Exit\n";

       cout<<"Enter your choice: ";
       cin>>ch;

       switch(ch)
       {
            case 1: register_vehicle(v1,mp,s,ump); break;
            case 2: { string s; cout<<"enter reg: "; cin>>s; search_by_regnum(mp,s); break; }
            case 3: { string s; cout<<"enter owner: "; cin>>s; search_by_ownername(mp,s); break; }
            case 4: { string s; cout<<"enter reg: "; cin>>s; update_owner(mp,v1,s); break; }
            case 5: { string str; cout<<"enter reg to delete: "; cin>>str; delete_vehicle(mp,v1,str,ump,s); break; }
            case 6: display_vehicles(v1); break;
            case 7: vehicle_statistics(v1,ump,s); break;

            case 8: undo_last_delete(v1,mp,s,ump); break;
            case 9: add_to_service_queue(); break;
            case 10: process_service_queue(); break;
            case 11: show_priority_models(); break;
            case 12: print_history_forward(); break;
            case 13: print_history_backward(); break;

            case 14: cout<<"Exiting the system... Thank you!"; exit(0);
       }
    }
}
