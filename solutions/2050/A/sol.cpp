#include <bits/stdc++.h>

using namespace std;

int main() {
    
    int t; cin>>t;
    while(t--){
        
        int n, m, cnt=0, ans=0;
        cin>>n>>m;
        string s[n];
        for(int i=0; i<n; i++){
            cin>>s[i];    
        }
        for(int j=0; j<n; j++){
            cnt+=s[j].size();
            
            if(cnt<=m){
                ans++;
            }else{
                //cout<<ans<<endl;
                break;
            }
            
        }
        
        cout<<ans<<endl;
        
      
    
        
    }


    return 0;
}