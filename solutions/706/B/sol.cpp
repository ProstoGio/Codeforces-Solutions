#include <bits/stdc++.h>
using namespace std;

int main(){
    int n, q;
    cin>>n;
    vector<int> x(n);
    for(int i=0; i<n; i++)cin>>x[i];
    cin>>q;
    vector<int> m(q);
    for(int i=0; i<q; i++)cin>>m[i];
    
    sort(x.begin(), x.end());
    // for(auto i : x){
    //     cout<<i<<" ";
    // }cout<<"\n";
    
    for(int i=0; i<q; i++){
        int cash=m[i];
        int l=0, r=n;
        while(l<r){
            int mid=(l+r)/2;
            if(x[mid]<=cash)l=mid+1;
                else r=mid;
        }
        cout<<l<<"\n";
    }
    
    
    return 0;
}