class Solution {
public:
    int totalStrength(vector<int>& strength) {
        int n = strength.size();
        const int MOD = 1e9+7;

        vector<int>pre(n+1, 0), ppre(n+2, 0);
        for(int i=0; i<n; i++){
            pre[i+1] = (pre[i] + strength[i])%MOD;
        }
        for(int i=0; i<=n; i++){
            ppre[i+1] = (ppre[i] + pre[i])%MOD;
        }

        long long ans=0;
        stack<int>st;
        for(int i=0; i<=n; i++){
            int curr = i==n ? 0 : strength[i]; 
            while(!st.empty() && curr < strength[st.top()]){
                int mid = st.top(); st.pop();

                int l = st.empty() ? -1+1 : st.top()+1;
                int r = i-1;
                //  start => l....mid
                //  end => mid....r

                long long posSum = (ppre[r+2]-ppre[mid+1]+MOD)%MOD;
                long long a = ((mid-l+1)*posSum)%MOD;

                long long negSum = (ppre[mid+1]-ppre[l]+MOD)%MOD;
                long long b = ((r-mid+1)*negSum)%MOD;

                long long currSum = (a-b+MOD)%MOD;
                ans = (ans+currSum*strength[mid])%MOD;
            }
            st.push(i);
        }
        return ans;
    }
};