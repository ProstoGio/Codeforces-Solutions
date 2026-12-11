#include <bits/stdc++.h>
using namespace std;



void calc(){
	int a, b, c, d;
	cin>>a>>b>>c>>d;
	int x, y, z;
	x=a+b;
	y=c-b;
	z=d-c;
		
	int x1=0, y1=0, z1=0;
	if(a+b==x)x1++;
    if(c-b==x)x1++;
	if(d-c==x)x1++;
	
	if(a+b==y)y1++;
    if(c-b==y)y1++;
	if(d-c==y)y1++;
	
	if(a+b==z)z1++;
    if(c-b==z)z1++;
	if(d-c==z)z1++;
	//cout<<x1<<" "<<y1<<" "<<z1<<endl;
	cout<<max({x1, y1, z1})<<endl;
}


int main() {
	
	int t;
	cin>>t;
	while(t--){
		calc();
	}


    return 0;
}