#include <bits/stdc++.h>
using namespace std;
int n;
vector<vector<int>> g(1e4+4);
vector<int> used(1e4+4, 0);
vector<int> c(1e4+4);
vector<int> col(1e4+4, 0);
vector<int> par(1e4+4, 0);

void dfs(int v, int color){
    used[v]=1;
    col[v]=color;
    for(auto i : g[v]){
        if(!used[i] && par[v]!=i){
            dfs(i, color);
        }
    }
}

int main(){
    cin>>n;
    for(int i=2; i<=n; i++){
        int p;
        cin>>p;
        g[i].push_back(p);
        g[p].push_back(i);
        par[i]=p;
    }
    par[1]=1;
    for(int i=1; i<=n; i++){
        cin>>c[i];
    }
    
    int cnt = 0;
    for(int i=1; i<=n; i++){
        if(col[i]!=c[i]){
            dfs(i, c[i]);
            cnt++;
            used.clear();
            used.resize(1e4+4, 0);
        }
    }
    cout<<cnt;
    cout<<"\n";


    return 0;
}