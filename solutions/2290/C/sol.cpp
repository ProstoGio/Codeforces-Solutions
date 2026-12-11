#include <bits/stdc++.h>
using namespace std;

int main(){
    int t; cin>>t;
    while(t--){
        int n;
        cin>>n;
        vector<int> h(n);
        for(int i=0; i<n; i++){
            cin>>h[i];
        }
        
        sort(h.begin(), h.end());
        vector<int> h2(n);
        int i=0, j=1, k1=0, k2=n-1;
        while(j<n || i<n){
            if(i<n){
                h2[k1]=h[i];
            }
            if(j<n){
                h2[k2]=h[j];
            }
            i+=2;
            j+=2;
            k1++;
            k2--;
        }
        
        int ans=0;
        int mx1=0; int idx1;
        for(int p=0; p<n; p++){
            if(h2[p]>mx1){
                ans++;
                mx1=h2[p];
                idx1=p;
            }
        }
        
        int mx2=0;
        for(int p=n-1; p>idx1; p--){
            if(h2[p]>mx2){
                ans++;
                mx2=h2[p];
            }
        }
        
        cout<<ans<<"\n";
        for(auto x : h2){
            cout<<x<<" ";
        }cout<<"\n";
  
    }
    
    
    
    return 0;
}