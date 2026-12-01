#include <bits/stdc++.h>
using namespace std;

#define forn(i, n) for (int i = 0; i < (n); i++)

using vi = vector<int>;
using ii = pair<int, int>;

#define DBG(x) cerr << #x << " = " << (x) << endl
#define RAYA cerr << "---------------------------------\n" 

#define fst first
#define snd second
#define SIZE(c) int((c).size())

const int MAX_N = 4e6;
int B[MAX_N];

struct SegmentTree{
	int n;
		
	SegmentTree(vi &A) : n(SIZE(A)){
		build(1, 0, n-1, A);
	}
	
	void build(int v, int l, int r, vi &A){
		if (l == r) B[v] = A[l];
		else {
			int m = (l+r)/2;
			build(2*v, l, m, A);
			build(2*v+1, m+1, r, A);
			B[v] = B[2*v] + B[2*v+1];
		}
	}
	
	int query(int v, int tl, int tr, int l, int r){
		if (tr < l || r < tl) return 0;
		if (l <= tl && tr <= r) return B[v];
		int tm = (tl+tr)/2;
		return query(2*v, tl, tm, l, r) + query(2*v+1, tm+1, tr, l, r);
	}
	
	int makeQuery(int l, int r){ return query(1, 0, n-1, l, r); }
	
	void update(int v, int tl, int tr, int pos, int x){
		if (tl == tr) B[v] = x;
		else {
			int tm = (tl+tr)/2;
			if (pos <= tm) update(2*v, tl, tm, pos, x);
			else update(2*v+1, tm+1, tr, pos, x);
			B[v] = B[2*v] + B[2*v+1];
		}
	}
	
	void makeUpdate(int pos, int x){ return update(1, 0, n-1, pos, x); }
	
	ii bs(int v, int tl, int tr, int l, int r, int x){
		if (tr < l || r < tl) return make_pair(-1, x);
		if (l <= tl && tr <= r && B[v] <= x) return make_pair(-1, x-B[v]);
		if (tl == tr) return make_pair(tr, -1);
		  
		int tm = (tl + tr)/2;
		ii resL = bs(2*v, tl, tm, l, r, x);
		if (resL.fst != -1) return resL;
		return bs(2*v+1, tm+1, tr, l, r, resL.snd);
	}
	
	int findSuffixGreaterThan(int l, int r, int x){ return bs(1, 0, n-1, l, r, x).fst; }
};

int n;

int main(){
	cin.tie(0);
	cin.sync_with_stdio(0);
	
	cin >> n;
	vi P(2*n, 1);
	SegmentTree T(P);
	
	int currentPos = 0;
	forn(_, n-1){
		int jump; cin >> jump;		
		int longitudCiclo = T.makeQuery(currentPos, currentPos+n-1);
		jump %= longitudCiclo;
		
		int eliminatedPlayer = T.findSuffixGreaterThan(currentPos, currentPos+n-1, jump) % n;
		cout << eliminatedPlayer+1 << " ";
		
		T.makeUpdate(eliminatedPlayer, 0);
		T.makeUpdate(eliminatedPlayer+n, 0);		
		currentPos = T.findSuffixGreaterThan(eliminatedPlayer, eliminatedPlayer+n-1, 0) % n;
	}
	
	cout << "\n";
	cout << currentPos+1 << "\n";
	
	return 0;
}
