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
#define PI 3.141592653589793

const int MAX_N = 1000000007;

void solve(){
    ll a, b, q;
    cin >> a >> b >> q;
    ll lcm_ab = lcm(a, b), max_ab = max(a, b);
    for (int i = 0; i < q; i++){
        ll l, r, ans = 0;
        cin >> l >> r;
        ans = r - l + 1;

        // Subtrai o ciclo no início (se tiver)
        ll c_l = l / lcm_ab;
        ll i_start = c_l * lcm_ab;
        ll i_end = i_start + max_ab - 1;
        if (i_end >= l) {
            ans -= i_end - l + 1;
        }

        // Subtrai o ciclo no final
        ll c_r = r / lcm_ab;
        i_start = c_r * lcm_ab;
        i_end = i_start + max_ab - 1;
        ans -= max_ab;
        if (i_end > r)
            ans += i_end - r;

        // Subtrai os ciclos no meio
        ll k = c_r - c_l - 1;
        ans -= k * max_ab;
        cout << ans << " ";
    }
    cout << endl;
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