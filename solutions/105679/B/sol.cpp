#include <bits/stdc++.h>
using namespace std;

int main(){
    int c1, c2, c3, c4, c5; // omg c2 <3
    cin>>c1>>c2>>c3>>c4>>c5;
    int frow=0, r=0;
    if(c1>0)frow++;
    if(c2>0)frow++;
    if(c3>0)frow++;
    if(c4>0)frow++;
    if(c5>0)frow++;
    r=5-c1-c2-c3-c4-c5;
    if(frow+r==5 || frow==1){
        cout<<"op";
        return 0;
    }else if(frow+r==4 || frow==2){
        cout<<"add oil";
        return 0;
    }
    
    cout<<"gg";
    
    return 0;
}