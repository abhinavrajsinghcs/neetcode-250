class Solution {
public:
    int majorityElement(vector<int>& nums) {
        unordered_map<int,int> um;
        for(auto elem : nums)
            um[elem]++;
        for(auto elem : um){
            if(elem.second> nums.size()/2)
                return elem.first;
        }
        return -1;
    }
};