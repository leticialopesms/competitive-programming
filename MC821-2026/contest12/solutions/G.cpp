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
typedef vector<ld> vld;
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

const int MAX_N = 1000000007;

// =============== //
// === STRUCTS === //
// =============== //

struct point { 
    double x, y; // default constructor
    point() { x = y = 0.0; }
    
    // user-defined
    point(double _x, double _y) : x(_x), y(_y) {}

    // override less than operator
    // use EPS (1e-9) when comparing two floating points
    // useful for sorting
    bool operator < (point other) const {
        // first criteria by x-coordinate
        if (fabs(x - other.x) > EPS)
            return x < other.x;
        // second criteria by y-coordinate
        else if (fabs(y - other.y) > EPS)
            return y < other.y;
        return 0; 
    }

    // equals
    bool operator == (point other) const {
        return (fabs(x - other.x) < EPS && (fabs(y - other.y) < EPS)); 
    } 
};

struct point_i { 
    int x, y; // default constructor
    point_i() { x = y = 0; }
    
    // user-defined
    point_i(int _x, int _y) : x(_x), y(_y) {}

    // override less than operator
    bool operator < (point_i other) const {
        if (x != other.x)
            return x < other.x;
        else if (y != other.y)
            return y < other.y;
        return 0; 
    }

    // equals
    bool operator == (point_i other) const {
        return (x == other.x && y == other.y); 
    } 
};

struct line { double a, b, c; }; // a way to represent a line

// name: vec is different from STL vector
struct vec { 
    double x, y; 
    vec(double _x, double _y) : x(_x), y(_y) {} 
};

// ================= //
// === FUNCTIONS === //
// ================= //

// === Euclidean distance === //
// hypot(dx, dy) returns sqrt(dx * dx + dy * dy)
// return double
double dist(point p1, point p2) {
    return hypot(p1.x - p2.x, p1.y - p2.y); 
}

// === Point rotation === //
double DEG_to_RAD(double d) { 
    return d * PI / 180.0; 
}

// rotate p by theta degrees CCW w.r.t origin (0,0)
point rotate(point p, double theta) {
    double rad = DEG_to_RAD(theta); // multiply theta with PI / 180.0
    return point(p.x * cos(rad) - p.y * sin(rad),
                 p.x * sin(rad) + p.y * cos(rad)); 
}

// === Line equation === //
// the answer is stored in the third parameter (pass by reference)
void pointsToLine(point p1, point p2, line &l) {
    if (fabs(p1.x - p2.x) < EPS) {
        l.a = 1.0; 
        l.b = 0.0; 
        l.c = -p1.x; // vertical line is fine
    } else {
        // default values
        l.a = -(double)(p1.y - p2.y) / (p1.x - p2.x);
        l.b = 1.0; // IMPORTANT: we fix the value of b to 1.0
        l.c = -(double)(l.a * p1.x) - p1.y;
    }
}

// === Parallel, same, intersection of lines === //
// check coefficients a & b
bool areParallel(line l1, line l2) {
    return (fabs(l1.a - l2.a) < EPS) && (fabs(l1.b - l2.b) < EPS); 
}

// also check coefficient c
bool areSame(line l1, line l2) {
    return areParallel(l1, l2) && (fabs(l1.c - l2.c) < EPS); 
}

// returns true (+ intersection point) if two lines intersect
bool areIntersect(line l1, line l2, point &p) {
    if (areParallel(l1, l2)) return false; // no intersection
    
    // solve system of 2 linear algebraic equations with 2 unknowns
    p.x = (l2.b * l1.c - l1.b * l2.c) / (l2.a * l1.b - l1.a * l2.b);
    
    // special case: test for vertical line to avoid division by zero
    if (fabs(l1.b) > EPS) 
        p.y = -(l1.a * p.x + l1.c);
    else
        p.y = -(l2.a * p.x + l2.c);
        
    return true; 
}

// === Vector operations === //
// convert 2 points to vector a->b
vec toVec(point a, point b) {
    return vec(b.x - a.x, b.y - a.y); 
}

// nonnegative s = [ <1 .. 1 .. >1 ] shorter.same.longer
vec scale(vec v, double s) {
    return vec(v.x * s, v.y * s); 
}

// translate p according to v
point translate(point p, vec v) {
    return point(p.x + v.x, p.y + v.y); 
}

// === Distance from point to line/segment === //
double dot(vec a, vec b) { 
    return (a.x * b.x + a.y * b.y); 
}

double norm_sq(vec v) { 
    return v.x * v.x + v.y * v.y; 
}

// returns the distance from p to the line defined by
// two points a and b (a and b must be different)
// the closest point is stored in the 4th parameter (byref)
double distToLine(point p, point a, point b, point &c) {
    // formula: c = a + u * ab
    vec ap = toVec(a, p), ab = toVec(a, b);
    double u = dot(ap, ab) / norm_sq(ab);
    c = translate(a, scale(ab, u)); // translate a to c
    return dist(p, c); // Euclidean distance between p and c
}

// returns the distance from p to the line segment ab defined by
// two points a and b (still OK if a == b)
// the closest point is stored in the 4th parameter (byref)
double distToLineSegment(point p, point a, point b, point &c) {
    vec ap = toVec(a, p), ab = toVec(a, b);
    double u = dot(ap, ab) / norm_sq(ab);
    
    if (u < 0.0) { 
        c = point(a.x, a.y); // closer to a
        return dist(p, a);  // Euclidean distance between p and a
    }
    if (u > 1.0) { 
        c = point(b.x, b.y); // closer to b
        return dist(p, b);  // Euclidean distance between p and b
    }
    
    return distToLine(p, a, b, c); // run distToLine as above
}

void solve(){
    int n, px, py;
    cin >> n >> px >> py;
    point p(px, py);
    vld DISTS_TO_P(n);
    vld DISTS_TO_LINE(n);
    int x, y;
    cin >> x >> y;
    vector<point> points(n);
    point p_i(x, y);
    points[0] = p_i;
    DISTS_TO_P[0] = dist(p, points[0]);
    for (int i = 1; i < n; i++) {
        cin >> x >> y;
        point p_i(x, y);
        points[i] = p_i;
        DISTS_TO_P[i] = dist(p, points[i]);
        DISTS_TO_LINE[i] = distToLineSegment(p, points[i-1], points[i], p_i);
    }
    DISTS_TO_LINE[0] = distToLineSegment(p, points[n-1], points[0], p_i);
    sort(all(DISTS_TO_P));
    sort(all(DISTS_TO_LINE));
    ld R = DISTS_TO_P.back();
    ld r = DISTS_TO_LINE.front();
    ld area = PI * (R * R - r * r);
    cout << fixed << setprecision(10) << area << endl;
}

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