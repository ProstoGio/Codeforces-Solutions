#include <bits/stdc++.h>
using namespace std;
long long n, s, Sn;
int main(){
    cin>>n>>s;
    Sn=((1+n)*n)/2;
    if(Sn<s){
        cout<<1<<"\n";
        return 0;
    }else{
        long long answer=0;
        for(long long i=n; i>=1; i--){
            if(Sn-i+1<s){
                continue;
            }else if(Sn-i+1==s){
                answer++;
                cout<<answer<<"\n";
                return 0;
            }
            
            Sn=Sn-i+1;
            answer++;
        }
    }
    
    
    
    
    return 0;
}