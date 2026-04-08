#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Point {
    int x, y;
};

const int MAXN = 200005;
int n;
Point pts[MAXN];
int y_max_arr[MAXN];
int y_min_arr[MAXN];

int bit_smin[MAXN];
int bit_pmax[MAXN];
int bit_sweep[MAXN];

void update_smin(int y, int val) {
    int idx = n - y + 1;
    for (; idx <= n; idx += idx & -idx) {
        bit_smin[idx] = min(bit_smin[idx], val);
    }
}

int query_smin(int y) {
    if (y > n) return n + 2;
    int idx = n - y + 1;
    int res = n + 2;
    for (; idx > 0; idx -= idx & -idx) {
        res = min(res, bit_smin[idx]);
    }
    return res;
}

void clear_smin(int y) {
    int idx = n - y + 1;
    for (; idx <= n; idx += idx & -idx) {
        bit_smin[idx] = n + 2;
    }
}

void update_pmax(int y, int val) {
    int idx = y;
    for (; idx <= n; idx += idx & -idx) {
        bit_pmax[idx] = max(bit_pmax[idx], val);
    }
}

int query_pmax(int y) {
    if (y < 1) return 0;
    int idx = y;
    int res = 0;
    for (; idx > 0; idx -= idx & -idx) {
        res = max(res, bit_pmax[idx]);
    }
    return res;
}

void clear_pmax(int y) {
    int idx = y;
    for (; idx <= n; idx += idx & -idx) {
        bit_pmax[idx] = 0;
    }
}

void update_sweep(int val, int delta) {
    int idx = val;
    for (; idx <= n + 1; idx += idx & -idx) {
        bit_sweep[idx] += delta;
    }
}

int query_sweep(int val) {
    int idx = val;
    int res = 0;
    for (; idx > 0; idx -= idx & -idx) {
        res += bit_sweep[idx];
    }
    return res;
}

struct Event {
    int type; // 0: ADD, 1: POS, 2: NEG
    int val;
};

vector<Event> events[MAXN];

long long solve(int left, int right) {
    if (left >= right) return 0;
    int mid = left + (right - left) / 2;
    long long ans = solve(left, mid) + solve(mid + 1, right);

    for (int i = mid; i >= left; --i) {
        int y_A = pts[i].y;
        y_max_arr[i] = query_smin(y_A + 1);
        if (y_max_arr[i] > n) y_max_arr[i] = n + 1;
        update_smin(y_A, y_A);
    }
    for (int i = mid; i >= left; --i) {
        clear_smin(pts[i].y);
    }

    for (int i = mid + 1; i <= right; ++i) {
        int y_B = pts[i].y;
        y_min_arr[i] = query_pmax(y_B - 1);
        update_pmax(y_B, y_B);
    }
    for (int i = mid + 1; i <= right; ++i) {
        clear_pmax(pts[i].y);
    }

    vector<int> active_y;
    for (int i = left; i <= mid; ++i) {
        int y_A = pts[i].y;
        events[y_A].push_back({0, y_max_arr[i]});
        active_y.push_back(y_A);
    }

    for (int i = mid + 1; i <= right; ++i) {
        int y_B = pts[i].y;
        events[y_B].push_back({1, y_B});
        active_y.push_back(y_B);
        if (y_min_arr[i] > 0) {
            events[y_min_arr[i]].push_back({2, y_B});
            active_y.push_back(y_min_arr[i]);
        }
    }

    sort(active_y.begin(), active_y.end());
    active_y.erase(unique(active_y.begin(), active_y.end()), active_y.end());

    for (int y : active_y) {
        for (const auto& ev : events[y]) {
            if (ev.type == 0) {
                update_sweep(ev.val, 1);
            }
        }
        for (const auto& ev : events[y]) {
            if (ev.type == 1) {
                ans += query_sweep(n + 1) - query_sweep(ev.val);
            } else if (ev.type == 2) {
                ans -= query_sweep(n + 1) - query_sweep(ev.val);
            }
        }
    }

    for (int i = left; i <= mid; ++i) {
        update_sweep(y_max_arr[i], -1);
    }

    for (int y : active_y) {
        events[y].clear();
    }

    return ans;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    if (!(cin >> n)) return 0;

    vector<int> ys(n);
    for (int i = 0; i < n; ++i) {
        cin >> pts[i].x >> pts[i].y;
        ys[i] = pts[i].y;
    }

    sort(ys.begin(), ys.end());
    ys.erase(unique(ys.begin(), ys.end()), ys.end());

    for (int i = 0; i < n; ++i) {
        pts[i].y = lower_bound(ys.begin(), ys.end(), pts[i].y) - ys.begin() + 1;
    }

    sort(pts, pts + n, [](const Point& a, const Point& b) {
        return a.x < b.x;
    });

    for (int i = 1; i <= n; ++i) {
        bit_smin[i] = n + 2;
        bit_pmax[i] = 0;
    }
    for (int i = 1; i <= n + 1; ++i) {
        bit_sweep[i] = 0;
    }

    long long result = solve(0, n - 1);
    cout << result << "\n";

    return 0;
}
