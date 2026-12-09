class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        bool allowed[128][128] = {};

        // Store valid replacements: old character -> new character.
        for (auto& mapping : mappings) {
            allowed[mapping[0]][mapping[1]] = true;
        }

        int n = s.size();
        int m = sub.size();

        // Check every possible substring window.
        for (int i = 0; i <= n - m; i++) {
            bool match = true;

            for (int j = 0; j < m; j++) {
                char original = sub[j];
                char target = s[i + j];

                if (original != target && !allowed[original][target]) {
                    match = false;
                    break;
                }
            }

            if (match)
                return true;
        }

        return false;
    }
};