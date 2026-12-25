class Solution {
public:
    int minAbsoluteSumDiff(vector<int>& nums1, vector<int>& nums2) {
        const int MOD = 1e9 + 7;
        vector<int> sorted(nums1);
        sort(sorted.begin(), sorted.end());

        long long sum = 0;
        int maxGain = 0;

        for (int i = 0; i < nums1.size(); i++) {
            int diff = abs(nums1[i] - nums2[i]);
            sum += diff;

            auto it = lower_bound(sorted.begin(), sorted.end(), nums2[i]);

            // closest value >= nums2[i]
            if (it != sorted.end())
                maxGain = max(maxGain, diff - abs(*it - nums2[i]));

            // closest value < nums2[i]
            if (it != sorted.begin())
                maxGain = max(maxGain, diff - abs(*prev(it) - nums2[i]));
        }

        return (sum - maxGain) % MOD;
    }
};