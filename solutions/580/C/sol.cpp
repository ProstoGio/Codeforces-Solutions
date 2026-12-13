#include <bits/stdc++.h>
using namespace std;
int n, m;
vector<vector<int>> g(1e5+1);
vector<int> used(1e5+1, 0);
vector<int> cat(1e5+1);
vector<int> amount(1e5+1, 0);
vector<int> leaves;
vector<int> answ(1e5+1);

void dfs(int v, int cnt, int mx){
    used[v]=1;
    int cnt2;
    if(cat[v]==0){
        amount[v]=cnt;
        cnt2=0;
    }else{
        amount[v]=cnt+cat[v];
        cnt2=amount[v];
    }

    int mx2 = max(mx, amount[v]);
    
    bool ind = false;
    for(auto i : g[v]){
        if(!used[i]){
            ind = true;
            dfs(i, cnt2, mx2);
        }
    }

    answ[v]=mx2;
    if(!ind)leaves.push_back(v);
}


int main(){
    cin>>n>>m;
    for(int i=1; i<=n; i++){
        cin>>cat[i];
    }

    for(int i=0; i<n-1; i++){
        int u, v;
        cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    dfs(1, 0, 0);
    int ans = 0;
    for(auto i : leaves){
        if(answ[i]<=m)ans++;
    }

    cout<<ans;
    cout<<"\n";
    

    return 0;
}