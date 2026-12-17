class Solution {
public:
    bool isHappy(int n) {
        unordered_set<int> st;
        while(n != 1 && st.find(n) == st.end()) {
            st.insert(n);
            int new_n = 0;
            while(n) {
                int rem = n % 10;
                new_n += rem * rem;
                n /= 10;
            }
            n = new_n;
        }
        return n == 1;
    }
};