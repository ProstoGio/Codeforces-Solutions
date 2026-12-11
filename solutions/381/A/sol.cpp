#include <bits/stdc++.h>
using namespace std;
 
int main () {
	
	int n;
	cin>>n;
	int a[n], s=0, d=0;
	for(int i=0; i<n; i++){
		cin>>a[i];
	}
	
	int j=0, k=n-1;
	for(int m=0; m<n; m++){
		if(m%2==0){
			if(a[j]>a[k]){
				s+=a[j];
				j++;
			}
			else{
				s+=a[k];
				k--;
			}
		}
		
		
		if(m%2!=0){
			if(a[j]>a[k]){
				d+=a[j];
				j++;
			}
			else{
				d+=a[k];
				k--;
			}
		}
		
		
	}
	cout<<s<<" "<<d;
	
	
	
	return 0;
}