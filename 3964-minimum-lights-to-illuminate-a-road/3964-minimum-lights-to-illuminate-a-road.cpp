class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int> diff(n + 1, 0);

        // Mark coverage of existing bulbs.
        for (int i = 0; i < n; i++) {
            if (lights[i] > 0) {
                int l = max(0, i - lights[i]);
                int r = min(n - 1, i + lights[i]);

                diff[l]++;
                diff[r + 1]--;
            }
        }

        int ans = 0;
        int coverage = 0;

        // Find positions that are not illuminated.
        for (int i = 0; i < n; i++) {
            coverage += diff[i];

            if (coverage == 0) {
                ans++;

                // A new bulb covers i, i+1 and i+2.
                coverage++;
                if (i + 3 <= n) {
                    diff[i + 3]--;
                }
            }
        }

        return ans;
    }
};