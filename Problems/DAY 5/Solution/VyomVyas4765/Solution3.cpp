#include <bits/stdc++.h>
using namespace std;

// Approach: for a fixed set S of segments that exist, the probability is
// prod over i in S of p_i * prod over i not in S of (1 - p_i)
// = prod over all i of (1 - p_i) * prod over i in S of p_i / (1 - p_i).
// so take P = prod of (1 - p_i) once, and give each segment a weight w_i = p_i / (1 - p_i).
// every cell covered exactly once means the chosen segments tile 1..m with no gaps or overlaps,
// so dp[x] = sum of weights of all tilings of cells 1..x.
// dp[0] = 1, and for a segment (l, r): dp[r] += dp[l-1] * w. go through segments grouped by l so dp[l-1] is final.
// answer = dp[m] * P, everything mod 998244353 (p/q becomes p * inverse(q)).
// Time complexity: O(n log MOD + m), the log is from the modular inverses
// Space complexity: O(n + m)

const long long MOD = 998244353;

long long power(long long b, long long e) {
    b %= MOD;
    long long res = 1;
    while (e > 0) {
        if (e & 1) res = res * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    cin >> n >> m;
    vector<vector<pair<int, long long>>> byL(m + 2);
    long long P = 1;
    for (int i = 0; i < n; i++) {
        int l, r;
        long long p, q;
        cin >> l >> r >> p >> q;
        long long prob = p * power(q, MOD - 2) % MOD;
        long long notProb = (q - p) * power(q, MOD - 2) % MOD;
        P = P * notProb % MOD;
        long long w = prob * power(notProb, MOD - 2) % MOD;
        byL[l].push_back({r, w});
    }

    vector<long long> dp(m + 1, 0);
    dp[0] = 1;
    for (int l = 1; l <= m; l++) {
        for (auto &seg : byL[l]) {
            int r = seg.first;
            dp[r] = (dp[r] + dp[l - 1] * seg.second) % MOD;
        }
    }
    cout << dp[m] * P % MOD << "\n";
    return 0;
}
