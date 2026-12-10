
class Solution {
public:
    vector<int> arrayChange(vector<int>& nums,
                            vector<vector<int>>& operations) {

        unordered_map<int, int> mp;

        // Store element and its index
        for (int i = 0; i < nums.size(); i++) {
            mp[nums[i]] = i;
        }

        // Perform replacements
        for (auto &op : operations) {
            int from = op[0];
            int to = op[1];

            int idx = mp[from];

            nums[idx] = to;

            mp[to] = idx;
            mp.erase(from);
        }

        return nums;
    }
};
