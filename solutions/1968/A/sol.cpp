#include <bits/stdc++.h> 
using namespace std; 
  
int gcd(int a, int b) { 
    int result=min(a, b); 
    while(result>0) { 
        if (a%result==0 && b%result==0) { 
            break; 
        } 
        result--; 
    } 
  
    return result; 
} 
  
int main() {
    
    int t, x;
    cin>>t;
    int a[t], k=0;
    for(int j=0; j<t; j++){
        cin>>x;
        int y;
        y=x-1;
        a[k]=y;
        
        k++;
    }
    
    for(int i=0; i<t; i++){
        cout<<a[i]<<endl;
    }
    
    
     
    
    return 0; 
} 