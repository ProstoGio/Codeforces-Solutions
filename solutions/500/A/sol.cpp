#include <bits/stdc++.h>
using namespace std;
int n, t;
vector<vector<int>> g(3*1e4+3);
vector<int> used(3*1e4+3);

void dfs(int v){
    used[v]=1;
    for(auto i : g[v]){
        if(!used[i]){
            dfs(i);
        }
    }
}

int main(){
    cin>>n>>t;
    for(int i=1; i<=n-1; i++){
        int a;
        cin>>a;
        g[i].push_back(i+a);
    }

    dfs(1);
    if(!used[t]){
        cout<<"NO";
    }else{
        cout<<"YES";
    }

    cout<<"\n";
    return 0;
}