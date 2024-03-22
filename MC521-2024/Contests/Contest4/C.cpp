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


mii mapa;

int fatoracao(int n){
    // contabilizar cada fração
    // ir dividindo até n
    if (n < 4) return 1;
    int cont = 0;
    int fator = 2;
    while (fator <= n) {
        if (n % fator == 0) {
            cont++;
            mapa[fator]++;
            n /= fator;
        }
        else {
            fator++;
        }
    }
    return cont;
}

void solve(int n){
    int cnt = fatoracao(n);
    cout << cnt << endl;

    int t = 1;
    while (fatoracao(n) <= fatoracao(t)){
        
    }

    // imprimindo o mapa
    for (auto it = mapa.begin(); it != mapa.end(); it++){
        cout << it->first << " " << it->second << endl;
    }

}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    // int t;
    // cin >> t;
    // while (t--)
    //   solve();
    int n;
    cin >> n;
    // while (cin >> n)
        solve(n);
    return 0;
}