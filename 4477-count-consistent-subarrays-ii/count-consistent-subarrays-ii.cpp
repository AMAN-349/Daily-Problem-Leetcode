class Solution {
public:
    long long countConsistent(vector<int>& nums) {
        int n=nums.size();
        int B=31;
        vector<int> left(n,-1);
        vector<int> right(n,n);

        vector<int> last(B,-1);
        vector<int> nxt(B,n);

        for(int i=0;i<n;i++)
        {
            int mask=nums[i];

            for(int b=0;b<B;b++)
            {
                if(mask&(1<<b))
                {
                    left[i]=max(left[i],last[b]);
                }
            }

            for(int b=0;b<B;b++)
            {
                if(!(mask&(1<<b)))
                {
                    last[b]=i;
                }
            }
        }

        for(int i=n-1;i>=0;i--)
        {
            int mask=nums[i];

            for(int b=0;b<B;b++)
            {
                if(mask&(1<<b))
                {
                    right[i]=min(right[i],nxt[b]);
                }
            }

            for(int b=0;b<B;b++)
            {
                if(!(mask&(1<<b)))
                {
                    nxt[b]=i;
                }
            }
        }

        //here we find previous smaller or equal element

        stack<int> st;

        for(int i=0;i<n;i++)
        {
            while(!st.empty() && nums[st.top()]>nums[i])
            {
                st.pop();
            }

            if(!st.empty())
            {
                left[i]=max(left[i],st.top());
            }
            st.push(i);
        } 

        long long ans=0;

        for(int i = 0; i < n; i++)
        {
            long long L = i - left[i];
            long long R = right[i] - i;

            ans += L * R;
        }
        return ans;
    }
};