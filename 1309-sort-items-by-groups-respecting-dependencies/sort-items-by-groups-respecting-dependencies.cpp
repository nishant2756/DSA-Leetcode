class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        // Give each ungrouped item its own unique group
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) group[i] = m++;
        }

        vector<vector<int>> itemAdj(n), grpAdj(m);
        vector<int> itemIndeg(n, 0), grpIndeg(m, 0);

        for (int i = 0; i < n; i++) {
            for (int b : beforeItems[i]) {
                itemAdj[b].push_back(i);
                itemIndeg[i]++;
                if (group[b] != group[i]) {
                    grpAdj[group[b]].push_back(group[i]);
                    grpIndeg[group[i]]++;
                }
            }
        }

        vector<int> itemOrder = topoSort(itemAdj, itemIndeg);
        vector<int> grpOrder = topoSort(grpAdj, grpIndeg);
        if (itemOrder.empty() || grpOrder.empty()) return {};

        // Bucket items by group, keeping item topological order
        vector<vector<int>> buckets(m);
        for (int item : itemOrder) buckets[group[item]].push_back(item);

        vector<int> res;
        for (int g : grpOrder)
            res.insert(res.end(), buckets[g].begin(), buckets[g].end());
        return res;
    }

private:
    vector<int> topoSort(vector<vector<int>>& adj, vector<int>& indeg) {
        int sz = indeg.size();
        queue<int> q;
        for (int v = 0; v < sz; v++)
            if (indeg[v] == 0) q.push(v);

        vector<int> order;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            order.push_back(u);
            for (int v : adj[u])
                if (--indeg[v] == 0) q.push(v);
        }
        return (int)order.size() == sz ? order : vector<int>();
    }
};