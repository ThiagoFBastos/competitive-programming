class Solution {
public:
    vector<double> calcEquation(vector<vector<string>>& equations, vector<double>& values, vector<vector<string>>& queries) {
       /* 
        A / B = x
        C / B  = y

        A = Bx
        C = By

        A / C = x / y
      */

        unordered_map<string, int> v2id;
        vector<vector<pair<int, double>>> adj;

        auto get_vertex_id = [&](const string& s) {
            if(auto it = v2id.find(s); it != v2id.end())
                return it->second;
            v2id[s] = v2id.size();
            adj.emplace_back();
            return v2id[s];
        };

        const int n = static_cast<int>(equations.size());
        const int q = static_cast<int>(queries.size());

        for(int i = 0; i < n; ++i) {
            const int u = get_vertex_id(equations[i][0]);
            const int v = get_vertex_id(equations[i][1]);
            adj[u].emplace_back(v, 1.0 / values[i]);
            adj[v].emplace_back(u, values[i]);
        }

        const int m = static_cast<int>(v2id.size());
        vector<bool> vis(m, false);
        vector<double> cost(m), answers;
        
        answers.reserve(q);

        for(int i = 0; i < q; ++i) {
            const int u = get_vertex_id(queries[i][0]);
            const int v = get_vertex_id(queries[i][1]);

            if(max(u, v) >= m) {
                answers.push_back(-1.0);
                continue;
            }

            fill(vis.begin(), vis.end(), false);

            queue<int> q;

            q.push(u);
            vis[u] = true;
            cost[u] = 1.0;

            while(!q.empty()) {
                const int s = q.front();
                q.pop();

                if(s == v)
                    break;

                for(const auto [t, c] : adj[s]) {
                    if(vis[t])
                        continue;

                    vis[t] = true;
                    cost[t] = cost[s] / c;
                    q.push(t);
                }
            }

            if(vis[v])
                answers.push_back(cost[v]);
            else
                answers.push_back(-1.0);
        }

        return answers;
    }
};