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


struct line { double a, b, c; }; // a way to represent a line: ax + by + c = 0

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

// === Angle between 2 vectors === //
// returns angle aob in rad
double angle(point a, point o, point b) {
    vec oa = toVec(o, a), ob = toVec(o, b);
    return acos(dot(oa, ob) / sqrt(norm_sq(oa) * norm_sq(ob))); 
}

// === Cross product and collinearity === //
double cross(vec a, vec b) { 
    return a.x * b.y - a.y * b.x; 
}

// returns true if point r is on the left side of line pq
// another way to calculate the cross product escalar
// note: to accept collinear points, we have to change the > 0
bool ccw(point p, point q, point r) {
    return cross(toVec(p, q), toVec(p, r)) > 0; 
}

// returns true if point r is on the same line as the line pq
bool collinear(point p, point q, point r) {
    return fabs(cross(toVec(p, q), toVec(p, r))) < EPS; 
}

// === Pythagorean theorem === //
bool PyTheorem(double hyp, double c1, double c2) {
    return fabs(hyp * hyp - c1 * c1 - c2 * c2) < EPS;
}

bool isRightTriangle(point a, point b, point c) {
    if (collinear(a, b, c))
        return false;
    double ab = dist(a, b);
    double bc = dist(b, c);
    double ac = dist(a, c);
    return PyTheorem(ab, bc, ac) || PyTheorem(bc, ab, ac) || PyTheorem(ac, ab, bc);
}

// create a line parallel to r and passing through point p
void createParallelLine(line r, point p, line &r_) {
    // m' = m = -a/b
    // y - y0 = m(x - x0)
    // -> y - y0 = -a/b(x - x0)
    // -> ax + by - (ax0 + by0) = 0
    // -> c' = -(ax0 + by0)
    r_.a = r.a;
    r_.b = r.b;
    r_.c = -(r_.a * p.x + r_.b * p.y);
}

void solve(){
    int x1, y1, x2, y2, x3, y3;
    cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3;
    // create 3 points
    point p1(x1, y1), p2(x2, y2), p3(x3, y3);
    // create 3 lines
    line p1p2, p1p3, p2p3;
    pointsToLine(p1, p2, p1p2);
    pointsToLine(p1, p3, p1p3);
    pointsToLine(p2, p3, p2p3);
    // create 3 parallel lines
    line p1p2Parallel, p1p3Parallel, p2p3Parallel;
    createParallelLine(p1p2, p3, p1p2Parallel);
    createParallelLine(p1p3, p2, p1p3Parallel);
    createParallelLine(p2p3, p1, p2p3Parallel);
    // get all the intersection points between the parallel lines
    point intersection1, intersection2, intersection3;
    areIntersect(p1p2Parallel, p1p3Parallel, intersection1);
    areIntersect(p1p2Parallel, p2p3Parallel, intersection2);
    areIntersect(p1p3Parallel, p2p3Parallel, intersection3);
    cout << "3" << endl;
    for (point p : {intersection1, intersection2, intersection3}) {
        // this avoids printing -0
        if (fabs(p.x) < EPS) p.x = 0;
        if (fabs(p.y) < EPS) p.y = 0;
        cout << p.x << " " << p.y << endl;
    }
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