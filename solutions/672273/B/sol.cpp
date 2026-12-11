#include <bits/stdc++.h>
using namespace std;
long long l, r, n;
vector<long long> a;
int main(){
    ios_base::sync_with_stdio(0); cin.tie(0);
    cin>>l>>r;
    cin>>n;
    for(long long i=0; i<n; i++){long long num; cin>>num; a.push_back(num);}
    long long answer=0;
    long long stp=l;
    for(long long i=0; i<n; i++){
        long long dist=a[i]-stp;
        answer+=dist/2;
        answer++;
        stp=a[i]+1;
    }
    stp--;
    long long dist=r-stp;
    answer+=dist/2;
    
    cout<<answer<<"\n";
    
    
    
    
    return 0;
}