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

void solve(){
    int n, t, t_book;
    cin >> n >> t;
    vi books;
    for (int i = 1; i <= n; ++i) {
        cin >> t_book;
        books.pb(t_book);
    }
    int max_books = 0;
    int counter_time, counter_books;
    for (int i = 0; i < n; ++i) {
        counter_time = books[i];
        if (counter_time > t) {
            continue;
        }
        int j = i + 1;
        while (j < n) {
            counter_time += books[j];
            if (counter_time > t) {
                counter_books = j - i;
                if (counter_books > max_books)
                    max_books = counter_books;
                break;
            }
            j++;
        }
        if (j == n) {
            counter_books = j - i;
            if (counter_books > max_books) {
                max_books = counter_books;
            }
            break;
        }
    }
    cout << max_books << endl;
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