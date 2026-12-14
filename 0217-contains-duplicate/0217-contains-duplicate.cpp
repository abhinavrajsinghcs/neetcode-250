class Solution {
public:
    bool containsDuplicate(vector<int>& nums) {
        set<int> s;
        for(auto elem : nums){
            if(s.count(elem))
                return true;
            else{
                s.insert(elem);
            }
        }
        return false;
    }
};