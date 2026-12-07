#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace std;
using namespace __gnu_pbds;

typedef long double ld;
#define endl '\n'

void solve(){
    ld a, b, c, d;
    cin >> a >> b >> c >> d;
    ld ans = (a/b) / (1 - (1-(a/b))*(1-(c/d)));
    cout << fixed << setprecision(12);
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