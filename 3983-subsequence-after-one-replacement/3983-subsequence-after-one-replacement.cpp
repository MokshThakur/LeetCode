class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size();

        if (n > t.size())
            return false;

        int withoutChange = 0;
        int withChange = 0;

        for (char c : t) {
            int prev = withoutChange;

            // Match without using replacement.
            if (withoutChange < n && s[withoutChange] == c) {
                withoutChange++;
            }

            // Match after already using replacement.
            if (withChange < n && s[withChange] == c) {
                withChange++;
            }

            // Use the replacement at the current position.
            withChange = max(withChange, prev + 1);

            if (withChange >= n)
                return true;
        }

        return false;
    }
};