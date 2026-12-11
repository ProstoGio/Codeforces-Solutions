#include <bits/stdc++.h>
using namespace std;
int n, m, s;
vector<vector<int>> g(50000);
vector<int> used(50000);
vector<int> t_out;

void dfs(int v){
    used[v]=1;
    for(auto x : g[v]){
        if(!used[x]){
            dfs(x);
        }
    }
    t_out.push_back(v);
    
}

void dfs2(int v){
    used[v]=1;
    for(auto x : g[v]){
        if(!used[x]){
            dfs2(x);
        }
    }
}

int main(){
    ios_base::sync_with_stdio(0); cin.tie(0);
    cin>>n>>m>>s;
    for(int i=0; i<m; i++){int u, v; cin>>u>>v; g[u].push_back(v);}
    
    int answer=0;
    dfs(s);
    for(int i=0; i<n; i++){
        if(!used[i]){
            dfs(i);
        }
    }
    used.clear();
    used.resize(50000, 0);
    reverse(t_out.begin(), t_out.end());
    dfs2(s);
    for(int i=0; i<t_out.size(); i++){
        if(!used[t_out[i]]){
            answer++;
            dfs2(t_out[i]);
        }
    }
    
    
    
    cout<<answer<<"\n";
    
    return 0;
}