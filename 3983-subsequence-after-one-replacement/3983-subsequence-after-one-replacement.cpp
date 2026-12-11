
class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size();
        int m = t.size();

        if (n > m) return false;

        vector<int> pre(n, -1), suf(n, -1);

        // Prefix matching
        int j = 0;

        for (int i = 0; i < n; i++) {
            while (j < m && s[i] != t[j]) {
                j++;
            }

            if (j == m) break;

            pre[i] = j++;
        }

        // Already a subsequence
        if (pre[n - 1] != -1) return true;

        // Suffix matching
        j = m - 1;

        for (int i = n - 1; i >= 0; i--) {
            while (j >= 0 && s[i] != t[j]) {
                j--;
            }

            if (j < 0) break;

            suf[i] = j--;
        }

        // Try replacing each character
        for (int i = 0; i < n; i++) {

            bool left = (i == 0 || pre[i - 1] != -1);
            bool right = (i == n - 1 || suf[i + 1] != -1);

            if (!left || !right) continue;

            int leftPos = (i == 0) ? -1 : pre[i - 1];
            int rightPos = (i == n - 1) ? m : suf[i + 1];

            if (leftPos < rightPos - 1) {
                return true;
            }
        }

        return false;
    }
};
