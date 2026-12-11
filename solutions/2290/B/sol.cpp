#include <bits/stdc++.h>
using namespace std;

int main(){
    int t; cin>>t;
    while(t--){
        int n;
        cin>>n;
        string s;
        cin>>s;
        char ind=s[0];
        int cnt=(ind=='R') ? 0 : 1;
        for(int i=0; i<s.size(); i++){
            if(s[i]==ind){
                ind=(ind=='R') ? 'B' : 'R';
            }else{
                cnt++;
            }
        }
        cout<<cnt<<"\n";
    }
    
    
    
    return 0;
}