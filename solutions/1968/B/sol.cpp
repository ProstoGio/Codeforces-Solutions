#include <bits/stdc++.h> 
using namespace std; 
  
int main() {
    
    int t;
    cin>>t;
    while(t--){
        int n, m;
        cin>>n>>m;
        string a, b;
        cin>>a;
        cin>>b;
        int j=0, k=0;
        for(int i=0; i<n; i++){
            int p=0;
            while(j<m){
                if(b[j]==a[i]){
                    k++;
                    p++;
                    j++;
                    break;
                }  
                
                j++;
            }
            
            if(p==0){
                break;
            }
            
            
        }
        cout<<k<<"\n";
    }
    
    
    
     
    
    return 0; 
} 
