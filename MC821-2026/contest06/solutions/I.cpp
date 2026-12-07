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

#define endl '\n'
#define debug cerr << "\ni'm here\n"  << endl;

const int MAX_N = 1e9;

void solve(){
    int n;
    cin >> n;
    mii c;
    for (int i = 0; i < n; i++) {
        int a_i;
        cin >> a_i;
        c[a_i%3]++;
    }
    int ans = 0;
    while (c[0] != n/3 || c[1] != n/3 || c[2] != n/3) {
        for (int i = 0; i < 3; i++) {
            // c0 -> c1 -> c2 -> c0 -> ...
            while (c[i] > n/3) {
                c[i]--;
                c[(i+1)%3]++;
                ans++;
            }
        }
    }
    cout << ans << endl;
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