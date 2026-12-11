#include <bits/stdc++.h>
using namespace std;

int main(){
    
    int t;
    cin>>t;
    while(t--){
        int a, b;
        cin>>a>>b;
        int ans=0;
        // a -> b
        // you can add kenti
        // you can subtract luwi
        if(a-b>0){
            //we gotta subtract
            int diff=a-b;
            if(diff%2==0){
                a-=diff;
                ans++;
            }else{
                a=a-(diff+1)+1;
                ans+=2;
            }
        }else if(a-b<0){
            //we gotta add
            int diff=abs(a-b);
            if(diff%2==0){
                a=a+(diff+3)-3;
                ans+=2;
            }else{
                a+=diff;
                ans++;
            }
        }
        
        cout<<ans<<endl;
    }
    
    
    
    return 0;
}