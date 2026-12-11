#include <bits/stdc++.h>
using namespace std;
long long n;
long long g[2][100000];
long long dp[2][100000];

int main(){

    cin>>n;
    for(long long i=0; i<2; i++){
        for(long long j=0; j<n; j++){
            cin>>g[i][j];
        }
    }

    dp[0][0]=g[0][0];
    dp[1][0]=g[1][0];

    long long mxF=dp[0][0];
    long long mxS=dp[1][0];



    for(long long i=1; i<n; i++){
        dp[0][i]=mxS+g[0][i];
        dp[1][i]=mxF+g[1][i];

        mxF=max(mxF, dp[0][i]);
        mxS=max(mxS, dp[1][i]);
    }

    long long mx=max(mxF, mxS);

    cout<<mx<<endl;








    return 0;
}


