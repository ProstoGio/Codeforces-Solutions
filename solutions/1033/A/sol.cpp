#include <bits/stdc++.h>
#define pb push_back
using namespace std;
int n;
int ax, ay, bx, by, cx, cy;

int func1(int x){
    int y=x+ay-ax;
    return y;
}

int func2(int x){
    int y=-1*x+ay+ax;
    return y;
}

bool PosChecker(int x, int y){
    if(func1(x)==y || func2(x)==y)return true;
    return false;
    
}


int main(){
    
    cin>>n;
    cin>>ax>>ay;
    cin>>bx>>by;
    cin>>cx>>cy;
    
    if(((bx<ax && cx<ax && by<ay && cy<ay) || (bx>ax && cx>ax && by<ay && cy<ay) || (bx<ax && cx<ax && by>ay && cy>ay) || (bx>ax && cx>ax && by>ay && cy>ay)) && !PosChecker(cx, cy)){
        cout<<"YES"<<"\n";        
    }else{
        cout<<"NO"<<"\n";
    }
    
    
    
    
    return 0;
}