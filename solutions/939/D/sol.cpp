#include <bits/stdc++.h>
using namespace std;
int n;
string s1, s2;
vector<char> p(150);
vector<int> siz(150);
vector<pair<char,char>> ans;

void make_set(char v){
    p[v]=v;
    siz[v]=1;
}

char find_set(char v){
    if(v==p[v]){
        return v;
    }
    return p[v]=find_set(p[v]);
}

void union_set(char a, char b){
    a=find_set(a);
    b=find_set(b);
    if(a!=b){
        if(siz[a]<siz[b])swap(a, b);
        p[b]=a;
        siz[a]+=siz[b];
        pair<char, char> spell;
        spell={a, b};
        ans.push_back(spell);
    }
}

int main(){
    cin>>n;
    cin>>s1>>s2;
    for(char i='a'; i<='z'; i++){
        make_set(i);
    }
 
    for(int i=0; i<n; i++){
        union_set(s1[i], s2[i]);
    }

    cout<<ans.size()<<"\n";
    for(int i=0; i<ans.size(); i++){
        cout<<ans[i].first<<" "<<ans[i].second<<"\n";
    }



    return 0;
}