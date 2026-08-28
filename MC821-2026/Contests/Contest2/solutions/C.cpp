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
typedef vector<pair<ll, ll>> vpll;
typedef pair<int, int> pii;
typedef map<int, int> mii;
typedef map<ll, ll> mll;
typedef map<char, int> mci;
typedef map<string, int> msi;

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

static bool sortbysec(const tuple<ll, ll, ll>& a, const tuple<ll, ll, ll>& b) {
    return (get<0>(a) > get<0>(b));
}

void solve(){
    ll n, m, h, t_ij, rudolf_points, rudolf_penalty;
    cin >> n >> m >> h;
    vector<tuple<ll, ll, ll>> ranking;
    // mll points;
    // mll penalties;
    for (int i = 1; i <= n; i++) {
        vll times;
        for (int j = 1; j <= m; j++) {
            cin >> t_ij;
            times.push_back(t_ij);
        }
        sort(times.begin(), times.end());
        ll counter = 0, k = 0, penalty = 0;
        while (counter <= h && k < m) {
            if (counter + times[k] <= h) {
                penalty += (counter + times[k]);
                counter += times[k];
                k++;
            }
            else 
                break;
        }
        ranking.push_back({k, penalty, i});
        // points[i] = k;
        // penalties[i] = penalty;
        // cout << i << " - " << k << " - " << penalty << endl;
        if (i == 1) {
            rudolf_points = k;
            rudolf_penalty = penalty;
        }
    }
    sort(ranking.begin(), ranking.end(), sortbysec);
    ll k = 0;
    for (const auto& tuple : ranking) {
        // cout << "Tuple "<<k<<": " << get<0>(tuple) << ", " << get<1>(tuple) << ", " << get<2>(tuple) << endl;
        k++;
        if (get<0>(tuple) == rudolf_points) {
            if (get<2>(tuple) != 1) {
                if (get<1>(tuple) >= rudolf_penalty) {
                    k--;
                }
            }
        }
        else if (get<0>(tuple) < rudolf_points) {
            k--;
            break;
        }
    }
    cout << k << endl;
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