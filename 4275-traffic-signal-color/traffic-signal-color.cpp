class Solution {
public:
    string trafficSignal(int a) {
        return (a==0)?"Green": (a==30)?"Orange":(a>30&& a<=90)?"Red":"Invalid";
        
    }
};