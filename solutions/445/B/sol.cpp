#include <bits/stdc++.h>
using namespace std;
int n, m;
vector<int> p(100);
vector<int> siz(100);

void make_set(int v){
    p[v]=v;
    siz[v]=1;
}

int find_set(int v){
    if(p[v]==v){
        return v;
    }
    return p[v]=find_set(p[v]);
}

void union_set(int a, int b){
    a=find_set(a);
    b=find_set(b);
    if(a!=b){
        if(siz[a]<siz[b])swap(a,b);
        p[b]=a;
        siz[a]+=siz[b];
    }
}

int main(){
    cin>>n>>m;
    for(int i=1; i<=n; i++)make_set(i);
    for(int i=0; i<m; i++){
        int u, v;
        cin>>u>>v;
        union_set(u, v);
    }

    vector<int> leaders;
    for(int i=1; i<=n; i++){
        if(p[i]==i)leaders.push_back(i);
    }

    long long ans=1;
    for(int i=0; i<leaders.size(); i++){
        ans*=pow(2, siz[leaders[i]]-1);
    }

    cout<<ans<<"\n";

    return 0;
}