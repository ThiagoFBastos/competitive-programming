#include "bits/stdc++.h"

using namespace std;

constexpr int N = 1e6 + 5;

template <typename T, typename F>
requires std::regular_invocable<F&, const T&, const T&> 
&& std::convertible_to<std::invoke_result_t<F&, const T&, const T&>, T>
&& std::copy_constructible<T>
class SparseTable
{
public:
    /**
     * @brief initialize the sparse table data structure
     * @param begin the start iterator of the sequence
     * @param end the end iterator of the sequence
     * @param op the binary function that calculates the answer
     */
    template <typename It>
	requires std::convertible_to<typename std::iterator_traits<It>::value_type, T>
    SparseTable(It begin, It end, const F& op):
        _op(op)
    {
        std::size_t n = std::distance(begin, end);

        assert(n != 0);

        std::size_t lg = 32 - __builtin_clz(n);

        _st.resize(lg);

        _st[0] = std::vector<T>(begin, end);
        
        for(std::size_t i = 1; i < lg; ++i)
            _st[i].resize(n);

        for(std::size_t i = 1; i < lg; ++i)
            for(std::size_t j = 0; j + (1 << i) <= n; ++j)
                _st[i][j] = _op(_st[i - 1][j], _st[i - 1][j + (1 << (i - 1))]);
    }

    /**
     * @brief answer the value of constant query idempotent operation
     * @param l the leftmost index of interval
     * @param r the rightmost index of interval
     */
    T query(std::size_t l, std::size_t r) const
    {
        assert(l <= r && r < _st[0].size());

        std::size_t lg = 31 - __builtin_clz(r - l + 1);

        return _op(_st[lg][l], _st[lg][r + 1 - (1 << lg)]);
    }

    /**
     * @brief answer the value of log query operation
     * @param initial the start value of the variable with the answer
     * @param l the leftmost index of interval
     * @param r the rightmost index of interval
     */
    T query(T initial, std::size_t l, std::size_t r) const
    {
       assert(l <= r && r < _st[0].size());

        auto distance = r - l + 1;
        std::size_t lg = 31 - __builtin_clz(distance);

        T answer = initial;

        for(std::size_t i = 0; i <= lg; ++i)
        {
            if(distance & (1 << i))
            {
                answer = _op(answer, _st[i][l]);
                l += (1 << i);
            }
        }

        return answer;
    }

private:
    /* the sparse table data */
    std::vector<std::vector<T>> _st;

    /* binary operator that handles with the calculation of result*/
    F _op;
};

/**
 * @brief Factory function of the sparse table data structure
 * @param begin the start iterator of the sequence
 * @param end the end iterator of the sequence
 * @param op the binary function that calculates the answer
 */
template<typename It, typename F>
inline auto make_sparse_table(It begin, It end, F&& op)
{
    using T = typename std::iterator_traits<It>::value_type;
    return SparseTable<T, std::decay_t<F>>(begin, end, std::forward<F>(op));
}

pair<int, int> a[N];
int parent[N];

void build(auto& sp, int p, int lo, int hi) {
    if(lo > hi) return;

    const auto [val, idx] = sp.query(lo, hi);

    parent[idx] = p != -1 ? p : idx;

    build(sp, idx, lo, idx - 1);
    build(sp, idx, idx + 1, hi);
}

 
int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0);

    int n;

    cin >> n;

    for(int i = 0; i < n; ++i) {
        cin >> a[i].first;
        a[i].second = i;
    }

    auto sp = make_sparse_table(a, a + n, ranges::min);

    build(sp, -1, 0, n - 1);

    for(int i = 0; i < n; ++i)
        cout << parent[i] << ' ';

    cout << '\n';

	return 0;
}