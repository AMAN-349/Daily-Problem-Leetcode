class Cashier {
public:
    int cnt;
    int m;
    int dis;
    unordered_map<int,int> mp;
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        m=n;
        cnt=0;
        dis=discount;
        for(int i=0;i<products.size();i++)
        {
            mp[products[i]]=prices[i];
        }
    }
    
    double getBill(vector<int> product, vector<int> amount) {
        double total=0;
        cnt++;
        for(int i=0;i<product.size();i++)
        {
            total+=mp[product[i]]*amount[i];
        }

        double sub=dis*0.01*total;

        if(cnt%m==0)
        {
            total-=sub;
        }
        return total;
    }
};

/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier* obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj->getBill(product,amount);
 */