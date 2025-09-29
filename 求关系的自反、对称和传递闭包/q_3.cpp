#include <iostream>
#include <vector>
#include <limits>

using namespace std;

// 定义矩阵类型
using Matrix = vector<vector<int>>;

// 计算自反闭包
Matrix CalculateReflexiveClosure(const Matrix& matrix) 
{
    Matrix result = matrix;
    size_t size = result.size();

    for (size_t i = 0; i < size; ++i) 
    {
        result[i][i] = 1; // 设置对角线元素为1
    }
    return result;
}

// 计算对称闭包
Matrix CalculateSymmetricClosure(const Matrix& matrix) 
{
    Matrix result = matrix;
    size_t size = result.size();

    for (size_t i = 0; i < size; ++i) 
    {
        for (size_t j = 0; j < size; ++j) 
        {
            if (result[i][j] == 1) 
            {
                result[j][i] = 1; // 保证对称关系
            }
        }
    }
    return result;
}

//计算传递闭包
Matrix CalculateTransitiveClosure(const Matrix& matrix) 
{
    Matrix result = matrix;
    size_t size = result.size();

    for (size_t k = 0; k < size; ++k) 
    {
        for (size_t i = 0; i < size; ++i) 
        {
            for (size_t j = 0; j < size; ++j) 
            {
                result[i][j] = result[i][j] || (result[i][k] && result[k][j]); // Floyd-Warshall 算法
            }
        }
    }
    return result;
}

// 打印矩阵
void PrintMatrix(const Matrix& matrix) 
{
    size_t size = matrix.size();
    for (size_t i = 0; i < size; ++i) 
    {
        cout << " ";
        cout << "[";
        for (size_t j = 0; j < size; ++j) 
        {
            if (j > 0)
            {
                cout << ",";
            }
            cout << matrix[i][j];
        }
        cout << "]" << endl;
    }
}

// 输入矩阵
Matrix InputMatrix(int row, int col)
{
    Matrix matrix(row, vector<int>(col, 0));
    cout << "请输入矩阵内容 (0 或 1):" << endl << endl;

    for (int i = 0; i < row; ++i) 
    {
        cout << "请输入第" << i << "行元素：";
        for (int j = 0; j < col; ++j) 
        {
            int value;
            while (true) 
            {
                cin >> value;
                if (value == 0 || value == 1) 
                {
                    matrix[i][j] = value;
                    break;
                }
                else 
                {
                    cout << "请输入 0 或 1！" << endl;
                }
            }
        }
    }
    return matrix;
}

int main() 
{
    cout << "+--------------------------------------------------------------+" << endl;
    cout << "|                                                              |" << endl;
    cout << "|                  求关系的自反、对称、传递闭包                |" << endl;
    cout << "|                                                              |" << endl;
    cout << "+--------------------------------------------------------------+" << endl << endl;

    // 输入矩阵大小
    int row, col;
    while (true) 
    {
        cout << "请输入矩阵的行 (2~10): ";
        cin >> row;

        if (row >= 2 && row <= 10)
        {
            break;
        }
        else 
        {
            cout << "输入无效，请输入范围内的值！" << endl;
        }
    }
    while (true)
    {
        cout << "请输入矩阵的列 (2~10): ";
        cin >> col;

        if (col >= 2 && col <= 10)
        {
            break;
        }
        else
        {
            cout << "输入无效，请输入范围内的值！" << endl;
        }
    }

    // 输入矩阵
    Matrix matrix = InputMatrix(row, col);

    // 计算并输出自反闭包
    cout << "\n自反闭包:\n";
    Matrix reflexiveClosure = CalculateReflexiveClosure(matrix);
    PrintMatrix(reflexiveClosure);

    // 计算并输出对称闭包
    cout << "\n对称闭包:\n";
    Matrix symmetricClosure = CalculateSymmetricClosure(matrix);
    PrintMatrix(symmetricClosure);

    // 计算并输出传递闭包
    cout << "\n传递闭包:\n";
    Matrix transitiveClosure = CalculateTransitiveClosure(matrix);
    PrintMatrix(transitiveClosure);

    return 0;
}