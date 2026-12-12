class Solution {
public:
    static bool cmp(const long long&a, const long long&b){
        return abs(a)<abs(b);
    }
    
    long long maxProduct(vector<int>& nums) {
        int n = nums.size();
        sort(nums.begin(), nums.end(), cmp);
        
        if(nums[0] == 0 && nums[n-2]==0)
            return 0;

        long long p = 1;
        return abs(p*1ll*nums[n-2]*nums[n-1]*1e5);
    }
};