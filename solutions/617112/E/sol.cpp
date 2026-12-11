#include <bits/stdc++.h>
using namespace std;
map <pair<int,int>, int> mp;
map <pair<int,int>, int> used;
map <pair<int,int>, int> d;

void bfs(int a, int b, int c, int z){
    queue<pair<int,int>> q;
    q.push({a,b});
    used[{a,b}]=1;
    
    while(!q.empty()){
        pair<int,int> co;
        co.first=q.front().first;
        co.second=q.front().second;
        q.pop();
        
        if(co.first==c && co.second==z){
            cout<<d[{c,z}];
            exit(0);
        }
        
        if(mp[{co.first+1, co.second}]==1 && used[{co.first+1, co.second}]==0){
            used[{co.first+1,co.second}]=1;
            q.push({co.first+1, co.second});
            d[{co.first+1,co.second}]=d[{co.first,co.second}]+1;
        }
        
        if(mp[{co.first-1, co.second}]==1 && used[{co.first-1, co.second}]==0){
            used[{co.first-1,co.second}]=1;
            q.push({co.first-1, co.second});
            d[{co.first-1,co.second}]=d[{co.first,co.second}]+1;
        }
        
        if(mp[{co.first, co.second+1}]==1 && used[{co.first, co.second+1}]==0){
            used[{co.first,co.second+1}]=1;
            q.push({co.first, co.second+1});
            d[{co.first,co.second+1}]=d[{co.first,co.second}]+1;
        }
        
        if(mp[{co.first, co.second-1}]==1 && used[{co.first, co.second-1}]==0){
            used[{co.first,co.second-1}]=1;
            q.push({co.first, co.second-1});
            d[{co.first,co.second-1}]=d[{co.first,co.second}]+1;
        }
        
        if(mp[{co.first+1, co.second+1}]==1 && used[{co.first+1, co.second+1}]==0){
            used[{co.first+1,co.second+1}]=1;
            q.push({co.first+1, co.second+1});
            d[{co.first+1,co.second+1}]=d[{co.first,co.second}]+1;
        }
        
        if(mp[{co.first+1, co.second-1}]==1 && used[{co.first+1, co.second-1}]==0){
            used[{co.first+1,co.second-1}]=1;
            q.push({co.first+1, co.second-1});
            d[{co.first+1,co.second-1}]=d[{co.first,co.second}]+1;
        }
        
        if(mp[{co.first-1, co.second+1}]==1 && used[{co.first-1, co.second+1}]==0){
            used[{co.first-1,co.second+1}]=1;
            q.push({co.first-1, co.second+1});
            d[{co.first-1,co.second+1}]=d[{co.first,co.second}]+1;
        }
        
        if(mp[{co.first-1, co.second-1}]==1 && used[{co.first-1, co.second-1}]==0){
            used[{co.first-1,co.second-1}]=1;
            q.push({co.first-1, co.second-1});
            d[{co.first-1,co.second-1}]=d[{co.first,co.second}]+1;
        }
    }
    cout<<-1;
}
 
int main(){
	
	int x0, y0, x1, y1, n;
	cin>>x0>>y0>>x1>>y1;
	cin>>n;
	
	mp[{x0,y0}]=1;
	mp[{x1,y1}]=1;
	
	while(n--){
		int r, a, b;
		cin>>r>>a>>b;
		for(int i=a; i<=b; i++){
			mp[{r,i}]=1;
		}
	}
	
	bfs(x0, y0, x1, y1);

    //cout<<mp.size();
	
	
	
	return 0;
}