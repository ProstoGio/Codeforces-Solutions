#include <bits/stdc++.h>
using namespace std;

int main () {
	
	int n;
	cin>>n;
	string k[n];
	for(int i=0; i<n; i++){
		int a[3];
		for(int j=0; j<3; j++){
			cin>>a[j];
		}
		sort(a, a+3);
		if(a[1]+a[2]>=10)k[i]="YES";
			else k[i]="NO";
	}
	for(int i=0; i<n; i++){
		cout<<k[i]<<endl;
	}
	
	
	
	return 0;
}