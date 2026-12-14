#include<bits/stdc++.h>
using namespace std;

#define forn(i, n) for (int i = 0; i < (n); i++)
#define forsn(i, s, n) for (int i = (s); i < (n); i++)
#define SIZE(c) int((c).size())
#define all(c) (c).begin(), (c).end()

using ld = long double;
using vld = vector<ld>;
using cd = complex<ld>;
using vcd = vector<cd>;

const double PI = acos(-1.0);

int MOD;

void fft(vcd &a, bool invert){
	int n = SIZE(a);
	if (n == 1) return ;
	
	vcd a0(n/2), a1(n/2);
	for (int i = 0; 2*i < n; i++){
		a0[i] = a[2*i];
		a1[i] = a[2*i+1];
	}
	
	fft(a0, invert);
	fft(a1, invert);
	
	double ang = 2*PI/n*(invert ? -1 : 1);
	cd w(1), wn(cos(ang), sin(ang));
	for (int i = 0; 2*i < n; i++){
		a[i] = a0[i] + w*a1[i];
		a[i+n/2] = a0[i] - w*a1[i];
		if (invert){
			a[i] /= 2;
			a[i+n/2] /= 2;
		}
		w *= wn;
	}
}

vld multiply(vld &a, vld &b, bool flag){
	vcd fa(all(a)), fb(all(b));
	int n = 1;
	while (n < SIZE(a) + SIZE(b)) n <<= 1;
	fa.resize(n);
	fb.resize(n);
	
	fft(fa, false);
	fft(fb, false);
	forn(i, n) fa[i] *= fb[i];
	fft(fa, true);
	
	vld result((flag ? MOD : n));
	forn(i, SIZE(fa)) result[(flag ? i % MOD : i)] += fa[i].real();
	return result;
}

int main(){
	cin.tie(0);
	cin.sync_with_stdio(0);
	
	int k, v; cin >> k >> v;
	
	MOD = 1 << k;	
	
	vld P(MOD), nextP(MOD);
	forn(_, v-1){
		ld P_votar; cin >> P_votar;
		int nOfVotes; cin >> nOfVotes;
		
		ld P_no_votar = (ld) 1.0 - P_votar;
		if (_ == 0){
			nextP[nOfVotes] = P_votar;
			nextP[0] = P_no_votar;
		} else forn(j, MOD) nextP[j] = P_no_votar*P[j] + P_votar*P[(j-nOfVotes)&(MOD-1)];
		
		P.swap(nextP);
	}

	// P[i] = Probabilidad de tener i votos
	
	vld bits(2*MOD);
	forn(i, SIZE(bits)) bits[i] = __builtin_popcount(i % MOD);
	// bits[i] = # de bits prendidos si la cantidad total de votos es i
	
	vld P_R = P; 
	reverse(all(P_R));
	
	vld res = multiply(P_R, bits, false);
	
	ld max_expected_value = -1.0;
	int bestX = -1;
	
	forsn(i, MOD-1, 2*MOD-1){
		if (res[i] > max_expected_value) bestX = i-(MOD-1);
		max_expected_value = max(max_expected_value, res[i]);
	}
	
	cout << bestX << "\n";
	
	return 0;
}
