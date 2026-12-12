class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long temp1=0;
        long long temp2=0;
        for(auto i:nums)
            {
                if(abs(i)>temp1){
                   temp2=max(temp2,temp1);
                   temp1=max(temp1,1LL*abs(i));
                }
                else{
                    temp2=max(temp2,1LL*abs(i));
                }
            }
        return (1LL)*temp1*temp2*100000;
    }
};