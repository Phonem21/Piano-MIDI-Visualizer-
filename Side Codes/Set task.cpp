#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin>>n;

    vector<int> a(n);
    for(int i=0; i<n; i++)
    {
        cin>>a[i];
    }

    set<int> b;
    for(int i=0;i<n;i++)
    {
        b.insert(a[i]);
    }

    cout<<size(b)<<endl;
    for(int x: b)
    {
        cout<<x<<" ";
    }

    return 0;
}