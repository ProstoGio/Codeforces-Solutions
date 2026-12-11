#include <bits/stdc++.h>
using namespace std;

int main(){
    
    int t;
    cin>>t;
    while(t--){
       int n;
       cin>>n;
       vector<int> a(n);
       vector<int> k;
       vector<int> l;
       for(int i=0; i<n; i++)cin>>a[i];
       for(int x : a){
           if(x%2==0)l.push_back(x);
                else k.push_back(x);
           
       }
        sort(l.begin(), l.end());
        sort(k.begin(), k.end());
        vector<int> v;
        if(!k.empty() && !l.empty()){
            int ki=0, li=0;
            for(int x : a){
                if(li<l.size() && (ki==k.size() || l[li]<k[ki])){
                    v.push_back(l[li]);
                    li++;
                }else{
                    v.push_back(k[ki]);
                    ki++;
                }
            }
            
            for(int x : v)cout<<x<<" ";
            cout<<endl;
        }else{
            for(int x : a)cout<<x<<" ";
            cout<<endl;
        }
        
        
        
    }
    
    
    return 0;
}