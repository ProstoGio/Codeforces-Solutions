#include <bits/stdc++.h>
using namespace std;

int main(){
    int t; cin>>t;
    while(t--){
        int a, b, c;
        cin>>a>>b>>c;
        vector<int> v;
        v.push_back(a);
        v.push_back(b);
        v.push_back(c);
        
        sort(v.begin(), v.end());
        if(v[2]-v[0]==2 && v[1]==v[2]-1){
            cout<<"Yes\n";
        }else{
            cout<<"No\n";
        }
    }
    
    
    
    return 0;
}