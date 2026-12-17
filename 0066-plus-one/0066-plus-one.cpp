class Solution {
public:
    vector<int> plusOne(vector<int>& digits) {
        vector<int> ans;
        int n = digits.size()-1;
        int carry = 0;
        int sum = digits[n]+1;
        ans.push_back(sum%10);
        carry = sum/10;
        sum=0;
        for(int i = n-1;i>=0;--i){
            sum = carry + digits[i];
            ans.push_back(sum%10);
            carry = sum/10;
        }
        if(carry)
        ans.push_back(carry);
        reverse(ans.begin(),ans.end());
        return ans;
    }
};