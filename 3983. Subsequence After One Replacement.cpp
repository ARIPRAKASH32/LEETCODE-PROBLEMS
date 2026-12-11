class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        const size_t n = s.size();
        if (n > t.size())
            return false;
        size_t exact = 0;
        size_t changed = 0;
        for (char ch : t) {
            if (changed == n)
                return true;
            if (s[changed] == ch) ++changed;
            const size_t candidate = exact + 1;
            if (changed < candidate) changed = candidate;
            if (s[exact] == ch) ++exact;
        }
    return changed == n;
    }
};
