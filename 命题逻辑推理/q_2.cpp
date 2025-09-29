#include <iostream>
#include <cmath> // 使用cmath库进行数学计算，例如2的幂运算

using namespace std;

// 函数声明
void DisplayIntro();                                        // 显示程序简介
bool EvaluateLogic(bool A, bool B, bool C, bool D, bool E); // 执行逻辑推理判断

/* 主函数 */
int main()
{
    // 显示程序的简介和问题描述
    DisplayIntro();

    cout << "按下回车键开始逻辑推理..." << endl;
    cin.get(); // 等待用户按下回车键

    // 遍历所有命题变量的可能组合（共2^5 = 32种情况）
    for (int i = 0; i < (1 << 5); i++)
    {
        // 使用位操作提取每一位作为布尔值
        bool A = i & 0b1;      // 第0位对应A
        bool B = i & 0b10;     // 第1位对应B
        bool C = i & 0b100;    // 第2位对应C
        bool D = i & 0b1000;   // 第3位对应D
        bool E = i & 0b10000;  // 第4位对应E

        // 调用逻辑推理函数进行验证
        if (EvaluateLogic(A, B, C, D, E))
        {
            // 输出满足条件的命题组合
            cout << "推理结果: A = " << (A ? "True" : "False")
                << ", B = " << (B ? "True" : "False") << endl;
            cout << "所以营业员 " << (A ? "A" : "")
                << (B ? "B" : "") << " 偷了手表" << endl;
        }
    }

    // 等待用户输入后退出程序
    cout << "\n按任意键退出程序..." << endl;
    cin.get();
    return 0;
}

void DisplayIntro()
{
    // 显示标题
    cout << "+---------------------------------+" << endl;
    cout << "|          命题逻辑推理           |" << endl;
    cout << "|  Propositional Logic Reasoning  |" << endl;
    cout << "+---------------------------------+" << endl << endl;

    // 显示问题描述
    cout << "问题描述" << endl;
    cout << "[命题 1] 营业员 A 或 B 偷了手表" << endl;
    cout << "[命题 2] 若 A 作案，则作案不在营业时间" << endl;
    cout << "[命题 3] 若 B 提供的证据正确，则货柜未上锁" << endl;
    cout << "[命题 4] 若 B 提供的证据不正确，则作案发生在营业时间" << endl;
    cout << "[命题 5] 货柜上了锁" << endl << endl;

    // 显示命题变量的表示方式
    cout << "命题变元表示" << endl;
    cout << "[命题 A] 营业员 A 偷了手表" << endl;
    cout << "[命题 B] 营业员 B 偷了手表" << endl;
    cout << "[命题 C] 作案不在营业时间" << endl;
    cout << "[命题 D] B 提供的证据正确" << endl;
    cout << "[命题 E] 货柜未上锁" << endl << endl;
}

/* 参数设置：
   bool A - 营业员 A 是否偷了手表
   bool B - 营业员 B 是否偷了手表
   bool C - 作案是否发生在非营业时间
   bool D - B 提供的证据是否正确
   bool E - 货柜是否未上锁
 */
bool EvaluateLogic(bool A, bool B, bool C, bool D, bool E)
{
    return (A || B) &&      // 命题 1: A 或 B 至少一人作案
        (!A || C) &&        // 命题 2: 若 A 作案，则必须在非营业时间
        (!D || E) &&        // 命题 3: 若 B 的证据正确，则货柜未上锁
        (D || !C) &&        // 命题 4: 若 B 的证据不正确，则作案发生在营业时间
        !E;              // 命题 5: 货柜已上锁
}