#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        if (n <= 2) return n;

        // left[i]: length of longest arithmetic subarray ending at i
        vector<int> left(n, 2);
        left[0] = 1;
        for (int i = 2; i < n; ++i) {
            if ((long long)nums[i] - nums[i - 1] == (long long)nums[i - 1] - nums[i - 2]) {
                left[i] = left[i - 1] + 1;
            }
        }

        // right[i]: length of longest arithmetic subarray starting at i
        vector<int> right(n, 2);
        right[n - 1] = 1;
        for (int i = n - 3; i >= 0; --i) {
            if ((long long)nums[i + 1] - nums[i] == (long long)nums[i + 2] - nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            }
        }

        // Base case: extending an existing subarray by changing 1 adjacent element
        int ans = max(left[n - 2] + 1, right[1] + 1);

        // Try modifying index i (1 <= i <= n - 2)
        for (int i = 1; i < n - 1; ++i) {
            // Option 1: Extend only the left subarray or only the right subarray
            ans = max({ans, left[i - 1] + 1, right[i + 1] + 1});

            // Option 2: Bridge left[i-1] and right[i+1] through index i
            long long totalDiff = (long long)nums[i + 1] - nums[i - 1];
            if (totalDiff % 2 == 0) {
                long long diff = totalDiff / 2;
                int leftLen = 1;
                if (i - 2 >= 0 && (long long)nums[i - 1] - nums[i - 2] == diff) {
                    leftLen = left[i - 1];
                }
                int rightLen = 1;
                if (i + 2 < n && (long long)nums[i + 2] - nums[i + 1] == diff) {
                    rightLen = right[i + 1];
                }
                ans = max(ans, leftLen + 1 + rightLen);
            }
        }

        return ans;
    }
};
