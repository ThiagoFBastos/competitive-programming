#include "bits/stdc++.h"

using namespace std;

#define INF 1000000000
#define INFLL 1000000000000000000ll
#define EPS 1e-9
#define all(x) x.begin(),x.end()
#define rall(x) x.rbegin(),x.rend()
#define pb push_back
#define fi first
#define sc second

using i64 = long long;
using u64 = unsigned long long;
using ld = long double;
using ii = pair<int, int>;
using i128 = __int128;

template<int N>
struct SuffixArray {
	int tsa[N], c[N], tc[N], head[N], inv[N], sa[N], lcp[N], length;
	char str[N];

	void bucket(int n, int L) {
		memset(head, 0, sizeof head);

		for(int i = 0; i < n; ++i) ++head[c[i]];

		int maxi = max(300, n), k = 0;

		for(int i = 0; i < maxi; ++i) {
			swap(k, head[i]);
			k += head[i];
		}

		for(int i = 0; i < n; ++i) {
			int j = (sa[i] - L + n) % n;
			tsa[head[c[j]]++] = j;
		}

		memcpy(sa, tsa, n * sizeof(int));
	}

	void suffixarray() {
		int n = length + 1;
		for(int i = 0; i < n; ++i) {
			sa[i] = i;
			c[i] = str[i];
		}
		bucket(n, 0);
		for(int L = 1; L < n; L <<= 1) {
			bucket(n, L);
			for(int i = 0, cc = -1; i < n; ++i)
				tc[sa[i]] = !i || c[sa[i]] != c[sa[i - 1]] || c[(sa[i] + L) % n] != c[(sa[i - 1] + L) % n] ? ++cc : cc;
			memcpy(c, tc, n * sizeof(int));
		}
		for(int i = 0; i < n - 1; ++i) sa[i] = sa[i + 1];
	}

	void computeLCP() {
		int k = 0;
		for(int i = 0; i < length; ++i) inv[sa[i]] = i;
		for(int j = 0; j < length; ++j) {
			int i = inv[j];
			while(i > 0 && str[sa[i] + k] == str[sa[i - 1] + k]) ++k;
			lcp[i] = k;
			k = max(k - 1, 0);
		}
	}

	int lower_bound(const char* target) {
		int n = strlen(target), l = 0, r = length - 1;
		while(l < r) {
			int m = (l + r) / 2, i = sa[m], j = 0;
			while(i < length && j < n && str[i] == target[j]) ++i, ++j;
			if(str[i] >= target[j]) r = m;
			else l = m + 1;
		}
		return r;
	}

	SuffixArray() {}

	SuffixArray(const char* _str) {
		build(_str);
	}

	void build(const char* _str) {
		length = strlen(_str);
		strcpy(str, _str);
		suffixarray();
	}
};

struct Traits
{
	using value_type = i64;

	static value_type neutral()
	{
		return 0;
	}

	static value_type merge(const value_type& lhs, const value_type& rhs)
	{
		return lhs | rhs;
	}
};

template <typename Traits>
class SegTree
{
public:

	using value_type = typename Traits::value_type;

    /**
     * @brief Initialize the Segment Tree data structure with neutral elements
     * @param n the number of nodes
     */
	SegTree(std::size_t n):
		_len(n)
	{
		if(n == 0)
			throw std::invalid_argument("the size must be greater than zero");

		_container.assign(2 * n, Traits::neutral());
	}

    /**
     * @brief Initialize the Segment Tree data structure with the values
     * of range R
     * @param R the range of values 
     */
	template<typename R>
	SegTree(R&& r):
		SegTree(std::size(r))
	{
		std::copy(std::begin(r), std::end(r), _container.begin() + _len);

		for(size_t i = _len - 1; i > 0; --i)
			_container[i] = Traits::merge(_container[i << 1], _container[(i << 1) | 1]);
	}

    /**
     * @brief Calculate the result of merging all reacheable nodes using the merge method
     * from the trait
     * @param l the leftmost position in the segment
     * @param r the rightmost position in the segment
     */
	value_type query(std::size_t l, std::size_t r) const
	{
		value_type result_left = Traits::neutral();
		value_type result_right = Traits::neutral();

		if(l > r)
			throw std::invalid_argument("the range is degenerated");
		else if(r >= _len)
			throw std::out_of_range("range out of bounds");

		for(l += _len, r += _len; l <= r; l >>= 1, r >>= 1)
		{
			if(l & 1) result_left = Traits::merge(result_left, _container[l++]);
			if(~r & 1) result_right = Traits::merge(_container[r--], result_right);
		}

		return Traits::merge(result_left, result_right);
	}

    /**
     * @brief Update the target position to receive the new value
     * @param k the position of the element
     * @param value the new value
     */
	void update(std::size_t k, value_type value)
	{
		if(k >= _len)
			throw std::out_of_range("index out of bounds");

		k += _len;

		_container[k] = value;

		for(k >>= 1; k; k >>= 1)
			_container[k] = Traits::merge(_container[k << 1], _container[(k << 1) | 1]);
	}

    /**
     * @return the number of nodes
     */
	std::size_t size() const noexcept
	{
		return _len;
	}

private:

    /** The number of nodes */
	std::size_t _len;

    /** The container of nodes */
	std::vector<value_type> _container;
};

constexpr int N = 6e5 + 100;

char str[N];
int cur = 0, suf[N], lo[N], hi[N], who[N];
SuffixArray<N> sa;

void solve() {
	int n;

	while(true) {
		cin >> n;

		if(!n) break;

		vector<i64> st;
	
		cur = 0;

		for(int i = 0; i < n; ++i) {
			string s;
			
			cin >> s;

			int l = static_cast<int>(s.size());

			for(const char c : s) {
				suf[cur] = l--;	
				who[cur] = i;
				str[cur++] = c;
			}

			who[cur] = n;
			suf[cur] = 0;
			str[cur++] = 32 + i;	
		}

		vector<i64> values(cur);

		str[cur] = '\0';
	
		sa.build(str);
		sa.computeLCP();

		vector<ii> dq;

		for(int i = 0; i < cur; ++i) {
			const ii x(sa.lcp[i], i);
			while(!dq.empty() && dq.back().fi >= x.fi) dq.pop_back();
			lo[i] = dq.empty() ? 0 : dq.back().sc;
			dq.pb(x);
			values[i] = 1ll << who[sa.sa[i]];
		}

		SegTree<Traits> seg(values);

		dq.clear();

		for(int i = cur - 1; i >= 0; --i) {
			const ii x(sa.lcp[i], i);
			while(!dq.empty() && dq.back().fi >= x.fi) dq.pop_back();
			hi[i] = dq.empty() ? cur - 1 : dq.back().sc - 1;
			dq.pb(x);
		}

		for(int i = 0; i < cur; ++i) {
			const int k = sa.sa[i];
			if(sa.lcp[i]) st.pb(seg.query(lo[i], hi[i]));
			if(sa.lcp[i] < suf[k] && (i + 1 == cur || sa.lcp[i + 1] < suf[k])) st.pb(1ll << who[k]);
		}

		sort(all(st));
		st.resize(unique(all(st)) - st.begin());
		cout << st.size() << '\n';
	}
}

int main() {
	ios_base :: sync_with_stdio(false);
	cin.tie(0);
	int t = 1;
	//cin >> t;
	while(t--) solve();
	return 0;
}
