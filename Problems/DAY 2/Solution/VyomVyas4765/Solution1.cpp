#include <bits/stdc++.h>
using namespace std;

// Approach: sort the lantern positions. the two ends of the street get light from
// only one lantern, so they need the full distance (a[0] and l - a[n-1]).
// between two lanterns both of them light the gap, so half the gap is enough.
// answer is the max of all of these.
// Time complexity: O(n log n) because of sorting
// Space complexity: O(n)

int main() {
    int n, l;
    cin >> n >> l;
    vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    sort(a.begin(), a.end());

    // biggest gap between two lanterns next to each other
    int mx = 0;
    for (int i = 1; i < n; i++) {
        mx = max(mx, a[i] - a[i - 1]);
    }

    double ans = max(a[0], l - a[n - 1]);
    ans = max(ans, mx / 2.0);

    printf("%.10f\n", ans);
    return 0;
}
