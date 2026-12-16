class Solution {
public:
      int solve(int n, unordered_map<int,int>& dp) {
        if (n == 0) return 1;
        if (n < 0) return 0;
        if(dp.count(n)) return dp[n];
        int oneStep = solve(n - 1,dp);
        int twoStep = solve(n - 2,dp);
        return dp[n] = oneStep + twoStep;
    }
    int climbStairs(int n) {
        unordered_map<int,int> dp;
        return solve(n,dp);
    }
};