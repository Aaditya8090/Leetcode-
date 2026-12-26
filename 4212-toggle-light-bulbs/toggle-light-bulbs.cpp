class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
         map<int, int>mp;
        for(int i: bulbs)
            mp[i]++;
        vector<int>v;
        for(auto [a,b]: mp)
            if(b%2==1)
                v.push_back(a);
        
        return v;
        
    }
};