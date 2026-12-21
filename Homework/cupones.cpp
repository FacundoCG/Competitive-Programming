#include <bits/stdc++.h>

using namespace std;

#define forn(i, n) for (int i = 0; i < (n); i++)
#define pb push_back
#define SIZE(c) int((c).size())

using ll = long long;
using vl = vector<ll>;
const ll MAX_VALUE = 2e13;

const int MAX_N = 3e6;

int leftChild[MAX_N], rightChild[MAX_N];
vl sumAlt = {0, 0};
vector<int8_t> parity = {0, 0};

struct SegmentTree{
	ll n = MAX_VALUE;
	int vertex = 1;
	int new_node(){ 
		sumAlt.pb(0);
		parity.pb(0);
		assert(SIZE(sumAlt) < MAX_N);
		return SIZE(sumAlt)-1; 
	}
	int leftChildOf(int v){ return ((leftChild[v] != 0) ? leftChild[v] : (leftChild[v] = new_node())); }
	int rightChildOf(int v){ return ((rightChild[v] != 0) ? rightChild[v] : (rightChild[v] = new_node())); }
	
	void update(int v, ll tl, ll tr, ll pos, ll x){
		if (tl == tr) {
			sumAlt[v] ^= x;
			parity[v] ^= 1;
			return ;
		}
		
		ll tm = (tl+tr)/2;
		if (pos <= tm) update(leftChildOf(v), tl, tm, pos, x);
		else update(rightChildOf(v), tm+1, tr, pos, x);
		sumAlt[v] = sumAlt[rightChild[v]];
		if (parity[rightChild[v]] == 0) sumAlt[v] += sumAlt[leftChild[v]];
		else sumAlt[v] -= sumAlt[leftChild[v]];
		parity[v] = parity[leftChild[v]] ^ parity[rightChild[v]];
	}
	
	void makeUpdate(ll pos, ll x){ update(1, 0, n-1, pos, x);}
	
	ll makeQuery(){ return sumAlt[1];}
} T;

ll S = 0;

ll agregar(ll x){
	S += x;
	T.makeUpdate(x, x);
	return (S+T.makeQuery())/2;
}

ll sacar(ll x){
	S -= x;
	T.makeUpdate(x, x);
	return (S+T.makeQuery())/2;
}
