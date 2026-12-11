#include <bits/stdc++.h>
using namespace std;

int main(){
    
    int t;
    cin>>t;
    while(t--){
        int n;
        cin>>n;
        vector<int> a(n+1);
        vector<int> k;
        vector<int> l;
        for(int i=1; i<=n; i++){
            cin>>a[i];
            if(a[i]%2==0){
                l.push_back(a[i]);
            }else{
                k.push_back(a[i]);
            }
        }
        
        if(k.size()%2!=0){
            cout<<"Yes"<<endl;
        }else if(k.size()>=1 && l.size()>=1){
                cout<<"Yes"<<endl;
        }else{
            cout<<"No"<<endl;
        }
        
        
    }
    
    
    return 0;
}