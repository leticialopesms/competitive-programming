#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace std;
using namespace __gnu_pbds;

template <typename T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

typedef long long ll;
typedef long double ld;
typedef unsigned long long ull;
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

const int MOD = 1000000007;

ll power(ll base, ll exp) {
    ll result = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp % 2 == 1) {
            result = (result * base) % MOD;
        }
        base = (base * base) % MOD;
        exp /= 2;
    }
    return result;
}

ll mod_inverse(ll n) {
    return power(n, MOD - 2);
}

ull factorial(int n) {
    ull fat = 1;
    for (int i = 2; i <= n; i++) {
        fat *= i;
        fat %= MOD;
    }
    return fat;
}

void solve(){
    char c;
    string str;
    getline(cin, str);
    ll n = (ll)str.size();
    mci counts;
    for (ll i = 0; i < n; i++) {
        c = str[i];
        counts[c]++;
    }
    ull n_fact = factorial(n);
    for (auto i : counts) {
        // a / b! = a * modInverse(b!) % MOD
        // n_fact /= factorial(i.second);
        n_fact = n_fact * mod_inverse((factorial(i.second))) % MOD;
    }
    cout << n_fact << endl;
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