#include <bits/stdc++.h>
using namespace std;

int main(){
    
    int t;
    cin>>t;
    while(t--){
        int n, m;
        cin>>n>>m;
        int ans=0;
        if(n>m){
            ans=ans+n+m-2+m;
        }else if(n<m){
            ans=ans+m+n-2+n;
        }else if(n==m && n!=1 && m!=1){
            ans=ans+m+n-2+n;
        }
        
        
        cout<<ans<<endl;
        
    }
    
    
    return 0;
}