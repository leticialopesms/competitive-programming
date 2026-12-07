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
    int n;
    cin >> n;
    vi A(n);
    cin >> A[0];
    int intersections = 0;
    for (int i = 1; i < n; i++) {
        // 1 = circle
        // 2 = triangle
        // 3 = square
        cin >> A[i];
        if (A[i-1] + A[i] == 5) { // 2 + 3 (infinite points)
            cout << "Infinite" << endl;
            return;
        }
        if (A[i-1] + A[i] == 3) {
            intersections += 3; // 1 + 2 (3 intersections)
            if (i >= 2)
                if (A[i-2] == 3)
                    intersections -= 1; // 3 + [1 + 2] (1 intersection)
        }
        else
            intersections += 4; // 1 + 3 (4 intersections)
    }
    cout << "Finite" << endl;
    cout << intersections << endl;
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