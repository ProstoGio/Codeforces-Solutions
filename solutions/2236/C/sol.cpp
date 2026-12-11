#include <bits/stdc++.h>
#define ff first
#define ss second
#define pb push_back
using namespace std;

int main() {
	int t;
	cin>>t;
	while(t--) {
		int a, b, x;
		cin>>a>>b>>x;
		vector<int> a1;
		vector<int> b1;
		a1.pb(a);
		b1.pb(b);
		while(true) {
			if(a==0) {
				break;
			} else {
				a/=x;
				a1.pb(a);
			}
		}
		while(true) {
			if(b==0) {
				break;
			} else {
				b/=x;
				b1.pb(b);
			}
		}
		
		
        
		int answer=INT_MAX;
		for(int i=0; i<a1.size(); i++) {
			for(int j=0; j<b1.size(); j++) {
				answer=min(answer, i+j+abs(a1[i]-b1[j]));
			}
		}
		cout<<answer<<"\n";
	}

	return 0;
}