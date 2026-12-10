class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        unordered_map<int, int> position;

        // Store each number's index.
        for (int i = 0; i < nums.size(); i++) {
            position[nums[i]] = i;
        }

        // Perform replacement operations.
        for (auto& op : operations) {
            int oldVal = op[0];
            int newVal = op[1];

            int idx = position[oldVal];

            nums[idx] = newVal;

            position.erase(oldVal);
            position[newVal] = idx;
        }

        return nums;
    }
};