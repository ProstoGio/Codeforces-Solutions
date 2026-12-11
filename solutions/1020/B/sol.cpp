#include <bits/stdc++.h>
using namespace std;
int n;
vector<vector<int>> g(1500);
vector<int> used(1500);
vector<int> ans;

void dfs(int v){
    used[v]=1;
    for(auto i : g[v]){
        if(!used[i]){
            dfs(i);
        }else{
            ans.push_back(i);
        }
    }
}

int main(){
    cin>>n;
    for(int i=1; i<=n; i++){
        int p;
        cin>>p;
        g[i].push_back(p);
    }

    for(int i=1; i<=n; i++){
        dfs(i);
        cout<<ans[0]<<" ";
        ans.clear();
        used.clear();
        used.resize(n+1, 0);
    }


    return 0;
}