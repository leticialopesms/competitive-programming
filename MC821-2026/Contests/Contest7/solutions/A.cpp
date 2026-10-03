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

/*
2 - 4 - 8 - 16 - 22 - 24 - 28 - 36 - 42 - ...
6 - 12 - 14 - 18 - 26 - 32 - 34 - 38 - 46 - ...
10 - 10 - 10 - ...

2 - 4 - 8 - 6 (terminados em 4, 6 e 8 são múltiplos de 4)
6 - 2 - 4 - 8 (terminados em 2 são múltiplos de 4)
*/

void solve(){
    int n, a_i;
    cin >> n;
    vi arr;
    int div_5 = 0;
    for (int i = 0; i < n; i++) {
        cin >> a_i;
        // ímpares viram pares
        if (a_i % 2 != 0)
            a_i = a_i + (a_i % 10);
        if (a_i % 5 == 0)
            div_5++;
        arr.pb(a_i);
    }
    if (div_5 == n) {
        for (int i = 1; i < n; i++) {
            if (arr[i] != arr[0]) {
                cout << "No" << endl;
                return;
            }
        }
        cout << "Yes" << endl;
        return;
    }
    if (div_5 > 0) {
        cout << "No" << endl;
        return;
    }
    int mul_4 = 0;
    for (int i = 0; i < n; i++) {
        // analisamos somente os que terminam em 4, 6 e 8
        if (arr[i] % 10 == 2)
            arr[i] = arr[i] + (arr[i] % 10);
        if (arr[i] % 4 == 0)
            mul_4++;
    }
    if (mul_4 == n || mul_4 == 0)
        cout << "Yes" << endl;
    else
        cout << "No" << endl;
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