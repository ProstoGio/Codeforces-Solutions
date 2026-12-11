#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin>>t;
    while(t--){
        string s;
        int n;
        cin>>n;
        cin>>s;
        int cnt1=0, cnt2=0;
        for(int i=0; i<s.size(); i++){
            if(s[i]=='(')cnt1++;
                else cnt2++;
        }
        if(cnt1!=cnt2){
            cout<<"NO\n";
        }else{
            cout<<"YES\n";
        }
    }

    return 0;
}