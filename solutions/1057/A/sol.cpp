#include <bits/stdc++.h>
using namespace std;
int n;
vector<vector<int>> g(2*1e5+2);
vector<int> used(2*1e5+2);
vector<int> parent(2*1e5+2);

void dfs(int v, int p){
    used[v]=1;
    parent[v]=p;
    for(auto i : g[v]){
        if(!used[i]){
            dfs(i, v);
        }
    }
}

int main(){
    cin>>n;
    for(int i=2; i<=n; i++){
        int p;
        cin>>p;
        g[i].push_back(p);
    }

    dfs(n, n);
    
    int u = 1;
    while(u!=n){
        cout<<u<<" ";
        u=parent[u];
    }
    cout<<u;
           
    cout<<"\n";
    return 0;
}