// 1. MATRIX EXPONENTIATION
/*ll binpow(ll a, ll b, ll m) {
    a %= m;
    ll res = 1;
    while (b > 0) {
        if (b & 1) res = (res * a) % m;
        a = (a * a) % m;b >>= 1;
    }
    return res;
}*/
struct Matrix {
    int dim;vector<vll> mat;
    Matrix(int _dim) : dim(_dim), mat(_dim, vll(_dim, 0)) {}
    // Phép nhân ma trận
    Matrix operator*(const Matrix& other) const {
        Matrix result(dim);
        for (int i = 0; i < dim; ++i) 
            for (int j = 0; j < dim; ++j) 
                for (int k = 0; k < dim; ++k) 
                    result.mat[i][j] = (result.mat[i][j] + mat[i][k] * other.mat[k][j]) % MOD;
        return result;
    }
    // Tạo ma trận đơn vị
    static Matrix identity(int dim) {
        Matrix I(dim);
        for (int i = 0; i < dim; ++i) I.mat[i][i] = 1;
        return I;
    }
};
// Lũy thừa ma trận (dùng binpow)
Matrix matrix_pow(Matrix a, ll b) {
    Matrix res = Matrix::identity(a.dim);
    while (b > 0) {
        if (b & 1) res = res * a;
        a = a * a;b >>= 1;
    }
    return res;
}
// 2. BASIC DP
// 0/1 Knapsack: giá trị lớn nhất với tổng trọng lượng không quá W
ll knapsack01(vector<int>& weight, vector<ll>& value, int W) {
    vll dp(W + 1, 0);
    for (int i = 0; i < sz(weight); i++)
        for (int w = W; w >= weight[i]; w--)
            dp[w] = max(dp[w], dp[w - weight[i]] + value[i]);
    return dp[W];
}
// LIS: trả về độ dài dãy con tăng chặt
int LIS(vector<ll>& a) {
    vll tail;
    for (ll x : a) {
        auto it = lower_bound(all(tail), x);
        if (it == tail.end()) tail.pb(x);
        else *it = x;
    }
    return sz(tail);
}
// Digit DP: đếm số trong [0, N] không chứa chữ số c
ll count_without_digit(string N, int c) {
    vector<vector<vector<ll>>> memo(sz(N) + 1, vector<vector<ll>>(2, vector<ll>(2, -1)));
    function<ll(int, int, int)> dfs = [&](int i, int tight, int started) -> ll {
        if (i == sz(N)) return 1;
        ll& ans = memo[i][tight][started];
        if (ans != -1) return ans;
        ans = 0;
        int lim = tight ? N[i] - '0' : 9;
        for (int d = 0; d <= lim; d++)
            if (d != c || !started)
                ans += dfs(i + 1, tight && d == lim, started || d != 0);
        return ans;
    };
    return dfs(0, 1, 0);
}
// 3. BASIC GEOMETRY
struct Point {
    ld x, y;
    Point operator+(Point p) const { return {x + p.x, y + p.y}; }
    Point operator-(Point p) const { return {x - p.x, y - p.y}; }
    Point operator*(ld k) const { return {x * k, y * k}; }
};
ld cross(Point a, Point b) { return a.x * b.y - a.y * b.x; }
ld dot(Point a, Point b) { return a.x * b.x + a.y * b.y; }
int orientation(Point a, Point b, Point c) {
    ld z = cross(b - a, c - a);
    return (z > 1e-12) - (z < -1e-12);
}
bool on_segment(Point a, Point b, Point p) {
    return orientation(a, b, p) == 0 && dot(p - a, p - b) <= 1e-12;
}
bool segments_intersect(Point a, Point b, Point c, Point d) {
    int x = orientation(a, b, c), y = orientation(a, b, d);
    int z = orientation(c, d, a), t = orientation(c, d, b);
    if (!x && on_segment(a, b, c)) return true;
    if (!y && on_segment(a, b, d)) return true;
    if (!z && on_segment(c, d, a)) return true;
    if (!t && on_segment(c, d, b)) return true;
    return x != y && z != t;
}
vector<Point> convex_hull(vector<Point> p) {
    sort(all(p), [](Point a, Point b) { return a.x != b.x ? a.x < b.x : a.y < b.y; });
    p.erase(unique(all(p), [](Point a, Point b) {
        return abs(a.x - b.x) < 1e-12 && abs(a.y - b.y) < 1e-12;
    }), p.end());
    if (sz(p) <= 1) return p;
    vector<Point> h;
    for (Point x : p) {
        while (sz(h) >= 2 && cross(h.back() - h[sz(h) - 2], x - h.back()) <= 0) h.pop_back();
        h.pb(x);
    }
    int lower = sz(h);
    for (int i = sz(p) - 2; i >= 0; i--) {
        while (sz(h) > lower && cross(h.back() - h[sz(h) - 2], p[i] - h.back()) <= 0) h.pop_back();
        h.pb(p[i]);
    }
    h.pop_back();
    return h;
}
ld polygon_area(vector<Point>& p) {
    ld area = 0;
    for (int i = 0; i < sz(p); i++) area += cross(p[i], p[(i + 1) % sz(p)]);
    return abs(area) / 2;
}
bool point_in_polygon(Point p, vector<Point>& poly) {
    bool inside = false;
    for (int i = 0, j = sz(poly) - 1; i < sz(poly); j = i++) {
        if (on_segment(poly[j], poly[i], p)) return true;
        bool cross_y = (poly[i].y > p.y) != (poly[j].y > p.y);
        if (cross_y && p.x < (poly[j].x - poly[i].x) * (p.y - poly[i].y)
                              / (poly[j].y - poly[i].y) + poly[i].x)
            inside = !inside;
    }
    return inside;
}
// 4. MONOTONIC STACK / QUEUE
vector<int> next_greater(vector<ll>& a) {
    int n = sz(a); vi ans(n, -1), st;
    for (int i = 0; i < n; i++) {
        while (!st.empty() && a[st.back()] < a[i])
            ans[st.back()] = i, st.pop_back();
        st.pb(i);
    }
    return ans;
}
vector<ll> sliding_min(vector<ll>& a, int k) {
    deque<int> dq; vector<ll> ans;
    for (int i = 0; i < sz(a); i++) {
        while (!dq.empty() && dq.front() <= i - k) dq.pop_front();
        while (!dq.empty() && a[dq.back()] >= a[i]) dq.pop_back();
        dq.push_back(i);
        if (i >= k - 1) ans.pb(a[dq.front()]);
    }
    return ans;
}
// 5. BITMASK DP / SOS DP
void sos_dp(vll& dp) {
    int n = __lg(sz(dp));
    for (int bit = 0; bit < n; bit++)
        for (int mask = 0; mask < sz(dp); mask++)
            if (mask & (1 << bit)) dp[mask] += dp[mask ^ (1 << bit)];
}
pair<ll, ll> min_cost_max_flow(int n, int s, int t, vector<tuple<int, int, ll, ll>>& edges) {
    struct MCEdge { int to, rev; ll cap, cost; };
    vector<vector<MCEdge>> g(n);
    auto add_edge = [&](int u, int v, ll cap, ll cost) {
        g[u].pb({v, sz(g[v]), cap, cost});
        g[v].pb({u, sz(g[u]) - 1, 0, -cost});
    };
    for (auto [u, v, cap, cost] : edges) add_edge(u, v, cap, cost);
    ll total_cost = 0, total_flow = 0;
    while (true) {
        vll dist(n, LINF); vi pv(n), pe(n); queue<int> q; vector<bool> inq(n);
        dist[s] = 0; q.push(s); inq[s] = 1;
        while (!q.empty()) {
            int u = q.front(); q.pop(); inq[u] = 0;
            for (int i = 0; i < sz(g[u]); i++) {
                auto& e = g[u][i];
                if (e.cap && dist[e.to] > dist[u] + e.cost) {
                    dist[e.to] = dist[u] + e.cost; pv[e.to] = u; pe[e.to] = i;
                    if (!inq[e.to]) q.push(e.to), inq[e.to] = 1;
                }
            }
        }
        if (dist[t] == LINF) break;
        ll flow = LINF;
        for (int v = t; v != s; v = pv[v]) flow = min(flow, g[pv[v]][pe[v]].cap);
        for (int v = t; v != s; v = pv[v]) {
            auto& e = g[pv[v]][pe[v]];
            e.cap -= flow; g[v][e.rev].cap += flow;
        }
        total_flow += flow; total_cost += flow * dist[t];
    }
    return {total_flow, total_cost};
}
// 6. GAUSSIAN ELIMINATION
// Giải hệ Ax = b; trả về nghiệm, false nếu vô nghiệm.
bool gaussian(vector<vector<ld>> a, vector<ld>& ans) {
    int n = sz(a), m = n ? sz(a[0]) - 1 : 0, row = 0;
    vector<int> where(m, -1);
    for (int col = 0; col < m && row < n; col++) {
        int sel = row;
        for (int i = row; i < n; i++)
            if (abs(a[i][col]) > abs(a[sel][col])) sel = i;
        if (abs(a[sel][col]) < 1e-12) continue;
        swap(a[sel], a[row]); where[col] = row;
        for (int i = 0; i < n; i++) if (i != row) {
            ld c = a[i][col] / a[row][col];
            for (int j = col; j <= m; j++) a[i][j] -= a[row][j] * c;
        }
        row++;
    }
    for (int i = 0; i < n; i++) {
        ld sum = 0;
        for (int j = 0; j < m; j++) sum += abs(a[i][j]);
        if (sum < 1e-12 && abs(a[i][m]) > 1e-12) return false;
    }
    ans.assign(m, 0);
    for (int i = 0; i < m; i++) if (where[i] != -1)
        ans[i] = a[where[i]][m] / a[where[i]][i];
    return true;
}
// 7. FFT POLYNOMIAL MULTIPLICATION
using cd = complex<ld>;
const ld PI = acosl(-1);
void fft(vector<cd>& a, bool invert) {
    int n = sz(a);
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        cd wlen = polar((ld)1, 2 * PI / len * (invert ? -1 : 1));
        for (int i = 0; i < n; i += len) {
            cd w(1);
            for (int j = 0; j < len / 2; j++) {
                cd u = a[i + j], v = a[i + j + len / 2] * w;
                a[i + j] = u + v; a[i + j + len / 2] = u - v; w *= wlen;
            }
        }
    }
    if (invert) for (cd& x : a) x /= n;
}
vector<ll> multiply(vector<ll> a, vector<ll> b) {
    int n = 1;
    while (n < sz(a) + sz(b)) n <<= 1;
    vector<cd> fa(all(a)), fb(all(b)); fa.resize(n); fb.resize(n);
    fft(fa, false); fft(fb, false);
    for (int i = 0; i < n; i++) fa[i] *= fb[i];
    fft(fa, true); vector<ll> res(sz(a) + sz(b) - 1);
    for (int i = 0; i < sz(res); i++) res[i] = llround(fa[i].real());
    return res;
}
// 2. DINIC'S ALGORITHM (MAX FLOW)
struct Edge {
    int to;ll cap;  // Khả năng thông qua
    ll flow;int rev; // Chỉ số của cạnh ngược
};
struct Dinic {
    int n;vector<vector<Edge>> adj;vi level; // Đồ thị mức (cho BFS)
    vi ptr;   // Con trỏ (cho DFS)
    Dinic(int _n) : n(_n), adj(_n) {}

    void add_edge(int u, int v, ll cap) {
        Edge fwd = {v, cap, 0, sz(adj[v])};
        Edge bwd = {u, 0, 0, sz(adj[u])}; // Cạnh ngược ban đầu có cap = 0
        adj[u].pb(fwd);
        adj[v].pb(bwd);
    }
    // Xây dựng đồ thị mức
    bool bfs(int s, int t) {
        level.assign(n, -1);level[s] = 0;
        queue<int> q;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (auto& edge : adj[u]) {
                if (edge.cap - edge.flow > 0 && level[edge.to] == -1) {
                    level[edge.to] = level[u] + 1;
                    q.push(edge.to);
                }
            }
        }
        return level[t] != -1;
    }
    // Đẩy luồng bằng DFS
    ll dfs(int u, int t, ll pushed) {
        if (pushed == 0) return 0;
        if (u == t) return pushed;
        
        for (int& cid = ptr[u]; cid < sz(adj[u]); ++cid) {
            auto& edge = adj[u][cid];int v = edge.to;
            if (level[u] + 1 != level[v] || edge.cap - edge.flow == 0) continue;
            
            ll tr = dfs(v, t, min(pushed, edge.cap - edge.flow));
            if (tr == 0) continue;
            
            edge.flow += tr;
            adj[v][edge.rev].flow -= tr; // Cập nhật cạnh ngược
            return tr;
        }
        return 0;
    }
    // Tính luồng cực đại từ s đến t
    ll max_flow(int s, int t) {
        ll total_flow = 0;
        while (bfs(s, t)) {
            ptr.assign(n, 0);
            while (ll pushed = dfs(s, t, LINF)) total_flow += pushed;
        }
        return total_flow;
    }
};
void solve() {
    int n, m;
    cin >> n >> m;

    // --- VÍ DỤ CÁCH GỌI HÀM ---
    
    // // 1. Matrix Exponentiation (Ví dụ: tính Fibonacci)
    // Matrix T(2);
    // T.mat[0][0] = 1; T.mat[0][1] = 1;
    // T.mat[1][0] = 1; T.mat[1][1] = 0;
    // Matrix T_n = matrix_pow(T, n - 1);
    // // (F_n, F_{n-1}) = (F_1, F_0) * T^(n-1) = (1, 0) * T^(n-1)
    // cout << "Fib(n) = " << T_n.mat[0][0] << "\n";

    // // 2. Dinic Max Flow (Giả sử 0 là nguồn, n-1 là đích)
    // Dinic flow_solver(n);
    // for (int i = 0; i < m; ++i) {
    //     int u, v;
    //     ll cap;
    //     cin >> u >> v >> cap;
    //     flow_solver.add_edge(u, v, cap);
    // }
    // cout << "Max flow = " << flow_solver.max_flow(0, n - 1) << "\n";
}
