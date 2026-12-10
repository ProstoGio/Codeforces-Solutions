#include <bits/stdc++.h>
using namespace std;
int t;
vector<vector<int>> g(4*1e3+4);
vector<int> used(4*1e3+4);
vector<pair<int, int>> dp(4*1e3+4, {0,0}); 

void reset(){
    g.clear();
    g.resize(4*1e3+4);
    used.clear();
    used.resize(4*1e3+4);
    dp.clear();
    dp.resize(4*1e3+4, {0, 0});
}


void dfs(int v, string s){
    // cout<<"in: "<<v<<" { b = "<<dp[v].first<<", w = "<<dp[v].second<<" }\n";
    used[v]=1;
    
    
    for(auto i : g[v]){
        if(!used[i]){
            dfs(i, s);
            dp[v].first+=dp[i].first;
            dp[v].second+=dp[i].second;
        }

    }

    if(s[v-1]=='B')dp[v].first++;
        else dp[v].second++;

    // cout<<"back: "<<v<<" { b = "<<dp[v].first<<", w = "<<dp[v].second<<" }\n";
}

int main(){
    cin>>t;
    while(t--){
        int n;
        cin>>n;
        string s;
        for(int i=2; i<=n; i++){
            int a;
            cin>>a;
            g[i].push_back(a);
            g[a].push_back(i);
        }
        cin>>s;
        dfs(1, s);

        int ans=0;
        for(int i=1; i<=n; i++){
            if(dp[i].first==dp[i].second && dp[i].first!=0)ans++;
        }

        cout<<ans;
        cout<<"\n";

        reset();
    }


    return 0;
}