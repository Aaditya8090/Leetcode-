class Solution {
public:
    int maxFrequency(vector<int>& nums, int k) {
        sort(nums.begin(), nums.end());

        int n = nums.size();
        
        int l=0, ans=0;
        long long win_sum = 0;

        for(int r=0; r<n; r++){
            win_sum += nums[r];

            long long need = nums[r] *1ll* (r-l+1);

            while(need-win_sum > k){
                win_sum -= nums[l];
                l++;
                need = nums[r] *1ll* (r-l+1);
            }

            ans = max(ans, r-l+1);
        }
        return ans;
    }
};