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

void solve(){
    int n, m, a_i;
    mii remainders;
    cin >> n >> m;
    for (int i = 0; i < n; i++){
        cin >> a_i;
        remainders[a_i % m]++;
    }
    int num_arrays = 0, num_i, num_m_i;
    if (remainders[0] > 0)
        num_arrays++;
    if (remainders[m / 2] > 0 && m % 2 == 0)
        num_arrays++;
    for (int i = 1; 2 * i < m; i++){
        num_i = remainders[i];
        num_m_i = remainders[m - i];
        if ((num_i == 0 || num_m_i == 0) || (abs(num_i - num_m_i) > 1))
            num_arrays += abs(num_i - num_m_i);
        else
            num_arrays++;
    }
    cout << num_arrays << endl;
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