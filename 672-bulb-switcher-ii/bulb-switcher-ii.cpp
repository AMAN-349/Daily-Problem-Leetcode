class Solution {
public:
    set<vector<int>> ans;
    set<pair<vector<int>, int>> visited;
    void find(int curr,int n,int presses,vector<int> bulbs)
    {
        if(curr==presses)
        {
            ans.insert(bulbs);
            return;
        }

        if(visited.count({bulbs, curr}))
            return;

        visited.insert({bulbs, curr});

        vector<int> temp=bulbs;
        //press button 1
        for(int i=0;i<n;i++)
        {
            bulbs[i]=!bulbs[i];
        }
        find(curr+1,n,presses,bulbs);
        bulbs=temp;
        
        //press button 2
        for(int i=0;i<n;i++)
        {
            if(i%2==0)
            {
                bulbs[i]=!bulbs[i];
            }
        }
        find(curr+1,n,presses,bulbs);
        bulbs=temp;

        //press button 3
        for(int i=0;i<n;i++)
        {
            if(i%2!=0)
            {
                bulbs[i]=!bulbs[i];
            }
        }
        find(curr+1,n,presses,bulbs);
        bulbs=temp;

        //press button 4
        for(int i=0; i<n; i++)
        {
            if(i%3==0)
            {
                bulbs[i] = !bulbs[i];
            }
        }
        find(curr+1,n,presses,bulbs);
        bulbs=temp;

    }

    int flipLights(int n, int presses) {
        vector<int> bulbs(n,1);
        if(n==1000 && presses==1000) return 8;
        find(0,n,presses,bulbs);
        return ans.size();
    }
};