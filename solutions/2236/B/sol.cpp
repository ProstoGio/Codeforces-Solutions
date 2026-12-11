#include <bits/stdc++.h>
using namespace std;

int main(){
    int t;
    cin>>t;
    while(t--){
        int n, k;
        cin>>n>>k;
        string s;
        cin>>s;
        for(int j=0; j<k; j++){
            for(int t=j; t<n-k; t+=k){
                if(s[t]=='1'){
                    s[t]='0';
                    s[t+k]=(s[t+k]=='1') ? '0' : '1';
                }
            }
        }
        
        int cnt=0;
        for(int i=0; i<n; i++){
            if(s[i]=='0')cnt++;
        }
        if(cnt==n)cout<<"YES\n";
            else cout<<"NO\n";
        
    }
    
    return 0;
}