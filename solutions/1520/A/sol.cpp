#include <bits/stdc++.h>
using namespace std;
int d[26];
int main (){
	
	int t;
	cin>>t;
	while(t--){
		int n;
		cin>>n;
		string s, ans="YES"; 
		cin>>s;
		int j=s[0]-'A'; 
		d[j]=1;
		for(int k=1; k<n; k++){
			if(s[k]!=s[k-1]){
				j=s[k-1]-'A';
				d[j]=2;
				j=s[k]-'A';
				if(d[j]==2)ans="NO";
				 else d[j]=1;
			}
		}
		cout<<ans<<endl;
		for(int k=0; k<26; k++)d[k]=0;
	}
	
	
	return 0;
}