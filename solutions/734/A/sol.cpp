#include <bits/stdc++.h>
using namespace std;

int main() {

    int quanity, d=0, a=0;
    string DorA;
    cin>>quanity;
    cin>>DorA;
    for(int i=0; i<DorA.size(); i++){
        if(DorA[i]=='D')d++;	
	}
	if(d==quanity-d){
        cout<<"Friendship";
    }else{
        if(d>quanity-d)cout<<"Danik";
         else cout<<"Anton";
    }
    
    
    
    
    return 0;
}