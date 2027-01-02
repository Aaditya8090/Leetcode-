class Solution {
public:
    long long maximumSubarraySum(vector<int>& nums, int k) {
        int n = nums.size();

        long long ans = 0, sum=0;
        unordered_map<int, int>mp;
        int l=0;
        
        for(int r=0; r<n; r++){
            mp[nums[r]]++;
            sum += nums[r];

            while(mp[nums[r]] > 1 || r-l+1 > k){
                sum -= nums[l];
                mp[nums[l]]--;
                l++;
            }

            if(r-l+1 == k){
                ans = max(ans, sum);
            }
        }
        return ans;
    }
};