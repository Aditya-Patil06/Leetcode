class Solution {
public:
    string resultingString(string s) {
        string st;
        st.reserve(s.size());

        for (char c : s) {
            if (!st.empty()) {
                int diff = abs((int)st.back() - (int)c);
                // Consecutive in either order, considering circular alphabet
                if (diff == 1 || diff == 25) {
                    st.pop_back();
                    continue;
                }
            }
            st.push_back(c);
        }

        return st;
    }
};