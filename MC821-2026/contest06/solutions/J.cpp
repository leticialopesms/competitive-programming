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
    ll n, k, a_i;
    mll remainders;
    cin >> n >> k;
    for (ll i = 0; i < n; i++){
        cin >> a_i;
        remainders[a_i % k]++;
    }
    ll longest_remainder = 0, remainder = 0;
    for (auto &r : remainders){
        if (r.first == 0)
            continue;
        if (r.second > longest_remainder) {
            longest_remainder = r.second;
            remainder = r.first;
        }
    }
    if (longest_remainder == 0)
        cout << 0 << endl;
    else
        cout << longest_remainder * k - remainder + 1 << endl;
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