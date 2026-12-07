class Solution {
public:
    int minimumBuckets(string s) {
        int n=s.size();
        if(n==1)
        {
            if(s[0]=='H')
            return -1;

            return 0;
        }
        if(s[0]=='H' && s[1]=='H')
        {
            return -1;
        }
        if(s[n-1]=='H' && s[n-2]=='H')
        {
            return -1;
        }
        for(int i=1;i<n-1;i++)
        {
            if(s[i]=='H' && s[i-1]=='H' && s[i+1]=='H')
            {
                return -1;
            }
        }

        for(int i=0;i<n;i++)
        {
            if(s[i]=='H')
            {
                if(i<n-1 && s[i+1]=='.' && (i==0 || s[i-1]!='I'))
                {
                    s[i+1]='I';
                }
                else{
                    if(i>0)
                    s[i-1]='I';
                }
            }
        }
        int ans=0;
        for(auto i:s)
        {
            if(i=='I')
            {
                ans++;
            }
        }
        return ans;
    }
};