#include <bits/stdc++.h>
using namespace std;

int main() {

    int number, subtract_quanity;
    cin>>number>>subtract_quanity;
    for(int i=0; i<subtract_quanity; i++){
    	if(number%10==0){
    		number=number/10;
		}else{
			number-=1;
		}
	}
	cout<<number;
     
    
    
    return 0;
}
