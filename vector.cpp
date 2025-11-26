#include<iostream>
#include<vector>
#include<set>
#include<algorithm>
using namespace std;
void insertvalues(vector<int>&v1,int n);
void printvalues(vector<int>&v1);
void reversevalues(vector<int>&v1);
void sortvalues(vector<int>&v1);
void setvalues(vector<int>&v1);
void findvalue(vector<int>&v1);
int main()
{
    vector<int>v1;
    int n=5;
    int x=0;
   
    while(1)
    {
        cout<<"1.insert 2.reverse 3.sort 4.set 5.print 6.find 7.exit ";
        cout<<"enter the choice: ";
        cin>>x;
        switch(x)
        {
            case 1:
            {
                insertvalues(v1,n);
                cout<<endl;
                break;
            }
            case 2:
            {
                cout<<"reversed vector values are : ";
                reversevalues(v1);
                printvalues(v1);
                cout<<endl;
                break;
            }
            case 3:
            {
                cout<<"sorted vector values are : ";
                sortvalues(v1);
                printvalues(v1);
                cout<<endl;
                break;
            }
            case 4:
            {
                cout<<"set vector values are : ";
                setvalues(v1);
                printvalues(v1);
                cout<<endl;
                break;
            }
            case 5:
            {
                cout<<"original vector values are : ";
                printvalues(v1);
                cout<<endl;
                break;
            }
            case 6:
            {
                findvalue(v1);
                break;
            }
            case 7:
            {
                exit(0);
            }
        }
    }
    return 0;
}

void insertvalues(vector<int>&v1,int n)
{
    int x=0;
     
    for(int i=0;i<5;i++)
    {
        cin>>x;
        v1.push_back(x);
    }
   
}
void printvalues(vector<int>&v1)
{
    for (auto it:v1)
    {
        cout<<it<<" ";

    }
 
}
void reversevalues(vector<int>&v1)
{
    reverse(v1.begin(),v1.end());
}
void sortvalues(vector<int>&v1)
{
    sort(v1.begin(),v1.end());
}
void setvalues(vector<int>&v1)
{
    // sort(v1.begin(),v1.end());
    // v1.erase(unique(v1.begin(),v1.end()),v1.end());
    set<int>s1(v1.begin(),v1.end());
    v1.assign(s1.rbegin(),s1.rend());
}
void findvalue(vector<int>&v1)
{
    int x;
    cout<<"enter the value to search: ";
    cin>>x;
    auto it=find(v1.begin(),v1.end(),x);
    if(it!=v1.end())
    {
        cout<<"value found at index number: "<<it-v1.begin()<<endl;

    }

}
