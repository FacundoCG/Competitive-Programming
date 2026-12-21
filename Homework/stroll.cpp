#include <bits/stdc++.h>
using namespace std;

#define forn(i, n) for (int i = 0 ; i < (n); i++)
#define forsn(i, s, n) for (int i = (s); i < (n); i++)
#define pb push_back
#define SIZE(c) int((c).size())
#define DBG(x) cerr << #x << " = " << (x) << endl
#define RAYA cerr << "------------------------------\n"

using ll = long long;
using tint = ll;
using vt = vector<tint>;
using ii = pair<int, int>;
using vii = vector<ii>; 

const int MAX_T = 5e4;
const int MAX_N = 10;
const int MOD = 998244353;
const ll ROOT = 15311432;
const int ROOT_PW = 1 << 23;

tint addMod(tint a, tint b){ return ((a % MOD) + (b % MOD)) % MOD; }
tint mulMod(tint a, tint b){ return ((a % MOD) * (b % MOD)) % MOD; }
tint binPowMod(tint a, tint b){
	tint res = 1;
	while (b > 0){
		if (b & 1) res = mulMod(res, a);
		a = mulMod(a, a);
		b >>= 1;
	}
	return res;
}
tint inverse(tint a) { return binPowMod(a, MOD - 2); }

tint F[MAX_N][MAX_T];
tint D[MAX_N][MAX_N][MAX_T];
vii edges;

// Recursive NTT 
// omega is a primitive n-th root of unity.
void nttRec(const vt &A, vt &res, int start, int step, int n, int dest, tint omega) {
    if (n == 1) {
        res[dest] = A[start];
        return;
    }
 
    int half = n/2;
    tint omega2 = omega * omega % MOD;
 
    // Even coefficients
    nttRec(A, res, start, step * 2, half, dest, omega2);
 
    // Odd coefficients
    nttRec(A, res, start + step, step * 2, half, dest + half, omega2);
 
    // Combine
    tint w = 1;
    forn(k, half) {
        tint u = res[dest + k];
        tint v = w * res[dest + half + k] % MOD;
        res[dest + k] = (u + v) % MOD;
        res[dest + half + k] = (u - v + MOD) % MOD;
        w = w * omega % MOD;
    }
}
 
// Forward or inverse NTT
void ntt(vt &A, bool invert) {
    int n = SIZE(A);
    assert(n > 0 && (n & (n - 1)) == 0);
    assert(n <= ROOT_PW);
 
    tint omega = binPowMod(ROOT, (MOD - 1) / n);
    if (invert) omega = inverse(omega);
 
    vt res(n);
    nttRec(A, res, 0, 1, n, 0, omega);
 
    if (invert) {
        tint inv_n = inverse(n);
        for (tint &x : res) x = x * inv_n % MOD;
    }
    A = move(res);
}
 
vt multiply(vt A, vt B) {
    int resultSize = SIZE(A) + SIZE(B) - 1;
 
    int n = 1;
    while (n < resultSize) n <<= 1;
 
    assert(n <= ROOT_PW);
 
    for (tint &x : A) x = (x % MOD + MOD) % MOD;
    for (tint &x : B) x = (x % MOD + MOD) % MOD;
 
    A.resize(n, 0);
    B.resize(n, 0);
 
    // Evaluate both polynomials
    ntt(A, false);
    ntt(B, false);
 
    // Pointwise multiplication
    vt res(n);
    forn(i, n)
        res[i] = A[i] * B[i] % MOD;
 
    // Recover product coefficients
    ntt(res, true);
 
    res.resize(resultSize);
    return res;
}

int n, nOfEdges, T; 

void cdq(int l, int r){
	if (l >= r) return ;
	int m = (l+r)/2;
	cdq(l, m);
	
	for (auto [v, u] : edges){
		vt F_v;
		forsn(i, l, m+1) F_v.pb(F[v][i]);
		vt C;
		forn(i, r-l+1) C.pb(D[v][u][i]);
		vt P = multiply(F_v, C);
		forsn(k, m+1, r+1) F[u][k] = addMod(F[u][k], P[k-l]);
	}
	
	cdq(m+1, r);
}

int main(){
	cin.tie(0);
	cin.sync_with_stdio(0);
	
	cin >> n >> nOfEdges >> T;
	
	F[0][0] = 1;
	forn(_, nOfEdges){
		int v, u; cin >> v >> u;
		v--; u--;
		edges.pb(make_pair(v, u));
		edges.pb(make_pair(u, v));
		forsn(d, 1, T+1) cin >> D[v][u][d];
		forsn(d, 1, T+1) D[u][v][d] = D[v][u][d];
	}
	
	cdq(0, T);
	cout << F[0][T] << "\n";
	
	return 0;
}
