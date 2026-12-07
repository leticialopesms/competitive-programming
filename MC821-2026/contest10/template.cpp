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
#define PI acos(-1.0)
#define EPS 1e-9
// const int MAX_N = 1e5;

// Reference: S. Halim e F. Halim. Competitive Programming 2, Second Edition Lulu (www.lulu.com), 2011.

#define MAX_N 100010            // second approach: O(n log n)

char T[MAX_N];                  // the input string, up to 100K characters
int n;                          // the length of input string
int RA[MAX_N], tempRA[MAX_N];   // rank array and temporary rank array
int SA[MAX_N], tempSA[MAX_N];   // suffix array and temporary suffix array
int c[MAX_N];                   // for counting/radix sort

int Phi[MAX_N];
int PLCP[MAX_N];
int LCP[MAX_N]; // LCP[i] = length of longest common prefix of previous suffix T + SA[i-1] and current suffix T + SA[i]

void countingSort(int k) {          // O(n)
    int i, sum, maxi = max(300, n); // up to 255 ASCII chars or length of n
    memset(c, 0, sizeof c);         // clear frequency table
    for (i = 0; i < n; i++)         // count the frequency of each integer rank
        c[i + k < n ? RA[i + k] : 0]++;
    for (i = sum = 0; i < maxi; i++) {
        int t = c[i]; c[i] = sum; sum += t;
    }
    for (i = 0; i < n; i++) // shuffle the suffix array if necessary
        tempSA[c[SA[i] + k < n ? RA[SA[i] + k] : 0]++] = SA[i];
    for (i = 0; i < n; i++) // update the suffix array SA
        SA[i] = tempSA[i];
}

void constructSA () {                        // this version can go up to 100000 characters
    int i, k, r;
    for (i = 0; i < n; i++) RA[i] = T[i];    // initial rankings
    for (i = 0; i < n; i++) SA[i] = i;       // initial SA: {0, 1, 2, ..., n-1}
    for (k = 1; k < n; k <<= 1) {            // repeat sorting process log n times
        countingSort(k);                     // sort SA based on the second item
        countingSort(0);                     // stable sort SA based on the first item
        tempRA[SA[0]] = r = 0;               // re-ranking; start from rank r = 0
        for (i = 1; i < n; i++)              // compare adjacent suffixes
            tempRA[SA[i]] =                  // if same pair => same rank r; otherwise, increase r
                (RA[SA[i]] == RA[SA[i-1]] && RA[SA[i]+k] == RA[SA[i-1]+k]) ? r : ++r;
        for (i = 0; i < n; i++)              // update the rank array RA
            RA[i] = tempRA[i];
        if (RA[SA[n-1]] == n-1) break;       // nice optimization trick
    }
}

void computeLCP() {
    int i, L;
    Phi[SA[0]] = -1;            // default value
    for (i = 1; i < n; i++)     // compute Phi in O(n)
        Phi[SA[i]] = SA[i-1];   // remember which suffix is behind this suffix
    for (i = L = 0; i < n; i++) {       // compute Permuted LCP in O(n)
        if (Phi[i] == -1) { PLCP[i] = 0; continue; }    // special case
        while (T[i + L] == T[Phi[i] + L]) L++;      // L will be increased max n times
        PLCP[i] = L;
        L = max(L-1, 0);        // L will be decreased max n times
    }
    for (i = 1; i < n; i++)     // compute LCP in O(n)
        LCP[i] = PLCP[SA[i]];   // put the permuted LCP back to the correct position
}

void solve(){
    cin >> ws;
    cin.getline(T, MAX_N);
    n = (int)strlen(T);
    constructSA();
    for (int i = 0; i < n; i++) printf("%2d\t%s\n", SA[i], T + SA[i]);
}

// void solve(){
//     cin >> T;
//     n = strlen(T);
//     T[n++] = '$';
//     constructSA();
//     computeLCP();
//     ll distincts = 0;
//     for (int i = 1; i < n; i++) {
//         // SA[i] = the index in which the suffix starts in the original string T
//         // n - SA[i] = the length of the suffix starting at index SA[i]
//         distincts += (n - 1) - SA[i];
//         distincts -= LCP[i];
//     }
//     cout << distincts << endl;
// }

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    // int t;
    // cin >> t;
    // while (t--)
    //     solve();
    solve();
    return 0;
}