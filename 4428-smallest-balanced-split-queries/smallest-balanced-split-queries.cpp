class Solution {
public:

    int binsearch(int l, int r, char ch1, char ch2,
                vector<vector<int>>& prefix,
                vector<vector<int>>& suffix)
    {
        int ans = -1;

        while(l <= r)
        {
            int m = l + (r-l)/2;

            int cntleft = 0;
            int cntright = 0;

            for(int i = ch1-'a'; i <= ch2-'a'; i++)
            {
                if(prefix[m-1][i] > 0)
                    cntleft++;

                if(suffix[m][i] > 0)
                    cntright++;
            }

            if(cntleft >= cntright)
            {
                if(cntleft == cntright)
                    ans = m;

                r = m-1;
            }
            else
            {
                l = m+1;
            }
        }

        return ans;
    }

    vector<int> balancedSplits(string s, vector<string>& queries) {
        int n=s.size();

        vector<vector<int>> prefix;
        vector<vector<int>> suffix;

        vector<int> temp(26,0);

        temp[s[0]-'a']++;
        prefix.push_back(temp);

        for(int i=1;i<n;i++)
        {
            temp[s[i]-'a']++;
            prefix.push_back(temp);
        }

        fill(temp.begin(),temp.end(),0);
        temp[s[n-1]-'a']++;
        suffix.push_back(temp);

        for(int i=n-2;i>=0;i--)
        {
            temp[s[i]-'a']++;
            suffix.push_back(temp);
        }

        reverse(suffix.begin(),suffix.end());
        vector<int> ans;

        for(auto it:queries)
        {
            char ch1=it[0];
            char ch2=it[1];

            int temp=binsearch(1,n-1,ch1,ch2,prefix,suffix);
            if(temp!=-1)
            ans.push_back(temp-1);

            else
            ans.push_back(temp);
        }

        return ans;

    }
};