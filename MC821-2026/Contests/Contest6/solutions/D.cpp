#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace std;
using namespace __gnu_pbds;

typedef long long ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<pair<int, int>> vpii;
typedef pair<int, int> pii;
typedef map<int, int> mii;
typedef map<ll, ll> mll;
typedef set<int> si;

#define endl '\n'
#define debug cerr << "\ni'm here\n"  << endl;

const int MAX_N = 1e9;

void solve(){
    int n;
    cin >> n;
    vi a;
    ll product = 1;
    for (int i = 1; i < n; i++) {
        if (gcd(i, n) == 1) {
            a.push_back(i);
            product = (product * i) % n;
        }
    }
    if (product % n != 1) {
        a.pop_back();
    }
    cout << a.size() << endl;
    for (int value : a) {
        cout << value << " ";
    }
    cout << endl;
}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    // int t;
    // cin >> t;
    // while (t--)
    //   solve();
    solve();
    return 0;
}