#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace std;
using namespace __gnu_pbds;

template <typename T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

typedef long long ll;

#define endl '\n'

// Código retirado dos slides de aula

ll MOD = 1000000007;
#define MAX_N 2

struct Matrix {ll mat[MAX_N][MAX_N];};

Matrix matMul(Matrix a , Matrix b ) {
    Matrix ans;
    ll k;
    for (ll i = 0; i < MAX_N; i++) {
        for (ll j = 0; j < MAX_N; j++) {
            for (ans.mat[i][j] = k = 0; k < MAX_N; k++) {
                ans.mat[i][j] += (a.mat[i][k]% MOD) * (b.mat[k][j]% MOD);
                ans.mat[i][j] %= MOD;
            }
        }
    }
    return ans;
}

Matrix matPow(Matrix base, ll n) {
    Matrix ans;
    for (ll i = 0; i < MAX_N; i++) {
        for (ll j = 0; j < MAX_N; j++) {
            ans.mat[i][j] = (i == j);
        }
    }
    while (n > 0) {
        if (n % 2)
            ans = matMul(ans, base);
        base = matMul(base, base);
        n /= 2;
    }
    return ans;
}

void solve() {
    ll n;
    cin >> n;

    Matrix ans;
    ans.mat[0][0] = 1; ans.mat[0][1] = 1;
    ans.mat[1][0] = 1; ans.mat[1][1] = 0;

    ans = matPow(ans, n);
    cout << ans.mat[0][1] << endl;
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