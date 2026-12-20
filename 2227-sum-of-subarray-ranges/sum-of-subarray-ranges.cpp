class Solution {
public:
    long long subArrayRanges(vector<int>& arr) {
        int n=arr.size();
        vector<int> prev(n);
        vector<int> next(n);

        stack<int> st;
        for(int i=0;i<n;i++)
        {
            while(!st.empty() && arr[i]<arr[st.top()])
            {
                next[st.top()]=i;
                st.pop();
            }
            st.push(i);
        }
        while(!st.empty())
        {
            next[st.top()]=n;
            st.pop();
        }

        for(int i=n-1;i>=0;i--)
        {
            while(!st.empty() && arr[i]<=arr[st.top()])
            {
                prev[st.top()]=i;
                st.pop();
            }
            st.push(i);
        }
        while(!st.empty())
        {
            prev[st.top()]=-1;
            st.pop();
        }
        
        long long ans=0;
        for(int i=0;i<n;i++)
        {
            long long x=1LL*(i-prev[i])*(next[i]-i)*arr[i];
            ans-=x;
        }


        for(int i=0;i<n;i++)
        {
            while(!st.empty() && arr[st.top()]<arr[i])
            {
                next[st.top()]=i;
                st.pop();
            }
            st.push(i);
        }

        while(!st.empty())
        {
            next[st.top()]=n;
            st.pop();
        }

        for(int i=n-1;i>=0;i--)
        {
            while(!st.empty() && arr[i]>=arr[st.top()])
            {
                prev[st.top()]=i;
                st.pop();
            }
            st.push(i);
        }

        while(!st.empty())
        {
            prev[st.top()]=-1;
            st.pop();
        }

        for(int i=0;i<n;i++)
        {
            long long x=1LL*(i-prev[i])*(next[i]-i)*arr[i];
            ans+=x;
        }

        return ans;

    }
};