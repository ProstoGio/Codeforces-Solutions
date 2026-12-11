#include <bits/stdc++.h>
using namespace std;

long long power(int x, int y){
    long long res=1;
    while(y--){
        res=(res*x)%1000000007;
    }
    return res;
}

int main() {
    
    int t; cin>>t;
    while(t--){
        int n, k;
        cin>>n>>k;
        int ans=0, ind=1, p=0;
        while(ind<=k){
            if((k&ind) > 0)
                ans+=power(n, p);
                ans=ans%1000000007;
                ind=ind<<1;
                p++;
               
        }
        
        cout<<ans<<endl;
        
    }
    
    
    
   


    return 0;
}