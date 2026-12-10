#include <bits/stdc++.h>
using namespace std;
int t;
vector<int> a(5*1e3+5);
vector<int> used(5*1e3+5);
map<int, vector<int>> m;
map<int, int> m2;
set<int> gangs;
vector<int> path;
int k=0;

void reset(){
    a.clear();
    a.resize(5*1e3+5);
    used.clear();
    used.resize(5*1e3+5);
    m.clear();
    m2.clear();
    gangs.clear();
    path.clear();
    k=0;
}

void dfs(int v, int g){
    used[v]=1;
    path.push_back(v);
    int i=0;
    bool ind = false;

    auto it = gangs.find(g);
    it++;
    while(it!=gangs.end()){
        int newGang = *it;
        if(m[newGang].size()-1>=k && g!=newGang){
            int u = m[newGang][k];
            dfs(u, newGang);
            ind = true;
            break;
        }
        it++;
    }
    if(!ind){
        k++;
        auto it2 = gangs.begin();
        while(it2!=gangs.end()){
            int newGang = *it2;
            if(m[newGang].size()-1>=k && g!=newGang){
                int u = m[newGang][k];
                dfs(u, newGang);
                break;
            }
            it2++;
        }
    }
}

int main(){
    cin>>t;
    while(t--){
        int n;
        cin>>n;
        for(int i=1; i<=n; i++){
            cin>>a[i];
            m2[i]=a[i];
            gangs.insert(a[i]);
            m[a[i]].push_back(i);
        }
        if(gangs.size()==1){
            cout<<"NO\n";
            reset();
            continue;
        }

        // for(auto i : gangs){
        //     cout<<i<<". ";
        //     for(auto j : m[i]){
        //         cout<<j<<" ";
        //     }
        //     cout<<"\n";
        // }

        int g1 = *(gangs.begin());
        int u1 = m[g1][0];
        
        dfs(u1, g1);

        cout<<"YES\n";
        for(int i=0; i<path.size()-1; i++){
            cout<<path[i]<<" "<<path[i+1]<<"\n";
        }

        for(int i=1; i<=n; i++){
            if(!used[i]){
                auto it=gangs.find(m2[i]);
                auto it1=gangs.find(m2[i]);
                auto it2=gangs.find(m2[i]);
                auto next=++it1;
                if(next!=gangs.end()){
                    cout<<i<<" "<<m[*next][0]<<"\n";
                }else if(it!=gangs.begin()){
                    auto prev=--it2;
                    cout<<i<<" "<<m[*prev][0]<<"\n";
                }
            }
        }

        reset();
    }


    return 0;
}