#include <bits/stdc++.h>
using namespace std;
int n, m;
vector<int> p(150);
vector<int> siz(150);
map<int, int> mp;

void make_set(int v){
    p[v]=v;
    siz[v]=1;
}

int find_set(int v){
    if(p[v]==v){
        return v;
    }
    return p[v]=find_set(p[v]);
}

void union_set(int a, int b){
    a=find_set(a);
    b=find_set(b);
    if(a!=b){
        if(siz[a]<siz[b])swap(a, b);
        p[b]=a;
        siz[a]+=siz[b];
    }
}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cin>>n>>m;
    for(int i=1; i<=n; i++)make_set(i);
    int fls = 0;
    for(int i=1; i<=n; i++){
        int k;
        cin>>k;
        if(k==0)fls++;
        while(k--){
            int v;
            cin>>v;
            // cout<<i<<" -> "<<v<<" ";
        
            
            if(mp.find(v)==mp.end()){
                mp[v]=i;
                // cout<<"NULL, new val = "<<mp[v];
            }else{
                union_set(mp[v], i);
                mp[v]=i;
                // cout<<mp[v];
            }
            // cout<<"\n";
        }
    }

    int cnt=0;
    for(int i=1; i<=n; i++){
        if(i==p[i])cnt++;
    }

    // for(int i=1; i<=n; i++){
    //     cout<<i<<" "<<p[i]<<"\n";
    // }
    if(fls==n)cout<<cnt;
        else cout<<cnt-1;
    cout<<"\n";

    



    return 0;
}