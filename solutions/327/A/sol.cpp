#include <bits/stdc++.h>
using namespace std;
int n;
vector<int> a;

int main(){

    int n;
    cin>>n;
    a.resize(n);
    for(int i=0; i<n; i++)cin>>a[i];

    int mx=-1;
    for(int i=0; i<n; i++){
        for(int j=i; j<n; j++){
            vector<int> v=a;
            for(int t=i; t<=j; t++){
                v[t]=1-v[t];
            }

            int cnt=0;
            for(int t=0; t<n; t++){
                cnt+=(v[t]==1 ? 1 : 0);
            }

            if(mx<cnt)mx=cnt;
        }
    }

    cout<<mx<<endl;





    return 0;
}


