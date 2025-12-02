/*

problem credits: http://www.thejoboverflow.com/problem/371/

You are given an array A of n integers. You will have to pick 3 subarrays from the array l1, l2, and l3.

The subarray l1 must be a prefix and l3 must be suffix. Minimum length of the all the subarrays must be 1. 

An Element of the array A cannot be present in more than 1 of these subarrays.

Find the maximum sum of all the elements in each of these 3 subarrays.

Solution: Comments used as required
*/

#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;
    while(t--) {
        int n ;
        cin >> n;
        vector<long long>a(n);
        for(int  i =0; i <n; i++) cin >> a[i];
        vector<long long>suf(n);
        
        //Getting maximum suf
        long long sum = suf[n-1] = a[n-1];
        for(int i = n -2; i >= 0; i--) {
            sum += a[i];
            suf[i] = max(suf[i+1], sum);
        }
        
        // dp[i] => max of l1 + l2 ending at i
        vector<long long>dp(n);
        long long preSum = dp[1] = a[0] + a[1]; //At 1, Needed to take 0 for l1 and a[1] for l2
        long long max_presum = max(a[0], preSum);
        for(int i = 2; i < n; i++) {
            preSum += a[i];
            /*
                1. I can restart l2 from this index which is max_presum + a[i];
                2. Or, I can extend l2 from prev i.e., dp[i-1] +a[i 
            */
            dp[i] = max(max_presum + a[i], dp[i-1] + a[i]);
            max_presum = max(max_presum, preSum);
        }
        
        long long ans = LLONG_MIN;
        
        for(int i = 1; i < n-1; i++) {
            // Picking max of dp[i] + suf[i+1]
            ans = max(ans, dp[i] + suf[i+1]);
        }
        cout << ans << endl;
    }
}
