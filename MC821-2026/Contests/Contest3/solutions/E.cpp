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

#define MAXDIGITS 150 /* maximum length bignum */
#define PLUS 1        /* positive sign bit */
#define MINUS -1      /* negative sign bit */

typedef struct {
    char digits[MAXDIGITS]; /* represent the number */
    int signbit;            /* 1 if positive, -1 if negative */
    int lastdigit;          /* index of high-order digit */
} bignum;

void subtract_bignum(bignum *,bignum *,bignum *);

void initialize_bignum(bignum *n) {
    int i; /* counter */
    n->signbit = PLUS;
    n->lastdigit = 0;
    for (i = 0; i < MAXDIGITS; i++) {
        n->digits[i] = (char)0;
    }
}

void zero_justify(bignum *n) {
    while ((n->lastdigit > 0) && (n->digits[n->lastdigit] == 0)) {
        n->lastdigit--;
    }

    if ((n->lastdigit == 0) && (n->digits[0] == 0)) {
        n->signbit = PLUS; /* hack to avoid -0 */
    }
}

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
    initialize_bignum(n);
    if (s.empty()) return;
    int len = s.size();

    if (s[0] == '-') {
        n->signbit = MINUS;
        n->lastdigit = len - 2;
    }
    else if (s[0] == '+') {
        n->signbit = PLUS;
        n->lastdigit = len - 2;
    }
    else {
        n->signbit = PLUS;
        n->lastdigit = len - 1;
    }

    for (int i = 0; i <= n->lastdigit; i++) {
        n->digits[i] = s[len - 1 - i] - '0';
    }
    zero_justify(n);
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

void subtract_bignum(bignum * a, bignum * b, bignum * c){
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
    string n;
    ll d;
    bignum num, sub, temp, bignum_10, minus_17, plus_17;
    string_to_bignum("-17", &minus_17);
    string_to_bignum("17", &plus_17);
    string_to_bignum("10", &bignum_10);
    while(cin >> n) {
        if (n == "0") break;
        string_to_bignum(n, &num);
        while (compare_bignum(&num, &minus_17) == PLUS || compare_bignum(&num, &plus_17) == MINUS) {
            d = num.digits[0] * 5;
            num.signbit = PLUS;
            divide_bignum(&num, &bignum_10, &temp);
            ll_to_bignum(d, &sub);
            subtract_bignum(&temp, &sub, &num);
        }
        if (compare_bignum(&num, &minus_17) == 0 || compare_bignum(&num, &plus_17) == 0 || (num.lastdigit == 0 && num.digits[0] == 0)) {
            cout << "1" << endl;
        } else {
            cout << "0" << endl;
        }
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