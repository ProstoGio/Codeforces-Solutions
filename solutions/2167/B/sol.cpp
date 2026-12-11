#include <bits/stdc++.h>
using namespace std;

int main(){
    
    int q;
    cin>>q;
    while(q--){
        int n;
        cin>>n;
        string s, t;
        cin>>s>>t;
        vector<int> s2(150);
        vector<int> t2(150);
        int ind=0;
        
        for(int i=0; i<n; i++){
            s2[s[i]]++;
            t2[t[i]]++;
        }
        
        for(int i=0; i<n; i++){
            if(t2[t[i]]!=s2[t[i]]){
                cout<<"No"<<endl;
                ind=1;
                break;
            }
        }
        
        if(ind==0)cout<<"Yes"<<endl;
        
        
    }
    
    
    return 0;
}