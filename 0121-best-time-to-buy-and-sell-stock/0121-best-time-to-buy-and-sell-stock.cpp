class Solution {
public:
    int maxProfit(vector<int>& prices) {
    int maxProfit = 0;
    int mini = prices[0];
    for(auto elem : prices){
        maxProfit = max(maxProfit,elem - mini);
        mini = min(mini,elem);
    }
    return maxProfit;
    }
};