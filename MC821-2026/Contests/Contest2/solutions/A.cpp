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

const int MAX = 1000000000;

ll potencia2 (ll x, ll p) {
    ll aux;
    if (p == 0)
        return 1;
    if (x > MAX)
        return -1;
    else if (p % 2 == 0 ) {
        aux = potencia2(x , p / 2);
        return aux * aux ;
    } else {
        aux = potencia2(x, (p - 1) / 2);
        return x * aux * aux ;
    }
}

void solve(){
    ifstream fin("pow.in");
    ofstream fout("pow.out");

    ll a, b;
    fin >> a >> b;
    ll pot = potencia2(a, b);
    if (pot > MAX || pot < 0)
        fout << -1 << endl;
    else
        fout << pot << endl;

    fin.close();
    fout.close();
}

int main(){
    // ios_base::sync_with_stdio(0);
    // cin.tie(0);
    // int t;
    // cin >> t;
    // while (t--)
    //   solve();
    solve();
    return 0;
}