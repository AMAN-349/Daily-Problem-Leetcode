class Solution {
public:
    long long countGoodSubarrays(vector<int>& nums) {

        int n = nums.size();
        int B = 31;  // For non-negative signed int values

        vector<int> left(n, -1);
        vector<int> right(n, n);

        // Step 1: Previous incompatible elements
        vector<int> last(B, -1);

        for(int i = 0; i < n; i++)
        {
            int num = nums[i];

            for(int b = 0; b < B; b++)
            {
                if((num & (1LL << b)) == 0)
                {
                    left[i] = max(left[i], last[b]);
                }
            }

            for(int b = 0; b < B; b++)
            {
                if(num & (1LL << b))
                {
                    last[b] = i;
                }
            }
        }

        // Step 2: Next incompatible elements
        vector<int> nxt(B, n);

        for(int i = n-1; i >= 0; i--)
        {
            int num = nums[i];

            for(int b = 0; b < B; b++)
            {
                if((num & (1LL << b)) == 0)
                {
                    right[i] = min(right[i], nxt[b]);
                }
            }

            for(int b = 0; b < B; b++)
            {
                if(num & (1LL << b))
                {
                    nxt[b] = i;
                }
            }
        }

        // Step 3: Previous greater or equal
        stack<int> st;

        for(int i = 0; i < n; i++)
        {
            while(!st.empty() && nums[st.top()] < nums[i])
            {
                st.pop();
            }

            if(!st.empty())
            {
                left[i] = max(left[i], st.top());
            }

            st.push(i);
        }
        
        long long ans = 0;

        for(int i = 0; i < n; i++)
        {
            long long L = i - left[i];
            long long R = right[i] - i;

            ans += L * R;
        }

        return ans;
    }
};