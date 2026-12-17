class Solution {
public:
    int reverseBits(int n) {
        uint32_t ans = 0;
        for(int i = 0; i < 32; i++) {
            int currBit = n & 1;
            ans = (ans << 1) | currBit;
            n = n >> 1;
        }
        return ans;
    }
};