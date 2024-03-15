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

int find(int x, int link[]) {
    // while (x != link[x]) x = link[x];
    // return x;
    if(x == link[x]) return x;
    return link[x] = find(link[x], link);
}

bool same(int a, int b, int link[]) {
    return find(a, link) == find(b, link);
}

// void unite(int a, int b, int link[], int size[]) {
//     a = find(a, link);
//     b = find(b, link);
//     if (size[a] < size[b]) swap(a,b);
//     size[a] += size[b];
//     link[b] = a;
// }

void unite(int a, int b, int link[]) {
    a = find(a, link);
    b = find(b, link);
    if (a != b) {
        link[a] = b;
    }
}

void solve(){
    int N, Q;
    cin >> N >> Q;

    int a, b;
    char operation;

    int link[N+1];
    // int size[N+1];

    for (int i = 0; i < N; i++) {
        link[i] = i;
        // size[i] = 1;
    }

    for (int i = 0; i < Q; i++) {
        cin >> operation >> a >> b;
        if (operation == '=') {
            // unite(a, b, link, size);
            unite(a, b, link);
        } else {
            if (a == b)
                cout << "yes" << endl;
            else if (same(a, b, link))
                cout << "yes" << endl;
            else
                cout << "no" << endl;
        }
    }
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