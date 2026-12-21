#include <bits/stdc++.h>

using namespace std;

#define forn(i, n) for (int i = 0; i < (n); i++)
#define pb push_back
#define SIZE(c) int((c).size())

using ll = long long;
const ll MAX_VALUE = 2e13;

struct Info{
	ll sumAlt = 0;
	int nOfElems = 0;
};

const int MAX_N = 3e6;

int leftChild[MAX_N], rightChild[MAX_N];

struct SegmentTree{
	ll n = MAX_VALUE;
	int vertex = 1;
	vector<Info> tree = {Info(), Info()};
	int new_node(){ 
		tree.pb(Info());
		return SIZE(tree)-1; 
	}
	int leftChildOf(int v){ return ((leftChild[v] != 0) ? leftChild[v] : (leftChild[v] = new_node())); }
	int rightChildOf(int v){ return ((rightChild[v] != 0) ? rightChild[v] : (rightChild[v] = new_node())); }
	
	Info combine(Info l, Info r){
		Info res = r;
		if (r.nOfElems % 2 == 0) res.sumAlt += l.sumAlt;
		else res.sumAlt -= l.sumAlt;
		res.nOfElems += l.nOfElems;
		return res;
	}
	
	void update(int v, ll tl, ll tr, ll pos, ll x){
		if (tl == tr) {
			tree[v].sumAlt ^= x;
			tree[v].nOfElems ^= 1;
			return ;
		}
		
		ll tm = (tl+tr)/2;
		if (pos <= tm) update(leftChildOf(v), tl, tm, pos, x);
		else update(rightChildOf(v), tm+1, tr, pos, x);
		tree[v] = combine(tree[leftChild[v]], tree[rightChild[v]]);
	}
	
	void makeUpdate(ll pos, ll x){ update(1, 0, n-1, pos, x);}
	
	Info query(int v, ll tl, ll tr, ll l, ll r){
		if (tr < l || r < tl || v == 0) return Info();
		if (l <= tl && tr <= r) return tree[v];
		ll tm = (tl+tr)/2;
		return combine(query(leftChild[v], tl, tm, l, r), query(rightChild[v], tm+1, tr, l, r));
	}
	
	Info makeQuery(){ return query(1, 0, n-1, 0, n-1);}
} T;

ll S = 0;

ll agregar(ll x){
	S += x;
	T.makeUpdate(x, x);
	return (S+T.makeQuery().sumAlt)/2;
}

ll sacar(ll x){
	S -= x;
	T.makeUpdate(x, x);
	return (S+T.makeQuery().sumAlt)/2;
}