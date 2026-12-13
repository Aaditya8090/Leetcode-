class Solution {
public:
    int ans=0;

    int solve1(vector<int>& nums, int limit){
        int n = nums.size();
        int maxLen  = 0;

        int i=0, j=0, diff=0;
        map<int, int>mp;

        for(i=0,j=0; j<n; j++){
            mp[nums[j]]++;
            diff = ((--mp.end())->first) - (mp.begin()->first);
            while(diff>limit){
                mp[nums[i]]--;
                if(mp[nums[i]]==0)
                    mp.erase(nums[i]);
                i++;
                diff = ((--mp.end())->first) - (mp.begin()->first);
            }
            maxLen = max(maxLen, j-i+1);
        }
        return maxLen;
    }

    void solve2(vector<int>&nums, int k){
        int n = nums.size();
        deque<int>mn, mx;

        int l=0;
        for(int r =0; r<n; r++){
            while(!mn.empty() && nums[r]<=nums[mn.back()]){
                mn.pop_back();
            }
            mn.push_back(r);

            while(!mx.empty() && nums[r] >= nums[mx.back()]){
                mx.pop_back();
            }
            mx.push_back(r);

            while(nums[mx.front()]-nums[mn.front()] > k){
                if(mn.front() == l)mn.pop_front();
                if(mx.front() == l)mx.pop_front();
                l++;
            }

            ans = max(ans, r-l+1);
        }
    }

    int longestSubarray(vector<int>& nums, int limit) {
        // Sliding Window + Ordered map
        // return solve1(nums, limit);

        // Sliding Window + Monotonic Deque
        solve2(nums, limit);
        return ans;
    }
};