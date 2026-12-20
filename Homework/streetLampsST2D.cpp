#include <bits/stdc++.h>
using namespace std;

#define forn(i, n) for (int i = 0; i < (n); i++)
#define forsn(i, s, n) for (int i = (s); i < (n); i++)
#define fst first
#define snd second
#define pb push_back
#define SIZE(c) int((c).size())

using vi = vector<int>;
using ii = pair<int, int>;
using ll = long long;

const int INF = 1e9;
const int MAX_N = 4e5;
int A[MAX_N];

struct SegmentTreeSparse{
	struct Node{ 
		ll weight = 0; 
		int l = 0, r = 0; 
	};
	vector<Node> tree = {Node(), Node()}; 
	int new_node(){
		tree.pb(Node());
		return SIZE(tree)-1;
	}
		
	int leftChild(int node){
		if (tree[node].l == 0) tree[node].l = new_node();
		return tree[node].l;			
	}
		
	int rightChild(int node){
		if (tree[node].r == 0) tree[node].r = new_node();
		return tree[node].r;			
	}
		
	void update(int node, int l, int r, int l_q, int r_q, ll x){
		if (r_q < l || r < l_q) return ;
		if (l_q <= l && r <= r_q){
			tree[node].weight += x;
			return ;
		}
		int m = (l+r)/2;			
		if (l_q <= m) update(leftChild(node), l, m, l_q, r_q, x);
		if (m+1 <= r_q) update(rightChild(node), m+1, r, l_q, r_q, x);
	}
		
	ll query(int node, int l, int r, int pos){
		ll res = tree[node].weight;
		if (l == r) return res;
		int m = (l+r)/2;
		if (pos <= m && tree[node].l != 0) res += query(tree[node].l, l, m, pos);
		else if (pos > m && tree[node].r != 0)res += query(tree[node].r, m+1, r, pos);
		return res;
	}
};

struct SegmentTree2D{
	SegmentTreeSparse tree[MAX_N*4];
	int n = MAX_N;
	
	SegmentTree2D(){}
	
	void update(int v, int tl, int tr, int l_q, int r_q, int l_y, int r_y, ll x){
		if (tr < l_q || r_q < tl) return;
		if (l_q <= tl && tr <= r_q){
			tree[v].update(1, 0, n-1, l_y, r_y, x);
			return ;
		}
		
		int tm = (tl+tr)/2;
		if (l_q <= tm) update(2*v, tl, tm, l_q, r_q, l_y, r_y, x);
		if (tm+1 <= r_q) update(2*v+1, tm+1, tr, l_q, r_q, l_y, r_y, x);
	}
	
	void makeUpdate(int l_q, int r_q, int l_y, int r_y, ll x){ update(1, 0, n-1, l_q, r_q, l_y, r_y, x);}
	
	ll query(int v, int tl, int tr, int pos_q, int pos_y){
		ll res = tree[v].query(1, 0, n-1, pos_y);
		if (tl == tr) return res;
		int tm = (tl+tr)/2;
		if (pos_q <= tm) res += query(2*v, tl, tm, pos_q, pos_y);
		else res += query(2*v+1, tm+1, tr, pos_q, pos_y);
		return res;
	}
	
	ll makeQuery(int pos_q, int pos_y){ return query(1, 0, n-1, pos_q, pos_y);}
} T;

set<ii> activeIntervals;

ii getActiveInterval(int pos){
	auto it = --activeIntervals.lower_bound(make_pair(pos, INF));
	return *it;
}

void turnOff(ii p, int pos){
	activeIntervals.erase(p);
	int l = p.fst, r = p.snd;
	if (l <= pos-1) activeIntervals.insert(make_pair(l, pos-1));
	if (pos+1 <= r) activeIntervals.insert(make_pair(pos+1, r));
}

int n, q;
ii turnOn(int pos){
	int l = pos, r = pos;
	if (pos-1 >= 0 && A[pos-1]){
		ii p1 = getActiveInterval(pos-1);
		l = p1.fst;
		activeIntervals.erase(p1);
	} 
	if (pos+1 < n && A[pos+1]){
		ii p2 = getActiveInterval(pos+1);
		r = p2.snd;
		activeIntervals.erase(p2);
	} 
	activeIntervals.insert(make_pair(l, r));
	return make_pair(l, r);
}

bool isActive(int l, int r){
	if (!A[l]) return false;
	auto [_, R] = getActiveInterval(l); 
	return r <= R;
}

int main(){
	cin.tie(0);
	cin.sync_with_stdio(0);
	
	cin >> n >> q;
	forn(i, n){
		char c; cin >> c;
		A[i] = (int) c - '0';
	}
	
	forn(i, n){
		if (!A[i]) continue;
		int j = i;
		while (j+1 < n && A[j+1]) j++;
		activeIntervals.insert(make_pair(i, j));
		i = j+1;
	}
		
	forsn(t, 1, q+1){
		string s; cin >> s;
		if (s == "toggle"){
			int pos; cin >> pos; pos--;
			if (A[pos]){ 
				auto [l, r] = getActiveInterval(pos); 
				T.makeUpdate(l, pos, pos, r, t);
				turnOff(make_pair(l, r), pos);
			} else {
				auto [l, r] = turnOn(pos);
				T.makeUpdate(l, pos, pos, r, -t);
			}
			A[pos] ^= 1;
		} else {
			int l, r; cin >> l >> r;
			l--; r -= 2;
			int res = t*isActive(l, r);
			res += T.makeQuery(l, r); 
			cout << res << "\n";
		}
	}
	
	return 0;
}
