#include <bits/stdc++.h>

using namespace std;

int main() {
    int t;
    cin>>t;

    while(t--){
        int n;
        cin>>n;

        int a[n];
        long long sum=0;

        for(int i=0; i<n; i++){
            cin>>a[i];
            sum+=a[i];
        }

        int moves=0;
        if(sum%3==0)goto End;

        for(int i=0; i<n; i++){
            for(int j=0; j<n; j++){
                if((sum-a[j])%3==0){
                    sum-=a[j];
                    a[j]=0;
                    moves++;
                    goto End;
                }
            }
            a[i]++;
            sum++;
            moves++;
            if(sum%3==0)goto End;
        }

        End:cout<<moves<<endl;
    }


    return 0;
}