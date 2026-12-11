#include <bits/stdc++.h>
using namespace std;

int main(){
    
    int t;
    cin>>t;
    while(t--){
        int s;
        cin>>s;
        int sum=0;
        while(s!=0){
            int rem=s/10;
            if(rem==0){
                sum+=s;
                s-=s;
            }else{
                sum+=rem*10;
                s=s-rem*10+rem;  
            }
        }
        
        cout<<sum<<endl;
        
        
    }
    
    
    return 0;
}