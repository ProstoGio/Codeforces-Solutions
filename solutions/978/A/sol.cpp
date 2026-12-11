#include <bits/stdc++.h>
using namespace std;

int main() {

    int n;
    cin >> n;
    vector <int> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    
    vector <int> b;
    b.push_back(a[n-1]);
    for (int i = n-2; i >= 0; i--) {
        int ind = 0;
        for (int j = 0; j < b.size(); j++) {
            if (b[j] == a[i])ind = 1;
        }
        if (!ind) {
            b.push_back(a[i]);
        }
    }

    reverse(b.begin(), b.end());

    cout << b.size() << endl;
    for (int i = 0; i < b.size(); i++) {
        cout << b[i] << " ";
    }






    return 0;
}