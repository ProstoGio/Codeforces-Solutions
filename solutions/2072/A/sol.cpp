#include <bits/stdc++.h>
using namespace std;

int main() {
    
    int t;
    cin>>t;
    while(t--){
        int n, k, p;
        cin>>n>>k>>p;
        
        int k2=abs(k);
        int ans=0;
        if(k2%p==0)ans=k2/p;
            else ans=k2/p+1;
        
        if(ans>n){
            cout<<-1<<endl;
        }else{
            cout<<ans<<endl;
        }
        
    }
    



    return 0;
}