class Solution {
public:
    vector<int> parent, rank;

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);

        return parent[x];
    }

    void unite(int a, int b) {
        int rootA = find(a);
        int rootB = find(b);

        if (rootA == rootB)
            return;

        if (rank[rootA] < rank[rootB]) {
            parent[rootA] = rootB;
        } else if (rank[rootA] > rank[rootB]) {
            parent[rootB] = rootA;
        } else {
            parent[rootB] = rootA;
            rank[rootA]++;
        }
    }

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();

        parent.resize(n);
        rank.assign(n, 0);

        for (int i = 0; i < n; i++)
            parent[i] = i;

        for (auto& p : pairs) {
            unite(p[0], p[1]);
        }

        unordered_map<int, priority_queue<char, vector<char>, greater<char>>> groups;

        for (int i = 0; i < n; i++) {
            int root = find(i);
            groups[root].push(s[i]);
        }

        for (int i = 0; i < n; i++) {
            int root = find(i);
            s[i] = groups[root].top();
            groups[root].pop();
        }

        return s;
    }
};