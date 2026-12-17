class Solution {
public:
    int solve(int n,unordered_map<int,int> &dp){
        if(n==0 || n==1) return n;
        if(n==2) return 1;
        if(dp.count(n)) return dp[n];
        return dp[n] = solve(n-1,dp) + solve(n-2,dp) +solve(n-3,dp);
    }
    int tribonacci(int n) {
        unordered_map<int,int> dp;
        return solve(n,dp);
    }
};