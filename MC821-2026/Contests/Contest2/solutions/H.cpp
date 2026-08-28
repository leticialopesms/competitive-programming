#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace std;
using namespace __gnu_pbds;

template <typename T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

typedef long long ll;

#define endl '\n'

ll make_upper(string word) {
    int len_word = word.length();
    int counter_upper = 0;
    for (int i = 0; i < len_word; ++i) {
        if (word[i] >= 'A' && word[i] <= 'Z')
            counter_upper++;
    }
    if (counter_upper > len_word / 2)
        return 0;
    else
        return 1;
}

void solve(){
    string word;
    getline(cin, word);
    if (make_upper(word) == 0)
        std::transform(word.begin(), word.end(), word.begin(), ::toupper);
    else
        std::transform(word.begin(), word.end(), word.begin(), ::tolower);
    cout << word << endl;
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