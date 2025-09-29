#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <algorithm>
#include <cstring>
#include <chrono>
#include <cstdlib>
#include <ctime>

using namespace std;

const int INF = INT_MAX;

// ---------- 随机图生成函数 ----------
void generateRandomGraph(vector<vector<int>>& capacity, int nodes, int edges, int maxCapacity, int& source, int& sink) {
    srand(static_cast<unsigned>(time(0)));
    capacity.assign(nodes, vector<int>(nodes, 0));

    for (int i = 0; i < edges; ++i) {
        int u = rand() % nodes;
        int v = rand() % nodes;
        while (u == v || capacity[u][v] > 0) { // 防止生成自环或重复边
            u = rand() % nodes;
            v = rand() % nodes;
        }
        capacity[u][v] = rand() % maxCapacity + 1;
    }

    source = rand() % nodes;
    sink = rand() % nodes;
    while (sink == source) { // 确保源点和汇点不同
        sink = rand() % nodes;
    }
}

// ---------- Ford-Fulkerson 实现 ----------
bool dfs(vector<vector<int>>& residual, vector<bool>& visited, int u, int sink, int& flow) {
    if (u == sink) return true;
    visited[u] = true;

    for (size_t v = 0; v < residual[u].size(); ++v) {
        if (!visited[v] && residual[u][v] > 0) {
            int currFlow = min(flow, residual[u][v]);
            if (dfs(residual, visited, v, sink, currFlow)) {
                residual[u][v] -= currFlow;
                residual[v][u] += currFlow;
                flow = currFlow; // 更新 flow
                return true;
            }
        }
    }
    return false;
}

int fordFulkerson(vector<vector<int>>& capacity, int source, int sink) {
    int n = capacity.size();
    vector<vector<int>> residual = capacity;
    int maxFlow = 0;

    while (true) {
        vector<bool> visited(n, false);
        int flow = INF;
        if (!dfs(residual, visited, source, sink, flow)) break;
        maxFlow += flow;
    }
    return maxFlow;
}

// ---------- Edmonds-Karp 实现 ----------
bool bfs(vector<vector<int>>& residual, vector<int>& parent, int source, int sink) {
    int n = residual.size();
    vector<bool> visited(n, false);
    queue<int> q;
    q.push(source);
    visited[source] = true;
    parent[source] = -1;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v = 0; v < n; ++v) {
            if (!visited[v] && residual[u][v] > 0) {
                parent[v] = u;
                visited[v] = true;

                if (v == sink) return true;
                q.push(v);
            }
        }
    }
    return false;
}

int edmondsKarp(vector<vector<int>>& capacity, int source, int sink) {
    int n = capacity.size();
    vector<vector<int>> residual = capacity;
    vector<int> parent(n);
    int maxFlow = 0;

    while (bfs(residual, parent, source, sink)) {
        int pathFlow = INF;
        for (int v = sink; v != source; v = parent[v]) {
            int u = parent[v];
            pathFlow = min(pathFlow, residual[u][v]);
        }
        for (int v = sink; v != source; v = parent[v]) {
            int u = parent[v];
            residual[u][v] -= pathFlow;
            residual[v][u] += pathFlow;
        }
        maxFlow += pathFlow;
    }
    return maxFlow;
}

// ---------- Push-Relabel 实现 ----------
int pushRelabel(vector<vector<int>>& capacity, int source, int sink) {
    int n = capacity.size();
    vector<vector<int>> flow(n, vector<int>(n, 0));
    vector<int> height(n, 0), excess(n, 0);
    vector<bool> active(n, false);
    height[source] = n;

    queue<int> overflowNodes;

    for (int v = 0; v < n; ++v) {
        if (capacity[source][v] > 0) {
            flow[source][v] = capacity[source][v];
            flow[v][source] = -flow[source][v];
            excess[v] += flow[source][v];
            excess[source] -= flow[source][v];
            if (v != source && v != sink) overflowNodes.push(v);
        }
    }

    auto relabel = [&](int u) {
        int minHeight = INF;
        for (int v = 0; v < n; ++v) {
            if (capacity[u][v] - flow[u][v] > 0) {
                minHeight = min(minHeight, height[v]);
            }
        }
        height[u] = minHeight + 1;
        };

    auto push = [&](int u, int v) {
        int delta = min(excess[u], capacity[u][v] - flow[u][v]);
        flow[u][v] += delta;
        flow[v][u] -= delta;
        excess[u] -= delta;
        excess[v] += delta;
        if (excess[v] > 0 && v != source && v != sink && !active[v]) {
            active[v] = true;
            overflowNodes.push(v);
        }
        };

    while (!overflowNodes.empty()) {
        int u = overflowNodes.front();
        overflowNodes.pop();
        active[u] = false;

        for (int v = 0; v < n; ++v) {
            if (capacity[u][v] - flow[u][v] > 0 && height[u] == height[v] + 1) {
                push(u, v);
                if (excess[u] == 0) break;
            }
        }
        if (excess[u] > 0) {
            relabel(u);
            overflowNodes.push(u);
            active[u] = true;
        }
    }

    return excess[sink];
}

int main() {
    int choice;
    cout << "Choose input method (1: Manual input, 2: Random graph): ";
    cin >> choice;

    vector<vector<int>> capacity;
    int n, m, source, sink;

    if (choice == 1) {
        cout << "Enter number of nodes and edges: ";
        cin >> n >> m;
        capacity.assign(n, vector<int>(n, 0));
        cout << "Enter edges (u, v, capacity):" << endl;
        for (int i = 0; i < m; ++i) {
            int u, v, c;
            cin >> u >> v >> c;
            capacity[u][v] = c;
        }
        cout << "Enter source and sink nodes: ";
        cin >> source >> sink;
    }
    else if (choice == 2) {
        cout << "Enter number of nodes, edges, and max capacity: ";
        cin >> n >> m;
        int maxCapacity;
        cin >> maxCapacity;
        generateRandomGraph(capacity, n, m, maxCapacity, source, sink);
        cout << "Random graph generated with source: " << source << ", sink: " << sink << endl;
    }

    auto start = chrono::high_resolution_clock::now();
    int maxFlowFordFulkerson = fordFulkerson(capacity, source, sink);
    auto end = chrono::high_resolution_clock::now();
    cout << "Ford-Fulkerson Max Flow: " << maxFlowFordFulkerson
        << " (Time: " << chrono::duration_cast<chrono::milliseconds>(end - start).count() << " ms)" << endl;

    start = chrono::high_resolution_clock::now();
    int maxFlowEdmondsKarp = edmondsKarp(capacity, source, sink);
    end = chrono::high_resolution_clock::now();
    cout << "Edmonds-Karp Max Flow: " << maxFlowEdmondsKarp
        << " (Time: " << chrono::duration_cast<chrono::milliseconds>(end - start).count() << " ms)" << endl;

    start = chrono::high_resolution_clock::now();
    int maxFlowPushRelabel = pushRelabel(capacity, source, sink);
    end = chrono::high_resolution_clock::now();
    cout << "Push-Relabel Max Flow: " << maxFlowPushRelabel
        << " (Time: " << chrono::duration_cast<chrono::milliseconds>(end - start).count() << " ms)" << endl;

    return 0;
}
