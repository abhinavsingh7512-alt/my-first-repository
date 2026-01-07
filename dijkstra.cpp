#include <iostream>
#include <vector>
#include <queue>
#include <limits>
using namespace std;

using ll = long long;
const ll INF = numeric_limits<ll>::max();

struct Edge {
    int to;
    ll w;
};

vector<ll> dijkstra(int n, int src, const vector<vector<Edge>>& adj) {
    vector<ll> dist(n, INF);
    dist[src] = 0;

    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
    pq.push({0, src});

    while (!pq.empty()) {
        auto top = pq.top(); pq.pop();
        ll d = top.first;
        int u = top.second;

        if (d != dist[u]) continue;

        for (const Edge &e : adj[u]) {
            int v = e.to;
            ll w = e.w;
            if (dist[v] > d + w) {
                dist[v] = d + w;
                pq.push({dist[v], v});
            }
        }
    }

    return dist;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<Edge>> adj(n);

    for (int i = 0; i < m; ++i) {
        int u, v;
        ll w;
        cin >> u >> v >> w;
        u--; 
        v--;
        adj[u].push_back({v, w});
        // adj[v].push_back({u, w}); // for undirected graph
    }

    int src;
    cin >> src;
    src--;

    vector<ll> dist = dijkstra(n, src, adj);

    for (int i = 0; i < n; ++i) {
        if (dist[i] == INF) cout << "INF";
        else cout << dist[i];
        if (i + 1 < n) cout << ' ';
    }
    cout << '\n';

    return 0;
}
