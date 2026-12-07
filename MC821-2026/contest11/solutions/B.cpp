#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace std;
using namespace __gnu_pbds;

template <typename T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

typedef long long ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<ll> vll;
typedef vector<char> vc;
typedef vector<string> vs;
typedef vector<pair<int, int>> vpii;
typedef vector<pair<char, int>> vpci;
typedef pair<int, int> pii;
typedef map<int, int> mii;
typedef map<ll, ll> mll;
typedef map<char, int> mci;
typedef map<string, int> msi;
typedef set<int> si;
typedef set<char> sc;
typedef set<string> ss;

#define endl '\n'
#define f first
#define s second
#define pb push_back
#define ppb pop_back
#define mp make_pair
#define all(c) (c).begin(), (c).end()
#define lbnd lower_bound
#define ubnd upper_bound
#define debug cerr << "\ni'm here\n"  << endl;
#define PI acos(-1.0)
#define EPS 1e-9

const int MAX_N = 1000000007;

void solve(){
    ll ans = 0;
    int n;
    cin >> n;
    vll p(n);
    // y = x + p[i]
    for (int i = 0; i < n; ++i) {
        cin >> p[i];
    }
    int p_even = 0;
    int p_odd = 0;
    for (int i = 0; i < n; i++) {
        if (p[i] % 2 == 0)
            p_even++;
        else
            p_odd++;
    }
    int m;
    cin >> m;
    vll q(m);
    // y = x + q[i]
    for (int i = 0; i < m; ++i) {
        cin >> q[i];
        if (q[i] % 2 == 0)
            ans += p_even;
        else
            ans += p_odd;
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