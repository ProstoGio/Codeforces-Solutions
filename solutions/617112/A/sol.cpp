#include <bits/stdc++.h>
using namespace std;
int var;

int main() {

	int t;
	cin>>t;
	while(t--) {
		int n;
		cin>>n;
		string s1, s2;
		cin>>s1;
		cin>>s2;
		
		for(int i=0; i<n; i++){
		    if(s1[i]==s2[i] && s1[i]=='1'){
		        cout<<"NO"<<endl;
		        goto endloop;
		    }
		}
    
        cout<<"YES"<<endl;
        
        endloop:
        var=1;
        
	}



	return 0;
}