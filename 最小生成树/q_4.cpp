#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip> // 用于格式化输出
#include <set> // 用于存储唯一的顶点

using namespace std;

// 定义边的数据结构
struct Edge
{
    int u, v;       // 边的两个端点
    int weight;     // 边的权值

    bool operator<(const Edge& other) const
    {
        return weight < other.weight;
    }
};

// 并查集类
class UnionFind
{
private:
    vector<int> parent;
    vector<int> rank;

public:
    UnionFind(int n)
    {
        // 初始化
        parent.resize(n);
        rank.resize(n, 0);
        for (int i = 0; i < n; i++)
        {
            parent[i] = i;
        }
    }

    int Find(int x) // 找到节点x所属集合的根节点
    {
        if (parent[x] != x)
        {
            parent[x] = Find(parent[x]); // 把根节点作为父节点（相当于压缩路径）
        }
        return parent[x];
    }

    bool Unite(int x, int y)
    {
        int rootX = Find(x);
        int rootY = Find(y);

        if (rootX != rootY) // 根据树的的高度，将矮的树连接到高的树上
        {
            if (rank[rootX] > rank[rootY])
            {
                parent[rootY] = rootX;
            }
            else if (rank[rootX] < rank[rootY])
            {
                parent[rootX] = rootY;
            }
            else
            {
                parent[rootY] = rootX;
                rank[rootX]++;
            }
            return true;
        }
        return false;
    }
};

// Kruskal算法实现
pair<int, vector<Edge>> kruskal(int n, vector<Edge>& edges)
{
    sort(edges.begin(), edges.end()); // 按权值排序
    UnionFind uf(n);                  // 创建并查集
    vector<Edge> mst;                 // 用于保存最小生成树的边
    int totalWeight = 0;              // 最小生成树的总权值

    for (const Edge& edge : edges)
    {
        if (uf.Unite(edge.u, edge.v)) // 如果两顶点未连接，加入最小生成树
        {
            mst.push_back(edge);
            totalWeight += edge.weight;
        }
    }
    // 返回总权值和边集
    return { totalWeight, mst };
}

void DisplayEdgeWeights(const vector<Edge>& edges)
{
    cout << "所有边的权值:\n";
    for (const Edge& edge : edges)
    {
        cout << "边 (" << edge.u + 1 << ", " << edge.v + 1 << ") 权值: " << edge.weight << "\n";
    }
}

// 输出最小生成树的边信息
void DisplayMSTEdges(const vector<Edge>& mst) {
    cout << "\n最小生成树的边:\n";
    for (const auto& edge : mst) {
        cout << "边 (" << edge.u << ", " << edge.v << ") 权重: " << edge.weight << endl;
    }
}

int main()
{
    int n, m;
    cout << "请输入图的顶点数目: ";
    cin >> n;
    cout << "请输入图的边的数目: ";
    cin >> m;

    vector<Edge> edges(m);

    cout << "请输入每条边的起点（使用0索引）、终点和权重（格式：起点 终点 权重）:\n";
    for (int i = 0; i < m; i++)
    {
        cout << "第 " << (i + 1) << " 条边: ";
        cin >> edges[i].u >> edges[i].v >> edges[i].weight;
    }

    // 输出边权值
    DisplayEdgeWeights(edges);
    cout << endl;

    // 调用 Kruskal 算法
    auto result = kruskal(n, edges);
    int totalWeight = result.first;
    vector<Edge> mst = result.second;

    // 输出最小生成树结果
    cout << "\n最小生成树的总权值: " << totalWeight << "\n";

    // 输出最小生成树的边信息
    DisplayMSTEdges(mst);


    return 0;
}
