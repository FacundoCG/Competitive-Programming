#include <bits/stdc++.h>
using namespace std;

#define forn(i, n) for (int i = 0; i < (n); i++)
#define forsn(i, s, n) for (int i = (s); i < (n); i++)
#define pb push_back
#define SIZE(c) int((c).size())

using ll = long long;
using tint = ll;
using vi = vector<int>;

const int MAX_N = 2e5;
const int MOD = 663224321;
const tint ROOT = 3;
const int ROOT_PW = 1 << 19;

tint T[MAX_N+1], T_prime[MAX_N+1];
tint F[MAX_N+1];
tint fact[MAX_N+1], invFact[MAX_N+1];

tint mod(tint a){
	tint res = a % MOD;
	if (res < 0) res += MOD;
	return res; 
}

tint addMod(tint a, tint b){ return (mod(a) + mod(b)) % MOD; }

tint mulMod(tint a, tint b){
	ll res = (ll) mod(a)*mod(b);
	return (tint) (res % MOD);
}

tint binPowMod(tint a, tint b){
	tint res = 1;
	while (b > 0){
		if (b & 1) res = mulMod(res, a);
		a = mulMod(a, a);
		b >>= 1;
	}
	return res;
}

tint divideMod(tint a, tint b){ return mulMod(a, binPowMod(b, MOD-2)); }

void init(){
	fact[0] = 1;
	invFact[0] = divideMod(1, fact[0]);

	forsn(i, 1, MAX_N+1){
		fact[i] = mulMod(fact[i-1], i);
		invFact[i] = divideMod(1, fact[i]);
	}
	
	forn(i, MAX_N+1){
		T[i] = binPowMod(2, (ll)i*(i-1)/2);
		F[i] = T[i];
		T_prime[i] = mulMod(T[i], invFact[i]);
	}
}

using vt = vector<tint>;

tint inverse(tint a) { return binPowMod(a, MOD - 2); }
 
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

void cdq(int l, int r){
	if (l >= r) return ;
	int m = (l+r)/2;
	cdq(l, m);
	
	vector<tint> F_prime;
	forsn(i, l, m+1) F_prime.pb(mulMod(F[i], invFact[i-1]));
	
	vector<tint> current_T_prime;
	ll maxDiff = r-l;
	forsn(i, 1, maxDiff+1) current_T_prime.pb(T_prime[i]);
	
	vector<tint> P = multiply(F_prime, current_T_prime);
	forsn(k, m+1, r+1){
		assert(k-1-l >= 0);
		ll c = P[k-1-l]; 
		ll x = mulMod(fact[k-1], c);
		F[k] = addMod(F[k], -x);
	}
	
	cdq(m+1, r);
}

int main(){
	cin.tie(0);
	cin.sync_with_stdio(0);
	
	init();
	cdq(1, MAX_N);
	
	int q; cin >> q;
	forn(_, q){
		int n; cin >> n;
		cout << F[n] << "\n";
	}
	
	return 0;
}
