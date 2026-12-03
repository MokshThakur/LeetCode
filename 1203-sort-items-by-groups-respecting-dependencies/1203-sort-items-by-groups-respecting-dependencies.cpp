class Solution {
public:
    vector<int> topologicalSort(vector<vector<int>>& adj, vector<int>& indegree) {
        queue<int> q;
        vector<int> order;

        for (int i = 0; i < indegree.size(); i++) {
            if (indegree[i] == 0)
                q.push(i);
        }

        while (!q.empty()) {
            int node = q.front();
            q.pop();

            order.push_back(node);

            for (int next : adj[node]) {
                indegree[next]--;

                if (indegree[next] == 0)
                    q.push(next);
            }
        }

        if (order.size() != adj.size())
            return {};

        return order;
    }

    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        // Give every ungrouped item its own group.
        for (int i = 0; i < n; i++) {
            if (group[i] == -1)
                group[i] = m++;
        }

        vector<vector<int>> itemGraph(n);
        vector<vector<int>> groupGraph(m);

        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(m, 0);

        for (int i = 0; i < n; i++) {
            for (int prev : beforeItems[i]) {

                // Item dependency: prev must come before i.
                itemGraph[prev].push_back(i);
                itemIndegree[i]++;

                // Group dependency, only if groups differ.
                if (group[prev] != group[i]) {
                    groupGraph[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        // Sort groups and items topologically.
        vector<int> groupOrder =
            topologicalSort(groupGraph, groupIndegree);

        vector<int> itemOrder =
            topologicalSort(itemGraph, itemIndegree);

        if (groupOrder.empty() || itemOrder.empty())
            return {};

        // Store sorted items group-wise.
        vector<vector<int>> itemsInGroup(m);

        for (int item : itemOrder) {
            itemsInGroup[group[item]].push_back(item);
        }

        // Build the final answer following group order.
        vector<int> answer;

        for (int g : groupOrder) {
            for (int item : itemsInGroup[g]) {
                answer.push_back(item);
            }
        }

        return answer;
    }
};