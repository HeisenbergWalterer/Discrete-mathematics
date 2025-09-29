#include <iostream>
#include <vector>
#include <limits>

using namespace std;

// Warshall 算法实现传递闭包
void WarshallAlgorithm(vector<vector<int>>& relationMatrix) 
{
    int n = relationMatrix.size(); // 获取矩阵的规模

    // Warshall 算法核心逻辑
    for (int k = 0; k < n; ++k) // 遍历每一个中间节点 k
    { 
        for (int i = 0; i < n; ++i) // 遍历每一个起点 i
        { 
            for (int j = 0; j < n; ++j) // 遍历每一个终点 j
            {
                /*
                 * 如果从节点 i 到节点 k 可达 (relationMatrix[i][k] == 1),
                 * 且从节点 k 到节点 j 可达 (relationMatrix[k][j] == 1),
                 * 那么节点 i 到节点 j 应该设置为可达 (relationMatrix[i][j] = 1)。
                 */
                relationMatrix[i][j] = relationMatrix[i][j] || (relationMatrix[i][k] && relationMatrix[k][j]);
            }
        }
    }
}

// 打印关系矩阵
void PrintMatrix(const vector<vector<int>>& matrix) 
{
    int n = matrix.size();
    cout << "矩阵:" << endl;
    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < n; ++j) 
        {
            cout << matrix[i][j] << " ";
        }
        cout << endl;
    }
}

// 输入矩阵大小并验证
int InputMatrixSize() 
{
    int n;
    while (true) 
    {
        cout << "请输入集合的大小 (矩阵的维数，2~100): ";
        cin >> n;
        if (cin.good() && n >= 2 && n <= 100) 
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return n;
        }
        else 
        {
            cerr << "输入无效，请输入一个 2 到 100 之间的整数!" << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

// 输入关系矩阵
vector<vector<int>> InputRelationMatrix(int size) 
{
    vector<vector<int>> matrix(size, vector<int>(size));
    cout << "请输入关系矩阵 (每行输入 " << size << " 个 0 或 1):" << endl;
    for (int i = 0; i < size; ++i) 
    {
        for (int j = 0; j < size; ++j)
        {
            while (true) 
            {
                cin >> matrix[i][j];
                if (cin.good() && (matrix[i][j] == 0 || matrix[i][j] == 1)) 
                {
                    break;
                }
                else
                {
                    cerr << "输入无效，请重新输入矩阵元素 (0 或 1):" << endl;
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }
            }
        }
    }
    return matrix;
}

int main() 
{
    while (true) 
    {
        cout << "+-------------------------------------------+" << endl;
        cout << "|     Warshall 算法求解传递闭包程序         |" << endl;
        cout << "+-------------------------------------------+" << endl << endl;

        // 输入矩阵大小
        int size = InputMatrixSize();

        // 输入关系矩阵
        vector<vector<int>> relationMatrix = InputRelationMatrix(size);

        cout << "\n输入的初始关系矩阵为:" << endl;
        PrintMatrix(relationMatrix);

        // 调用 Warshall 算法求传递闭包
        WarshallAlgorithm(relationMatrix);

        cout << "\n传递闭包后的关系矩阵为:" << endl;
        PrintMatrix(relationMatrix);

        // 是否继续运行程序
        cout << "\n是否继续运行程序? (y/n): ";
        char choice;
        cin >> choice;
        if (choice == 'n' || choice == 'N') break;

    }

    return 0;
}
