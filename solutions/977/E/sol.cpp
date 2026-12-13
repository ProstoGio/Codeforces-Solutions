#include <bits/stdc++.h>
using namespace std;
int n, m;
vector<vector<int>> g(2*1e5+2);
vector<int> used(2*1e5+2);
bool isCycle = true;

void dfs(int v){
    used[v]=1;
    if(g[v].size()!=2)isCycle=false;
    for(auto i : g[v]){
        if(!used[i]){
            dfs(i);
        }
    }
}

int main(){

    cin>>n>>m;
    for(int i=0; i<m; i++){
        int u, v;
        cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    int ans=0;
    for(int i=1; i<=n; i++){
        if(!used[i]){
            dfs(i);
            if(isCycle)ans++;

            isCycle=true;
        }
    }

    cout<<ans;
    cout<<"\n";


    return 0;
}