class Solution {
public:

    static vector<bool> primes;

    static void sieve()
    {
        int n = 10000000;

        primes.assign(n + 1, true);
        primes[0] = primes[1] = false;

        for(int i = 2; 1LL * i * i <= n; i++)
        {
            if(primes[i])
            {
                for(int j = i * i; j <= n; j += i)
                    primes[j] = false;
            }
        }
    }

    int longestGoodSubsequence(vector<int>& nums)
    {
        if(primes.empty())
            sieve();

        int n = nums.size();
        vector<int> dp(n, 1);

        int ans = 1;

        for(int i = 1; i < n; i++)
        {
            for(int j = 0; j < i; j++)
            {
                long long diff = abs(1LL * nums[i] - nums[j]);

                if(diff < primes.size() && primes[diff])
                {
                    dp[i] = max(dp[i], dp[j] + 1);
                }
            }

            ans = max(ans, dp[i]);
        }

        return ans;
    }
};

vector<bool> Solution::primes;