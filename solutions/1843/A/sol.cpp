#include <bits/stdc++.h>
using namespace std;

int main (){
	
	int t;
	cin>>t;
	while(t--){
		int n, sum=0;
		cin>>n;
		int a[n];
		for(int i=0; i<n; i++){
			cin>>a[i];
		}
		sort(a, a+n);
		int mn=0, mx=n-1;
		for(int i=0; i<mx; i++){
			sum+=a[mx]-a[mn];
			mx--;
			mn++;
		}
		cout<<sum<<endl;
	}
	
	
	
	return 0;
}