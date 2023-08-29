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

const ll MAX_N = 100005;


void solve(){
    ll N, K, e;
    vll sales;
    cin >> N >> K;
    for (ll x = 0; x < N; ++x) {
        cin >> e;
        sales.pb(e);
    }

    ll i = 0, temp = 0, index_maior = 1, index_menor = 1;
    for (ll j = i; j < i + K; ++j) {
        temp += sales[j];
    }
    ll maior_soma = temp;
    ll menor_soma = temp;
    i = 1;

    while (i <= N - K) {
        temp = temp - sales[i-1] + sales[i+K-1];
        if (temp > maior_soma) {
            maior_soma = temp;
            index_maior = i + 1;
        }
        if (temp < menor_soma) {
            menor_soma = temp;
            index_menor = i + 1;
        }
        i++;
    }
    cout << index_menor << " " << index_maior << endl;
}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    solve();
    return 0;
}