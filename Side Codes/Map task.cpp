#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin>>n;

    vector<string> a(n);
    for(int i=0; i<n; i++)
    {
        cin>>a[i];
    }

    map<string, int> k;
    for(int i=0; i<n; i++)
    {
        k[a[i]]++;
    }

    for (auto& [word, c] : k) {
        cout << word << " " << c << "\n";
    }

    return 0;
}