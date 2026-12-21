class Solution {
public:
    unordered_map<string, bool> memo;

    bool solve(int i, int j, int diff, string& s1, string& s2) {
        int m = s1.size();
        int n = s2.size();

        if (i == m && j == n)
            return diff == 0;

        string key = to_string(i) + "#" + to_string(j) + "#" + to_string(diff);

        if (memo.count(key))
            return memo[key];

        // Process digits in s1.
        int num = 0;
        for (int k = i; k < m && isdigit(s1[k]); k++) {
            num = num * 10 + (s1[k] - '0');

            if (solve(k + 1, j, diff + num, s1, s2))
                return memo[key] = true;
        }

        // Process digits in s2.
        num = 0;
        for (int k = j; k < n && isdigit(s2[k]); k++) {
            num = num * 10 + (s2[k] - '0');

            if (solve(i, k + 1, diff - num, s1, s2))
                return memo[key] = true;
        }

        // If s1 has extra characters, match them with s2.
        if (diff > 0 && j < n && isalpha(s2[j])) {
            if (solve(i, j + 1, diff - 1, s1, s2))
                return memo[key] = true;
        }

        // If s2 has extra characters, match them with s1.
        else if (diff < 0 && i < m && isalpha(s1[i])) {
            if (solve(i + 1, j, diff + 1, s1, s2))
                return memo[key] = true;
        }

        // If both have letters, they must be equal.
        else if (diff == 0 && i < m && j < n &&
                 isalpha(s1[i]) && isalpha(s2[j]) &&
                 s1[i] == s2[j]) {

            if (solve(i + 1, j + 1, diff, s1, s2))
                return memo[key] = true;
        }

        return memo[key] = false;
    }

    bool possiblyEquals(string s1, string s2) {
        memo.clear();
        return solve(0, 0, 0, s1, s2);
    }
};