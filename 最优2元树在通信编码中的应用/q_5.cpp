#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <cctype> // 用于字符检查
#include <limits>
#include <iomanip>

using namespace std;

// 节点结构，用于构造霍夫曼树
struct Node 
{
    int frequency; // 使用频率
    Node* left;    // 左子节点
    Node* right;   // 右子节点

    // 构造函数
    Node(char sym, int freq) : frequency(freq), left(nullptr), right(nullptr) {}
};

// 比较函数，用于优先队列实现小顶堆
struct Compare 
{
    bool operator()(Node* a, Node* b) 
    {
        return a->frequency > b->frequency;
    }
};

// 使用递归方法遍历霍夫曼树，并生成前缀码
void GenerateCodes(Node* root, const string& code, vector<string>& codes) 
{
    if (!root) return;

    // 如果当前节点是叶子节点，则记录前缀码
    if (!root->left && !root->right) 
    {
        cout << setw(5) << root->frequency << ": " << code << endl;
        codes.push_back(code);
        return;
    }

    // 递归遍历左子树和右子树
    GenerateCodes(root->left, code + "0", codes);
    GenerateCodes(root->right, code + "1", codes);
}

// 清理霍夫曼树的内存
void CleanupTree(Node* root) 
{
    if (!root) return;
    CleanupTree(root->left);
    CleanupTree(root->right);
    delete root;
}

// 输入节点个数和每个节点的频率
void InputSymbolsAndFrequencies(int& n, vector<int>& frequencies) 
{
    cout << "请输入最优二元树节点个数[整数范围: 2~2147483647]: ";
    while (!(cin >> n) || n <= 1)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "请输入一个有效的正整数，，且节点个数大于1:" << endl;
    }

    // 初始化
    frequencies.resize(n);

    // 输入每个节点的频率值（即节点标识符）
    cout << "请输入每个节点的内容（频率值）：\n";
    for (int i = 0; i < n; ++i) 
    {
        int frequency;
        while (!(cin >> frequency) || frequency < 0 || frequency > 32767)
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "输入无效，请输入一个合法的频率值 [0~32767]: ";
        }
        frequencies[i] = frequency;
    }
}

int main()
{
    int n;
    vector<int> frequencies; // 存储符号对应的使用频率

    // 输入符号及其频率
    InputSymbolsAndFrequencies(n, frequencies);

    // 构造优先队列，相当于实现对使用频率进行排序（小顶堆：任意节点的值都小于或等于其子节点）
    priority_queue<Node*, vector<Node*>, Compare> pq; // 存储类型：Node*；底层容器：vector<Node*>；优先级规则：Compare
    for (int i = 0; i < n; ++i)
    {
        pq.push(new Node(i, frequencies[i])); // 节点标识符为其在数组中的索引
    }

    // 构造霍夫曼树
    while (pq.size() > 1) 
    {
        Node* left = pq.top();
        pq.pop();
        Node* right = pq.top();
        pq.pop();

        // 合并两个频率最小的节点
        Node* merged = new Node(-1, left->frequency + right->frequency); // 使用-1表示合并节点
        merged->left = left;
        merged->right = right;
        pq.push(merged);
    }

    // 最优二元树的根节点
    Node* root = pq.top();

    // 生成并输出前缀码
    vector<string> codes(n, "");
    cout << endl <<  "最优二元树编码:" << endl;
    GenerateCodes(root, "", codes);

    // 清理动态分配的内存
    CleanupTree(root);

    return 0;
}
