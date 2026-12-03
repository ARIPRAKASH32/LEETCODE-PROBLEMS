class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        int G = m;
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) group[i] = G++;
        }

        vector<vector<int>> itemGraph(n), groupGraph(G);
        vector<int> itemIn(n, 0), groupIn(G, 0);

        for (int i = 0; i < n; i++) {
            for (int b : beforeItems[i]) {
                itemGraph[b].push_back(i);
                itemIn[i]++;
                if (group[b] != group[i]) {
                    groupGraph[group[b]].push_back(group[i]);
                    groupIn[group[i]]++;
                }
            }
        }

        vector<int> itemOrder = topo(itemGraph, itemIn, n);
        vector<int> groupOrder = topo(groupGraph, groupIn, G);
        if (itemOrder.empty() || groupOrder.empty()) return {};

        vector<vector<int>> bucket(G);
        for (int item : itemOrder) bucket[group[item]].push_back(item);

        vector<int> res;
        res.reserve(n);
        for (int g : groupOrder) {
            for (int item : bucket[g]) res.push_back(item);
        }
        return res;
    }

private:
    vector<int> topo(vector<vector<int>>& graph, vector<int>& indeg, int size) {
        vector<int> order;
        order.reserve(size);
        for (int i = 0; i < size; i++) {
            if (indeg[i] == 0) order.push_back(i);
        }
        for (int head = 0; head < (int)order.size(); head++) {
            int u = order[head];
            for (int v : graph[u]) {
                if (--indeg[v] == 0) order.push_back(v);
            }
        }
        return (int)order.size() == size ? order : vector<int>();
    }
};
