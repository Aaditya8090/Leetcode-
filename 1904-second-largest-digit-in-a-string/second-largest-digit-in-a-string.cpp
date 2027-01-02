class Solution {
public:
    int secondHighest(string s) {
        int fst = -1, sec = -1;
        for(char c: s){
            if(isdigit(c)){
                int dig = c-'0';
                if(dig>fst){
                    sec = dig;
                    swap(fst, sec);
                }else if(dig>sec && dig<fst){
                    sec = dig;
                }
            }
        }
        return sec;
    }
};