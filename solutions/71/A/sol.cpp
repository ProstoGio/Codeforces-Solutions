#include <bits/stdc++.h>
using namespace std;

int main() {

    int n;
    cin>>n;
    string letter;
    while(n--){
    	cin>>letter;
    	int size=letter.size();
    	if(size>10){
    		cout<<letter[0]<<size-2<<letter[size-1]<<endl;
		}else{
			cout<<letter<<endl;
		}
	}
	
    

    return 0;
}