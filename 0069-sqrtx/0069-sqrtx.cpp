class Solution {
public:
    int mySqrt(int x) {
        if(x==1) return 1; 
        int start = 0;
        int end = x/2;
        int ans = 1;
        while(start<=end){
            long long mid = start + (end-start)/2;
            if(mid*mid <= x){
                ans = mid;
                start = mid+1;
            } else {
                end = mid-1;
            }
        }
        return ans;
    }
};