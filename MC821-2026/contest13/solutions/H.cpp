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
    ld x, y; // default constructor
    point() { x = y = 0.0; }
    
    // user-defined
    point(ld _x, ld _y) : x(_x), y(_y) {}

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

struct line { ld a, b, c; }; // a way to represent a line

// name: vec is different from STL vector
struct vec { 
    ld x, y; 
    vec(ld _x, ld _y) : x(_x), y(_y) {} 
};

// ================= //
// === FUNCTIONS === //
// ================= //

// === Euclidean distance === //
// hypot(dx, dy) returns sqrt(dx * dx + dy * dy)
// return ld
ld dist(point p1, point p2) {
    return hypot(p1.x - p2.x, p1.y - p2.y); 
}

// === Point rotation === //
ld DEG_to_RAD(ld d) { 
    return d * PI / 180.0; 
}

// rotate p by theta degrees CCW w.r.t origin (0,0)
point rotate(point p, ld theta) {
    ld rad = DEG_to_RAD(theta); // multiply theta with PI / 180.0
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
        l.a = -(ld)(p1.y - p2.y) / (p1.x - p2.x);
        l.b = 1.0; // IMPORTANT: we fix the value of b to 1.0
        l.c = -(ld)(l.a * p1.x) - p1.y;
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
vec scale(vec v, ld s) {
    return vec(v.x * s, v.y * s); 
}

// translate p according to v
point translate(point p, vec v) {
    return point(p.x + v.x, p.y + v.y); 
}

// === Distance from point to line/segment === //
ld dot(vec a, vec b) { 
    return (a.x * b.x + a.y * b.y); 
}

ld norm_sq(vec v) { 
    return v.x * v.x + v.y * v.y; 
}

// returns the distance from p to the line defined by
// two points a and b (a and b must be different)
// the closest point is stored in the 4th parameter (byref)
ld distToLine(point p, point a, point b, point &c) {
    // formula: c = a + u * ab
    vec ap = toVec(a, p), ab = toVec(a, b);
    ld u = dot(ap, ab) / norm_sq(ab);
    c = translate(a, scale(ab, u)); // translate a to c
    return dist(p, c); // Euclidean distance between p and c
}

// returns the distance from p to the line segment ab defined by
// two points a and b (still OK if a == b)
// the closest point is stored in the 4th parameter (byref)
ld distToLineSegment(point p, point a, point b, point &c) {
    vec ap = toVec(a, p), ab = toVec(a, b);
    ld u = dot(ap, ab) / norm_sq(ab);
    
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
ld angle(point a, point o, point b) {
    vec oa = toVec(o, a), ob = toVec(o, b);
    return acos(dot(oa, ob) / sqrt(norm_sq(oa) * norm_sq(ob))); 
}

// === Cross product and collinearity === //
ld cross(vec a, vec b) { 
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

// returns true if point p is on the line segment ab
bool onSegment(point p, point a, point b) {
    return collinear(a, b, p) && dot(toVec(a, p), toVec(b, p)) <= EPS;
}

// === Circles === //

int insideCircle (point_i p, point_i c, int r) { // all integer version
    int dx = p.x - c.x, dy = p.y - c.y; // all integer
    int Euc = dx * dx + dy * dy, rSq = r * r;
    return Euc < rSq ? 0 : Euc == rSq ? 1 : 2; //inside/border/outside
}

ld perimeter(ld ab, ld bc, ld ca) {
    return ab + bc + ca;
}

ld area(ld ab, ld bc, ld ca) {
    ld s = 0.5 * perimeter(ab, bc, ca);
    return sqrt(s * (s - ab) * (s - bc) * (s - ca));
}

ld rInCircle (ld ab, ld bc, ld ca) {
    return area (ab, bc, ca) / (0.5 * perimeter (ab, bc, ca));
}

ld rInCircle (point a, point b, point c) {
    return rInCircle (dist (a, b), dist(b, c), dist (c, a));
}

ld rCircumCircle(ld ab, ld bc, ld ca) {
    return ab * bc * ca / (4.0 * area(ab, bc, ca));
}

// assumption: the required points/lines functions have been written
// returns 1 if there is an inCircle center, returns 0 otherwise
// if this function returns 1, ctr will be the inCircle center
// and r is the same as rInCircle
int inCircle (point p1, point p2, point p3, point &ctr, ld &r) {
    r = rInCircle (p1, p2, p3);
    if (fabs(r) < EPS) return 0; // no inCircle center

    line l1, l2; // compute these two angle bisectors
    ld ratio = dist (p1, p2) / dist (p1, p3);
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
ld perimeter (const vector<point> &P) {
    ld result = 0.0;
    for (int i = 0; i < (int) P.size() - 1; i++) // remember that P[0] = P[n]
        result += dist (P[i], P[i+1]);
    return result;
}

// returns the area, which is half the determinant
ld area (const vector<point> &P) {
    ld result = 0.0, x1, y1, x2, y2;
    for (int i = 0; i < (int) P.size() - 1; i++) {
        x1 = P[i].x; x2 = P[i+1].x;
        y1 = P[i].y; y2 = P[i+1].y;
        result += (x1 * y2 - x2 * y1);
    }
    return fabs(result) / 2.0;
}

// returns true if the polygon is convex
bool isConvex (const vector<point> &P) {
    int sz = (int)P.size();
    if (sz <= 3) return false; // a point/sz = 2 or a line/sz = 3 is not convex
    bool isLeft = ccw (P[0], P[1], P[2]); // remember one result
    for (int i = 1; i < sz - 1; i++) // then compare with the others
        if (ccw(P[i], P[i+1], P[(i+2) == sz ? 1 : i+2]) != isLeft)
            return false; // different sign -> this polygon is concave
    return true; // this polygon is convex
}

// returns true if point p is in either convex/concave polygon P
bool inPolygon (point pt, const vector<point> &P) {
    if ((int)P.size() == 0) return false;
    // check if pt is on any of the edges of the polygon
    for (int i = 0; i < (int)P.size()-1; i++) {
        if (onSegment(pt, P[i], P[i+1]))
            return true;
    }
    ld sum = 0; // assume the first vertex is equal to the last vertex
    for (int i = 0; i < (int) P.size()-1; i++) {
        if (ccw(pt, P[i], P[i+1]))
            sum += angle (P[i], pt, P[i+1]); // left turn/ccw
        else sum -= angle (P[i], pt, P[i+1]); // right turn/cw
    }
    return fabs (fabs (sum) - 2*PI) < EPS;
}

// line segment p-q intersect with line A-B.
// / if they do not intersect, the intersection point is undefined
point lineIntersectSeg (point p, point q, point A, point B) {
    point s;
    line l1, l2;
    pointsToLine(p, q, l1);
    pointsToLine(A, B, l2);
    areIntersect(l1, l2, s);
    return s;
}

// cuts polygon Q along the line formed by point a -> point b
// (note: the last point must be the same as the first point)
vector<point> cutPolygon (point a, point b, const vector<point> &Q) {
    vector<point> P;
    for (int i = 0; i < (int) Q.size(); i++) {
        ld left1 = cross (toVec(a, b), toVec(a, Q[i])), left2 = 0;
        if (i != (int) Q.size()-1) left2 = cross (toVec(a, b), toVec(a, Q[i+1]));
        if (left1 > -EPS) P.push_back (Q[i]); // Q[i] is on the left of ab
        if (left1 * left2 < -EPS) // edge (Q[i], Q[i+1]) crosses line ab
            P.push_back (lineIntersectSeg (Q[i], Q[i+1], a, b));
    }
    if (!P.empty() && !(P.back() == P.front()))
        P.push_back (P.front()); // make P's first point = P's last point
    return P;
}

point pivot;

bool angleCmp (point a, point b) { // angle-sorting function
    if (collinear (pivot, a, b)) // special case
        return dist (pivot, a) < dist (pivot, b); // check which one is closer
    ld d1x = a.x - pivot.x, d1y = a.y - pivot.y;
    ld d2x = b.x - pivot.x, d2y = b.y - pivot.y;
    return (atan2 (d1y, d1x) - atan2 (d2y, d2x)) < 0; // compare two angles
}

// returns a list of points on the convex hull in counter-clockwise order
vector<point> CH(vector<point> P) { // the content of P may be reshuffled
    int i, j, n = (int) P.size();
    if (n <= 3) {
        if (!(P[0] == P[n-1])) P.push_back(P[0]); // safeguard from corner case
        return P; // special case, the CH is P itself
    }

    // first, find P0 = point with lowest Y and if tie rightmost X
    int P0 = 0;
    for (i = 1; i < n; i++)
        if (P[i].y < P[P0].y || (P[i].y == P[P0].y && P[i].x > P[P0].x))
            P0 = i;

    point temp = P[0]; P[0] = P[P0]; P[P0] = temp; // swap P[P0] with P[0]

    // second, sort points by angle w.r.t. pivot P0
    pivot = P[0]; // use this global variable as reference
    sort(++P.begin(), P.end(), angleCmp); // we do not sort P[0]

    // third, the ccw tests
    vector<point> S;
    S.push_back(P[n-1]); S.push_back(P[0]); S.push_back(P[1]); // initial S
    i = 2; // then, we check the rest
    while (i < n) { // note: N must be >= 3 for this method to work
        j = (int)S.size() - 1;
        if (ccw(S[j-1], S[j], P[i])) S.push_back(P[i++]); // left turn, accept
        else S.pop_back(); // or pop the top of S until we have a left turn
    }
    return S; // return the result
}

void solve(){
    int n;
    cin >> n;
    vector<point> C(n+1);
    vector<point> T(4);
    for (int i = 0; i < n; i++) {
        cin >> C[i].x >> C[i].y;
        if  (i < 3) 
            T[i] = C[i];
    }
    C[n] = C[0];
    T[3] = T[0];
    if (n == 3) {
        cout << "1 2 3" << endl;
        return;
    }
    int first_point = 1, last_point = 3;
    while (collinear(T[0], T[1], T[2])) {
        if (onSegment(T[2], T[0], T[1])) {
            T[0] = T[2];
            T[3] = T[0];
            first_point = last_point;
        }
        T[2] = C[last_point];
        last_point++;
    }
    for (int i = last_point; i < n; i++) {
        if (inPolygon(C[i], T)) {
            if (collinear(T[0], T[1], C[i])) {
                T[0] = C[i];
                T[3] = T[0];
                first_point = i+1;
            }
            else {
                T[2] = C[i];
                last_point = i+1;
            }
        }
    }
    cout << first_point << " 2 " << last_point << endl;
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