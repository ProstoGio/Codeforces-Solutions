#include <iostream>
using namespace std;

int b[101];


int main (){
	
	int n;
	cin>>n;
	for(int i=1; i<=n; i++){
		int j;
		cin>>j;
		b[j]++;
	}
	int max=0;
	for(int i=1; i<=100; i++){
		if(max<b[i])max=b[i];
	}
    cout<<max;
    
   
	
	return 0;
}