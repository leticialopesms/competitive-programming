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

// === Circles === //

int insideCircle (point_i p, point_i c, int r) { // all integer version
    int dx = p.x - c.x, dy = p.y - c.y; // all integer
    int Euc = dx * dx + dy * dy, rSq = r * r;
    return Euc < rSq ? 0 : Euc == rSq ? 1 : 2; //inside/border/outside
}

double perimeter(double ab, double bc, double ca) {
    return ab + bc + ca;
}

double area(double ab, double bc, double ca) {
    double s = 0.5 * perimeter(ab, bc, ca);
    return sqrt(s * (s - ab) * (s - bc) * (s - ca));
}

double rInCircle (double ab, double bc, double ca) {
    return area (ab, bc, ca) / (0.5 * perimeter (ab, bc, ca));
}

double rInCircle (point a, point b, point c) {
    return rInCircle (dist (a, b), dist(b, c), dist (c, a));
}

double rCircumCircle(double ab, double bc, double ca) {
    return ab * bc * ca / (4.0 * area(ab, bc, ca));
}

// assumption: the required points/lines functions have been written
// returns 1 if there is an inCircle center, returns 0 otherwise
// if this function returns 1, ctr will be the inCircle center
// and r is the same as rInCircle
int inCircle (point p1, point p2, point p3, point &ctr, double &r) {
    r = rInCircle (p1, p2, p3);
    if (fabs(r) < EPS) return 0; // no inCircle center

    line l1, l2; // compute these two angle bisectors
    double ratio = dist (p1, p2) / dist (p1, p3);
    point p = translate (p2, scale (toVec (p2, p3), ratio / (1 + ratio)));
    pointsToLine (p1, p, l1);

    ratio = dist (p2, p1) / dist (p2, p3);
    p = translate (p1, scale (toVec (p1, p3), ratio / (1 + ratio)));
    pointsToLine (p2, p, l2);

    areIntersect(l1, l2, ctr); // get their intersection point
    return 1;
}

// returns the perimeter, which is the sum of Euclidian distances
// of consecutive line segments (polygon edges)
double perimeter (const vector<point> &P) {
    double result = 0.0;
    for (int i = 0; i < (int) P.size() - 1; i++) // remember that P[0] = P[n]
        result += dist (P[i], P[i+1]);
    return result;
}

// returns the area, which is half the determinant
double area (const vector<point> &P) {
    double result = 0.0, x1, y1, x2, y2;
    for (int i = 0; i < (int) P.size() - 1; i++) {
        x1 = P[i].x; x2 = P[i+1].x;
        y1 = P[i].y; y2 = P[i+1].y;
        result += (x1 * y2 - x2 * y1);
    }
    return fabs(result) / 2.0;
}

void solve(){
    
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