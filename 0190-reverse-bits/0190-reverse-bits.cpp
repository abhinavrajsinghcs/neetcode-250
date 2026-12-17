class Solution {
public:
    int reverseBits(int n) {
        string ans="";
        for(int i = 0; i < 32; i++) {
            int currBit = n & 1;
            ans.push_back(currBit + '0');
            n = n >> 1;
        }
        return stoull(ans, nullptr, 2);
    }
};