#include <bits/stdc++.h>
#define pb push_back
using namespace std;
int n;
vector<long long> p(200001);
vector<long long> sum(200001);
vector<long long> a(200001);
vector<long long> b(200001);
vector<long long> c(200001, -1);
vector<long long> ans;
long long mx=0;

long long find_set(long long v){
    if(p[v]==v)return v;
    return p[v]=find_set(p[v]);
}

void union_set(long long a, long long b){
    a=find_set(a);
    b=find_set(b);
    if(a!=b){
        p[b]=a;
        sum[a]+=sum[b];
        mx=max(sum[a], mx);
    }
}

int main(){
    
    cin>>n;
    for(long long i=1; i<=n; i++)p[i]=i;
    for(long long i=1; i<=n; i++){
        cin>>a[i];
    }
    for(int i=1; i<=n; i++){
        cin>>b[i];
    }
    
    ans.pb(0);
    for(long long i=n; i>=1; i--){
        c[b[i]]=a[b[i]];
        sum[b[i]]=a[b[i]];
        mx=max(sum[b[i]], mx);
        
        if(b[i]>1 && c[b[i]-1]!=-1)union_set(b[i]-1, b[i]);
        if(b[i]<n && c[b[i]+1]!=-1)union_set(b[i]+1, b[i]);
            
        ans.pb(mx);
        
    }

    
    
    reverse(ans.begin(), ans.end());
    for(int i=1; i<=n; i++){
        cout<<ans[i]<<endl;
    }
    
    
    
    
    
    
    return 0;
}