#include <bits/stdc++.h>
using namespace std;
long long n, m, k, ans;

int main(){
	
	cin>>n>>m>>k;
	long long l=1;
	long long r=m;
	while(l<=r){
		long long x=(l+r)/2; // amount we give to frodo
		long long y1=k-1, y2=n-k; // amount of hobits one one side and another
		long long p1, p2; // amount of pillows will be on one side and another
		
		if(y1>x-1){
			p1=((x-1)*x)/2+y1-x+1;
		}else{
			p1=(((2*x)-1-y1)*y1)/2;
		}
		
		if(y2>x-1){
			p2=((x-1)*x)/2+y2-x+1;
		}else{
			p2=(((2*x)-1-y2)*y2)/2;
		}
		
		long long sum=p1+p2+x;
		if(sum<=m){
			ans=x;
			l=x+1;
		}else{
		    r=x-1;
		}
		
	}
	
	cout<<ans<<endl;
	
	
	
	return 0;
}