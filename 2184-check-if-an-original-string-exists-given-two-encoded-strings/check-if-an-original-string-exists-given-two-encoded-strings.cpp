
class Solution {
public:
    int n, m;
    map<tuple<int,int,int>, bool> dp;

    bool find(int i, int j, string& s1, string& s2, int carry) {

        if(i == n && j == m)
            return carry == 0;

        if(i > n || j > m)
            return false;

        auto state = make_tuple(i, j, carry);

        if(dp.count(state))
            return dp[state];

        bool ans = false;

        int ch1 = i < n ? s1[i] : 0;
        int ch2 = j < m ? s2[j] : 0;

        // Both are characters
        if(carry == 0 && isalpha(ch1) && isalpha(ch2)) {
            if(ch1 != ch2)
                return dp[state] = false;

            ans |= find(i+1, j+1, s1, s2, 0);
        }

        // Both are digits: extend either number
        if(isdigit(ch1) && carry <= 0) {
            int num = 0;

            for(int k = i; k < n && isdigit(s1[k]); k++) {
                num = num * 10 + s1[k] - '0';
                ans |= find(k+1, j, s1, s2, carry + num);
            }
        }

        if(isdigit(ch2) && carry >= 0) {
            int num = 0;

            for(int k = j; k < m && isdigit(s2[k]); k++) {
                num = num * 10 + s2[k] - '0';
                ans |= find(i, k+1, s1, s2, carry - num);
            }
        }

        // Consume unmatched wildcard characters
        if(carry > 0 && j < m && isalpha(ch2)) {
            ans |= find(i, j+1, s1, s2, carry-1);
        }

        if(carry < 0 && i < n && isalpha(ch1)) {
            ans |= find(i+1, j, s1, s2, carry+1);
        }

        return dp[state] = ans;
    }

    bool possiblyEquals(string s1, string s2) {
        n = s1.size();
        m = s2.size();

        dp.clear();

        return find(0, 0, s1, s2, 0);
    }
};
