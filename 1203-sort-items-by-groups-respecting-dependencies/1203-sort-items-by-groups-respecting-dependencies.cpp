class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        // Assign separate groups to ungrouped items
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = m++;
            }
        }

        vector<vector<int>> itemGraph(n);
        vector<vector<int>> groupGraph(m);

        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(m, 0);

        // Build graphs
        for (int i = 0; i < n; i++) {
            for (int prev : beforeItems[i]) {

                itemGraph[prev].push_back(i);
                itemIndegree[i]++;

                if (group[prev] != group[i]) {
                    groupGraph[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        // Topological sort of items
        vector<vector<int>> itemsInGroup(m);

        for (int i = 0; i < n; i++) {
            itemsInGroup[group[i]].push_back(i);
        }

        vector<int> itemOrder = topo(itemGraph, itemIndegree);

        if (itemOrder.size() != n)
            return {};

        // Group items according to their group
        vector<vector<int>> sortedItems(m);

        for (int x : itemOrder) {
            sortedItems[group[x]].push_back(x);
        }

        // Topological sort of groups
        vector<int> groupOrder = topo(groupGraph, groupIndegree);

        if (groupOrder.size() != m)
            return {};

        vector<int> ans;

        for (int g : groupOrder) {
            for (int x : sortedItems[g]) {
                ans.push_back(x);
            }
        }

        return ans;
    }

    vector<int> topo(vector<vector<int>>& graph, vector<int> indegree) {
        queue<int> q;

        for (int i = 0; i < indegree.size(); i++) {
            if (indegree[i] == 0)
                q.push(i);
        }

        vector<int> ans;

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            ans.push_back(u);

            for (int v : graph[u]) {
                indegree[v]--;

                if (indegree[v] == 0)
                    q.push(v);
            }
        }

        return ans;
    }
};