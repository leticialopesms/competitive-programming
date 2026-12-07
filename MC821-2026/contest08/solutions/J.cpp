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

// Fills lps[] for given patttern pat[0..M-1]
// lps = longest proper prefix which is also suffix
// lps[i] = the length of the longest proper prefix of pat[0..i] which is also a suffix of pat[0..i]
void computeLPSArray(string P, int M, vi &lps) {
    // length of the previous longest prefix suffix
    int len = 0;
    lps[0] = 0; // lps[0] is always 0
    // the loop calculates lps[i] for i = 1 to M-1
    int i = 1;
    while (i < M) {
        if (P[i] == P[len]) {
            len++;
            lps[i] = len;
            i++;
        }
        else // (P[i] != P[len])
        {
            if (len != 0) {
                len = lps[len - 1];
            }
            else { // if (len == 0)
                lps[i] = 0;
                i++;
            }
        }
    }
}

void solve(){
    int n, k;
    cin >> n >> k;
    string T;
    cin >> T;
    vi lps(n);
    computeLPSArray(T, n, lps);
    int index = lps[n - 1];
    // print the prefix of T k times
    for (int i = 0; i < k; i++) {
        cout << T.substr(0, n - index);
    }
    // print the suffix of T
    cout << T.substr(n - index) << endl;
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