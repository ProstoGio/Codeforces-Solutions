#include <bits/stdc++.h>
using namespace std;
int n, m;
vector<vector<int>> g(1e5+1);
vector<int> used(1e5+1);
vector<int> c(1e5+1);
long long mn = 1e9+1;

void dfs(int v){
    used[v]=1;
    mn=min(1LL*mn, 1LL*c[v]);
    for(auto i : g[v]){
        if(!used[i]){
            dfs(i);
        }
    }
}


int main(){
    cin>>n>>m;
    for(int i=1; i<=n; i++){
        cin>>c[i];
    }
    for(int i=0; i<m; i++){
        int u, v;
        cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    long long cost = 0;
    for(int i=1; i<=n; i++){
        if(!used[i]){
            dfs(i);
            cost+=mn;
            mn=1e9+1;
        }
    }

    cout<<cost<<"\n";

    

    return 0;
}