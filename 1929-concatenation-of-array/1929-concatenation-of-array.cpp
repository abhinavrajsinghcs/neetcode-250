class Solution {
public:
    vector<int> getConcatenation(vector<int>& nums) {
        vector<int> vec;
        vec.reserve(nums.size()+nums.size());
        vec.insert(vec.end(),nums.begin(),nums.end());
        vec.insert(vec.end(),nums.begin(),nums.end());
        return vec;
    }
};