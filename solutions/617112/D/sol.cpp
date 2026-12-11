#include <bits/stdc++.h>
using namespace std;
vector <int> g[100];
int used[100];
bool ind=false;

void dfs(int v, int u){
    used[v]=1;
    if(v==u)ind=true;
    for(auto x : g[v]){
        if(used[x]==0){
            dfs(x, u);
        }
    }
}

int main(){
    
    vector<pair<int,int>> intervals;
    int n;
    cin>>n;
    int x, a, b;
    cin>>x>>a>>b;
    intervals.push_back({a, b});

    int cnt=0;
    for(int i=1; i<n; i++){
        int y, c, d;
        cin>>y>>c>>d;
        
		if(y==1){
            for(int j=0; j<intervals.size(); j++){
            	if(c>intervals[j].first && c<intervals[j].second || d>intervals[j].first && d<intervals[j].second){
            		g[intervals.size()].push_back(j);
				}
				if(intervals[j].first>c && intervals[j].first<d || intervals[j].second>c && intervals[j].second<d){
					g[j].push_back(intervals.size());
				}
			}
			intervals.push_back({c, d});
        }else if(y==2){
            dfs(c-1, d-1);
            if(ind==true){
                cout<<"YES"<<endl;
                ind=false;
                for(int k=0; k<100; k++){
                    used[k]=0;
                }
            }else if(ind==false){
                cout<<"NO"<<endl;
                for(int k=0; k<100; k++){
                    used[k]=0;
                }
            }
            cnt++;
        }
    }
    
//    cout<<endl;
//    cout<<endl;
//    for(int i=0; i<intervals.size(); i++){
//        cout<<i<<"-> ";
//        for(int j=0; j<g[i].size(); j++){
//            cout<<g[i][j]<<" ";
//        }
//        cout<<endl;
//    }
    
    
    
    
    return 0;
}
