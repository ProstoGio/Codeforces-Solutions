#include <bits/stdc++.h>
using namespace std;

int main(){
    
    int t;
    cin>>t;
    while(t--){
        int n, k, ans=0, bal=0;
        cin>>n>>k;
        int a[n];
        for(int i=0; i<n; i++){
            cin>>a[i];
        }
        
        for(int i=0; i<n; i++){
            if(a[i]>=k){
                bal+=a[i];
            }
            
            if(a[i]==0){
                if(bal!=0){
                    bal--;
                    a[i]++;
                    ans++;
                }
            }
        }
        
        cout<<ans<<endl;
        
    }
    
    
    return 0;
}
