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

const int MAX_N = 1e6;

ll _sieve_size;
bitset <MAX_N> bs;
vi sums; // sums[i] = number of primes <= i

void sieve(ll upperbound) { // calculate sums of primes in [0..upperbound]
    _sieve_size = upperbound + 1; // add 1 to include upperbound
    bs.set(); // set all bits to 1
    bs[0] = bs[1] = 0; // except index 0 and 1

    for (ll i = 2; i <= _sieve_size; i++){
        if (bs[i]) {
            // cross out multiples of i starting from i * i!
            for (ll j = i * i; j <= _sieve_size; j += i) {
                bs[j] = 0;
            }
        }
    }
    sums.push_back(0);
    for (ll i = 1; i <= _sieve_size; i++) {
        sums.push_back(sums.back() + bs[i]);
    }
}

bool check_primes(int a, int b, int k, int l) {
    for (int i = a; i <= b - l + 1; i++) {
        if (sums[i + l - 1] - sums[i - 1] < k) {
            return false;
        }
    }
    return true;
}

void solve(){
    int a, b, k;
    cin >> a >> b >> k;
    int l = k, r = b - a + 1, result = -1;
    while (l <= r) {
        int m = (l + r) / 2;
        if (check_primes(a, b, k, m)) {
            r = m - 1;
            result = m;
        }
        else {
            l = m + 1;
        }
    }
    cout << result << endl;
}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    sieve(MAX_N);
    // int t;
    // cin >> t;
    // while (t--)
    //   solve();
    solve();
    return 0;
}