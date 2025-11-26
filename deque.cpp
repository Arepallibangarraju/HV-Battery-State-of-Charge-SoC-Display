#include<iostream>
//#include<vector>
#include<deque>
#include<set>
#include<algorithm>
#include<memory>
using namespace std;
void insertvalues(deque<shared_ptr<string>>&v1,int n);
void printvalues(deque<shared_ptr<string>>&v1);
void reversevalues(deque<shared_ptr<string>>&v1);
void sortvalues(deque<shared_ptr<string>>&v1);
void setvalues(deque<shared_ptr<string>>&v1);
void findvalue(deque<shared_ptr<string>>&v1);
int main()
{
    deque<shared_ptr<string>>v1;
    int n=5;
    int x=0;
   
    while(1)
    {
        cout<<"1.insert 2.delete 3.reverse 4.sort 5.set 6.print 7.find 8.exit ";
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
                cout<<"deque after deletion is: ";
                v1.pop_front();
                printvalues(v1);
                break;
            }
            case 3:
            {
                cout<<"reversed vector values are : ";
                reversevalues(v1);
                printvalues(v1);
                cout<<endl;
                break;
            }
            case 4:
            {
                cout<<"sorted vector values are : ";
                sortvalues(v1);
                printvalues(v1);
                cout<<endl;
                break;
            }
            case 5:
            {
                cout<<"set vector values are : ";
                setvalues(v1);
                printvalues(v1);
                cout<<endl;
                break;
            }
            case 6:
            {
                cout<<"original vector values are : ";
                printvalues(v1);
                cout<<endl;
                break;
            }
            case 7:
            {
                findvalue(v1);
                break;
            }
            case 8:
            {
                exit(0);
            }
        }
    }
    return 0;
}

void insertvalues(deque<shared_ptr<string>>&v1,int n)
{
    string x;
     
    for(int i=0;i<5;i++)
    {
        cin>>x;
        v1.push_back(make_shared<string>(x));
    }
   
}
void printvalues(deque<shared_ptr<string>>&v1)
{
    for (auto &it:v1)
    {
        cout<<*it<<" ";

    }
 
}
void reversevalues(deque<shared_ptr<string>>&v1)
{
    reverse(v1.begin(),v1.end());
}
void sortvalues(deque<shared_ptr<string>>&v1)
{
      sort(v1.begin(), v1.end(),
         [](const shared_ptr<string>& a, const shared_ptr<string>& b)
         {
             return *a < *b;
         });
}
void setvalues(deque<shared_ptr<string>>&v1)
{
    set<string> s;
    for(auto &p : v1)
        s.insert(*p);

    v1.clear();
    for(auto &val : s)
        v1.push_back(make_shared<string>(val));
}
void findvalue(deque<shared_ptr<string>>&v1)
{
    string x;
    cout<<"enter the element to search: ";
    cin>>x;
    //auto &it=find(v1.begin(),v1.end(),x);
    for(int i=0;i<v1.size();i++)
    {
    if(*v1[i] == x)
    {
        cout<<"value found at index number: "<<i<<endl;

    }
}

}
