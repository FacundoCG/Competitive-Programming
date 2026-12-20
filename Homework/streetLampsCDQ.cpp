#include <bits/stdc++.h>
using namespace std;

#define forn(i, n) for (int i = 0; i < (n); i++)
#define forsn(i, s, n) for (int i = (s); i < (n); i++)
#define esta(x, c) ((c).find(x) != (c).end())
#define pb push_back
#define fst first
#define snd second
#define all(c) (c).begin(), (c).end()
#define DBG(x) cerr << #x << " = " << (x) << endl;
#define RAYA cerr << "------------------------------------\n";

using vi = vector<int>;
using ii = pair<int, int>;

const int MAX_N = 4e5;
int res[MAX_N];

struct SegmentTree{
	int n = MAX_N-1;
	int B[4*MAX_N];
	
	SegmentTree(){}
	
	int query(int v, int tl, int tr, int l, int r){
		if (tr < l || r < tl) return 0;
		if (l <= tl && tr <= r) return B[v];
		int tm = (tl+tr)/2;
		return query(2*v, tl, tm, l, r) + query(2*v+1, tm+1, tr, l, r);
	}
	
	int makeQuery(int l, int r){ return query(1, 0, n-1, l, r);}
	
	void update(int v, int tl, int tr, int pos, int x){
		if (tl == tr) B[v] += x;
		else {
			int tm = (tl+tr)/2;
			if (pos <= tm) update(2*v, tl, tm, pos, x);
			else update(2*v+1, tm+1, tr, pos, x);
			B[v] = B[2*v] + B[2*v+1];
		}
	}
	
	void makeUpdate(int pos, int x){ update(1, 0, n-1, pos, x);}
} T;

set<int> bitOn, bitOff;
struct Query{
	int id;
	int pos, l, r;
	Query(int _id = -1, int _pos = -1, int _l = -1, int _r = -1)
		: id(_id), pos(_pos), l(_l), r(_r){}
		
	bool isUpdate(){return pos != -1; }
};

Query queries[MAX_N];

int flipBit(int pos){
	if (esta(pos, bitOn)){
		bitOn.erase(pos);
		bitOff.insert(pos);
	} else {
		bitOff.erase(pos);
		bitOn.insert(pos);
	}
	return esta(pos, bitOn);
}

const ii invalidInterval = make_pair(-1, -2);

int n, q;

int biggestPosSmallerThan(int x){
	auto it = bitOff.lower_bound(x);
	if (bitOff.empty() || it == bitOff.begin()) return -1;
	it--;
	return *it;
}

int smallestPosBiggerThan(int x){
	auto it = bitOff.lower_bound(x+1);
	if (it == bitOff.end()) return n;
	return *it;
}

ii greatestBitOnIntervalContains(int l, int r){
	int resL = biggestPosSmallerThan(l)+1, resR = smallestPosBiggerThan(r)-1;
	if (smallestPosBiggerThan(l-1) <= r || biggestPosSmallerThan(r+1) >= l || resL > resR) return invalidInterval;
	return make_pair(resL, resR);
}

bool isValid(ii p){ return p.fst <= p.snd; }

enum Action{ IN, QUERY, OUT};
struct Evento{
	int pos, id;
	int posToModify, weight;
	Action action;
	Evento(int _pos = -1, int _id = -1, int _posToModify = -1, int _weight = -1, Action _action = IN)
		: pos(_pos), id(_id), posToModify(_posToModify), weight(_weight), action(_action){}

	bool operator<(Evento &other) const {
		if (pos != other.pos) return pos < other.pos;
		return action < other.action;
	}
};

void agregarEvento(ii p, map<ii, ii> &durationOfInterval, vector<Evento> &E, int timeEnd){
	if (!esta(p, durationOfInterval) || !isValid(p)) return ;
	int weight = timeEnd-durationOfInterval[p].fst+1;
	int l = p.fst, r = p.snd;
	E.pb(Evento(l, -1, r, weight, IN));
	E.pb(Evento(r, -1, r, -weight, OUT));
	durationOfInterval.erase(p);
}

void cdq(int tl, int tr){
	if (tl > tr) return ;
	int tm = (tl+tr)/2;
	
	if (tl == tr && !queries[tm].isUpdate()){
		ii p = greatestBitOnIntervalContains(queries[tm].l, queries[tm].r);
		res[tm] += (p != invalidInterval);
		return ;
	}
	
	vi queriesFlip, queriesRange;
	forsn(i, tl, tm+1) if (queries[i].isUpdate()) queriesFlip.pb(i);
	forsn(i, tm+1, tr+1) if (!queries[i].isUpdate()) queriesRange.pb(i);
	
	map<ii, ii> durationOfInterval;
	for (int t : queriesRange){
		ii p = greatestBitOnIntervalContains(queries[t].l, queries[t].r);
		if (p != invalidInterval) durationOfInterval[p] = make_pair(tl, tm);
	}
	
	vector<Evento> E;
	for (int t : queriesFlip){
		int pos = queries[t].pos;
		if (flipBit(pos)){
			ii p = greatestBitOnIntervalContains(pos, pos); // El nuevo intervalo que vive en [t+1, tm]
			ii p1 = make_pair(p.fst, pos-1), p2 = make_pair(pos+1, p.snd); // Los intervalos viejos
			agregarEvento(p1, durationOfInterval, E, t);
			agregarEvento(p2, durationOfInterval, E, t);
			durationOfInterval[p] = make_pair(t+1, tm);
		} else {
			ii p1 = greatestBitOnIntervalContains(pos-1, pos-1);
			ii p2 = greatestBitOnIntervalContains(pos+1, pos+1);
			ii oldInterval = make_pair(p1.fst, p2.snd);
			if (oldInterval.fst < 0) oldInterval.fst = pos;
			if (oldInterval.snd < 0) oldInterval.snd = pos;
			agregarEvento(oldInterval, durationOfInterval, E, t);
			if (isValid(p1)) durationOfInterval[p1] = make_pair(t+1, tm);
			if (isValid(p2)) durationOfInterval[p2] = make_pair(t+1, tm);
		}
	}
	
	while (!durationOfInterval.empty()){
		auto [p, duration] = *durationOfInterval.begin();
		agregarEvento(p, durationOfInterval, E, tm);
	}
	
	for (int t : queriesRange){
		int l = queries[t].l, r = queries[t].r;
		E.pb(Evento(l, t, r, -1, QUERY));
	}
	
	sort(all(E));
	for (auto [pos, id, posToModify, weight, action] : E){
		if (action != QUERY) T.makeUpdate(posToModify, weight);
		else res[id] += T.makeQuery(posToModify, T.n-1);
	}
	
	cdq(tm+1, tr);
	for (int index : queriesFlip) flipBit(queries[index].pos);
	if (tl != tr) cdq(tl, tm);
}

int main(){
	cin.tie(0);
	cin.sync_with_stdio(0);
	
	cin >> n >> q;
	
	forn(i, n){
		char c; cin >> c;
		(c == '1' ? bitOn.insert(i) : bitOff.insert(i));
	}
	
	forn(i, q){
		string s; cin >> s;
		if (s == "toggle"){
			int pos; cin >> pos; pos--;
			queries[i] = Query(i, pos);
		} else {
			int l, r; cin >> l >> r;
			l--; r--;
			queries[i] = Query(i, -1, l, r-1);
		}
	}
	
	cdq(0, q-1);
	forn(i, q) if (!queries[i].isUpdate()) cout << res[i] << "\n";
	return 0;
}
