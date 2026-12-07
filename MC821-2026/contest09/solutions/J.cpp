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

string A, M;

int len(int l, int r) { // Longest Palindrome
    if (l > r) return 0;
    if (l == r) return 1;

    if (A[l] == A[r]) return 2 + len(l + 1, r - 1);
    else return max(len(l, r - 1), len(l + 1, r));
}

int longest_palindrome(int l, int r, int n) {
    if (l > r) return 0;
    if (l == r) return 1;
    if (A[l] == A[r]) {
        if (M[l*n + r] == 0)
            M[l*n + r] = 2 + longest_palindrome(l+1, r-1, n);
    }
    else {
        if (M[l*n + r] == 0)
            M[l*n + r] = max(longest_palindrome(l, r-1, n), longest_palindrome(l+1, r, n));
    }
    return M[n*l + r];
}

void solve() {
    cin >> A;
    int n = A.length();
    int M[n+1][n+1];
    memset(M, 0, sizeof M);
    cout << longest_palindrome(0, n - 1, n) << endl;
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