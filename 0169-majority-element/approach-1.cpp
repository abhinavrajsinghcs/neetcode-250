class Solution {
public:
    int majorityElement(vector<int>& nums) {
        int ans = 0;
        int count = 0;
        for(int i=0;i<nums.size();++i){
        if(count==0) ans = nums[i];
        if(ans==nums[i]) count++;
        else count--;
        }
        count = 0;
        for(int i=0;i<nums.size();++i){
            if(nums[i]==ans) count++;
        }
        return (count>ceil(nums.size()/2)) ? ans : -1;
    }
};