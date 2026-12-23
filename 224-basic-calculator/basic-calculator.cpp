class Solution {
public:
    int calculate(string s) {
        int n = s.size();

        long long num=0, result=0; 
        int sign=1;
        stack<int>st;

        for(int i=0; i<n; i++){
            if(isdigit(s[i])){
                num = num*10 + (s[i]-'0');
            }else if(s[i] == '+'){
                result += num*sign;
                num = 0;
                sign = 1;
            }else if(s[i] == '-'){
                result += num*sign;
                num = 0;
                sign = -1;
            }else if(s[i] == '('){
                st.push(result);
                st.push(sign);
                result = 0; 
                num=0;
                sign = 1; 
            }else if(s[i] == ')'){
                result += num*sign;
                num = 0;

                int prev_sign = st.top(); st.pop();
                int prev_res = st.top(); st.pop();

                result *= prev_sign;
                result += prev_res;
            }
        }
        result += num*sign;
        return result;
    }
};