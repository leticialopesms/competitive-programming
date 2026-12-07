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

const int MAX_N = 1e5;

void solve(){
    int n, a;
    cin >> n >> a;
    double a_rad = (a * PI) / 180;
    double v1v2vn = PI / n;
    int l = 3, r = n;   // 1 and 2 = v1v2
    int v = n;
    double min_diff = MAX_N;
    while (l <= r) {
        int m = (l + r) / 2;
        double v_i = v1v2vn * (n - m + 1);
        if (fabs(v_i - a_rad) < min_diff) {
            min_diff = fabs(v_i - a_rad);
            v = m;
        }
        if (v_i > a_rad)
            l = m + 1;
        else
            r = m - 1;
    }
    cout << 1 << " " << 2 << " " << v << endl;
}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    // int t;
    // cin >> t;
    // while (t--)
    //     solve();
    solve();
    return 0;
}