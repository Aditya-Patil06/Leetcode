class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        string built;
        built.reserve(s.size());

        for (const string& w : words) {
            built += w;

            if (built.size() > s.size()) return false;
            if (built.size() == s.size()) return built == s;
        }

        return false;
    }
};