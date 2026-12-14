class Solution {
public:
    vector<int> countPoints(vector<vector<int>>& points, vector<vector<int>>& queries) {
        const int n = static_cast<int>(points.size());
        const int q = static_cast<int>(queries.size());

        vector<int> answer(q, 0);

        for(int i = 0; i < q; ++i) {
            const auto& query = queries[i];
            assert(query.size() == 3);
            const int x0 = query[0], y0 = query[1], r = query[2];

            for(const auto& point : points) {
                const int x = point[0], y = point[1];

                const int delta_x = x - x0;
                const int delta_y = y - y0;

                answer[i] += delta_x * delta_x + delta_y * delta_y <= r * r;
            }
        }

        return answer;
    }
};