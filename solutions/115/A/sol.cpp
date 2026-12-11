#include <bits/stdc++.h>
using namespace std;
int n;
vector<vector<int>> g(2005);
vector<int> used(2005);
int cnt=0;

void dfs(int v){
    used[v]=1;
    cnt++;
    for(auto i : g[v]){
        if(!used[i]){
            dfs(i);
        }
    }
}


int main(){
    cin>>n;
    for(int i=1; i<=n; i++){
        int p;
        cin>>p;
        if(p!=-1){
            g[i].push_back(p);
        }
    }
    int mx=0;
    for(int i=1; i<=n; i++){
        dfs(i);
        mx=max(mx, cnt);
        cnt=0;
        used.clear();
        used.resize(n+1, 0);
    }

    // for(int i=1; i<=n; i++){
    //     cout<<i<<". ";
    //     for(int j=0; j<g[i].size(); j++){
    //         cout<<g[i][j]<<" ";
    //     }
    //     cout<<"\n";
    // }

    cout<<mx;
    cout<<"\n";

    return 0;
}