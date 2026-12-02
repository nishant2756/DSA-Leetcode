class Solution {
public:
    vector<int> parent;

    int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0);

        for (auto& p : pairs) {
            int a = find(p[0]), b = find(p[1]);
            if (a != b) parent[a] = b;
        }

        vector<vector<int>> idx(n);
        vector<string> chars(n);
        for (int i = 0; i < n; i++) {
            int r = find(i);
            idx[r].push_back(i);
            chars[r].push_back(s[i]);
        }

        for (int r = 0; r < n; r++) {
            sort(chars[r].begin(), chars[r].end());
            for (int k = 0; k < (int)idx[r].size(); k++) {
                s[idx[r][k]] = chars[r][k];
            }
        }

        return s;
    }
};