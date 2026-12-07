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
typedef set<int> si;

#define pb push_back
#define ppb pop_back
#define endl '\n'
#define debug cerr << "\ni'm here\n"  << endl;

const int MAX_N = 1e9;

void solve(){
    int n;
    cin >> n;
    vi a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }
    int x = 0;
    for (int i = 0; i < (n+1)/2; i++) {
        if (a[i] != a[n-i-1]) {
            int x_i = abs(a[i] - a[n-i-1]);
            if (x != x_i) {
                x = gcd(x, x_i);
            }
        }
        if (x == 1) break;
    }
    cout << x << endl;
}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    int t;
    cin >> t;
    while (t--)
      solve();
    // solve();
    return 0;
}