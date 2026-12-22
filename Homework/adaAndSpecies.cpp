#include <bits/stdc++.h>
using namespace std;

#define forn(i, n) for (int i = 0; i < (n); i++)
#define forsn(i, s, n) for (int i = (s); i < (n); i++)
#define SIZE(c) int((c).size())
#define all(c) (c).begin(), (c).end()
#define pb push_back
#define DBG(x) cerr << #x << " = " << (x) << endl
#define RAYA cerr << " ------------------------\n"

const int MAX_N = 3e5+1;
using ll = long long;

struct SegmentTree{
	int n = MAX_N-1;
	int B[4*MAX_N];
	
	int query(int v, int tl, int tr, int l, int r){
		if (tr < l || r < tl) return 0;
		if (l <= tl && tr <= r) return B[v];
		int tm = (tl+tr)/2;
		return query(2*v, tl, tm, l, r) + query(2*v+1, tm+1, tr, l, r);
	}
	
	int makeQuery(int r){ return query(1, 0, n-1, 0, r);}
	
	void update(int v, int l, int r, int pos, int x){
		if (l == r) B[v] += x;
		else {
			int m = (l+r)/2;
			if (pos <= m) update(2*v, l, m, pos, x);
			else update(2*v+1, m+1, r, pos, x);
			B[v] = B[2*v] + B[2*v+1];
		}
	}
	
	void makeUpdate(int pos, int x){ update(1, 0, n-1, pos, x);}
} T;

struct Point{
	int x = 0, y = 0, z = 0, w = 0;
	int id = -1;
	int isQuery = 0, isPoint = 0;
	bool isUsablePoint() { return isPoint == 2 && isQuery == 0; }
	bool isUsableQuery() { return isQuery == 2 && isPoint == 0; }
};

ostream & operator <<(ostream &os, const Point &P){
	cout << "{x:" << P.x << ", ";
	cout << "y:" << P.y << ", ";
	cout << "z:" << P.z << ", ";
	cout << "w:" << P.w << ", ";
	cout << "id:" << P.id << "}";
	return os;
}

template<typename T>
ostream & operator <<(ostream &os, const vector<T> &v){
	os << "[";
	forn(i, SIZE(v)){
		if (i > 0) os << ",";
		os << v[i];
	}
	return os << "]";
}

bool sortByX(Point p1, Point p2){ return p1.x < p2.x; }
bool sortByY(Point p1, Point p2){ return p1.y < p2.y; }
bool sortByZ(Point p1, Point p2){ return p1.z < p2.z; }
bool sortByW(Point p1, Point p2){ return p1.w < p2.w; }

int res[MAX_N];

void cdqz(int l, int r, vector<Point> &Pz){
	if (l >= r) return ;
	int m = (l+r)/2;
	
	vector<Point> Pl, Pr;
	forsn(i, l, m+1) Pl.pb(Pz[i]);
	forsn(i, m+1, r+1) Pr.pb(Pz[i]);
	cdqz(0, SIZE(Pl)-1, Pl);
	cdqz(0, SIZE(Pr)-1, Pr);
	
	for (Point &p : Pl) if (p.isUsablePoint()) T.makeUpdate(p.w, 1);
	for (Point p : Pr) if (p.isUsableQuery()) res[p.id] += T.makeQuery(p.w);
	for (Point &p : Pl)if (p.isUsablePoint()) T.makeUpdate(p.w, -1);
}

void cdqy(int l, int r, vector<Point> &Py){
	if (l >= r) return ;
	int m = (l+r)/2;
	
	vector<Point> Pl, Pr;
	forsn(i, l, m+1) Pl.pb(Py[i]);
	forsn(i, m+1, r+1) Pr.pb(Py[i]);
	cdqy(0, SIZE(Pl)-1, Pl);
	cdqy(0, SIZE(Pr)-1, Pr);
	
	vector<Point> Pz;
	for (Point p : Pl) {
		p.isPoint++;
		Pz.pb(p);
	}
	
	for (Point p : Pr) {
		p.isQuery++;
		Pz.pb(p);
	}
	sort(all(Pz), sortByZ);
	cdqz(0, SIZE(Pz)-1, Pz);
}

void cdqx(int l, int r, vector<Point> &Px){
	if (l >= r) return ;
	int m = (l+r)/2;
	
	vector<Point> Pl, Pr;
	forsn(i, l, m+1) Pl.pb(Px[i]);
	forsn(i, m+1, r+1) Pr.pb(Px[i]);
	cdqx(0, SIZE(Pl)-1, Pl);
	cdqx(0, SIZE(Pr)-1, Pr);

	vector<Point> Py;
	for (Point p : Pl) {
		p.isPoint++;
		Py.pb(p);
	}
	
	for (Point p : Pr) {
		p.isQuery++;
		Py.pb(p);
	}
	
	sort(all(Py), sortByY);
	cdqy(0, SIZE(Py)-1, Py);
}

int main(){
	cin.tie(0);
	cin.sync_with_stdio(0);
	
	int n; cin >> n;
	
	vector<Point> Px(n);	
	forn(i, n) {
		cin >> Px[i].x >> Px[i].y >> Px[i].z >> Px[i].w;
		Px[i].id = i;
	}
	
	sort(all(Px), sortByX);
	cdqx(0, SIZE(Px)-1, Px);
		
	int goodPoints = 0;
	forn(i, n) goodPoints += (res[i] == 0); 
	cout << goodPoints << "\n";
	return 0;
}
