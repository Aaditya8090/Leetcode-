class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        int n = s.size();
        int i=0;
        for(auto &word: words){
            for(char c: word){
                if(i == n)
                    return false;

                if(c == s[i])
                    i++;
                else
                    return false;
            }
            if(i == n)return true;
        }
        return false;
    }
};