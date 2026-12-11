#include <bits/stdc++.h>
using namespace std;


int main() {

	int t;
	cin>>t;
	while(t--){
		int n;
		cin>>n;
		vector <int> a(n);
		for(int i=0; i<n; i++){
		    cin>>a[i];
		}
		
		int mn=INT_MAX;
		for(int i=0; i<n; i++){
		    for(int j=0; j<n; j++){
		        if(abs(a[i]-a[j])<mn && i!=j){
		            mn=abs(a[i]-a[j]);
		        }
		    }
		}
		cout<<mn<<endl;
		
	}


	return 0;
}