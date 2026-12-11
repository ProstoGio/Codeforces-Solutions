#include <bits/stdc++.h>
using namespace std;
int t;
int main(){
    
    cin>>t;
    while(t--){
        string s;
        cin>>s;
        int i=0, ind=0;
        while(i<s.size()-1){
            if(s[i]=='Y' && s[i+1]=='N'){
                s.erase(i, 2);
                s.insert(i,"Y");
                ind=1;
            }else if(s[i]=='N' && s[i+1]=='Y'){
                s.erase(i, 2);
                s.insert(i,"Y");
                ind=1;
            }else if(s[i]=='N' && s[i+1]=='N'){
                s.erase(i, 2);
                s.insert(i,"N");
                ind=1;
            }
            
            if(ind==0)i++;
                else ind=0;
        }
        if(s.size()==1){
            cout<<"Yes"<<endl;
        }else{
            cout<<"No"<<endl;
        }
    }
    
    
    return 0;
}