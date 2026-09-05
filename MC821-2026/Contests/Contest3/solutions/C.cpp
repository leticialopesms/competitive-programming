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
#define all(c) (c).begin(), (c).end()
#define lbnd lower_bound
#define ubnd upper_bound
#define debug cerr << "\ni'm here\n"  << endl;
#define PI 3.141592653589793

const int MAX_N = 1000000007;

#define MAXDIGITS 100 /* maximum length bignum */
#define PLUS 1        /* positive sign bit */
#define MINUS -1      /* negative sign bit */

typedef struct {
    char digits[MAXDIGITS]; /* represent the number */
    int signbit;            /* 1 if positive, -1 if negative */
    int lastdigit;          /* index of high-order digit */
} bignum;

void subtract_bignum(bignum *,bignum *,bignum *);

void ll_to_bignum(ll s, bignum *n) {
    int i; /* counter */
    int t;  /* auxiliary */

    if (s >= 0) {
        n->signbit = PLUS;
    } else {
        n->signbit = MINUS;
    }

    for (i = 0; i < MAXDIGITS; i++) {
        n->digits[i] = (char)0;
    }

    n->lastdigit = -1;

    // absolute value
    t = (s >= 0) ? s : -s;
    while (t > 0) {
        n->lastdigit++;
        n->digits[n->lastdigit] = (char)(t % 10);
        t = t / 10;
    }

    if (s == 0) {
        n->lastdigit = 0;
    }
}

void string_to_bignum(string s, bignum *n){
    int i=s.size() - 1;
    for (char c : s) {
        n->digits[i] = c - '0';
        i--;
    }
    n->lastdigit = s.size() - 1;
    n->signbit = PLUS;
}

void initialize_bignum(bignum *n) {
    int i; /* counter */
    n->signbit = PLUS;
    n->lastdigit = 0;
    for (i = 0; i < MAXDIGITS; i++) {
        n->digits[i] = (char)0;
    }
}

int compare_bignum(bignum *a, bignum *b) {
    int i; /* counter */

    if ((a->signbit == MINUS) && (b->signbit == PLUS)) {
        return PLUS;
    }
    if ((a->signbit == PLUS) && (b->signbit == MINUS)) {
        return MINUS;
    }
    if (a->lastdigit > b->lastdigit) {
        return MINUS * a->signbit;
    }
    if (b->lastdigit > a->lastdigit) {
        return PLUS * a->signbit;
    }

    for (i = a->lastdigit; i >= 0; i--) {
        if (a->digits[i] > b->digits[i]) {
            return MINUS * a->signbit;
        }
        if (b->digits[i] > a->digits[i]) {
            return PLUS * a->signbit;
        }
    }

    return 0;
}

void digit_shift(bignum *n, int d) {
    /* multiply n by 10^d */
    int i; /* counter */

    if ((n->lastdigit == 0) && (n->digits[0] == 0)) {
        return;
    }

    for (i = n->lastdigit; i >= 0; i--) {
        n->digits[i + d] = n->digits[i];
    }
    for (i = 0; i < d; i++) {
        n->digits[i] = 0;
    }
    n->lastdigit = n->lastdigit + d;
}

void zero_justify(bignum *n) {
    while ((n->lastdigit > 0) && (n->digits[n->lastdigit] == 0)) {
        n->lastdigit--;
    }

    if ((n->lastdigit == 0) && (n->digits[0] == 0)) {
        n->signbit = PLUS; /* hack to avoid -0 */
    }
}

void add_bignum(bignum *a, bignum *b, bignum *c) {
    int i, carry; /* carry digit */

    initialize_bignum(c);
    if (a->signbit == b->signbit) {
        c->signbit = a->signbit;
    } else {
        if (a->signbit == MINUS) {
            a->signbit = PLUS;
            subtract_bignum(b, a, c);
            a->signbit = MINUS;
        } else {
            b->signbit = PLUS;
            subtract_bignum(a, b, c);
            b->signbit = MINUS;
        }
        return;
    }

    c->lastdigit = max(a->lastdigit, b->lastdigit) + 1;
    carry = 0;
    for (i = 0; i <= c->lastdigit; i++) {
        c->digits[i] = (char)(carry + a->digits[i] + b->digits[i]) % 10;
        carry = (carry + a->digits[i] + b->digits[i]) / 10;
    }
    zero_justify(c);
}

void subtract_bignum (bignum * a, bignum * b, bignum * c){
    int borrow;
    int v;
    int i;
    initialize_bignum(c);

    // if a number is negative, invest its sign and sum
    if ((a->signbit == MINUS) || (b->signbit == MINUS)) {
        b->signbit = -1 * b->signbit;
        add_bignum(a, b, c);
        b->signbit = -1 * b->signbit;
        return;
    }

    // place as first bignum the largest one
    if (compare_bignum(a, b) == PLUS) {
        subtract_bignum(b, a, c);
        c->signbit = MINUS;
        return;
    }

    c->lastdigit = max(a->lastdigit, b->lastdigit);
    borrow = 0;

    // subtract the number implementing the borrowing system
    for (i = 0; i <=(c->lastdigit); i++) {
        v = (a->digits[i] - borrow - b->digits[i]);
        if (a->digits[i] > 0) {
            borrow = 0;
        }
        if (v < 0) {
            v = v + 10;
            borrow = 1;
        }
        c->digits[i] = (char) v;
    }
    zero_justify(c);
}

void multiply_bignum(bignum * a, bignum * b, bignum * c){
    bignum row;             /* represent shifted row */
    bignum tmp;             /* placeholder bignum */
    int i, j;               /* counters */
    initialize_bignum(c);
    row=*a;
    for (i = 0; i <= b->lastdigit; i++) {
        for (j = 1; j <= b->digits[i]; j++) {
            add_bignum(c, &row, &tmp);
            *c = tmp;
        }
        digit_shift(&row, 1);
    }
    c->signbit = a->signbit * b->signbit;
    zero_justify(c);
}

void divide_bignum(bignum *a, bignum *b, bignum *c) {
    bignum row;                 /* represent shifted row */
    bignum tmp;                 /* placeholder bignum */
    int asign, bsign;           /* temporary signs */
    int i;                      /* counters */

    initialize_bignum(c); initialize_bignum(&row); initialize_bignum(&tmp);
    c->lastdigit = a->lastdigit;
    c->signbit = a->signbit * b->signbit;
    asign = a->signbit; a->signbit = PLUS;
    bsign = b->signbit; b->signbit = PLUS;

    for (i=a->lastdigit; i>=0; i--) {
        digit_shift(&row,1);
        row.digits[0] = a->digits[i];
        c->digits[i] = 0;
        while (compare_bignum(&row,b) != PLUS) {
            c->digits[i] ++;
            subtract_bignum(&row,b,&tmp);
            row = tmp;
        }
    }
    zero_justify(c);
    a->signbit = asign;
    b->signbit = bsign;
}

void solve(){
    ll N, F, k = 1;
    while(cin >> N >> F) {
        if (N == 0 && F == 0) {
            break;
        }
        string value;
        bignum num, sum, temp, div;
        initialize_bignum(&sum);
        initialize_bignum(&temp);
        for (int i = 0; i < N; i++) {
            cin >> value;
            initialize_bignum(&num);
            string_to_bignum(value, &num);
            add_bignum(&num, &sum, &temp);
            sum = temp;
        }
        initialize_bignum(&div);
        ll_to_bignum(F, &num);
        divide_bignum(&sum, &num, &div);
        char digit;
        cout << "Bill #" << k << " costs ";
        for (int i = sum.lastdigit; i >= 0; i--) {
            digit = sum.digits[i] + '0';
            cout << digit;
        }
        cout << ": each friend should pay ";
        for (int i = div.lastdigit; i >= 0; i--) {
            digit = div.digits[i] + '0';
            cout << digit;
        }
        cout << endl << endl;
        k++;
    }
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