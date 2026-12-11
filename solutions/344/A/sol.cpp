#include <bits/stdc++.h>
using namespace std;

int main() {

    int n, quanity_of_groups=0;
    cin>>n;
    int a[n];
    for(int i=0; i<n; i++){
    	cin>>a[i];
	}
	for(int i=0; i<n; i++){
		if(a[i]!=a[i+1])quanity_of_groups++;
	}
	cout<<quanity_of_groups;
     
    
    
    return 0;
}
