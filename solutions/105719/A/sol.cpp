#include <bits/stdc++.h>
using namespace std;
const unsigned long long m=1000000009ULL;
unsigned long long T;
 
unsigned long long s(unsigned long long n){
    if(n==0)return 0;
    unsigned long long k=((n+1)/2)%m;
    unsigned long long oddSum=(k*k)%m;
    return (oddSum+s(n/2))%m;
}
 
 
int main(){
    ios_base::sync_with_stdio(0), cin.tie(0);
    cin>>T;
    while(T--){
        unsigned long long l, r;
        cin>>l>>r;
        unsigned long long sm1=s(l-1);
        unsigned long long sm2=s(r);
        
        unsigned long long ans=(sm2+m-sm1)%m;
        
        cout<<ans<<"\n";
        
        
        
    }
    
   
    
    
    
    
    
    return 0;
}