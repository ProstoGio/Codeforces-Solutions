#include <bits/stdc++.h>
using namespace std;

int main(){
    int t;
    cin>>t;
    while(t--){
        int a, b, c;
        cin>>a>>b>>c;
        int d=a^b^c;
        vector<int> v={a,b,c};
        sort(v.begin(), v.end());
        int answer=d-v[1];
        
        cout<<answer<<"\n";
    }
    
    
    return 0;
}