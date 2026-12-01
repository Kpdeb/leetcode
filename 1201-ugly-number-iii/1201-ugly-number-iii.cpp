class Solution {
public:
    long long lcmCap(long long a, long long b, long long cap) {
        long long g = gcd(a, b);
        __int128 val = (__int128)(a / g) * b;

        if (val >= cap)
            return cap;

        return (long long)val;
    }

    int nthUglyNumber(int n, int a, int b, int c) {
        long long low = 1;
        long long high = 2000000000LL;

        long long ab = lcmCap(a, b, high + 1);
        long long ac = lcmCap(a, c, high + 1);
        long long bc = lcmCap(b, c, high + 1);
        long long abc = lcmCap(ab, c, high + 1);

        while (low < high) {
            long long mid = low + (high - low) / 2;

            long long count =
                mid / a + mid / b + mid / c
                - mid / ab - mid / ac - mid / bc
                + mid / abc;

            if (count >= n)
                high = mid;
            else
                low = mid + 1;
        }

        return (int)low;
    }
};