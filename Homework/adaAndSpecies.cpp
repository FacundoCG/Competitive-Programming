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
using vb = vector<bool>;

struct Point{
	int x = 0, y = 0, z = 0, w = 0;
	int id = -1;
	int isQuery = 0, isPoint = 0;
	bool isUsablePoint() { return isPoint == 1 && isQuery == 0; }
	bool isUsableQuery() { return isQuery == 1 && isPoint == 0; }
};

bool sortByX(const Point &p1, const Point &p2){ return p1.x < p2.x; }
bool sortByY(const Point &p1, const Point &p2){ return p1.y < p2.y; }
bool sortByZ(const Point &p1, const Point &p2){ return p1.z < p2.z; }
bool sortByW(const Point &p1, const Point &p2){ return p1.w < p2.w; }

int res[MAX_N];

struct Data{
	vector<Point> sortedPoints;
	vb isPoint;
};

template<typename Compare>
Data merge(vector<Point> &L, vector<Point> &R, Compare cmp){
	Data resSorted;
	int i = 0, j = 0;
	while (i < SIZE(L) || j < SIZE(R)){
		if (i < SIZE(L) && j < SIZE(R) && cmp(L[i], R[j])){
			resSorted.sortedPoints.pb(L[i++]);
			resSorted.isPoint.pb(true);
		} else if (i < SIZE(L) && j < SIZE(R) && cmp(R[j], L[i])){
			resSorted.sortedPoints.pb(R[j++]);
			resSorted.isPoint.pb(false);
		} else if (i < SIZE(L)){
			resSorted.sortedPoints.pb(L[i++]);
			resSorted.isPoint.pb(true);
		} else {
			resSorted.sortedPoints.pb(R[j++]);
			resSorted.isPoint.pb(false);
		}
	}
	return resSorted;
}

vector<Point> cdqy(int l, int r, vector<Point> &Py){
	if (l == r) return {Py[l]};
	if (l > r) return vector<Point>();
	int m = (l+r)/2;
	vector<Point> L = cdqy(l, m, Py);
	vector<Point> R = cdqy(m+1, r, Py);
	Data d = merge(L, R, sortByZ);
	int minW = MAX_N;
	forn(i, SIZE(d.sortedPoints)){
		if (d.isPoint[i] && d.sortedPoints[i].isUsablePoint()) minW = min(minW, d.sortedPoints[i].w);
		else if (!d.isPoint[i] && d.sortedPoints[i].isUsableQuery()) res[d.sortedPoints[i].id] += (minW < d.sortedPoints[i].w);
	}
	return d.sortedPoints;
}

vector<Point> cdqx(int l, int r, vector<Point> &Px){
	if (l > r) return vector<Point>();
	if (l == r) return {Px[l]};
	int m = (l+r)/2;
	vector<Point> L = cdqx(l, m, Px), R = cdqx(m+1, r, Px);
	Data d = merge(L, R, sortByY);
	vector<Point> Py = d.sortedPoints;
	forn(i, SIZE(d.sortedPoints)) Py[i].isPoint += (d.isPoint[i]);
	forn(i, SIZE(d.sortedPoints)) Py[i].isQuery += (!d.isPoint[i]);
	cdqy(0, SIZE(Py)-1, Py);
	return d.sortedPoints;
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
