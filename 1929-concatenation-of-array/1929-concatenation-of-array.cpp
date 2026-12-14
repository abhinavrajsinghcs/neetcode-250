class Solution {
public:
    vector<int> getConcatenation(vector<int>& nums) {
        int s = nums.size();
        vector<int> vec(2*s);
        for(int i=0;i<s;++i){
            vec[i] = nums[i];
            vec[i+s] = nums[i];
        }
        return vec;
    }
};