#include <bits/stdc++.h>

using namespace std;

constexpr int N = 5e5 + 10;

vector<int> adj[N];
map<vector<int>, int> subtree_id;
int n, id[N];

int dfs(int u) {
    vector<int> c;

    for(const int v : adj[u])
        c.push_back(dfs(v));

    sort(c.begin(), c.end());
    
    if(auto it = subtree_id.find(c); it != subtree_id.end())
        return id[u] = it->second;

    return id[u] = subtree_id[c] = subtree_id.size();
}

int main() {
    ios_base :: sync_with_stdio(false);
    cin.tie(0);
    
    cin >> n;

    for(int i = 1; i < n; ++i) {
        int p;
        cin >> p;
        adj[p].push_back(i);
    }

    std::ignore = dfs(0);

    const int m = *max_element(id, id + n);

    cout << m + 1 << '\n';

    for(int i = 0; i < n; ++i)
        cout << id[i] << ' ';

    cout << '\n';

    return 0;
}