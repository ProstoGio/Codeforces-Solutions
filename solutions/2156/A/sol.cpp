#include <bits/stdc++.h>
using namespace std;
// So if we have 5, we would divide it in m1=1, m2=1, m3=3;
// hao would eat 1, alex would eat 1 and save 3 for tmr which will be divided like m1=1, m2=1, m3=1;
// hao would eat 1 again, alex 1 again. last 1 will be saved for tmr and alex would eat it
// hao has eaten 2, alex has eaten 3.

// so we have to make sure to save as much as possible, so two small pieces and one big.

// if we have 4, then we divide it like m1=1, m2=1, m3=2;
// hao would eat 1, alex would eat 1;
// then next day alex would eat 2.
// hao has eaten 1, alex has eaten 3.

// what if we have 6 pieces; what if we divide it in m1=1, m2=1, m3=4;
// hao and alex both would eat 1. saving 4 for tmr;
// then 4 will be divided like: m1=1, m2=1, m3=2;
// hao and alex would eat 1 again and last 2 will be eaten by alex tmr;
// hao has eaten 2, alex has eaten 4, but is that best answer?

// what if we would divide it into m1=1, m2=2, m3=3;
// hao would eat 1 and alex would eat 2.
// then 3 will be divided like m1=1, m2=1, m3=1;
// and still, we get the same answer. So i guess it was the best answer we could get.

// m=n
// if(m>=3) then we seperate it as m1=1, m2=1, and m3 equals to m-m1-m2;
// then least if these will be added to hao, and the second least to alex;
// then m=m3. if(m<=2) then we add up it fully to alex and print answers. 
// we also continue this until m does not equal 0;

// alr lets prove my theory; lets say we got 8 pieces;
// acording to my theory we divide it into m1=1, m2=1 and m3=6;
// hao=1, alex=1;
// then we divide 6 into m1=1, m2=1, m3=4;
// hao=2, alex=2;
// then we divide 4 into m1=1, m2=1, m3=2;
// hao=3, alex=3;
// hao=3, alex=5;
// yep its alright!

int main(){
    
    int t;
    cin>>t;
    while(t--){
        int n;
        cin>>n;
        int Hao=0, Alex=0;
        int m=n;
        int m1=0, m2=0, m3=0;
        while(m!=0){
            int m1, m2, m3;
            if(m>=3){
                m1=1;
                m2=1;
                m3=m-m1-m2;
                Hao+=m1;
                Alex+=m2;
                m=m3;
            }else if(m<=2){
                Alex+=m;
                break;
            }
        }
        
        cout<<Hao<<endl;
    }
    
    
    
    return 0;
}