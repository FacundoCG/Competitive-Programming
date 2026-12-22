#include <bits/stdc++.h>
using namespace std;

#define forn(i, n) for (int i = 0; i < n; i++)
#define dforn(i, n) for (int i = (n)-1; i >= 0; i--)
#define forsn(i, s, n) for (int i = (s); i < n; i++)
#define pb push_back
#define all(c) (c).begin(), (c).end()
#define SIZE(c) int((c).size())
#define DBG(x) cerr << #x << " = " << (x) << endl
#define RAYA cerr << "-----------------------------\n"

using ll = long long;
using ii = pair<ll, ll>;
using vii = vector<ii>;
using vl = vector<ll>;
const int MAX_Q = 2e5;

ll res[MAX_Q];

const ll MAX_VALUE = 1e12;
const ll MAX_N_OF_NODES = 8e6;

ll leftChild[MAX_N_OF_NODES];
ll rightChild[MAX_N_OF_NODES];
int sumOfVertex[MAX_N_OF_NODES];

struct SegmentTreeSparse{
	int vertex = 1;
	ll n = MAX_VALUE+1;
	int new_vertex(){ return ++vertex; }
	
	int query(ll v, ll tl, ll tr, ll l, ll r){
		if (v == 0 || tr < l || r < tl) return 0;
		if (l <= tl && tr <= r) return sumOfVertex[v];
		ll tm = (tl+tr)/2;
		return query(leftChild[v], tl, tm, l, r)+query(rightChild[v], tm+1, tr, l, r);
	}
	
	ll makeQuery(ll l){ return query(1, 0, n-1, l, n-1);}
	
	ll getLeftChild(ll v){ return (leftChild[v] != 0) ? leftChild[v] : (leftChild[v] = new_vertex()); }
	ll getRightChild(ll v){ return (rightChild[v] != 0) ? rightChild[v] : (rightChild[v] = new_vertex()); }
	
	void update(ll v, ll l, ll r, ll pos, int x){
		if (l == r) sumOfVertex[v] += x;
		else {
			ll m = (l+r)/2;
			if (pos <= m) update(getLeftChild(v), l, m, pos, x);
			else update(getRightChild(v), m+1, r, pos, x);
			sumOfVertex[v] = sumOfVertex[leftChild[v]] + sumOfVertex[rightChild[v]];
		}
	}
	
	void makeUpdate(ll pos, int x){ update(1, 0, n-1, pos, x);}
} T;

struct Elem{
	ll x, y, z;
	int id;
	Elem(ll _x = -1, ll _y = -1, ll _z = -1, int _id = MAX_Q)
		: x(_x), y(_y), z(_z), id(_id){}
		
	bool operator<(Elem &other) const{
		if (x != other.x) return x < other.x;
		return id < other.id;
	}
	
	int isQuery(){ return id != MAX_Q; }
};

ostream & operator <<(ostream &os, const Elem &e){
	os << "{x: " << e.x << ", ";
	os << "y: " << e.y << ", ";
	os << "z: " << e.z << ", ";
	os << "id: " << e.id << "}";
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

vector<Elem> A;

bool sortByY(Elem e1, Elem e2){
	if (e1.y != e2.y) return e1.y < e2.y;
	return e1.id < e2.id;
}

void cdq(int l, int r){
	if (l >= r) return ;
	int m = (l+r)/2;
	
	// Fijate lo que aportan los puntos de [m+1, r] en las queries de [l, m]
	vector<Elem> B;
	forsn(i, l, m+1) if (A[i].isQuery()) B.pb(A[i]);
	forsn(i, m+1, r+1) if (!A[i].isQuery()) B.pb(A[i]);
	
	sort(all(B), sortByY);
	dforn(i, SIZE(B)){
		Elem e = B[i];
		if (e.isQuery()) res[e.id] += T.makeQuery(e.z);
		else T.makeUpdate(e.x+e.y, 1);
	}
	
	dforn(i, SIZE(B)){
		Elem e = B[i];
		if (!e.isQuery()) T.makeUpdate(e.x+e.y, -1);
	}
	
	cdq(l, m);
	cdq(m+1, r);
	
	// Me quedan puntos [y, z] contra (x, y). Mi objetivo es que: x+y >= z 
}

int main(){
	cin.tie(0);
	cin.sync_with_stdio(0);
	
	int n, q; cin >> n >> q;
	
	forn(_, n){
		ll x, y; cin >> x >> y;
		A.pb(Elem(x, y));
	}
	
	forn(i, q){
		ll x, y, z; cin >> x >> y >> z;
		A.pb(Elem(x, y, z, i));
	}
	
	sort(all(A));
	cdq(0, SIZE(A)-1);
	forn(i, q) cout << res[i] << "\n";
	
	return 0;
}
