#include <bits/stdc++.h>
using namespace std;

int main(){
    
    int t; cin>>t;
    while(t--){
        int n;
        cin>>n;
        vector <int> a(n);
        for(int i=0; i<n; i++){
            cin>>a[i];       
        }
        sort(a.begin(), a.end());
        for(int i=0; i<n; i++){
            if(a[i]<0)a[i]=a[i]*(-1);
                else break;
        }
        
        int sum=0;
        for(int k=0; k<n; k++){
            sum+=a[k];
        }
        
        cout<<sum<<endl;
        
    }
    
    
    
    
    return 0;
}
