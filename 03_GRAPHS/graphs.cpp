int n, m;                 // Số đỉnh, số cạnh
vvi adj;                  // Danh sách kề (đồ thị không trọng số)
vector<vpii> adj_weighted; // Danh sách kề (đồ thị có trọng số)
vector<bool> visited;     // Mảng đánh dấu đã thăm
// Hàm reset/khởi tạo
void init_graph(int num_nodes) {
    n = num_nodes;adj.assign(n + 1, vi());
    adj_weighted.assign(n + 1, vpii());
    visited.assign(n + 1, false);
}
// 13. TREE DP + REROOTING DP
// Ví dụ: tổng khoảng cách từ mọi đỉnh tới tất cả đỉnh còn lại
vector<ll> tree_distance_sum(vector<vi>& g) {
    int n = sz(g) - 1; vector<ll> sub(n + 1, 1), ans(n + 1);
    function<void(int, int)> dfs = [&](int u, int p) {
        for (int v : g[u]) if (v != p) {
            dfs(v, u); sub[u] += sub[v]; ans[1] += sub[v];
        }
    };
    dfs(1, 0);
    function<void(int, int)> reroot = [&](int u, int p) {
        for (int v : g[u]) if (v != p) {
            ans[v] = ans[u] + n - 2 * sub[v];
            reroot(v, u);
        }
    };
    reroot(1, 0);
    return ans;
}
// 14. CENTROID DECOMPOSITION
struct CentroidDecomposition {
    int n;
    vector<vi> g;
    vi sub, dead, centroid_parent;
    CentroidDecomposition(int n) : n(n), g(n + 1), sub(n + 1),
                                   dead(n + 1), centroid_parent(n + 1, -1) {}
    void add_edge(int u, int v) { g[u].pb(v); g[v].pb(u); }
    int get_size(int u, int p) {
        sub[u] = 1;
        for (int v : g[u]) if (v != p && !dead[v]) sub[u] += get_size(v, u);
        return sub[u];
    }
    int get_centroid(int u, int p, int total) {
        for (int v : g[u])
            if (v != p && !dead[v] && sub[v] > total / 2)
                return get_centroid(v, u, total);
        return u;
    }
    void build(int entry, int parent = -1) {
        int c = get_centroid(entry, -1, get_size(entry, -1));
        dead[c] = 1; centroid_parent[c] = parent;
        for (int v : g[c]) if (!dead[v]) build(v, c);
    }
};
// 15. HOPCROFT-KARP (BIPARTITE MATCHING)
struct HopcroftKarp {
    int n, m;
    vector<vi> g;
    vi pair_u, pair_v;
    vi dist;
    HopcroftKarp(int n, int m) : n(n), m(m), g(n + 1), pair_u(n + 1),
                                 pair_v(m + 1), dist(n + 1) {}
    void add_edge(int u, int v) { g[u].pb(v); }
    bool bfs() {
        queue<int> q; bool found = false;
        for (int u = 1; u <= n; u++) {
            if (!pair_u[u]) dist[u] = 0, q.push(u);
            else dist[u] = -1;
        }
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : g[u]) {
                if (!pair_v[v]) found = true;
                else if (dist[pair_v[v]] == -1)
                    dist[pair_v[v]] = dist[u] + 1, q.push(pair_v[v]);
            }
        }
        return found;
    }
    bool dfs(int u) {
        for (int v : g[u]) {
            if (!pair_v[v] ||
                (dist[pair_v[v]] == dist[u] + 1 && dfs(pair_v[v]))) {
                pair_u[u] = v; pair_v[v] = u; return true;
            }
        }
        dist[u] = -1; return false;
    }
    int max_matching() {
        int ans = 0;
        while (bfs()) for (int u = 1; u <= n; u++)
            if (!pair_u[u] && dfs(u)) ans++;
        return ans;
    }
};
// 1. DSU (DISJOINT SET UNION) / UNION-FIND
struct DSU {
    vi parent;vi sz; // Kích thước của mỗi tập
    DSU(int n) {
        parent.resize(n + 1);iota(all(parent), 0); // Gán parent[i] = i
        sz.assign(n + 1, 1);
    }
    // Tìm gốc của tập chứa u (có nén đường)
    int find(int u) {
        if (parent[u] == u)
            return u;
        return parent[u] = find(parent[u]);
    }
    // Hợp nhất hai tập chứa u và v (hợp nhất theo kích thước)
    bool unite(int u, int v) {
        int root_u = find(u);int root_v = find(v);
        if (root_u == root_v)
            return false; // Đã cùng một tập
        if (sz[root_u] < sz[root_v])
            swap(root_u, root_v);
        parent[root_v] = root_u;
        sz[root_u] += sz[root_v];
        return true;
    }
};
// 2. DFS (DEPTH FIRST SEARCH)
// Dùng biến toàn cục: adj, visited
void dfs(int u) {
    visited[u] = true;
    // cout << u << " "; // Xử lý đỉnh u
    for (int v : adj[u]) {
        if (!visited[v]) {
            dfs(v);
        }
    }
}
// 3. BFS (BREADTH FIRST SEARCH)
// Dùng biến toàn cục: adj
// Trả về vector khoảng cách từ start_node
vi bfs(int start_node) {
    vi dist(n + 1, -1); // Khởi tạo khoảng cách là -1 (chưa thăm)
    queue<int> q;
    q.push(start_node);dist[start_node] = 0;
    visited[start_node] = true; // Có thể dùng mảng visited toàn cục

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        // cout << u << " "; // Xử lý đỉnh u
        for (int v : adj[u]) {
            if (dist[v] == -1) { // !visited[v]
                dist[v] = dist[u] + 1;visited[v] = true;q.push(v);
            }
        }
    }
    return dist;
}
// 4. DIJKSTRA (ĐƯỜNG ĐI NGẮN NHẤT)
// Dùng adj_weighted
// Trả về vector khoảng cách từ start_node
vll dijkstra(int start_node) {
    vll dist(n + 1, LINF);
    dist[start_node] = 0;
    // {khoảng cách, đỉnh}
    priority_queue<pll, vpll, greater<pll>> pq;
    pq.push({0, start_node});

    while (!pq.empty()) {
        ll d = pq.top().ft;
        int u = pq.top().sc;
        pq.pop();
        // Tối ưu: nếu khoảng cách đã cũ thì bỏ qua
        if (d > dist[u])
            continue;
        for (auto& edge : adj_weighted[u]) {
            int v = edge.ft;
            int w = edge.sc;
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }
    return dist;
}
// 5. BELLMAN-FORD
// Trả về khoảng cách; có chu trình âm nếu relax được ở lần thứ n
vll bellman_ford(int start, vector<tuple<int, int, ll>>& edges) {
    vll dist(n + 1, LINF); dist[start] = 0;
    for (int i = 1; i <= n - 1; i++) {
        bool changed = false;
        for (auto [u, v, w] : edges)
            if (dist[u] < LINF && dist[v] > dist[u] + w)
                dist[v] = dist[u] + w, changed = true;
        if (!changed) break;
    }
    return dist;
}
// 5. KRUSKAL (MINIMUM SPANNING TREE)
struct Edge {
    int u, v, w;
    // Sắp xếp theo trọng số tăng dần
    bool operator<(const Edge& other) const {
        return w < other.w;
    }
};
// Cần danh sách cạnh và DSU
ll kruskal(vector<Edge>& edge_list, DSU& dsu) {
    sort(all(edge_list));
    ll mst_cost = 0;int edges_count = 0;

    for (const auto& edge : edge_list) {
        if (dsu.unite(edge.u, edge.v)) {
            mst_cost += edge.w;
            edges_count++;
        }
    }
    // Kiểm tra xem có đủ n-1 cạnh không (đồ thị liên thông)
    if (edges_count != n - 1)
        return -1; // Hoặc LINF, tùy vào bài toán
    return mst_cost;
}
// 6. 0-1 BFS
// Cạnh chỉ có trọng số 0 hoặc 1
vi zero_one_bfs(int start, vector<vector<pair<int, int>>>& g) {
    int n = sz(g) - 1;
    vi dist(n + 1, INF);
    deque<int> dq;
    dist[start] = 0; dq.push_front(start);
    while (!dq.empty()) {
        int u = dq.front(); dq.pop_front();
        for (auto [v, w] : g[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                if (w == 0) dq.push_front(v);
                else dq.push_back(v);
            }
        }
    }
    return dist;
}
// 7. FLOYD-WARSHALL
void floyd_warshall(vector<vector<ll>>& d) {
    int n = sz(d);
    for (int k = 0; k < n; k++)
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (d[i][k] < LINF && d[k][j] < LINF)
                    d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
}
// 8. SCC (KOSARAJU)
struct SCC {
    int n, comp_cnt = 0;
    vector<vi> g, rg;
    vi used, comp, order;
    SCC(int n) : n(n), g(n), rg(n), used(n), comp(n, -1) {}
    void add_edge(int u, int v) { g[u].pb(v); rg[v].pb(u); }
    void dfs1(int u) {
        used[u] = 1;
        for (int v : g[u]) if (!used[v]) dfs1(v);
        order.pb(u);
    }
    void dfs2(int u) {
        comp[u] = comp_cnt;
        for (int v : rg[u]) if (comp[v] == -1) dfs2(v);
    }
    int build() {
        for (int i = 0; i < n; i++) if (!used[i]) dfs1(i);
        reverse(all(order));
        for (int u : order) if (comp[u] == -1) dfs2(u), comp_cnt++;
        return comp_cnt;
    }
};
// 9. BRIDGES AND ARTICULATION POINTS
struct Bridges {
    int n, timer = 0;
    vector<vi> g;
    vi tin, low, is_cut;
    vector<pair<int, int>> bridges;
    Bridges(int n) : n(n), g(n + 1), tin(n + 1), low(n + 1), is_cut(n + 1) {}
    void add_edge(int u, int v) { g[u].pb(v); g[v].pb(u); }
    void dfs(int u, int parent = -1) {
        tin[u] = low[u] = ++timer;
        int children = 0;
        for (int v : g[u]) {
            if (v == parent) continue;
            if (tin[v]) low[u] = min(low[u], tin[v]);
            else {
                dfs(v, u); low[u] = min(low[u], low[v]);
                if (low[v] > tin[u]) bridges.pb({u, v});
                if (parent != -1 && low[v] >= tin[u]) is_cut[u] = 1;
                children++;
            }
        }
        if (parent == -1 && children > 1) is_cut[u] = 1;
    }
    void build() { for (int i = 1; i <= n; i++) if (!tin[i]) dfs(i); }
};
// 10. BIPARTITE MATCHING (KUHN)
struct BipartiteMatching {
    int n, m;
    vector<vi> g;
    vi match;
    vi used;
    BipartiteMatching(int n, int m) : n(n), m(m), g(n + 1), match(m + 1, 0), used(n + 1) {}
    void add_edge(int u, int v) { g[u].pb(v); }
    bool dfs(int u) {
        if (used[u]) return false;
        used[u] = 1;
        for (int v : g[u]) {
            if (!match[v] || dfs(match[v])) {
                match[v] = u; return true;
            }
        }
        return false;
    }
    int max_matching() {
        int ans = 0;
        for (int u = 1; u <= n; u++) {
            fill(all(used), 0);
            if (dfs(u)) ans++;
        }
        return ans;
    }
};
// 11. HEAVY-LIGHT DECOMPOSITION
struct HLD {
    int n, timer = 0;
    vector<vi> g;
    vi parent, depth, heavy, head, pos, sz_sub;
    HLD(int n) : n(n), g(n + 1), parent(n + 1), depth(n + 1),
                 heavy(n + 1, -1), head(n + 1), pos(n + 1), sz_sub(n + 1) {}
    void add_edge(int u, int v) { g[u].pb(v); g[v].pb(u); }
    int dfs(int u, int p) {
        parent[u] = p; sz_sub[u] = 1; int best = 0;
        for (int v : g[u]) if (v != p) {
            depth[v] = depth[u] + 1;
            sz_sub[u] += dfs(v, u);
            if (sz_sub[v] > best) best = sz_sub[v], heavy[u] = v;
        }
        return sz_sub[u];
    }
    void decompose(int u, int h) {
        head[u] = h; pos[u] = ++timer;
        if (heavy[u] != -1) decompose(heavy[u], h);
        for (int v : g[u])
            if (v != parent[u] && v != heavy[u]) decompose(v, v);
    }
    void build(int root = 1) { dfs(root, 0); decompose(root, root); }
    template<class F>
    void query_path(int u, int v, F query_segment) {
        while (head[u] != head[v]) {
            if (depth[head[u]] < depth[head[v]]) swap(u, v);
            query_segment(pos[head[u]], pos[u]);
            u = parent[head[u]];
        }
        if (depth[u] > depth[v]) swap(u, v);
        query_segment(pos[u], pos[v]);
    }
};
// 12. 2-SAT
struct TwoSAT {
    int n;
    SCC scc;
    TwoSAT(int n) : n(n), scc(2 * n) {}
    int id(int x, bool val) { return 2 * x + val; }
    void add_clause(int x, bool xv, int y, bool yv) {
        scc.add_edge(id(x, !xv), id(y, yv));
        scc.add_edge(id(y, !yv), id(x, xv));
    }
    bool solve(vi& answer) {
        scc.build(); answer.assign(n, 0);
        for (int i = 0; i < n; i++) {
            if (scc.comp[2 * i] == scc.comp[2 * i + 1]) return false;
            answer[i] = scc.comp[2 * i] < scc.comp[2 * i + 1];
        }
        return true;
    }
};
// 6. TOPOLOGICAL SORT (KAHN'S ALGORITHM)
// Dùng cho đồ thị có hướng (DAG)
// Dùng biến toàn cục: adj
vi kahn_topo_sort() {
    vi in_degree(n + 1, 0);
    for (int u = 1; u <= n; ++u) {
        for (int v : adj[u]) {
            in_degree[v]++;
        }
    }

    queue<int> q;
    for (int i = 1; i <= n; ++i) {
        if (in_degree[i] == 0) {
            q.push(i);
        }
    }

    vi topo_order;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        topo_order.pb(u);

        for (int v : adj[u]) {
            in_degree[v]--;
            if (in_degree[v] == 0) {
                q.push(v);
            }
        }
    }
    // Nếu sz(topo_order) == n thì đồ thị là DAG
    // Nếu sz(topo_order) < n thì đồ thị có chu trình
    return topo_order;
}
// 7. LCA
    template<typename T, class F = function<T(const T&, const T&)>>
    struct LCA {
        int n, LOG;
        vector<vector<int>> parent;
        vector<vector<T>> val;
        vector<int> depth;
        vector<vector<pair<int, T>>> adj;
        F func; // hàm gộp (vd: max, min, cộng)
        T identity; // giá trị đơn vị (vd: -inf, +inf, 0,...)

        LCA(int n, F func, T identity) : n(n), func(func), identity(identity) {
            LOG = 1;
            while ((1 << LOG) <= n) LOG++;
            parent.assign(LOG, vector<int>(n + 1, 0));
            val.assign(LOG, vector<T>(n + 1, identity));
            depth.assign(n + 1, 0);
            adj.assign(n + 1, {});
        }

        void addEdge(int u, int v, T w) {
            adj[u].push_back({v, w});
            adj[v].push_back({u, w});
        }

        void dfs(int u, int p) {
            for (auto [v, w] : adj[u]) {
                if (v == p) continue;
                parent[0][v] = u;
                val[0][v] = w;
                depth[v] = depth[u] + 1;
                dfs(v, u);
            }
        }

        void build(int root = 1) {
            dfs(root, 0);
            for (int k = 1; k < LOG; k++) {
                for (int u = 1; u <= n; u++) {
                    int mid = parent[k - 1][u];
                    parent[k][u] = parent[k - 1][mid];
                    val[k][u] = func(val[k - 1][u], val[k - 1][mid]);
                }
            }
        }

        T query(int u, int v) {
            if (u == v) return identity;
            T res = identity;
            if (depth[u] < depth[v]) swap(u, v);
            int diff = depth[u] - depth[v];
            for (int k = LOG - 1; k >= 0; k--) {
                if ((diff >> k) & 1) {
                    res = func(res, val[k][u]);
                    u = parent[k][u];
                }
            }
            if (u == v) return res;
            for (int k = LOG - 1; k >= 0; k--) {
                if (parent[k][u] != parent[k][v]) {
                    res = func(res, func(val[k][u], val[k][v]));
                    u = parent[k][u];
                    v = parent[k][v];
                }
            }
            return func(res, func(val[0][u], val[0][v]));
        }
    };
// 8. Euler tour
int in[MAX_N], out[MAX_N], cnt = 0;
void DFS(int u, int p){
    in[u] = ++cnt;
    for(auto x : adj[u]){
        if(x != p){
            DFS(x, u);
        }
    }
    out[u] = cnt;
}
void solve() {
    cin >> n >> m;
    init_graph(n);
    // Dùng cho Kruskal
    vector<Edge> edge_list;
    // Dùng cho DSU
    // DSU dsu(n); 
    for (int i = 0; i < m; ++i) {
        int u, v;int w;cin >> u >> v >> w; // Đồ thị có trọng số
        // 1. Cho đồ thị không trọng số (DFS, BFS, TopoSort)
        // adj[u].pb(v);
        // adj[v].pb(u); // Bỏ comment nếu là đồ thị vô hướng
        // 2. Cho đồ thị có trọng số (Dijkstra)
        adj_weighted[u].pb({v, w});
        adj_weighted[v].pb({u, w}); // Bỏ comment nếu là đồ thị vô hướng
        // 3. Cho Kruskal
        edge_list.pb({u, v, w});
    }

    // --- VÍ DỤ CÁCH GỌI HÀM ---

    // // Ví dụ 1: Chạy DFS từ đỉnh 1
    // fill(all(visited), false);
    // dfs(1);

    // // Ví dụ 2: Chạy BFS từ đỉnh 1 và in khoảng cách
    // fill(all(visited), false);
    // vi dist_bfs = bfs(1);
    // for (int i = 1; i <= n; ++i)
    //     cout << "Dist from 1 to " << i << " = " << dist_bfs[i] << "\n";

    // // Ví dụ 3: Chạy Dijkstra từ đỉnh 1 và in khoảng cách
    // vll dist_dijkstra = dijkstra(1);
    // for (int i = 1; i <= n; ++i) 
    //     cout << "Shortest path from 1 to " << i << " = " << dist_dijkstra[i] << "\n";

    // // Ví dụ 4: Chạy Kruskal
    // DSU dsu_kruskal(n);
    // ll mst_cost = kruskal(edge_list, dsu_kruskal);
    // cout << "MST cost: " << mst_cost << "\n";
    
    // // Ví dụ 5: Chạy TopoSort
    // vi topo_order = kahn_topo_sort();
    // if (sz(topo_order) < n) {
    //     cout << "Graph has a cycle!\n";
    // } else {
    //     cout << "Topo order: ";
    //     for (int node : topo_order)
    //         cout << node << " ";
    //     cout << "\n";
    // }

    // Ví dụ 7 : LCA
    /*  lca(số đỉnh tối đa, hàm muốn thực hiện vs mảng val, giá trị khởi tạo)
        LCA<int> lca(n, [](int a, int b){ return max(a, b); }, (int)-1e18);

        for (int i = 1; i < n; i++) {
            int u, v, w;cin >> u >> v >> w;
            lca.addEdge(u, v, w);
        }
        lca.build(1);
        while (q--) {
            int u, v;cin >> u >> v;
            cout << lca.query(u, v) << "\n";
        }*/
}
