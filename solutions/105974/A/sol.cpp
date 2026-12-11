#include <bits/stdc++.h>
using namespace std;
int n;

vector<long long> basis;

void add(long long x){
    for(long long i=0; i<basis.size(); i++){
        x=min(x, x^basis[i]);
    }

    if(x!=0)basis.push_back(x);

}

int main(){

    cin>>n;
    vector<long long> a(n);
    for(long long i=0; i<n; i++){
        cin>>a[i];
        add(a[i]);
    }

    long long bs=basis.size();
    long long ans=1;
    while(bs--){
        ans*=2;
    }

    cout<<ans;





    return 0;
}
