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

// char T[MAX_N], P[MAX_N]; // T = text, P = pattern
// int n, m; // n = length of T, m = length of P

void naiveMatching(char *T, char *P, int n, int m) {
    // n = length of T, m = length of P
    // T = text, P = pattern
    for (int i = 0; i < n; i++) { // try all potential starting indices
        bool found = true;
        for (int j = 0; j < m && found; j++) // use boolean flag found
            if (i + j >= n || P[j] != T[i + j]) // if mismatch found
                found = false; // abort this, shift starting index i by +1
        if (found) // if P[0..m-1] == T[i..i+m-1]
            printf("P is found at index %d in T\n", i);
    }
}

// Fills lps[] for given patttern pat[0..M-1]
// lps = the longest prefix suffix array
void computeLPSArray(char *P, int M, int *lps) {
    // length of the previous longest prefix suffix
    int len = 0;
    lps[0] = 0; // lps[0] is always 0
    // the loop calculates lps[i] for i = 1 to M-1
    int i = 1;
    while (i < M) {
        if (P[i] == P[len]) {
            len++;
            lps[i] = len;
            i++;
        }
        else // (P[i] != P[len])
        {
            if (len != 0) {
                len = lps[len - 1];
            }
            else { // if (len == 0)
                lps[i] = 0;
                i++;
            }
        }
    }
}

// Prints occurrences of P in T
void KMPSearch(char *P, char *T) {
    int M = strlen(P);
    int N = strlen(T);
    int lps[M]; // create lps[] that will hold the longest prefix suffix values for pattern
    
    // Preprocess the pattern (calculate lps[] array)
    computeLPSArray(P, M, lps);
    
    int i = 0;
    int j = 0; // index for T and P
    while (i < N) {
        if (P[j] == T[i]) {
            j++;
            i++;
        }
        if (j == M) {
            printf("Found pattern at index %d\n", i - j);
            j = lps[j - 1];
        }
        // mismatch after j matches
        else if (i < N && P[j] != T[i]) {
            // Do not need to match lps[0..lps[j-1]] characters
            if (j != 0)
                j = lps[j - 1];
            else
                i = i + 1;
        }
    }
}

void solve(){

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