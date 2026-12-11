#include <bits/stdc++.h>
using namespace std;
int var;

int main() {

	int t;
	cin>>t;
	while(t--){
		char a[50][50];
		int n;
		cin>>n;
		for(int i=0; i<n; i++){
		    for(int j=0; j<n; j++){
		        cin>>a[i][j];
		    }
		}
		
// 		for(int i=0; i<n; i++){
// 		    for(int j=0; j<n; j++){
// 		        cout<<a[i][j];
// 		    }
// 		    cout<<endl;
// 		}
// 		cout<<endl;
		for(int i=0; i<n-1; i++){
		    for(int j=0; j<n-1; j++){
		        
		      //  cout<<a[i][j]<<" "<<a[i+1][j]<<" "<<a[i][j+1]<<endl;
		        
		        if(a[i][j]=='1'){
		            if(a[i+1][j]=='0' && a[i][j+1]=='0'){
		                cout<<"NO"<<endl;
		                goto endloop;
		            }
		        }
		    }
		}
		
		cout<<"YES "<<endl;
		
		endloop:
		var=1;
		
	}


	return 0;
}