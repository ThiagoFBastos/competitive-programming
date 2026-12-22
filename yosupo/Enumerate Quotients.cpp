#include <bits/stdc++.h>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);

    long long n;

    cin >> n;

    vector<long long> st;

    for(auto i = 1ll; i * i <= n; ++i) {
        st.push_back(n / i);

        long long l = n / (i + 1) + 1, r = n / i;

        if(l <= r)
            st.push_back(i);
    }

    sort(st.begin(), st.end());
    st.resize(unique(st.begin(), st.end()) - st.begin());

    cout << st.size() << '\n';

    for(const auto a : st)
        cout << a << ' ';

    cout << '\n';

    return 0;
}