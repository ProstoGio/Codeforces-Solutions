#include <bits/stdc++.h>
using namespace std;

void tolowercase(string &s){
    for (auto& x : s) { 
        x = tolower(x); 
    }
}

int main() {
    
    int n;
    cin>>n;
    vector<string> names = {"polycarp"};
    vector<int> len = {1};
    
    for(int i=0; i<n; i++){
        string name1, repost, name2;
        cin>>name1>>repost>>name2;
        
        tolowercase(name1);
        tolowercase(name2);
        
        int ind=-1;
        for(int j=0; j<names.size(); j++){
            if(name2==names[j]){
                ind=len[j];
            }
        }
        
        if(ind!=-1){
            names.push_back(name1);
            len.push_back(ind+1);
        }
    }
    
    int ans=len[0];
    for(int i : len){
        if(i>ans)ans=i;
    }
    
    cout<<ans;


    return 0;
}