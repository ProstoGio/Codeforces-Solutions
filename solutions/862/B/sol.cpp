#include <bits/stdc++.h>
using namespace std;
long long n;
vector<vector<long long>> g(1e5+1);
vector<long long> used(1e5+1);
long long table[100001][3];
long long green=0, red=0;

void dfs(long long v, long long c){
    used[v]=1;
    long long child_color;
    if(c=='g'){
        child_color='r';
        green++;
        table[v][2]+=g[v].size();
    }else{
        child_color='g';
        red++;
        table[v][1]+=g[v].size();
    }

    for(auto i : g[v]){
        if(!used[i]){
            dfs(i, child_color);
        }
    }
}

int main(){
    cin>>n;
    for(int i=0; i<n-1; i++){
        long long u, v;
        cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    dfs(1, 'g');

    long long cnt=0;
    for(long long i=1; i<=n; i++){
        if(table[i][1]==0){
            if(table[i][2]!=red)cnt+=red-table[i][2];
        }else{
            if(table[i][1]!=green)cnt+=green-table[i][1];
        }
    }

    cout<<cnt/2<<"\n";

    return 0;
}