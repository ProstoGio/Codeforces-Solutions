#include <bits/stdc++.h>
using namespace std;

int main (){
	
	int t;
    cin>>t;
    while(t--){
        long long num; 
		cin>>num;
		long long sum=num;
		for(long long i=num; i>1; i=i/2){
			sum+=i/2;
		}
		cout<<sum<<endl;
	}
	
	
	return 0;
}