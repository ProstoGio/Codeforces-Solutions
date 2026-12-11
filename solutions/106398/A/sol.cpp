#include <bits/stdc++.h>
using namespace std;
int a, b;
int mx=0;
int main(){
    cin>>a>>b;
    for(int i=2; i<=1000; i=i+2){
        if((i*i)/2<=a && (i*i)/2<=b){
            mx=i;
        }
    }
    cout<<mx<<"\n";
    
    
    
    return 0;
}