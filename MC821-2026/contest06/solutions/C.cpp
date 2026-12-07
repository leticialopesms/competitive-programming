#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace std;
using namespace __gnu_pbds;

typedef long long ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<pair<int, int>> vpii;
typedef pair<int, int> pii;
typedef map<int, int> mii;
typedef set<int> si;

#define endl '\n'
#define debug cerr << "\ni'm here\n"  << endl;

const int MAX_N = 1e9;

// 8^0 -> 1

// 8^1 -> 8
// 8^2 -> 4
// 8^3 -> 2
// 8^4 -> 6

// 8^5 -> 8
// 8^6 -> 4
// 8^7 -> 2
// 8^8 -> 6
// ...

void solve(){
    ll n, ans;
    cin >> n;
    if (n == 0)
        ans = 1;
    else if (n % 4 == 1)
        ans = 8;
    else if (n % 4 == 2)
        ans = 4;
    else if (n % 4 == 3)
        ans = 2;
    else
        ans = 6;
    cout << ans << endl;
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