#include <bits/stdc++.h>
using namespace std;
string s;
int answer;
int main(){
    cin>>s;
    set<string> st;
    int sz=st.size();
    for(int i=1; i<s.size(); i=i+2){
        string sng="";
        sng+=s[i-1];
        sng+=+s[i];
        st.insert(sng);
        if(sz!=st.size()){
            answer++;
            sz=st.size();
        }
    }
    cout<<answer<<"\n";
    
    
    
    return 0;
}