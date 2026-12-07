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
// #define f first
// #define s second
#define pb push_back
#define ppb pop_back
#define mp make_pair
#define all(c) (c).begin(), (c).end()
#define lbnd lower_bound
#define ubnd upper_bound
#define debug cerr << "\ni'm here\n"  << endl;
#define PI 3.141592653589793

const int MAX_N = 1000000007;

void solve() { // Needleman Wunsnch's algorithm
    // char P[20] = "a", Q[20] = "a";
    string s, t;
    cin >> s >> t;
    // int n = (int) strlen (P), m = (int)strlen (Q);
    int n = s.length();
    int m = t.length();
    int i, j, table [n+1][m+1];
    memset(table, 0, sizeof table);
    // insert/delete = 0 point
    for (i=1; i<=n; i++)
        table[i][0] = i * 0;
    for (j=1; j<=m; j++)
        table [0][j] = j * 0;
    for ( i=1 ; i<=n; i++)
        for (j=1; j<=m; j++) {
            // match = 1 point, mismatch = 0 point
            table[i][j] = table[i - 1][j - 1] + (s[i - 1] == t[j-1]? 1: 0);
            // gap = 0 point
            table[i][j] = max(table[i][j], table [i - 1][j] - 0); // delete character from s
            table[i][j] = max(table[i][j], table[i][j - 1] - 0); // delete character from t
        }
    string s_l;
    // string t_l;
    i = n, j = m;
    while (i > 0 && j > 0) {
        if (s[i - 1] == t[j - 1]) {
            s_l += s[i - 1];
            // t_l += t[j - 1];
            i--;
            j--;
        } else if (table[i][j] == table[i - 1][j]) {
            i--;
        } else {
            j--;
        }
    }
    reverse(s_l.begin(), s_l.end());
    // reverse(t_l.begin(), t_l.end());
    cout << s_l << endl;
    // cout << t_l << endl;

    // cout << "DP Table:" << endl;
    // for ( i=0; i<=n; i++) {
    //     for (j=0; j <= m; j++) {
    //         printf("%3d", table[i][j]);
    //     }
    //     cout << endl;
    // }
    // cout << "Maximum Alingment Score: " << table[n][m] << endl;
    // return 0;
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