#include <bits/stdc++.h>

using namespace std;

 long long exp( long long n,  long long p,  long long mod) {
     long long ans = 1;
    for(; p > 0; p >>= 1) {
        if(p & 1) ans = ans * n % mod;
        n = n * n % mod;
    }
    return ans;
}

const int mod[] = {1004535809, 1092616193, 998244353};
const int root[] = {12289, 23747, 15311432};
const int root_1[] = {313564925, 642907570, 469870224};
const int root_pw[] = {1 << 21, 1 << 21, 1 << 23};

void ntt(vector<int>& a, bool invert, int m) {
    int n = a.size();

    for(int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1;
        for(; j >= bit; bit >>= 1) j -= bit;
        j += bit;
        if(i < j) swap(a[i], a[j]);
    }

    for(int len = 2, wlen; len <= n; len <<= 1) {
        wlen = invert ? root_1[m] : root[m];

        for(int i = len; i < root_pw[m]; i <<= 1)
            wlen = ( long long)wlen * wlen % mod[m];

        for(int i = 0; i < n; i += len) {
            for(int j = 0, w = 1; j < len / 2; ++j) {
                 long long u = a[i+j], v = ( long long)a[i+j+len/2] * w % mod[m];
                a[i+j] = u + v >= mod[m] ? u + v - mod[m] : u + v;
                a[i+j+len/2] = u - v < 0 ? u - v + mod[m] : u - v;
                w = ( long long)w * wlen % mod[m];
            }
        }
    }

    if(invert) {
         long long x = exp(n, mod[m] - 2, mod[m]);
        for(int& y : a) y = ( long long)y * x % mod[m];        
    }
}

vector<int> convolution(vector<int>& a, vector<int>& b, int m) {
	int n = 1 << (32 - __builtin_clz(2 * max(a.size(), b.size())));
	a.resize(n);
	b.resize(n);
	ntt(a, false, m);
	ntt(b, false, m);
	vector<int> res(n);
	for(int i = 0; i < n; ++i) res[i] = ( long long)a[i] * b[i] % mod[m];	
	ntt(res, true, m);
	return res;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);

    int n, m;

	cin >> n >> m;

	vector<int> a(n), b(m);

	for(int& v : a)
		cin >> v;

	for(int& v : b)
		cin >> v;

	auto ans = convolution(a, b, 2);

	for(int i = 0; i < n + m - 1; ++i)
		cout << ans[i] << ' ';

	cout << '\n';

    return 0;
}